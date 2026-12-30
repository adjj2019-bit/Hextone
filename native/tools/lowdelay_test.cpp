// g++ -std=c++20 -DJUCE_STANDALONE_APPLICATION=1 -DJUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1 -DNDEBUG=1 -DJUCE_USE_CURL=0 -I<JUCE>/modules lowdelay_test.cpp <JUCE>/modules/juce_core/juce_core.cpp <JUCE>/modules/juce_core/juce_core_CompilationTime.cpp -lpthread -ldl -lrt
#include <juce_core/juce_core.h>
#include "../app/LowDelay.h"
#include <cstdio>
using namespace hxlow;
static int ok = 0, bad = 0;
static void T (const char* n, bool c, const String& x = {}) { std::printf ("%s %s %s\n", c ? "  ok " : " BAD ", n, x.toRawUTF8()); (c ? ok : bad)++; }
static String S (const std::vector<int>& v) { String s; for (int i : v) s << i << " "; return s; }
int main()
{
    StringArray in { "Microphone (HD Webcam)", "Microphone (2- MIGHTY LITE BT MKII)" }, out { "Speakers (Realtek(R) Audio)", "Speakers (MIGHTY LITE BT MKII)" };
    T ("finds the amp", findNux (in) == in[1]);
    T ("pairs its speaker", partnerOf (in[1], out) == out[1]);
    T ("realtek pair", partnerOf ("Microphone (Realtek(R) Audio)", out) == out[0], core (out[0]));
    T ("no partner for the webcam", partnerOf (in[0], out).isEmpty());
    T ("plain name", core ("Focusrite USB ASIO") == "focusrite usb asio");
    StringArray dr { "ASIO4ALL v2", "Realtek ASIO", "NUX USB Audio ASIO Driver", "Focusrite USB ASIO" };
    T ("NUX driver", ownAsioDriver (dr, in[1]) == dr[2]);
    T ("Focusrite driver", ownAsioDriver (dr, "Analogue 1 + 2 (Focusrite USB Audio)") == dr[3], ownAsioDriver (dr, "Analogue 1 + 2 (Focusrite USB Audio)"));
    T ("webcam gets none", ownAsioDriver (dr, in[0]).isEmpty());
    T ("no NUX driver, no guess", ownAsioDriver ({ "ASIO4ALL v2", "Focusrite USB ASIO" }, in[1]).isEmpty());
    auto a = sizesToTry ({ 144, 160, 192, 224, 256, 288, 320, 384, 480, 512 }, 128, 512);  T ("exclusive sizes", ! a.empty() && a[0] == 144 && std::is_sorted (a.begin(), a.end()), S (a));
    auto b = sizesToTry ({ 64, 128, 256, 512, 1024 }, 128, 512);  T ("asio sizes", b.size() == 3 && b[0] == 128, S (b));
    auto c = sizesToTry ({ 480 }, 128, 512);  T ("shared", c.size() == 1 && c[0] == 480);
    auto d = sizesToTry ({ 32 }, 128, 512);  T ("one odd size still gets used", d.size() == 1);
    StringArray pc { "Microphone (HyperX QuadCast)", "Microphone (Realtek(R) Audio)", "Microphone (2- USB Audio CODEC)" };
    T ("the only interface", findInterface (pc, { "Realtek ASIO" }, pc[1]) == pc[2], findInterface (pc, { "Realtek ASIO" }, pc[1]));
    T ("two interfaces, the one with its driver", findInterface ({ "Line (Thing A)", "Analogue 1 + 2 (Focusrite USB Audio)" }, dr, "x").contains ("Focusrite"));
    T ("the one already chosen", findInterface ({ "Line (Thing A)", "Line (Thing B)" }, {}, "Line (Thing B)") == "Line (Thing B)");
    T ("can't tell: leaves it", findInterface ({ "Line (Thing A)", "Line (Thing B)" }, {}, "x").isEmpty());
    T ("the amp beats an interface", findInterface ({ "Analogue 1 + 2 (Focusrite USB Audio)", in[1] }, dr, "x") == in[1]);
    T ("the Sky Recorder, not the headset", findInterface ({ "Microphone (USB Audio Device)", "Microphone (SKY RECORDER)" }, dr, "Microphone (USB Audio Device)") == "Microphone (SKY RECORDER)");
    T ("nothing but the computer's own", findInterface ({ "Microphone (Realtek(R) Audio)", "Microphone Array (Intel)" }, dr, "Microphone (Realtek(R) Audio)").isEmpty());
    std::printf ("%d right, %d wrong\n", ok, bad); return bad;
}
