// Choosing the audio driver with the shortest delay (Windows). Plain decisions only, so they can be tested anywhere: native/tools/lowdelay_test.cpp
#pragma once
#include <vector>
#include <algorithm>

namespace hxlow
{
using juce::String;
using juce::StringArray;

inline bool isNux (const String& n)
{
    return n.containsIgnoreCase ("nux") || n.containsIgnoreCase ("mighty");
}

/** "Microphone (2- MIGHTY LITE BT MKII)" and "Speakers (MIGHTY LITE BT MKII)" both give "mighty lite bt mkii": the two halves of one device. */
inline String core (const String& n)
{
    auto s = n.contains ("(") && n.contains (")") ? n.fromFirstOccurrenceOf ("(", false, false).upToLastOccurrenceOf (")", false, false) : n;
    auto t = s.trim().toLowerCase();

    if (t.isNotEmpty() && juce::CharacterFunctions::isDigit (t[0]))
        if (const auto rest = t.fromFirstOccurrenceOf ("-", false, false).trim(); rest.isNotEmpty() && t.upToFirstOccurrenceOf ("-", false, false).trim().containsOnly ("0123456789"))
            t = rest;

    return t;
}

/** The words in a device's name that say which make it is. */
inline StringArray makerWords (const String& n)
{
    static const StringArray plain { "usb", "audio", "asio", "driver", "device", "microphone", "speakers", "speaker", "line", "input", "output", "analogue", "analog",
                                     "stereo", "digital", "interface", "headphones", "headset", "generic", "high", "definition", "windows", "class", "with", "and", "for" };
    auto w = StringArray::fromTokens (n.toLowerCase(), " ()-_+/.,", "");
    for (int i = w.size(); --i >= 0;)
        if (w[i].length() < 3 || plain.contains (w[i])) w.remove (i);
    return w;
}

/** The maker's own ASIO driver for this device, or an empty string. */
inline String ownAsioDriver (const StringArray& drivers, const String& device)
{
    if (isNux (device))
    {
        for (auto& d : drivers) if (isNux (d)) return d;
        return {};
    }

    const auto words = makerWords (device);

    for (auto& d : drivers)
        for (auto& w : makerWords (d))
            if (words.contains (w)) return d;

    return {};
}

/** Which of these is the amp? */
inline String findNux (const StringArray& names)
{
    for (auto& n : names) if (isNux (n)) return n;
    return {};
}

inline String partnerOf (const String& device, const StringArray& names)
{
    for (auto& n : names) if (core (n) == core (device)) return n;
    return isNux (device) ? findNux (names) : String();
}

/** Sound that belongs to the computer, a headset or a program: never the guitar. */
inline bool isBuiltIn (const String& n)
{
    static const StringArray words { "realtek", "high definition", "webcam", "camera", "camlink", "array", "nvidia", "amd ", "intel", "hands-free", "handsfree", "headset", "earphone", "bluetooth", "airpods", "buds",
                                     "stereo mix", "what u hear", "steam", "virtual", "vb-audio", "voicemod", "voicemeeter", "cable output", "sonar", "nahimic", "logitech", "hyperx", "razer", "corsair", "steelseries",
                                     "turtle beach", "astro", "yeti", "quadcast", "snowball", "wireless controller", "oculus", "quest", "remote audio", "asio4all", "fl studio", "built-in", "generic low latency" };
    for (auto& w : words) if (n.containsIgnoreCase (w)) return true;
    return n.trim().isEmpty();
}

/** Names that guitar gear goes by, for picking it out from a headset or some other USB sound device. */
inline bool isGuitarGear (const String& n)
{
    static const StringArray words { "sky", "recorder", "guitar", "instrument", "irig", "rocksmith", "focusrite", "scarlett", "behringer", "umc", "u-phoria", "steinberg", "ur12", "ur22", "ur24", "m-audio", "m-track",
                                     "presonus", "audiobox", "audient", "evo", "motu", "rme", "zoom", "line 6", "helix", "hx stomp", "pod ", "boss", "katana", "roland", "yamaha", "thr", "mooer", "valeton", "hotone",
                                     "ampero", "spark", "positive grid", "fender", "mustang", "komplete", "volt", "universal audio", "tascam", "native instruments", "arturia", "minifuse", "ssl", "headrush", "flamma", "sonicake", "donner" };
    for (auto& w : words) if (n.containsIgnoreCase (w)) return true;
    return false;
}

/** The input the guitar is most likely plugged into: the NUX amp, then an interface whose maker's driver is installed, then the one already chosen, then the only candidate. */
inline String findInterface (const StringArray& inputs, const StringArray& asioDrivers, const String& current)
{
    if (const auto n = findNux (inputs); n.isNotEmpty()) return n;

    StringArray maybe;
    for (auto& n : inputs) if (! isBuiltIn (n)) maybe.add (n);
    if (maybe.contains (current) && isGuitarGear (current)) return current;
    for (auto& n : maybe) if (isGuitarGear (n)) return n;
    if (maybe.contains (current)) return current;
    for (auto& n : maybe) if (const auto d = ownAsioDriver (asioDrivers, n); d.isNotEmpty() && ! isBuiltIn (d)) return n;

    StringArray devices;
    for (auto& n : maybe) devices.addIfNotAlreadyThere (core (n));
    return devices.size() == 1 ? maybe[0] : String();
}

/** What a buffer costs from string to speaker, in samples: once in, once out, and one more engine block when the size isn't a whole number of them. */
inline int cost (int bufferSize, int block)   { return 2 * bufferSize + (bufferSize % block == 0 ? 0 : block); }

/** Buffer sizes worth trying, shortest delay first. For equal delay the bigger buffer goes first, because it is steadier. */
inline std::vector<int> sizesToTry (const std::vector<int>& offered, int block, int largest)
{
    std::vector<int> v;
    for (int s : offered) if (s >= 96 && s <= largest) v.push_back (s);
    std::sort (v.begin(), v.end(), [block] (int a, int b) { const int ca = cost (a, block), cb = cost (b, block); return ca != cb ? ca < cb : a > b; });

    // stepping up by a few samples at a time would take all day: each step must be at least a millisecond longer
    std::vector<int> out;
    for (int s : v) if (out.empty() || (cost (s, block) - cost (out.back(), block) >= 48 && s > out.back())) out.push_back (s);
    if (out.empty() && ! offered.empty()) out.push_back (*std::min_element (offered.begin(), offered.end()));
    return out;
}
} // namespace hxlow
