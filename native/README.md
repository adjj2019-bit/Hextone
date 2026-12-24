# HEXTONE native apps

The same HEXTONE screens as the web version, running inside a native app, with the sound made by a C++ engine that
talks straight to the audio interface. This gives far lower latency than a browser can, and on iPhone it uses the
USB-C input (amp or interface), which Safari won't allow.

- `engine/` – the sound engine: the Web Audio features HEXTONE uses, rebuilt in C++ and checked against Chrome's output,
  plus native versions of the page's AudioWorklets (noise gate, valve stage, NAM captures via the official NAM core).
- `web/` – `index.html` is the web app with two script tags added; `hxbridge.js` forwards every audio call to the engine.
- `app/` – the JUCE app shell (window, web view, audio device, settings).
- `tools/` – test tools: an offline renderer and the comparisons against Chrome.

Built for free on GitHub's machines by `.github/workflows/native.yml`; downloads appear on the `native-latest` release.
The web version on the `main` branch is not changed by any of this.
