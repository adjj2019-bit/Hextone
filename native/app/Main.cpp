// HEXTONE native app.
// The HEXTONE screens run unchanged in a web view. Every sound they make goes through the C++ engine
// (engine/hx_engine.*) straight to the audio interface on Windows, or the USB input on iPhone, for low latency.
#include <juce_gui_extra/juce_gui_extra.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "BinaryData.h"
#include "hx_engine.h"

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
class SettingsPanel final : public Component
{
public:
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
            "Pick your audio interface for input and output. For the lowest latency choose "
            "\"Windows Audio (Exclusive Mode)\" and the smallest buffer that plays without clicks.",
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
        doneButton.setBounds (r.removeFromBottom (46).withSizeKeepingCentre (220, 42));
        r.removeFromBottom (10);
        selector.setBounds (r);
    }

private:
    Label title, hint, inputLabel;
    ComboBox inputBox;
    AudioDeviceSelectorComponent selector;
    TextButton doneButton;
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

        auto events = engine->takeEvents();   // also frees nodes the page let go of

        const int sel = engine->inSelPub.load();
        if (sel != lastInSel) { lastInSel = sel; devInfoDirty = true; }

        if (devInfoDirty)
        {
            devInfoDirty = false;
            auto d = deviceInfo();
            d["t"] = "dev";
            events.push_back (std::move (d));
        }

        if (events.empty() || ! browser->isVisible())
            return;

        auto all = hx::json::array();
        for (auto& e : events) all.push_back (std::move (e));

        browser->emitEventIfBrowserIsVisible ("hxev", var (String (all.dump (-1, ' ', false, hx::json::error_handler_t::replace))));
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
        if (saved == nullptr)   // first run: the low-latency shared mode, which still lets other apps play
        {
            for (auto* type : deviceManager.getAvailableDeviceTypes())
            {
                if (type->getTypeName() == "Windows Audio (Low Latency Mode)")
                {
                    deviceManager.setCurrentAudioDeviceType (type->getTypeName(), true);
                    auto setup = deviceManager.getAudioDeviceSetup();
                    setup.bufferSize = 128;
                    setup.sampleRate = 48000.0;
                    deviceManager.setAudioDeviceSetup (setup, true);
                    break;
                }
            }
        }
       #endif

        tuneDevice();
        makeEngine (currentRate());
        deviceManager.addChangeListener (this);
    }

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
        if (settings != nullptr)
            userChoseBuffer = true;   // changed by hand in the settings: leave it alone from now on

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
            const int total = jmax (reported, 2 * bs) + ownBuffer;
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
    const String getApplicationVersion() override   { return "2.0.0"; }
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
