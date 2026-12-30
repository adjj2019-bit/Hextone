/* HEXTONE native bridge: inside the native app, the web interface keeps running unchanged, but every Web Audio call is
   forwarded to the C++ engine, which plays through the audio interface with low latency (WASAPI/ASIO on Windows, Core Audio on iPhone). */
(function () {
  "use strict";
  const J = window.__JUCE__;
  if (!J || !J.backend || window.__HX_NATIVE__) return;
  window.__HX_NATIVE__ = true;
  const INIT = window.__HX_INIT__ || { sr: 48000, bs: 128, inName: "Audio input", outName: "Audio output", inCh: 2, latencyMs: 0 };
  const backend = J.backend;
  let SR = INIT.sr;
  try { if (!window.isSecureContext) Object.defineProperty(window, "isSecureContext", { value: true, configurable: true }); } catch (e) { }

  /* ---------- batched command channel ---------- */
  const Qd = []; let flushing = false;
  function send(c) { Qd.push(c); if (!flushing) { flushing = true; queueMicrotask(flush); } }
  function flush() { flushing = false; if (!Qd.length) return; const b = Qd.splice(0); backend.emitEvent("hx", JSON.stringify(b)); }
  function b64(f32) { const b = new Uint8Array(f32.buffer, f32.byteOffset, f32.byteLength); let s = ""; const CH = 0x8000; for (let i = 0; i < b.length; i += CH) s += String.fromCharCode.apply(null, b.subarray(i, i + CH)); return btoa(s); }
  function unb64(s) { const t = atob(s), a = new Uint8Array(t.length); for (let i = 0; i < t.length; i++) a[i] = t.charCodeAt(i); return new Float32Array(a.buffer); }
  function enc(v) {   // encode a port message: typed arrays become compact base64 floats
    if (v instanceof Float32Array) return { $f32: b64(v) };
    if (v instanceof Float64Array || v instanceof Int16Array || v instanceof Int32Array || v instanceof Uint8Array) return { $f32: b64(Float32Array.from(v)) };
    if (v instanceof ArrayBuffer) return { $f32: b64(new Float32Array(v)) };
    if (Array.isArray(v)) return v.map(enc);
    if (v && typeof v === "object") { const o = {}; for (const k in v) o[k] = enc(v[k]); return o; }
    return v;
  }

  function dec(v) {   // and back again
    if (Array.isArray(v)) return v.map(dec);
    if (v && typeof v === "object") { if (typeof v.$f32 === "string") return unb64(v.$f32); const o = {}; for (const k in v) o[k] = dec(v[k]); return o; }
    return v;
  }

  /* ---------- clock: native time, interpolated between sync messages ---------- */
  let ctBase = 0, perfBase = performance.now();
  const nowCT = () => ctBase + (performance.now() - perfBase) / 1000;

  /* ---------- node registry, kept alive by graph links like the browser does ---------- */
  let nextId = 1; const live = new Map();
  const FR = typeof FinalizationRegistry === "function" ? new FinalizationRegistry(id => send(["free", id])) : null;

  class HxParam {
    constructor(node, name, def, min, max) { this._n = node; this._k = name; this._v = def; this.defaultValue = def; this.minValue = min; this.maxValue = max; this.automationRate = "a-rate"; }
    get value() { return this._v; }
    set value(v) { v = +v; if (!isFinite(v)) return; this._v = v; send(["pv", this._n._id, this._k, v]); }
    setValueAtTime(v, t) { this._v = +v; send(["ps", this._n._id, this._k, "sv", +v, +t]); return this; }
    setTargetAtTime(v, t, tc) { this._v = +v; send(["ps", this._n._id, this._k, "st", +v, +t, +tc]); return this; }
    linearRampToValueAtTime(v, t) { this._v = +v; send(["ps", this._n._id, this._k, "lr", +v, +t]); return this; }
    exponentialRampToValueAtTime(v, t) { this._v = +v; send(["ps", this._n._id, this._k, "er", +v, +t]); return this; }
    cancelScheduledValues(t) { send(["ps", this._n._id, this._k, "cs", +t]); return this; }
    cancelAndHoldAtTime(t) { return this.cancelScheduledValues(t); }
    setValueCurveAtTime(c, t, d) { const n = c.length; if (!n) return this; this.setValueAtTime(c[0], t); for (let i = 1; i < n; i++) this.linearRampToValueAtTime(c[i], t + d * i / (n - 1)); return this; }
  }

  class HxNode {
    constructor(ctx, type, opts, nIn, nOut) {
      this.context = ctx; this._id = nextId++; this.numberOfInputs = nIn; this.numberOfOutputs = nOut;
      this._outs = new Set(); this._ins = new Set(); this._cc = 2; this._ccm = "max"; this._ci = "speakers"; this._lst = {};
      send(["new", this._id, type, opts || {}]); if (FR) FR.register(this, this._id);
    }
    _p(name, def, min = -3.4028235e38, max = 3.4028235e38) { const p = new HxParam(this, name, def, min, max); this[name] = p; return p; }
    connect(d, out = 0, inp = 0) {
      if (d instanceof HxParam) { send(["conp", this._id, d._n._id, d._k, out | 0]); this._outs.add(d._n); d._n._ins.add(this); return undefined; }
      if (!d || d._id == null) return d;
      send(["con", this._id, d._id, out | 0, inp | 0]); this._outs.add(d); d._ins.add(this); return d;
    }
    disconnect(d, out, inp) {
      if (d === undefined) { send(["dis", this._id]); for (const o of this._outs) o._ins.delete(this); this._outs.clear(); return; }
      if (typeof d === "number") { send(["dis", this._id, null, d]); return; }
      if (d instanceof HxParam) { send(["disp", this._id, d._n._id, d._k]); return; }
      if (!d || d._id == null) return;
      send(["dis", this._id, d._id, out == null ? null : out, inp == null ? null : inp]);
      if (out == null && inp == null) { this._outs.delete(d); d._ins.delete(this); }
    }
    get channelCount() { return this._cc; } set channelCount(v) { this._cc = v | 0; send(["set", this._id, "channelCount", v | 0]); }
    get channelCountMode() { return this._ccm; } set channelCountMode(v) { this._ccm = v; send(["set", this._id, "channelCountMode", v]); }
    get channelInterpretation() { return this._ci; } set channelInterpretation(v) { this._ci = v; send(["set", this._id, "channelInterpretation", v]); }
    addEventListener(t, f) { (this._lst[t] = this._lst[t] || []).push(f); }
    removeEventListener(t, f) { const l = this._lst[t]; if (l) this._lst[t] = l.filter(x => x !== f); }
    _fire(t, e) { const h = this["on" + t]; if (typeof h === "function") try { h.call(this, e); } catch (er) { console.error(er); } (this._lst[t] || []).forEach(f => { try { f.call(this, e); } catch (er) { console.error(er); } }); }
  }

  /* ---------- buffers: real AudioBuffer objects in the page, copied to native when first used ---------- */
  const bufIds = new WeakMap(); let nextBuf = 1;
  function bufId(b) {
    if (!b) return null; let id = bufIds.get(b); if (id) return id;
    id = nextBuf++; bufIds.set(b, id); const chs = []; for (let c = 0; c < Math.min(2, b.numberOfChannels); c++) chs.push({ $f32: b64(b.getChannelData(c)) });
    send(["buf", id, b.sampleRate, chs]); return id;
  }
  const mkBuf = (ch, len, sr) => new AudioBuffer({ numberOfChannels: Math.max(1, ch), length: Math.max(1, len), sampleRate: sr || SR });

  /* ---------- node types ---------- */
  class Dest extends HxNode { constructor(ctx) { super(ctx, "Gain", {}, 1, 0); } }   // placeholder object, real id 0 below
  class Gain extends HxNode { constructor(c) { super(c, "Gain", {}, 1, 1); this._p("gain", 1); } }
  function biq(type, f, Qv, g, fs) {   // coefficients exactly as the engine computes them, for getFrequencyResponse
    const nyq = fs / 2, cut = Math.min(1, Math.max(0, f / nyq)), A = Math.pow(10, g / 40), w = Math.PI * cut, cw = Math.cos(w), sw = Math.sin(w); let b0 = 1, b1 = 0, b2 = 0, a0 = 1, a1 = 0, a2 = 0;
    const al = Qx => sw / (2 * Qx);
    if (type === "lowpass") { const r = Math.pow(10, Qv / 20), a = sw / (2 * r), be = (1 - cw) / 2; [b0, b1, b2, a0, a1, a2] = [be, 2 * be, be, 1 + a, -2 * cw, 1 - a]; }
    else if (type === "highpass") { const r = Math.pow(10, Qv / 20), a = sw / (2 * r), be = (1 + cw) / 2; [b0, b1, b2, a0, a1, a2] = [be, -2 * be, be, 1 + a, -2 * cw, 1 - a]; }
    else if (type === "peaking") { const a = al(Qv); [b0, b1, b2, a0, a1, a2] = [1 + a * A, -2 * cw, 1 - a * A, 1 + a / A, -2 * cw, 1 - a / A]; }
    else if (type === "lowshelf" || type === "highshelf") { const a = 0.5 * sw * Math.SQRT2, k2 = 2 * Math.sqrt(A) * a, ap = A + 1, am = A - 1;
      if (type === "lowshelf") [b0, b1, b2, a0, a1, a2] = [A * (ap - am * cw + k2), 2 * A * (am - ap * cw), A * (ap - am * cw - k2), ap + am * cw + k2, -2 * (am + ap * cw), ap + am * cw - k2];
      else [b0, b1, b2, a0, a1, a2] = [A * (ap + am * cw + k2), -2 * A * (am + ap * cw), A * (ap + am * cw - k2), ap - am * cw + k2, 2 * (am - ap * cw), ap - am * cw - k2]; }
    else if (type === "bandpass") { const a = al(Qv); [b0, b1, b2, a0, a1, a2] = [a, 0, -a, 1 + a, -2 * cw, 1 - a]; }
    else if (type === "notch") { const a = al(Qv); [b0, b1, b2, a0, a1, a2] = [1, -2 * cw, 1, 1 + a, -2 * cw, 1 - a]; }
    else if (type === "allpass") { const a = al(Qv); [b0, b1, b2, a0, a1, a2] = [1 - a, -2 * cw, 1 + a, 1 + a, -2 * cw, 1 - a]; }
    return [[b0 / a0, b1 / a0, b2 / a0], [1, a1 / a0, a2 / a0]];
  }
  function freqResp(b, a, freqs, mag, ph, fs) { for (let i = 0; i < freqs.length; i++) { const w = 2 * Math.PI * freqs[i] / fs; let nr = 0, ni = 0, dr = 0, di = 0; for (let k = 0; k < b.length; k++) { nr += b[k] * Math.cos(-w * k); ni += b[k] * Math.sin(-w * k); } for (let k = 0; k < a.length; k++) { dr += a[k] * Math.cos(-w * k); di += a[k] * Math.sin(-w * k); }
      const dd = dr * dr + di * di, rr = (nr * dr + ni * di) / dd, ri = (ni * dr - nr * di) / dd; if (mag) mag[i] = Math.hypot(rr, ri); if (ph) ph[i] = Math.atan2(ri, rr); } }
  class Biquad extends HxNode {
    constructor(c) { super(c, "BiquadFilter", {}, 1, 1); this._t = "lowpass"; this._p("frequency", 350, 0, SR / 2); this._p("detune", 0); this._p("Q", 1); this._p("gain", 0); }
    get type() { return this._t; } set type(v) { this._t = v; send(["set", this._id, "type", v]); }
    getFrequencyResponse(f, m, p) { const [b, a] = biq(this._t, this.frequency.value * Math.pow(2, this.detune.value / 1200), this.Q.value, this.gain.value, SR); freqResp(b, a, f, m, p, SR); }
  }
  class Shaper extends HxNode {
    constructor(c) { super(c, "WaveShaper", {}, 1, 1); this._c = null; this._o = "none"; }
    get curve() { return this._c; } set curve(v) { this._c = v ? Float32Array.from(v) : null; send(["set", this._id, "curve", this._c ? { $f32: b64(this._c) } : null]); }
    get oversample() { return this._o; } set oversample(v) { this._o = v; send(["set", this._id, "oversample", v]); }
  }
  class IIR extends HxNode { constructor(c, ff, fb) { super(c, "IIRFilter", { feedforward: Array.from(ff), feedback: Array.from(fb) }, 1, 1); this._b = Array.from(ff).map(x => x / fb[0]); this._a = Array.from(fb).map(x => x / fb[0]); }
    getFrequencyResponse(f, m, p) { freqResp(this._b, this._a, f, m, p, SR); } }
  class Conv extends HxNode {
    constructor(c) { super(c, "Convolver", {}, 1, 1); this._b = null; this._n = true; this._ccm = "clamped-max"; }
    get buffer() { return this._b; } set buffer(b) { this._b = b || null; send(["set", this._id, "buffer", bufId(b)]); }
    get normalize() { return this._n; } set normalize(v) { this._n = !!v; send(["set", this._id, "normalize", !!v]); }
  }
  class Delay extends HxNode { constructor(c, max = 1) { super(c, "Delay", { maxDelayTime: max }, 1, 1); this._p("delayTime", 0, 0, max); } }
  class Panner extends HxNode { constructor(c) { super(c, "StereoPanner", {}, 1, 1); this._p("pan", 0, -1, 1); this._ccm = "clamped-max"; } }
  class Splitter extends HxNode { constructor(c, n = 6) { super(c, "ChannelSplitter", { numberOfOutputs: n }, 1, n); } }
  class Merger extends HxNode { constructor(c, n = 6) { super(c, "ChannelMerger", { numberOfInputs: n }, n, 1); } }
  class Scheduled extends HxNode {
    start(t = 0, off, dur) { const a = [+t || 0]; if (off != null) a.push(+off); if (dur != null) a.push(+dur); send(["call", this._id, "start", a]); }
    stop(t = 0) { send(["call", this._id, "stop", [+t || 0]]); }
    _ended() { this._fire("ended", { type: "ended", target: this }); send(["dis", this._id]); for (const o of this._outs) o._ins.delete(this); this._outs.clear(); }
  }
  class Osc extends Scheduled {
    constructor(c) { super(c, "Oscillator", {}, 0, 1); this._t = "sine"; this._p("frequency", 440, -SR / 2, SR / 2); this._p("detune", 0); }
    get type() { return this._t; } set type(v) { if (v === "custom") return; this._t = v; send(["set", this._id, "type", v]); }
    setPeriodicWave() { }
  }
  class ConstSrc extends Scheduled { constructor(c) { super(c, "ConstantSource", {}, 0, 1); this._p("offset", 1); } }
  class BufSrc extends Scheduled {
    constructor(c) { super(c, "AudioBufferSource", {}, 0, 1); this._b = null; this._l = false; this._ls = 0; this._le = 0; this._p("playbackRate", 1); this._p("detune", 0); }
    get buffer() { return this._b; } set buffer(b) { this._b = b || null; send(["set", this._id, "buffer", bufId(b)]); }
    get loop() { return this._l; } set loop(v) { this._l = !!v; send(["set", this._id, "loop", !!v]); }
    get loopStart() { return this._ls; } set loopStart(v) { this._ls = +v; send(["set", this._id, "loopStart", +v]); }
    get loopEnd() { return this._le; } set loopEnd(v) { this._le = +v; send(["set", this._id, "loopEnd", +v]); }
  }
  /* analysers: the engine sends time-domain snapshots for analysers the page actually reads; spectra are computed here */
  const anWant = new Set();
  function fftMag(x, N) { const re = new Float64Array(N), im = new Float64Array(N); for (let i = 0; i < N; i++) { const w = 0.42 - 0.5 * Math.cos(2 * Math.PI * i / N) + 0.08 * Math.cos(4 * Math.PI * i / N); re[i] = x[i] * w; }
    for (let i = 1, j = 0; i < N; i++) { let bit = N >> 1; for (; j & bit; bit >>= 1) j ^= bit; j ^= bit; if (i < j) { [re[i], re[j]] = [re[j], re[i]]; [im[i], im[j]] = [im[j], im[i]]; } }
    for (let len = 2; len <= N; len <<= 1) { const ang = -2 * Math.PI / len; for (let i = 0; i < N; i += len) for (let k = 0; k < len / 2; k++) { const wr = Math.cos(ang * k), wi = Math.sin(ang * k), ur = re[i + k], ui = im[i + k], vr = re[i + k + len / 2] * wr - im[i + k + len / 2] * wi, vi = re[i + k + len / 2] * wi + im[i + k + len / 2] * wr; re[i + k] = ur + vr; im[i + k] = ui + vi; re[i + k + len / 2] = ur - vr; im[i + k + len / 2] = ui - vi; } }
    const m = new Float32Array(N / 2); for (let k = 0; k < N / 2; k++) m[k] = Math.hypot(re[k], im[k]) / N; return m; }
  class Analyser extends HxNode {
    constructor(c) { super(c, "Analyser", {}, 1, 1); this._fft = 2048; this.smoothingTimeConstant = 0.8; this.minDecibels = -100; this.maxDecibels = -30; this._td = new Float32Array(2048); this._sm = null; this._stamp = 0; }
    get fftSize() { return this._fft; } set fftSize(v) { this._fft = v | 0; this._td = new Float32Array(this._fft); this._sm = null; send(["set", this._id, "fftSize", v | 0]); }
    get frequencyBinCount() { return this._fft / 2; }
    _feed(d) { if (d.length === this._fft) this._td = d; else { const t = new Float32Array(this._fft); t.set(d.subarray(Math.max(0, d.length - this._fft))); this._td = t; } this._stamp++; }
    getFloatTimeDomainData(a) { anWant.add(this); a.set(this._td.subarray(0, a.length)); }
    getByteTimeDomainData(a) { anWant.add(this); for (let i = 0; i < a.length && i < this._td.length; i++) a[i] = Math.max(0, Math.min(255, 128 * (1 + this._td[i]))); }
    _spec() { const N = this._fft, m = fftMag(this._td, N), t = this.smoothingTimeConstant; if (!this._sm || this._sm.length !== m.length) this._sm = new Float32Array(m.length); for (let k = 0; k < m.length; k++) this._sm[k] = t * this._sm[k] + (1 - t) * m[k]; return this._sm; }
    getFloatFrequencyData(a) { anWant.add(this); const s = this._spec(); for (let k = 0; k < a.length && k < s.length; k++) a[k] = s[k] > 0 ? 20 * Math.log10(s[k]) : -Infinity; }
    getByteFrequencyData(a) { anWant.add(this); const s = this._spec(), lo = this.minDecibels, hi = this.maxDecibels; for (let k = 0; k < a.length && k < s.length; k++) { const db = s[k] > 0 ? 20 * Math.log10(s[k]) : -1e9; a[k] = Math.max(0, Math.min(255, Math.round(255 * (db - lo) / (hi - lo)))); } }
  }
  class Comp extends HxNode { constructor(c) { super(c, "DynamicsCompressor", {}, 1, 1); this._p("threshold", -24, -100, 0); this._p("knee", 30, 0, 40); this._p("ratio", 12, 1, 20); this._p("attack", 0.003, 0, 1); this._p("release", 0.25, 0, 1); this.reduction = 0; this._ccm = "clamped-max"; } }
  class StreamSrc extends HxNode { constructor(c, s) { super(c, "MediaStreamSource", {}, 0, 1); this.mediaStream = s; } }
  class StreamDest extends HxNode { constructor(c) { super(c, "MediaStreamDestination", {}, 1, 0); try { this.stream = new MediaStream(); } catch (e) { this.stream = null; } } }
  class ElemSrc extends HxNode { constructor(c, el) { super(c, "Gain", {}, 0, 1); this.mediaElement = el; } }   // long recordings still play straight from the page for now
  class Script extends HxNode {
    constructor(c, bs = 2048, ni = 1, no = 1) { super(c, "ScriptProcessor", { bufferSize: bs || 2048, nin: ni, nout: no }, 1, 1); this.bufferSize = bs || 2048; this._ni = ni; this._no = no; this.onaudioprocess = null; scripts.set(this._id, this); }
    _in(d) { const B = this.bufferSize, ib = mkBuf(this._ni, B, SR), ob = mkBuf(this._no, B, SR); for (let c = 0; c < this._ni; c++) ib.copyToChannel(d.subarray(c * B, (c + 1) * B), c);
      this._fire("audioprocess", { inputBuffer: ib, outputBuffer: ob, playbackTime: nowCT() });
      const o = new Float32Array(B * this._no); for (let c = 0; c < this._no; c++) o.set(ob.getChannelData(c), c * B); if (o.some(v => v !== 0)) send(["msg", this._id, { $f32: b64(o) }]); }
  }
  const scripts = new Map();
  /* worklets: the processors are native ports with the same names and parameters; descriptors come from the module source */
  const procs = {};
  async function addModule(url) {
    let src = ""; try { src = typeof GATE_SRC === "string" ? GATE_SRC : ""; } catch (e) { } if (!src) try { src = await (await fetch(url)).text(); } catch (e) { return; }   // the page's own effect code, for their controls
    try { const Base = class { constructor() { this.port = { postMessage() { }, onmessage: null }; } };
      new Function("AudioWorkletProcessor", "registerProcessor", "sampleRate", "currentTime", "currentFrame", src)(Base, (n, cls) => { procs[n] = (cls && cls.parameterDescriptors) || []; }, SR, 0, 0);
    } catch (e) { console.warn("worklet module scan", e); }
  }
  const worklets = new Map();
  class Worklet extends HxNode {
    constructor(c, name, o = {}) {
      const descs = (procs[name] || []).map(d => ({ name: d.name, defaultValue: d.defaultValue == null ? 0 : d.defaultValue, minValue: d.minValue == null ? -3.4028235e38 : d.minValue, maxValue: d.maxValue == null ? 3.4028235e38 : d.maxValue, automationRate: d.automationRate || "a-rate" }));
      super(c, "Worklet", { name, numberOfInputs: o.numberOfInputs == null ? 1 : o.numberOfInputs, numberOfOutputs: o.numberOfOutputs == null ? 1 : o.numberOfOutputs, outputChannelCount: o.outputChannelCount || null, params: descs, ...(o.processorOptions ? { processorOptions: enc(o.processorOptions) } : {}) }, o.numberOfInputs == null ? 1 : o.numberOfInputs, o.numberOfOutputs == null ? 1 : o.numberOfOutputs);
      this.parameters = new Map(); descs.forEach(d => { this.parameters.set(d.name, new HxParam(this, d.name, d.defaultValue, d.minValue, d.maxValue)); });
      if (o.parameterData) for (const k in o.parameterData) { const p = this.parameters.get(k); if (p) p.value = o.parameterData[k]; }
      const self = this; const ls = [];
      this.port = { onmessage: null, postMessage(m) { send(["msg", self._id, enc(m)]); }, start() { }, close() { }, addEventListener(t, f) { if (t === "message") ls.push(f); }, removeEventListener() { }, _ls: ls };
      worklets.set(this._id, this);
    }
  }

  /* ---------- the AudioContext replacement ---------- */
  let current = null;
  class HxContext {
    constructor(opts) {
      if (current && current.state !== "closed") current.state = "closed";
      current = this; send(["reset"]); flush();
      this.sampleRate = SR; this.state = "running"; this.onstatechange = null; this.listener = {};
      this.baseLatency = (INIT.bs || 128) / SR; this.outputLatency = (INIT.latencyMs || 0) / 2000;
      this.destination = Object.create(HxNode.prototype); Object.assign(this.destination, { context: this, _id: 0, numberOfInputs: 1, numberOfOutputs: 0, _outs: new Set(), _ins: new Set(), _cc: 2, _ccm: "explicit", _ci: "speakers", _lst: {}, maxChannelCount: 2 });
      this.audioWorklet = { addModule };
    }
    get currentTime() { return nowCT(); }
    createGain() { return new Gain(this); } createBiquadFilter() { return new Biquad(this); } createWaveShaper() { return new Shaper(this); }
    createIIRFilter(ff, fb) { return new IIR(this, ff, fb); } createConvolver() { return new Conv(this); } createDelay(m) { return new Delay(this, m || 1); }
    createStereoPanner() { return new Panner(this); } createChannelSplitter(n) { return new Splitter(this, n || 6); } createChannelMerger(n) { return new Merger(this, n || 6); }
    createOscillator() { return new Osc(this); } createConstantSource() { return new ConstSrc(this); } createBufferSource() { return new BufSrc(this); }
    createAnalyser() { return new Analyser(this); } createDynamicsCompressor() { return new Comp(this); }
    createMediaStreamSource(s) { return new StreamSrc(this, s); } createMediaStreamDestination() { return new StreamDest(this); } createMediaElementSource(el) { return new ElemSrc(this, el); }
    createScriptProcessor(bs, ni, no) { return new Script(this, bs, ni == null ? 1 : ni, no == null ? 1 : no); }
    createBuffer(ch, len, sr) { return mkBuf(ch, len, sr); }
    createPeriodicWave() { return {}; }
    decodeAudioData(ab, ok, err) { const oc = new OfflineAudioContext(1, 1, SR); const p = oc.decodeAudioData(ab); p.then(b => { if (ok) ok(b); }, e => { if (err) err(e); }); return p; }
    resume() { this.state = "running"; return Promise.resolve(); } suspend() { return Promise.resolve(); }
    close() { this.state = "closed"; return Promise.resolve(); }
    getOutputTimestamp() { return { contextTime: nowCT(), performanceTime: performance.now() }; }
    setSinkId() { return Promise.resolve(); }
  }
  window.AudioContext = HxContext; window.webkitAudioContext = HxContext;
  window.AudioWorkletNode = Worklet;
  window.AudioNode = HxNode; window.AudioParam = HxParam; window.GainNode = Gain; window.WaveShaperNode = Shaper; window.AnalyserNode = Analyser; window.AudioBufferSourceNode = BufSrc;   // the page reaches into these to swap its shapers

  /* ---------- the audio interface stands in for the microphone ---------- */
  function fakeStream() {
    const tr = { kind: "audio", id: "hx-native-input", label: INIT.inName || "Audio interface", enabled: true, muted: false, readyState: "live", onended: null, onmute: null, onunmute: null,
      getSettings() { return { deviceId: "native", groupId: "native", sampleRate: SR, channelCount: INIT.inCh || 2, echoCancellation: false, noiseSuppression: false, autoGainControl: false, latency: (INIT.bs || 128) / SR }; },
      getConstraints() { return {}; }, getCapabilities() { return {}; }, applyConstraints() { return Promise.resolve(); }, stop() { this.readyState = "ended"; }, clone() { return this; }, addEventListener() { }, removeEventListener() { } };
    return { id: "hx-native", active: true, getTracks: () => [tr], getAudioTracks: () => [tr], getVideoTracks: () => [], addEventListener() { }, removeEventListener() { } };
  }
  if (!navigator.mediaDevices) { try { Object.defineProperty(navigator, "mediaDevices", { value: { addEventListener() { }, removeEventListener() { } }, configurable: true }); } catch (e) { } }
  if (navigator.mediaDevices) {
    try { navigator.mediaDevices.getUserMedia = async () => fakeStream(); } catch (e) { }
    try { navigator.mediaDevices.enumerateDevices = async () => [{ deviceId: "native", kind: "audioinput", label: INIT.inName || "Audio interface", groupId: "native" }, { deviceId: "native-out", kind: "audiooutput", label: INIT.outName || "Audio output", groupId: "native" }]; } catch (e) { }
  }

  /* ---------- events from the engine ---------- */
  /* The page fetches them when it has time, as raw samples. Nothing is ever pushed at it, so a slow moment can't build up a queue. */
  const onEvents = buf => {
    if (buf.byteLength < 4) return;
    const len = new Uint32Array(buf, 0, 1)[0]; let evs, at = 4 + len; try { evs = JSON.parse(new TextDecoder().decode(new Uint8Array(buf, 4, len))); } catch (e) { return; }
    for (const e of evs) {
      let smp = null; if (e.k !== undefined) { smp = new Float32Array(buf, at, e.k); at += e.k * 4; }
      if (e.t === "time") { ctBase = e.ct; perfBase = performance.now(); if (typeof e.cpu === "number") window.__HX_CPU__ = e.cpu; }
      else if (e.t === "pm") { const w = worklets.get(e.id); if (w) { const ev = { data: dec(e.d) }; if (typeof w.port.onmessage === "function") try { w.port.onmessage(ev); } catch (er) { console.error(er); } w.port._ls.forEach(f => { try { f(ev); } catch (er) { } }); } }
      else if (e.t === "end") { const n = liveSources.get(e.id); if (n) { liveSources.delete(e.id); n._ended(); } }
      else if (e.t === "an") { const a = analysers.get(e.id); if (a) a._feed(smp); }
      else if (e.t === "spin") { const s = scripts.get(e.id); if (s) s._in(smp); }
      else if (e.t === "dev") { Object.assign(INIT, e); updateBadge(); }
    }
  };
  let pullN = 0;
  const pull = async () => {
    const t0 = performance.now(); let wait = 28;
    try { const r = await fetch("hxev?" + (++pullN), { cache: "no-store" }); if (r.ok) onEvents(await r.arrayBuffer()); else wait = 250; } catch (e) { wait = 250; }
    setTimeout(pull, Math.max(4, wait - (performance.now() - t0)));
  };
  setTimeout(pull, 0);
  // remember scheduled sources and analysers by id so events can reach them (weakly held through the graph links)
  const liveSources = new Map(), analysers = new Map();
  const _sStart = Scheduled.prototype.start; Scheduled.prototype.start = function (...a) { liveSources.set(this._id, this); return _sStart.apply(this, a); };
  const anTick = () => { if (anWant.size) { const ids = []; for (const a of anWant) { analysers.set(a._id, a); ids.push([a._id, a._fft]); } anWant.clear(); send(["anreq", ids]); } };
  setInterval(anTick, 40);

  /* ---------- a small native audio settings button with the live latency ---------- */
  let badge = null;
  window.__HX_SETTINGS__ = () => { send(["native", "audioSettings"]); flush(); };
  function updateBadge() {
    window.dispatchEvent(new Event("hxdev"));
    if (!badge) return;
    const lat = INIT.latencyMs ? " · " + INIT.latencyMs.toFixed(1) + " ms" : "";
    let nm = String(INIT.inName || "").replace(/^(Microphone|Line|Input|Analogue|Analog)\s*\(?/i, "").replace(/\)$/, "").trim(); if (nm.length > 16) nm = nm.slice(0, 15) + "…";
    const ch = INIT.inCh >= 2 && INIT.inMode !== 3 && INIT.inSel ? " in " + INIT.inSel : "";
    badge.textContent = "⚙ " + (nm ? nm + ch + " · " : "") + Math.round((INIT.sr || SR) / 100) / 10 + " kHz · " + (INIT.bs || "") + lat;
    badge.title = "Input: " + (INIT.inName || "none") + "\nOutput: " + (INIT.outName || "none") + "\nTap for audio interface settings";
  }
  function addBadge() {
    if (document.querySelector(".rkst")) return;   // the rack shows the delay in its own top bar
    badge = document.createElement("button"); badge.id = "hxnative";
    badge.style.cssText = "position:fixed;z-index:99999;left:50%;transform:translateX(-50%);bottom:calc(env(safe-area-inset-bottom,0px) + 74px);font:600 11px/1 -apple-system,Segoe UI,sans-serif;padding:7px 10px;border-radius:999px;border:1px solid rgba(25,246,255,.6);background:rgba(8,6,20,.85);color:#bff;letter-spacing:.04em";
    badge.title = "Audio device, buffer size and latency"; badge.onclick = () => { send(["native", "audioSettings"]); flush(); };
    document.body.appendChild(badge); updateBadge();
  }
  if (document.readyState === "loading") document.addEventListener("DOMContentLoaded", addBadge); else addBadge();
})();
