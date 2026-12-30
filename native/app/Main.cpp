// HEXTONE native app.
// The HEXTONE screens run unchanged in a web view. Every sound they make goes through the C++ engine
// (engine/hx_engine.*) straight to the audio interface on Windows, or the USB input on iPhone, for low latency.
#include <juce_gui_extra/juce_gui_extra.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "BinaryData.h"
#include "hx_engine.h"
#include "LowDelay.h"

#if JUCE_IOS
std::string hxPreferUsbInput();     // IosAudio.mm: picks the USB audio input (amp or interface) when one is plugged in
std::string hxRouteInputName();
std::string hxRouteOutputName();
#endif

namespace hxapp
{
using namespace juce;

static const Colour kBack { 0xff14100d };
static const Colour kInk  { 0xfff3eddf };
static const Colour kNeon { 0xffa5f3dd };

static File dataDir()
{
    auto d = File::getSpecialLocation (File::userApplicationDataDirectory).getChildFile ("HEXTONE");
    d.createDirectory();
    return d;
}

static std::vector<std::byte> bytesOf (const char* data, size_t size)
{
    const auto* p = reinterpret_cast<const std::byte*> (data);
    return { p, p + size };
}

static String mimeFor (const String& name)
{
    if (name.endsWithIgnoreCase (".html")) return "text/html; charset=utf-8";
    if (name.endsWithIgnoreCase (".js"))   return "text/javascript; charset=utf-8";
    if (name.endsWithIgnoreCase (".css"))  return "text/css; charset=utf-8";
    if (name.endsWithIgnoreCase (".json")) return "application/json";
    if (name.endsWithIgnoreCase (".png"))  return "image/png";
    if (name.endsWithIgnoreCase (".svg"))  return "image/svg+xml";
    return "application/octet-stream";
}

//==============================================================================
// The audio thread: hands every device buffer to the engine.
struct AudioCallback final : public AudioIODeviceCallback
{
    std::atomic<hx::Engine*> engine { nullptr };   // only changed while this callback is removed from the device

    void audioDeviceIOCallbackWithContext (const float* const* in, int numIn, float* const* out, int numOut,
                                           int numSamples, const AudioIODeviceCallbackContext&) override
    {
        ScopedNoDenormals noDenormals;   // fading tails must not slow the audio thread down

        if (auto* e = engine.load())
        {
            e->processDevice (in, numIn, out, numOut, numSamples);
            return;
        }

        for (int c = 0; c < numOut; ++c)
            if (out[c] != nullptr)
                FloatVectorOperations::clear (out[c], numSamples);
    }

    void audioDeviceAboutToStart (AudioIODevice*) override {}
    void audioDeviceStopped() override {}
};

//==============================================================================
// Links leave the app for the system browser, so the rig page is never replaced.
class RigBrowser final : public WebBrowserComponent
{
public:
    using WebBrowserComponent::WebBrowserComponent;

    bool pageAboutToLoad (const String& url) override
    {
        if (url.startsWith (getResourceProviderRoot()) || url.startsWith ("about:") || url.startsWith ("data:")
            || url.startsWith ("blob:") || url.startsWith ("javascript:"))
            return true;

        openOutside (url);
        return false;
    }

    void newWindowAttemptingToLoad (const String& url) override   { openOutside (url); }

private:
    static void openOutside (const String& url)
    {
        if (url.startsWithIgnoreCase ("https://") || url.startsWithIgnoreCase ("http://") || url.startsWithIgnoreCase ("mailto:"))
            URL (url).launchInDefaultBrowser();
    }
};

//==============================================================================
// Audio interface settings, shown in place of the rig (native web views always sit above other components).
class SettingsPanel final : public Component,
                            private Timer
{
public:
    // Fills in the line under the "Find the shortest delay" button, and says whether the amp maker's own driver is missing.
    std::function<String (bool& needsDriver, bool& busy)> status;
    std::function<void()> findShortest;

    SettingsPanel (AudioDeviceManager& dm, int inputMode, std::function<void (int)> onInputMode, std::function<void()> onDone)
        : selector (dm, 1, 2, 2, 2, false, false, false, false),
          inputModeChanged (std::move (onInputMode)),
          done (std::move (onDone))
    {
        title.setText ("Audio interface", dontSendNotification);
        title.setFont (FontOptions (22.0f, Font::bold));
        title.setColour (Label::textColourId, kInk);
        addAndMakeVisible (title);

        hint.setText (
           #if JUCE_IOS
            "Plug your amp or interface into the USB-C port. HEXTONE uses it for input automatically. "
            "A smaller buffer means lower latency; raise it if you hear clicks.",
           #else
            "HEXTONE picks the fastest driver for your amp by itself. If you change it by hand below, it keeps your choice. "
            "If you hear crackles, choose a bigger buffer.",
           #endif
            dontSendNotification);
        hint.setFont (FontOptions (14.0f));
        hint.setColour (Label::textColourId, Colours::white.withAlpha (0.78f));
        hint.setJustificationType (Justification::topLeft);
        addAndMakeVisible (hint);

        inputLabel.setText ("Guitar input", dontSendNotification);
        inputLabel.setFont (FontOptions (15.0f, Font::bold));
        inputLabel.setColour (Label::textColourId, kInk);
        addAndMakeVisible (inputLabel);

        inputBox.addItem ("Automatic (the input you play)", 1);
        inputBox.addItem ("Input 1", 2);
        inputBox.addItem ("Input 2", 3);
        inputBox.addItem ("Both inputs (stereo)", 4);
        inputBox.setSelectedId (jlimit (0, 3, inputMode) + 1, dontSendNotification);
        inputBox.onChange = [this] { if (inputModeChanged) inputModeChanged (inputBox.getSelectedId() - 1); };
        addAndMakeVisible (inputBox);

        addAndMakeVisible (selector);

       #if JUCE_WINDOWS
        findButton.setButtonText ("Find the shortest delay");
        findButton.setColour (TextButton::buttonColourId, kNeon.withAlpha (0.22f));
        findButton.setColour (TextButton::textColourOffId, kInk);
        findButton.onClick = [this] { if (findShortest) findShortest(); timerCallback(); };
        addAndMakeVisible (findButton);

        driverButton.setButtonText ("Get the NUX driver");
        driverButton.setColour (TextButton::buttonColourId, kNeon.withAlpha (0.22f));
        driverButton.setColour (TextButton::textColourOffId, kInk);
        driverButton.onClick = [] { URL ("https://nuxaudio.com/product/mightylitebtmkii/").launchInDefaultBrowser(); };
        addChildComponent (driverButton);

        statusLabel.setFont (FontOptions (14.0f));
        statusLabel.setColour (Label::textColourId, kInk);
        statusLabel.setJustificationType (Justification::topLeft);
        addAndMakeVisible (statusLabel);
        startTimerHz (4);
       #endif

        doneButton.setButtonText ("Back to the rig");
        doneButton.setColour (TextButton::buttonColourId, kNeon.withAlpha (0.22f));
        doneButton.setColour (TextButton::textColourOffId, kInk);
        doneButton.onClick = [this] { if (done) done(); };
        addAndMakeVisible (doneButton);
    }

    void paint (Graphics& g) override
    {
        g.fillAll (kBack);
        g.setColour (kNeon.withAlpha (0.35f));
        g.drawHorizontalLine (title.getBottom() + 2, (float) title.getX(), (float) title.getRight());
    }

    void resized() override
    {
        auto r = getLocalBounds();

        if (auto* d = Desktop::getInstance().getDisplays().getPrimaryDisplay())
            r = d->safeAreaInsets.subtractedFrom (r);

        r = r.reduced (18, 14);
        title.setBounds (r.removeFromTop (36));
        r.removeFromTop (8);
        hint.setBounds (r.removeFromTop (58));
        auto row = r.removeFromTop (32);
        inputLabel.setBounds (row.removeFromLeft (110));
        inputBox.setBounds (row.withTrimmedLeft (6));
        r.removeFromTop (10);
       #if JUCE_WINDOWS
        auto fast = r.removeFromTop (34);
        findButton.setBounds (fast.removeFromLeft (jmin (200, fast.getWidth() / 2 - 4)));
        fast.removeFromLeft (8);
        driverButton.setBounds (fast.removeFromLeft (jmin (180, fast.getWidth())));
        r.removeFromTop (4);
        statusLabel.setBounds (r.removeFromTop (72));
        r.removeFromTop (6);
       #endif
        doneButton.setBounds (r.removeFromBottom (46).withSizeKeepingCentre (220, 42));
        r.removeFromBottom (10);
        selector.setBounds (r);
    }

private:
    void timerCallback() override
    {
        if (! status) return;
        bool needsDriver = false, busy = false;
        statusLabel.setText (status (needsDriver, busy), dontSendNotification);
        driverButton.setVisible (needsDriver);
        findButton.setEnabled (! busy);
        selector.setEnabled (! busy);
    }

    Label title, hint, inputLabel, statusLabel;
    ComboBox inputBox;
    AudioDeviceSelectorComponent selector;
    TextButton doneButton, findButton, driverButton;
    std::function<void (int)> inputModeChanged;
    std::function<void()> done;
};

//==============================================================================
class MainComponent final : public Component,
                            private Timer,
                            private ChangeListener
{
public:
    MainComponent()
    {
        setOpaque (true);
        inputMode = loadSettings().getIntValue ("inputMode", 0);
        startAudio();

        browser = std::make_unique<RigBrowser> (browserOptions());
        addAndMakeVisible (*browser);

       #if JUCE_WINDOWS
        if (! WebBrowserComponent::areOptionsSupported (browserOptions()))
        {
            problem = "HEXTONE needs the Microsoft Edge WebView2 Runtime. Install it from Microsoft's website, then open HEXTONE again.";
            browser->setVisible (false);
        }
       #endif

        browser->goToURL (WebBrowserComponent::getResourceProviderRoot());
        startTimerHz (60);

       #if JUCE_IOS || JUCE_ANDROID
        setSize (400, 860);
       #else
        setSize (480, 920);
       #endif
    }

    ~MainComponent() override
    {
        stopTimer();
        deviceManager.removeChangeListener (this);
        deviceManager.removeAudioCallback (&audio);
        deviceManager.closeAudioDevice();
        audio.engine.store (nullptr);
        settings.reset();
        browser.reset();
        engine.reset();
    }

    void paint (Graphics& g) override
    {
        g.fillAll (kBack);

        if (problem.isNotEmpty())
        {
            g.setColour (kInk);
            g.setFont (FontOptions (16.0f));
            g.drawFittedText (problem, getLocalBounds().reduced (24), Justification::centred, 6);
        }
    }

    void resized() override
    {
        if (browser != nullptr)  browser->setBounds (getLocalBounds());
        if (settings != nullptr) settings->setBounds (getLocalBounds());
    }

private:
    //==============================================================================
    WebBrowserComponent::Options browserOptions()
    {
        auto webData = dataDir().getChildFile ("WebView");
        webData.createDirectory();

        return WebBrowserComponent::Options {}
            .withBackend (WebBrowserComponent::Options::Backend::webview2)
            .withWinWebView2Options (WebBrowserComponent::Options::WinWebView2 {}
                                         .withUserDataFolder (webData)
                                         .withStatusBarDisabled()
                                         .withBackgroundColour (kBack))
            .withKeepPageLoadedWhenBrowserIsHidden()
            .withNativeIntegrationEnabled()
            .withEventListener ("hx", [this] (var payload) { onCommands (payload.toString()); })
            .withResourceProvider ([this] (const String& url) { return resourceFor (url); });
    }

    std::optional<WebBrowserComponent::Resource> resourceFor (const String& url)
    {
        auto path = url.upToFirstOccurrenceOf ("?", false, false).upToFirstOccurrenceOf ("#", false, false);
        auto name = path.fromLastOccurrenceOf ("/", false, false);

        if (name.isEmpty())
            name = "index.html";

        if (name == "hxev")
            return eventsForPage();

        if (name == "hxinit.js")
        {
            const auto text = ("window.__HX_INIT__=" + deviceInfo().dump (-1, ' ', false, hx::json::error_handler_t::replace) + ";");
            return WebBrowserComponent::Resource { bytesOf (text.data(), text.size()), mimeFor (name) };
        }

        int size = 0;
        const auto resourceName = name.replaceCharacters (".-", "__");

        if (const auto* data = BinaryData::getNamedResource (resourceName.toRawUTF8(), size))
            return WebBrowserComponent::Resource { bytesOf (data, (size_t) size), mimeFor (name) };

        return std::nullopt;
    }

    //==============================================================================
    void onCommands (const String& text)
    {
        auto batch = hx::json::parse (text.toStdString(), nullptr, false);

        if (batch.is_discarded() || ! batch.is_array())
            return;

        auto rest = hx::json::array();

        for (auto& c : batch)
        {
            if (c.is_array() && ! c.empty() && c[0].is_string() && c[0].get<std::string>() == "native")
                onNativeCommand (c);
            else
                rest.push_back (std::move (c));
        }

        if (engine != nullptr && ! rest.empty())
        {
            try { engine->post (rest); }
            catch (const std::exception&) {}
        }
    }

    void onNativeCommand (const hx::json& c)
    {
        const auto what = (c.size() > 1 && c[1].is_string()) ? c[1].get<std::string>() : std::string();

        if (what == "audioSettings")
            showSettings (true);
    }

    void showSettings (bool show)
    {
        if (show && settings == nullptr)
        {
            settings = std::make_unique<SettingsPanel> (deviceManager, inputMode,
                                                        [this] (int m) { setInputMode (m); },
                                                        [this] { MessageManager::callAsync ([sp = SafePointer<MainComponent> (this)] { if (sp != nullptr) sp->showSettings (false); }); });
           #if JUCE_WINDOWS
            settings->status = [this] (bool& needsDriver, bool& busy) { return lowDelayStatus (needsDriver, busy); };
            settings->findShortest = [this] { beginLowDelay (true); };
           #endif
            addAndMakeVisible (*settings);
            settings->setBounds (getLocalBounds());
            browser->setVisible (false);
        }
        else if (! show && settings != nullptr)
        {
            settings.reset();
            browser->setVisible (true);
            devInfoDirty = true;
        }
    }

    void setInputMode (int m)
    {
        inputMode = jlimit (0, 3, m);
        if (engine != nullptr) engine->inMode.store (inputMode);
        auto props = loadSettings();
        props.setValue ("inputMode", inputMode);
        saveSettings (props);
        devInfoDirty = true;
    }

    //==============================================================================
    void timerCallback() override
    {
        if (engine == nullptr || browser == nullptr)
            return;

       #if JUCE_WINDOWS
        lowDelayTick();

        if (engine == nullptr)
            return;
       #endif

        engine->freeRetired();   // nodes the page has let go of
    }

    /** The page asks for this about 30 times a second: meters, tuner, clock and messages from the engine, as raw samples.
        It is pulled, never pushed. Pushing it through emitEvent() meant escaping hundreds of kilobytes of text on this thread,
        which got slower the further behind it fell, until the window stopped responding. */
    WebBrowserComponent::Resource eventsForPage()
    {
        std::vector<hx::json> extra;

        if (engine == nullptr)
            return { bytesOf ("\2\0\0\0[]  ", 8), "application/octet-stream" };

        const int sel = engine->inSelPub.load();
        if (sel != lastInSel) { lastInSel = sel; devInfoDirty = true; }

        if (devInfoDirty)
        {
            devInfoDirty = false;
            auto d = deviceInfo();
            d["t"] = "dev";
            extra.push_back (std::move (d));
        }

        const auto packed = engine->packEvents (std::move (extra));
        return { bytesOf (packed.data(), packed.size()), "application/octet-stream" };
    }

    //==============================================================================
    void startAudio()
    {
        auto stateFile = dataDir().getChildFile ("audio-device.xml");
        std::unique_ptr<XmlElement> saved;

        if (stateFile.existsAsFile())
            saved = XmlDocument::parse (stateFile);

        AudioDeviceManager::AudioDeviceSetup preferred;
        preferred.sampleRate = 48000.0;
        preferred.bufferSize = 128;

        deviceManager.initialise (2, 2, saved.get(), true, {}, &preferred);

       #if JUCE_WINDOWS
        {
            auto props = loadSettings();
            low.auto_ = props.getIntValue ("audioAuto", 0) >= kLowDelayVersion;
            low.asioFailed = props.getValue ("asioFailed");
            low.byHand = low.auto_ && props.getBoolValue ("audioByHand", false);
            low.lookAt = Time::getMillisecondCounter() + 2500;   // once the rig is on screen, look for the amp and its fastest driver
        }
       #endif

        tuneDevice();
        makeEngine (currentRate());
        deviceManager.addChangeListener (this);
    }

   #if JUCE_WINDOWS
    //==============================================================================
    // Windows offers several ways to reach the same amp, and they differ by tens of milliseconds. HEXTONE tries them fastest first
    // (the maker's own ASIO driver, exclusive mode, then the shared modes), listens for dropouts, and keeps the first one that plays cleanly.
    struct Route { String type, in, out; };

    struct LowDelay
    {
        bool on = false, byHand = false, auto_ = false;
        std::vector<Route> routes;
        std::vector<int> sizes;
        size_t route = 0, size = 0;
        int step = 0, xruns = 0, bumps = 0, watchXruns = 0;
        uint32 next = 0, quietUntil = 0, lookAt = 0, watchAt = 0;
        String key, note, asioFailed;
    } low;

    static constexpr int kLowDelayVersion = 3;

    AudioIODeviceType* typeNamed (const String& n)
    {
        for (auto* t : deviceManager.getAvailableDeviceTypes())
            if (t->getTypeName() == n) return t;
        return nullptr;
    }

    StringArray asioDrivers()
    {
        if (auto* t = typeNamed ("ASIO")) return t->getDeviceNames();
        return {};
    }

    /** The input the guitar is plugged into: the NUX amp or an audio interface, if one is there. */
    String guitarInput()
    {
        if (auto* t = typeNamed ("Windows Audio"))
            return hxlow::findInterface (t->getDeviceNames (true), asioDrivers(), deviceManager.getAudioDeviceSetup().inputDeviceName);
        return {};
    }

    /** Is HEXTONE already playing through that device, in and out, by its best driver? */
    bool onFastRoute (const String& device)
    {
        const auto setup = deviceManager.getAudioDeviceSetup();
        const auto driver = hxlow::ownAsioDriver (asioDrivers(), device);

        if (deviceManager.getCurrentAudioDevice() == nullptr) return false;
        if (deviceManager.getCurrentAudioDeviceType() == "ASIO") return setup.inputDeviceName == driver || setup.outputDeviceName == driver;
        if (driver.isNotEmpty() && driver != low.asioFailed) return false;

        auto* shared = typeNamed ("Windows Audio");
        const auto out = shared != nullptr ? hxlow::partnerOf (device, shared->getDeviceNames (false)) : String();
        return hxlow::core (setup.inputDeviceName) == hxlow::core (device) && (out.isEmpty() || hxlow::core (setup.outputDeviceName) == hxlow::core (out));
    }

    void setByHand (bool b)
    {
        low.byHand = b;
        auto props = loadSettings();
        props.setValue ("audioByHand", b);
        saveSettings (props);
    }

    void beginLowDelay (bool asked)
    {
        if (low.on)
            return;

        for (auto* t : deviceManager.getAvailableDeviceTypes())
            t->scanForDevices();          // a driver that was installed a minute ago counts too

        const auto setup = deviceManager.getAudioDeviceSetup();
        auto in = guitarInput(), out = String();
        auto* shared = typeNamed ("Windows Audio");

        if (shared == nullptr)
            return;

        if (in.isNotEmpty())
        {
            out = hxlow::partnerOf (in, shared->getDeviceNames (false));
        }
        else
        {
            if (! asked)
                return;                    // only the user can say which of the other inputs is the guitar

            in = setup.inputDeviceName;

            if (! shared->getDeviceNames (true).contains (in))
            {
                low.note = "HEXTONE can't tell which input is your guitar. Pick it below, then press the button again.";
                return;
            }
        }

        if (out.isEmpty())
            out = shared->getDeviceNames (false).contains (setup.outputDeviceName) ? setup.outputDeviceName : shared->getDeviceNames (false)[jmax (0, shared->getDefaultDeviceIndex (false))];

        low.routes.clear();

        if (const auto d = hxlow::ownAsioDriver (asioDrivers(), in); d.isNotEmpty())
            low.routes.push_back ({ "ASIO", d, d });

        low.routes.push_back ({ "Windows Audio (Exclusive Mode)", in, out });
        low.routes.push_back ({ "Windows Audio (Low Latency Mode)", in, out });
        low.routes.push_back ({ "Windows Audio", in, out });

        low.on = true;
        low.route = low.size = 0;
        low.step = 0;
        low.bumps = 0;
        low.note = "Trying the fastest drivers. This takes a few seconds and the sound may cut in and out.";
        low.next = Time::getMillisecondCounter() + 200;
        if (asked) setByHand (false);
    }

    bool openRoute (const Route& r, int bufferSize)
    {
        if (typeNamed (r.type) == nullptr)
            return false;

        if (deviceManager.getCurrentAudioDeviceType() != r.type)
            deviceManager.setCurrentAudioDeviceType (r.type, true);

        auto setup = deviceManager.getAudioDeviceSetup();
        setup.inputDeviceName = r.in;
        setup.outputDeviceName = r.out;
        setup.sampleRate = 48000.0;
        setup.bufferSize = bufferSize;
        setup.useDefaultInputChannels = setup.useDefaultOutputChannels = true;

        const auto error = deviceManager.setAudioDeviceSetup (setup, true);
        auto* d = deviceManager.getCurrentAudioDevice();
        return error.isEmpty() && d != nullptr && d->isOpen() && d->getActiveInputChannels().countNumberOfSetBits() > 0;
    }

    void lowDelayTick()
    {
        const auto now = Time::getMillisecondCounter();

        if (! low.on)
        {
            if (low.lookAt != 0 && now > low.lookAt)
            {
                low.lookAt = 0;
                const auto device = guitarInput();
                auto* d = deviceManager.getCurrentAudioDevice();

                if (device.isNotEmpty() && ! low.byHand && (! low.auto_ || ! onFastRoute (device)))
                    beginLowDelay (false);
                else if (d == nullptr)
                    openRoute ({ "Windows Audio", {}, {} }, 0);
            }

            // it was clean when it was chosen, but a heavy preset can ask for more: give it one size more if it keeps dropping out
            if (low.auto_ && ! low.byHand && now > low.watchAt)
            {
                const int x = deviceManager.getXRunCount();

                if (low.watchAt != 0 && x - low.watchXruns > 12 && low.bumps < 2 && low.size + 1 < low.sizes.size() && low.route < low.routes.size())
                {
                    ++low.bumps;
                    low.quietUntil = now + 2000;
                    openRoute (low.routes[low.route], low.sizes[++low.size]);
                    devInfoDirty = true;
                }

                low.watchXruns = deviceManager.getXRunCount();
                low.watchAt = now + 10000;
            }

            return;
        }

        if (now < low.next)
            return;

        if (low.route >= low.routes.size())
        {
            low.on = false;
            low.quietUntil = now + 1500;
            low.note = "None of the drivers would open. Close anything else that is using the amp, unplug it and plug it back in, then try again.";
            return;
        }

        const auto& r = low.routes[low.route];

        if (low.step == 0)       // open it, and ask which buffer sizes it has
        {
            low.sizes.clear();
            low.size = 0;

            if (! openRoute (r, 0))
            {
                nextRoute (now);
                return;
            }

            std::vector<int> offered;
            if (auto* d = deviceManager.getCurrentAudioDevice())
                for (int b : d->getAvailableBufferSizes()) offered.push_back (b);

            low.sizes = hxlow::sizesToTry (offered, hx::Q, 512);
            low.step = 1;
        }

        if (low.step == 1)       // the next size
        {
            if (low.size >= low.sizes.size() || ! openRoute (r, low.sizes[low.size]))
            {
                nextRoute (now);
                return;
            }

            low.step = 2;
            low.next = Time::getMillisecondCounter() + 1500;   // drivers often hiccup as they start
            return;
        }

        if (low.step == 2)
        {
            low.xruns = deviceManager.getXRunCount();
            low.step = 3;
            low.next = now + 3000;
            return;
        }

        if (deviceManager.getXRunCount() - low.xruns > 2 && low.size + 1 < low.sizes.size())
        {
            ++low.size;
            low.step = 1;
            return;
        }

        low.on = false;
        low.auto_ = true;
        low.quietUntil = now + 1500;
        low.watchAt = 0;
        low.note.clear();
        low.asioFailed = low.routes[0].type == "ASIO" && r.type != "ASIO" ? low.routes[0].in : String();
        if (low.asioFailed.isNotEmpty())
            low.note = low.asioFailed + " is installed but wouldn't open, so this is the next fastest.";

        const auto setup = deviceManager.getAudioDeviceSetup();
        low.key = deviceManager.getCurrentAudioDeviceType() + "|" + setup.inputDeviceName + "|" + setup.outputDeviceName + "|" + String (setup.bufferSize);

        auto props = loadSettings();
        props.setValue ("audioAuto", kLowDelayVersion);
        props.setValue ("asioFailed", low.asioFailed);
        saveSettings (props);
        devInfoDirty = true;
    }

    void nextRoute (uint32 now)
    {
        ++low.route;
        low.step = 0;
        low.next = now + 100;
    }

    String lowDelayStatus (bool& needsDriver, bool& busy)
    {
        busy = low.on;
        const auto device = guitarInput();
        const bool noDriver = ! low.on && device.isNotEmpty() && hxlow::ownAsioDriver (asioDrivers(), device).isEmpty();
        needsDriver = noDriver && hxlow::isNux (device);

        if (low.on)
            return low.note;

        auto* d = deviceManager.getCurrentAudioDevice();

        if (d == nullptr)
            return low.note.isNotEmpty() ? low.note : String ("No audio device is open.");

        const auto info = deviceInfo();
        String s = "Now: about " + String (roundToInt (info.value ("latencyMs", 0.0))) + " ms, " + deviceManager.getCurrentAudioDeviceType()
                 + ". Sound comes out of " + deviceManager.getAudioDeviceSetup().outputDeviceName + ". ";
        if (low.note.isNotEmpty()) s << low.note << " ";
        if (needsDriver) s << "NUX's own driver for your amp should be faster still: install it, then press Find the shortest delay.";
        else if (noDriver) s << "If the maker of your interface has an ASIO driver, installing it should make this faster.";
        return s;
    }
   #endif

    double currentRate() const
    {
        if (auto* d = deviceManager.getCurrentAudioDevice())
            if (d->getCurrentSampleRate() > 0)
                return d->getCurrentSampleRate();

        return 48000.0;
    }

    void makeEngine (double rate)
    {
        deviceManager.removeAudioCallback (&audio);
        audio.engine.store (nullptr);
        engine = std::make_unique<hx::Engine> (rate);
        engine->inMode.store (inputMode);
        lastInSel = 0;
        audio.engine.store (engine.get());
        deviceManager.addAudioCallback (&audio);
    }

    void tuneDevice()
    {
        if (auto* d = deviceManager.getCurrentAudioDevice())
            d->setAudioPreprocessingEnabled (false);   // iPhone: measurement mode, no automatic gain or voice processing on the guitar

       #if JUCE_IOS
        const auto name = hxPreferUsbInput();
        const bool plugged = name != usbInputName;
        usbInputName = name;

        // A freshly plugged-in amp or interface often comes up on a bigger buffer: ask once for the small one.
        if (plugged && ! userChoseBuffer)
            MessageManager::callAsync ([sp = SafePointer<MainComponent> (this)] { if (sp != nullptr) sp->askForSmallBuffer(); });
       #endif
    }

    void askForSmallBuffer()
    {
        if (auto* d = deviceManager.getCurrentAudioDevice())
        {
            if (d->getCurrentBufferSizeSamples() <= hx::Q)
                return;

            auto setup = deviceManager.getAudioDeviceSetup();
            setup.bufferSize = hx::Q;
            deviceManager.setAudioDeviceSetup (setup, true);
        }
    }

    void changeListenerCallback (ChangeBroadcaster*) override
    {
       #if JUCE_WINDOWS
        if (Time::getMillisecondCounter() > low.quietUntil && ! low.on)
        {
            const auto now = deviceManager.getAudioDeviceSetup();
            const auto key = deviceManager.getCurrentAudioDeviceType() + "|" + now.inputDeviceName + "|" + now.outputDeviceName + "|" + String (now.bufferSize);

            if (settings != nullptr && low.key.isNotEmpty() && key != low.key)
                setByHand (true);          // changed by hand in the settings: leave it alone from now on

            low.key = key;
            low.lookAt = Time::getMillisecondCounter() + 1500;   // something was plugged in, unplugged or changed: see whether the amp is there now
        }
       #else
        if (settings != nullptr)
            userChoseBuffer = true;   // changed by hand in the settings: leave it alone from now on
       #endif

        if (auto xml = deviceManager.createStateXml())
            xml->writeTo (dataDir().getChildFile ("audio-device.xml"));

        tuneDevice();
        const double rate = currentRate();

        if (engine == nullptr || std::abs (engine->sr - rate) > 0.5)
        {
            makeEngine (rate);   // a new sample rate needs a new engine, and the rig page reloads to match it

            if (browser != nullptr)
                browser->goToURL (WebBrowserComponent::getResourceProviderRoot());
        }

        devInfoDirty = true;
    }

    hx::json deviceInfo() const
    {
        auto* d = deviceManager.getCurrentAudioDevice();
        const auto setup = deviceManager.getAudioDeviceSetup();
        const double rate = engine != nullptr ? engine->sr : currentRate();
        const int bs = d != nullptr ? d->getCurrentBufferSizeSamples() : 128;

        String inName = setup.inputDeviceName, outName = setup.outputDeviceName;
       #if JUCE_IOS
        inName = String (usbInputName.empty() ? hxRouteInputName() : usbInputName);
        outName = String (hxRouteOutputName());
       #endif
        if (d == nullptr) inName = "No audio device";

        double latencyMs = 0.0;

        if (d != nullptr && rate > 0)
        {
            const int reported = d->getInputLatencyInSamples() + d->getOutputLatencyInSamples();
            const int ownBuffer = bs % hx::Q == 0 ? 0 : hx::Q;
           #if JUCE_IOS
            const int total = reported + 2 * bs + ownBuffer;   // iOS reports the hardware alone; the buffer counts once on the way in and once on the way out
           #else
            // the shared modes also pass through Windows' own mixer, which holds a buffer of its own and doesn't report it
            const bool mixer = deviceManager.getCurrentAudioDeviceType().startsWith ("Windows Audio") && ! deviceManager.getCurrentAudioDeviceType().contains ("Exclusive");
            const int total = jmax (reported, 2 * bs) + ownBuffer + (mixer ? bs : 0);
           #endif
            latencyMs = 1000.0 * total / rate;
        }

        hx::json j;
        j["sr"] = rate;
        j["bs"] = bs;
        j["inName"] = inName.toStdString();
        j["outName"] = outName.toStdString();
        j["inCh"] = d != nullptr ? d->getActiveInputChannels().countNumberOfSetBits() : 0;
        j["latencyMs"] = latencyMs;
        j["inSel"] = lastInSel;
        j["inMode"] = inputMode;
        j["type"] = deviceManager.getCurrentAudioDeviceType().toStdString();
        return j;
    }

    //==============================================================================
    static PropertiesFile::Options propsOptions()
    {
        PropertiesFile::Options o;
        o.applicationName = "HEXTONE";
        o.filenameSuffix = ".settings";
        o.folderName = "HEXTONE";
        o.osxLibrarySubFolder = "Application Support";
        return o;
    }

    static PropertiesFile loadSettings()  { return PropertiesFile (propsOptions()); }
    static void saveSettings (PropertiesFile& p) { p.saveIfNeeded(); }

    //==============================================================================
    AudioDeviceManager deviceManager;
    AudioCallback audio;
    std::unique_ptr<hx::Engine> engine;
    std::unique_ptr<RigBrowser> browser;
    std::unique_ptr<SettingsPanel> settings;
    String problem;
    std::string usbInputName;
    int inputMode = 0, lastInSel = 0;
    bool devInfoDirty = true, userChoseBuffer = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};

//==============================================================================
class MainWindow final : public DocumentWindow
{
public:
    explicit MainWindow (const String& name)
        : DocumentWindow (name, kBack, DocumentWindow::allButtons)
    {
        setUsingNativeTitleBar (true);
        setContentOwned (new MainComponent(), true);

       #if JUCE_IOS || JUCE_ANDROID
        setFullScreen (true);
       #else
        setResizable (true, true);
        setResizeLimits (360, 560, 4000, 4000);

        int w = getWidth(), h = getHeight();   // phone-shaped, but never taller than the screen

        if (auto* d = Desktop::getInstance().getDisplays().getPrimaryDisplay())
            h = jmin (h, d->userArea.getHeight() - 60);

        centreWithSize (w, jmax (560, h));
       #endif

        setVisible (true);
    }

    void closeButtonPressed() override   { JUCEApplication::getInstance()->systemRequestedQuit(); }

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainWindow)
};

class HexToneApp final : public JUCEApplication
{
public:
    const String getApplicationName() override      { return "HEXTONE"; }
    const String getApplicationVersion() override   { return "2.1.0"; }
    bool moreThanOneInstanceAllowed() override      { return false; }

    void initialise (const String&) override        { window = std::make_unique<MainWindow> (getApplicationName()); }
    void shutdown() override                         { window.reset(); }
    void systemRequestedQuit() override              { quit(); }
    void anotherInstanceStarted (const String&) override {}

private:
    std::unique_ptr<MainWindow> window;
};
} // namespace hxapp

START_JUCE_APPLICATION (hxapp::HexToneApp)
