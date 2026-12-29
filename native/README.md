# HEXTONE native apps

The same HEXTONE screens as the web version, running inside a native app, with the sound made by a C++ engine that
talks straight to the audio interface. This gives far lower latency than a browser can, and on iPhone it uses the
USB-C input (amp or interface), which Safari won't allow.

- `engine/` – the sound engine: the Web Audio features HEXTONE uses, rebuilt in C++ and checked against Chrome's output,
  plus every effect on the page (`hx_effects.h`, translated from the page's own code) and NAM captures via the official NAM core.
- `web/` – `index.html` is the web app with two script tags added; `hxbridge.js` forwards every audio call to the engine.
- `app/` – the JUCE app shell (window, web view, audio device, settings).
- `tools/` – test tools: an offline renderer and the comparisons against Chrome.

Built for free on GitHub's machines by `.github/workflows/native.yml`; downloads appear on the `native-latest` release.
The web version on the `main` branch is not changed by any of this.

## Bringing a new web version into the apps
1. `python3 native/tools/mkpage.py index.html native/web/index.html` puts the page in the app.
2. `node native/tools/jsc.mjs index.html native/engine/hx_effects.h` translates its effects to C++ (needs the `acorn` package).
3. `node native/tools/fxparity.mjs index.html` checks every effect against the original, sample by sample.
