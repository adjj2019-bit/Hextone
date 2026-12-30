// HEXTONE native engine: a compact C++ implementation of the parts of the Web Audio API that HEXTONE uses,
// so the same rig the web app builds can run on a low-latency native audio device (WASAPI / ASIO / Core Audio).
// The web interface sends graph commands (create, connect, set, automate) as JSON; this engine renders them.
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>
#include "nlohmann/json.hpp"

namespace hx {
using json = nlohmann::json;
static constexpr int Q = 128;     // render quantum, same as Web Audio
static constexpr int MAXCH = 2;
static constexpr double PI = 3.14159265358979323846;

// ---------------------------------------------------------------- small helpers
inline std::vector<float> b64f32(const std::string& s) {
  static int T[256];
  static bool init = false;
  if (!init) { for (int i = 0; i < 256; i++) T[i] = -1; const char* a = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"; for (int i = 0; i < 64; i++) T[(unsigned char)a[i]] = i; init = true; }
  std::vector<uint8_t> b; b.reserve(s.size() * 3 / 4);
  int val = 0, bits = -8;
  for (unsigned char c : s) { if (T[c] < 0) continue; val = (val << 6) + T[c]; bits += 6; if (bits >= 0) { b.push_back((uint8_t)((val >> bits) & 0xFF)); bits -= 8; } }
  std::vector<float> f(b.size() / 4);
  if (!f.empty()) std::memcpy(f.data(), b.data(), f.size() * 4);
  return f;
}
inline std::string f32b64(const float* d, size_t n) {
  static const char* a = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  const uint8_t* p = (const uint8_t*)d; size_t len = n * 4; std::string o; o.reserve((len + 2) / 3 * 4);
  for (size_t i = 0; i < len; i += 3) {
    uint32_t v = p[i] << 16; if (i + 1 < len) v |= p[i + 1] << 8; if (i + 2 < len) v |= p[i + 2];
    o += a[(v >> 18) & 63]; o += a[(v >> 12) & 63]; o += (i + 1 < len) ? a[(v >> 6) & 63] : '='; o += (i + 2 < len) ? a[v & 63] : '=';
  }
  return o;
}
inline std::vector<float> jf32(const json& j) {  // accepts {"$f32": base64} or a plain number array
  if (j.is_object() && j.contains("$f32")) return b64f32(j["$f32"].get<std::string>());
  std::vector<float> v; if (j.is_array()) { v.reserve(j.size()); for (auto& x : j) v.push_back(x.is_number() ? x.get<float>() : 0.f); }
  return v;
}

// ---------------------------------------------------------------- FFT (radix-2, in place)
struct FFT {
  int n = 0, lg = 0; std::vector<std::complex<double>> tw; std::vector<int> rev;
  void init(int N) { n = N; lg = 0; while ((1 << lg) < n) lg++; tw.resize(n / 2); for (int i = 0; i < n / 2; i++) tw[i] = std::polar(1.0, -2 * PI * i / n);
    rev.resize(n); for (int i = 0; i < n; i++) { int r = 0; for (int b = 0; b < lg; b++) if (i & (1 << b)) r |= 1 << (lg - 1 - b); rev[i] = r; } }
  void run(std::complex<double>* a, bool inv) const {
    for (int i = 0; i < n; i++) if (i < rev[i]) std::swap(a[i], a[rev[i]]);
    for (int len = 2; len <= n; len <<= 1) { int st = n / len; for (int i = 0; i < n; i += len) for (int j = 0; j < len / 2; j++) {
      std::complex<double> w = inv ? std::conj(tw[j * st]) : tw[j * st]; auto u = a[i + j], v = a[i + j + len / 2] * w; a[i + j] = u + v; a[i + j + len / 2] = u - v; } }
    if (inv) for (int i = 0; i < n; i++) a[i] /= n;
  }
};

// ---------------------------------------------------------------- buses and channel mixing
struct Bus {
  int nch = 1; bool zero = false;      // zero: nothing above -170 dB in it
  alignas(16) float c[MAXCH][Q];
  void silence(int n) { nch = n; zero = true; std::memset(c, 0, sizeof(c)); }
  void check() { float m = 0; for (int k = 0; k < nch; k++) for (int n = 0; n < Q; n++) { float a = std::fabs(c[k][n]); m = a > m ? a : m; } zero = m < 3e-9f; }
};
inline void mixInto(Bus& d, const Bus& s, bool discrete) {
  if (s.zero) return;
  d.zero = false;
  if (s.nch == d.nch) { for (int k = 0; k < d.nch; k++) for (int n = 0; n < Q; n++) d.c[k][n] += s.c[k][n]; }
  else if (s.nch == 1 && d.nch == 2) { for (int n = 0; n < Q; n++) { d.c[0][n] += s.c[0][n]; if (!discrete) d.c[1][n] += s.c[0][n]; } }
  else if (s.nch == 2 && d.nch == 1) { for (int n = 0; n < Q; n++) d.c[0][n] += discrete ? s.c[0][n] : 0.5f * (s.c[0][n] + s.c[1][n]); }
}

struct Engine;
struct Node;
struct ConvState;

// ---------------------------------------------------------------- AudioParam with Web Audio automation
struct Param {
  std::string name; double value = 0, def = 0, minV = -3.4e38, maxV = 3.4e38; bool arate = true;
  struct Ev { int type; double t, v, tc, ts; };  // 0 setValue, 1 linear ramp, 2 exponential ramp, 3 setTarget
  std::vector<Ev> ev; int act = 0; double t0 = 0, v0 = 0, tv = 0, tc = 0, t1 = 0;
  std::vector<std::pair<Node*, int>> in;
  float buf[Q]; bool filled = false; float fv = 0;
  void insert(const Ev& e) { auto it = std::upper_bound(ev.begin(), ev.end(), e.t, [](double t, const Ev& x) { return t < x.t; }); ev.insert(it, e); }
  void cancel(double t) { ev.erase(std::remove_if(ev.begin(), ev.end(), [t](const Ev& e) { return e.t >= t; }), ev.end()); if ((act == 1 || act == 2) && t1 >= t) act = 0; }
  double lastEventTime(double now) const { return ev.empty() ? now : std::max(now, ev.back().t); }
  void compute(Engine& E, double tq, double dt);
};

// ---------------------------------------------------------------- shared audio buffers
struct ABuf { double sr = 48000; std::vector<std::vector<float>> ch; int len() const { return ch.empty() ? 0 : (int)ch[0].size(); } };

// ---------------------------------------------------------------- node base
struct Node {
  Engine* E = nullptr; int id = 0; std::string kind;
  int nIn = 1, nOut = 1, chCount = 2, chMode = 0; bool discrete = false;   // chMode: 0 max, 1 clamped-max, 2 explicit
  std::vector<std::vector<std::pair<Node*, int>>> ins; std::vector<Bus> out, inb; std::vector<char> inConn;
  std::vector<std::unique_ptr<Param>> params;
  uint64_t done = ~0ull; bool busy = false, pullingIn = false, reent = false; Bus fbPrev, fbCur;
  virtual ~Node() {}
  void setup(int ni, int no) { fbPrev.silence(1); fbPrev.nch = 0; nIn = ni; nOut = no; ins.assign(ni, {}); inb.resize(ni); inConn.assign(ni, 0); out.resize(no); for (auto& b : out) b.silence(1); for (auto& b : inb) b.silence(1); }
  Param* addP(const char* nm, double def, double mn = -3.4e38, double mx = 3.4e38, bool arate = true) {
    auto p = std::make_unique<Param>(); p->name = nm; p->value = p->def = def; p->minV = mn; p->maxV = mx; p->arate = arate; params.push_back(std::move(p)); return params.back().get(); }
  Param* P(const std::string& nm) { for (auto& p : params) if (p->name == nm) return p.get(); return nullptr; }
  virtual bool early() { return false; }               // DelayNode: can produce output before its input (breaks feedback cycles)
  virtual void produceEarly() {}
  virtual void process() = 0;
  virtual void setProp(const std::string&, const json&) {}
  virtual void call(const std::string&, const json&) {}
  virtual void onMsg(const json&) {}                    // worklet port message, called on the UI thread
  virtual bool autoPull() { return false; }
  /* Sleep: a node that has had silence in and silence out for longer than its own tail does no work until sound arrives again,
     so pedals that are switched off cost nothing. 0 = never sleeps. */
  virtual int tail() { return 0; }
  int quiet = 1 << 29;
  bool asleep = false;
  virtual void freeze() {}
};

// ---------------------------------------------------------------- engine
struct Engine {
  double sr = 48000; uint64_t qid = 0; double now() const { return (double)qid * Q / sr; }
  std::unordered_map<int, std::unique_ptr<Node>> nodes;          // owned and looked up on the UI thread
  std::unordered_map<int, std::shared_ptr<ABuf>> bufs;           // UI thread
  Node* dest = nullptr; std::vector<Node*> pullList;              // audio thread
  std::mutex qm; std::vector<std::function<void()>> pending, running;
  std::mutex em; std::vector<json> events; std::vector<std::vector<float>> blobs;   // sample data travels beside the events, in the same order
  std::vector<Node*> dead, all; std::vector<ConvState*> deadConv; std::mutex dm;
  std::vector<std::unique_ptr<Node>> retired;                   // UI thread: nodes waiting for the audio thread to let go of them
  void retire(Node* n);                                         // UI thread
  // device input for the current quantum
  Bus devIn; int devInCh = 1;
  // guitar input: with two inputs active, the one the guitar is plugged into is found by level and fed to the rig as mono
  std::atomic<int> inMode{0};      // 0 = auto (louder input), 1 = input 1, 2 = input 2, 3 = both as stereo
  int inSel = 0, xfFrom = 0, xfLeft = 0, xfLen = 1; float inEnv[2] = {0, 0}; std::atomic<int> inSelPub{0};

  // block adapter
  std::vector<float> inF[MAXCH], outF[MAXCH]; int inFill = 0, outFill = 0, outRead = 0, lastN = -1;
  std::atomic<double> cpu{0}; double cpuAcc = 0; int cpuN = 0;

  explicit Engine(double sampleRate);
  ~Engine() { dest = nullptr; }
  void enqueue(std::function<void()> f) { std::lock_guard<std::mutex> l(qm); pending.push_back(std::move(f)); }
  void emit(json j) { std::lock_guard<std::mutex> l(em); if (events.size() < 4096) events.push_back(std::move(j)); }
  // meters, tuner and script audio: "k" floats follow the event. Dropped, never queued up, when nobody is collecting them.
  void emitSamples(json j, const float* d, size_t n) { std::vector<float> v(d, d + n); j["k"] = n; std::lock_guard<std::mutex> l(em); if (events.size() < 4096 && blobs.size() < 128) { events.push_back(std::move(j)); blobs.push_back(std::move(v)); } }
  void freeRetired();                                   // UI thread: deletes nodes the audio thread has let go of
  std::vector<char> packEvents(std::vector<json> extra); // UI thread: everything since the last call, as [json length][json][samples]
  std::vector<json> takeEvents();                       // UI thread: events out, and frees retired nodes
  void pull(Node* n);
  void settle(Node* n);
  void renderQuantum();                                  // reads devIn, renders dest into dest->inb[0]
  void post(const json& batch);                          // UI thread
  Node* make(const std::string& type, const json& o);    // UI thread
  void processDevice(const float* const* in, int nin, float* const* outp, int nout, int n);
  Node* get(int id) { auto it = nodes.find(id); return it == nodes.end() ? nullptr : it->second.get(); }
};

inline void Param::compute(Engine& E, double tq, double dt) {
  if (ev.empty() && act == 0 && in.empty()) { float v = (float)std::min(maxV, std::max(minV, value)); if (!filled || v != fv) { for (int n = 0; n < Q; n++) buf[n] = v; fv = v; filled = true; } return; }
  filled = false;
  int N = arate ? Q : 1;
  for (int n = 0; n < N; n++) {
    double t = tq + n * dt;
    while (!ev.empty()) {
      const Ev& e = ev.front(); double st = (e.type == 1 || e.type == 2) ? e.ts : e.t; if (st > t + 1e-12) break;
      if (e.type == 0) { value = e.v; act = 0; }
      else if (e.type == 3) { act = 3; t0 = e.t; v0 = value; tv = e.v; tc = e.tc; }
      else { act = e.type; t0 = e.ts; v0 = value; t1 = e.t; tv = e.v; }
      ev.erase(ev.begin());
    }
    if (act == 3) { value = tc <= 0 ? tv : tv + (v0 - tv) * std::exp(-(t - t0) / tc); if (std::fabs(value - tv) < 1e-7 * std::max(1.0, std::fabs(tv))) { value = tv; act = 0; } }
    else if (act == 1) { if (t >= t1) { value = tv; act = 0; } else value = v0 + (tv - v0) * (t - t0) / std::max(1e-9, t1 - t0); }
    else if (act == 2) { if (t >= t1) { value = tv; act = 0; } else if (v0 * tv > 0) value = v0 * std::pow(tv / v0, (t - t0) / std::max(1e-9, t1 - t0)); }
    buf[n] = (float)value;
  }
  if (!arate) for (int n = 1; n < Q; n++) buf[n] = buf[0];
  for (auto& s : in) { const Bus& b = s.first->out[s.second]; if (b.nch == 2) for (int n = 0; n < Q; n++) buf[n] += 0.5f * (b.c[0][n] + b.c[1][n]); else for (int n = 0; n < Q; n++) buf[n] += b.c[0][n]; }
  float lo = (float)minV, hi = (float)maxV; for (int n = 0; n < Q; n++) { float v = buf[n]; buf[n] = v < lo ? lo : v > hi ? hi : v; }
}

inline void Engine::settle(Node* n) {
  bool q = true; for (auto& b : n->out) { b.check(); if (!b.zero) q = false; }
  const int T = n->tail(); if (T <= 0) return;
  if (q) for (auto& b : n->inb) if (!b.zero) { b.check(); if (!b.zero) { q = false; break; } }
  if (!q) { n->quiet = 0; return; }
  if (n->quiet < (1 << 28)) n->quiet++; else n->quiet = 1 << 28;
  if (n->quiet > T && n->nIn > 0) { n->asleep = true; for (auto& b : n->out) b.silence(b.nch); }
}
inline void Engine::pull(Node* n) {
  if (n->pullingIn) n->reent = true;
  if (n->done == qid || n->busy) return;
  n->busy = true;
  double tq = now(), dt = 1.0 / sr;
  if (n->asleep) {   // look at what is coming in first; stay asleep if it is silence
    bool any = false; for (int i = 0; i < n->nIn; i++) { bool on = false; for (auto& s : n->ins[i]) { pull(s.first); on = true; if (!s.first->out[s.second].zero) any = true; } n->inConn[i] = on; }
    if (!any && n->fbPrev.nch == 0) { for (auto& p : n->params) if (!p->ev.empty() || p->act) p->compute(*this, tq, dt); n->done = qid; n->busy = false; return; }
    n->asleep = false; n->quiet = 0;
  }
  for (auto& p : n->params) { for (auto& s : p->in) pull(s.first); p->compute(*this, tq, dt); }
  if (n->early()) {   // output from the delay buffer first, then pull and write the input (this is what breaks feedback loops)
    n->produceEarly(); n->done = qid; n->pullingIn = true;
    for (int i = 0; i < n->nIn; i++) {
      auto& L = n->ins[i]; int mx = 0; char cyc[64] = {0}; int k = 0;
      for (auto& s : L) { n->reent = false; pull(s.first); if (k < 64) cyc[k] = n->reent; k++; mx = std::max(mx, s.first->out[s.second].nch); }
      if (L.empty() && n->fbPrev.nch == 0) { n->inb[i].silence(1); n->inConn[i] = 0; continue; }
      int ch = n->chMode == 2 ? n->chCount : n->chMode == 1 ? std::min(mx, n->chCount) : std::max(1, mx); n->inb[i].silence(std::max(1, std::min(ch, MAXCH)));
      n->fbCur.silence(n->inb[i].nch); bool anyCyc = false; k = 0;
      // like the browser: sound coming back around a feedback loop is one render quantum later than sound arriving directly
      for (auto& s : L) { if (k < 64 && cyc[k]) { mixInto(n->fbCur, s.first->out[s.second], n->discrete); anyCyc = true; } else mixInto(n->inb[i], s.first->out[s.second], n->discrete); k++; }
      if (n->fbPrev.nch > 0) mixInto(n->inb[i], n->fbPrev, n->discrete);
      if (anyCyc) n->fbPrev = n->fbCur; else n->fbPrev.nch = 0;
      n->inConn[i] = L.empty() ? 0 : 1;
    }
    n->pullingIn = false; n->process(); settle(n); n->busy = false; return;
  }
  for (int i = 0; i < n->nIn; i++) {
    auto& L = n->ins[i]; int mx = 0; for (auto& s : L) { pull(s.first); mx = std::max(mx, s.first->out[s.second].nch); }
    if (L.empty()) { n->inb[i].silence(1); n->inConn[i] = 0; continue; }
    int ch = n->chMode == 2 ? n->chCount : n->chMode == 1 ? std::min(mx, n->chCount) : mx; n->inb[i].silence(std::max(1, std::min(ch, MAXCH)));
    for (auto& s : L) mixInto(n->inb[i], s.first->out[s.second], n->discrete); n->inConn[i] = 1;
  }
  n->process(); settle(n); n->done = qid; n->busy = false;
}

// ================================================================ node types
struct DestNode : Node { DestNode() { kind = "Destination"; setup(1, 0); chCount = 2; chMode = 2; } void process() override {} };

struct GainNode : Node {
  int tail() override { return 1; }
  Param* g; GainNode() { kind = "Gain"; setup(1, 1); g = addP("gain", 1); }
  void process() override { Bus& i = inb[0]; Bus& o = out[0]; o.nch = i.nch; for (int k = 0; k < i.nch; k++) for (int n = 0; n < Q; n++) o.c[k][n] = i.c[k][n] * g->buf[n]; }
};

struct BiquadNode : Node {
  int tail() override { return 40; }
  Param *f, *det, *q, *g; std::string type = "lowpass"; double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0; double z[MAXCH][4] = {};
  double lf = -1, ld = -1, lq = -1, lg = -1; std::string lt;
  BiquadNode(double sr) { kind = "BiquadFilter"; setup(1, 1); f = addP("frequency", 350, 0, sr / 2); det = addP("detune", 0, -153600, 153600); q = addP("Q", 1, -3.4e38, 3.4e38); g = addP("gain", 0, -3.4e38, 1541); }
  void setProp(const std::string& k, const json& v) override { if (k == "type") type = v.get<std::string>(); }
  void coefs(double fr, double Qv, double G, double sr) {
    double nyq = sr / 2, c = std::min(1.0, std::max(0.0, fr / nyq)); double A = std::pow(10.0, G / 40.0);
    auto setn = [&](double B0, double B1, double B2, double A0, double A1, double A2) { b0 = B0 / A0; b1 = B1 / A0; b2 = B2 / A0; a1 = A1 / A0; a2 = A2 / A0; };
    double w = PI * c, cw = std::cos(w), sw = std::sin(w);
    if (type == "lowpass") { if (c >= 1) setn(1, 0, 0, 1, 0, 0); else if (c > 0) { double r = std::pow(10.0, Qv / 20), al = sw / (2 * r), be = (1 - cw) / 2; setn(be, 2 * be, be, 1 + al, -2 * cw, 1 - al); } else setn(0, 0, 0, 1, 0, 0); }
    else if (type == "highpass") { if (c >= 1) setn(0, 0, 0, 1, 0, 0); else if (c > 0) { double r = std::pow(10.0, Qv / 20), al = sw / (2 * r), be = (1 + cw) / 2; setn(be, -2 * be, be, 1 + al, -2 * cw, 1 - al); } else setn(1, 0, 0, 1, 0, 0); }
    else if (type == "peaking") { if (c > 0 && c < 1) { if (Qv > 0) { double al = sw / (2 * Qv); setn(1 + al * A, -2 * cw, 1 - al * A, 1 + al / A, -2 * cw, 1 - al / A); } else setn(A * A, 0, 0, 1, 0, 0); } else setn(1, 0, 0, 1, 0, 0); }
    else if (type == "lowshelf") { if (c >= 1) setn(A * A, 0, 0, 1, 0, 0); else if (c > 0) { double al = 0.5 * sw * std::sqrt(2.0), k2 = 2 * std::sqrt(A) * al, ap = A + 1, am = A - 1;
        setn(A * (ap - am * cw + k2), 2 * A * (am - ap * cw), A * (ap - am * cw - k2), ap + am * cw + k2, -2 * (am + ap * cw), ap + am * cw - k2); } else setn(1, 0, 0, 1, 0, 0); }
    else if (type == "highshelf") { if (c >= 1) setn(1, 0, 0, 1, 0, 0); else if (c > 0) { double al = 0.5 * sw * std::sqrt(2.0), k2 = 2 * std::sqrt(A) * al, ap = A + 1, am = A - 1;
        setn(A * (ap + am * cw + k2), -2 * A * (am + ap * cw), A * (ap + am * cw - k2), ap - am * cw + k2, 2 * (am - ap * cw), ap - am * cw - k2); } else setn(A * A, 0, 0, 1, 0, 0); }
    else if (type == "bandpass") { if (c > 0 && c < 1) { if (Qv > 0) { double al = sw / (2 * Qv); setn(al, 0, -al, 1 + al, -2 * cw, 1 - al); } else setn(1, 0, 0, 1, 0, 0); } else setn(0, 0, 0, 1, 0, 0); }
    else if (type == "notch") { if (c > 0 && c < 1) { if (Qv > 0) { double al = sw / (2 * Qv); setn(1, -2 * cw, 1, 1 + al, -2 * cw, 1 - al); } else setn(0, 0, 0, 1, 0, 0); } else setn(1, 0, 0, 1, 0, 0); }
    else if (type == "allpass") { if (c > 0 && c < 1) { if (Qv > 0) { double al = sw / (2 * Qv); setn(1 - al, -2 * cw, 1 + al, 1 + al, -2 * cw, 1 - al); } else setn(-1, 0, 0, 1, 0, 0); } else setn(1, 0, 0, 1, 0, 0); }
  }
  void process() override {
    Bus& i = inb[0]; Bus& o = out[0]; o.nch = i.nch; double sr = E->sr;
    auto upd = [&](int n) { double fr = f->buf[n] * std::pow(2.0, det->buf[n] / 1200.0); if (fr != lf || q->buf[n] != lq || g->buf[n] != lg || type != lt) { coefs(fr, q->buf[n], g->buf[n], sr); lf = fr; lq = q->buf[n]; lg = g->buf[n]; lt = type; } };
    upd(0); bool vary = f->buf[0] != f->buf[Q - 1] || q->buf[0] != q->buf[Q - 1] || g->buf[0] != g->buf[Q - 1] || det->buf[0] != det->buf[Q - 1];
    for (int n = 0; n < Q; n++) {
      if (vary && (n & 15) == 0) upd(n);
      for (int k = 0; k < i.nch; k++) { double x = i.c[k][n], *s = z[k]; double y = b0 * x + b1 * s[0] + b2 * s[1] - a1 * s[2] - a2 * s[3]; s[1] = s[0]; s[0] = x; s[3] = s[2]; s[2] = y; o.c[k][n] = (float)y; }
    }
    for (int k = 0; k < MAXCH; k++) for (int j = 0; j < 4; j++) if (std::fabs(z[k][j]) < 1e-30) z[k][j] = 0;
  }
};

// Oversampler: low-latency half-band FIR (Blackman-windowed sinc), 2x per stage
struct HalfBand {
  std::vector<float> up, rk; int Ku = 32, Kd = 64;
  HalfBand() { init(); }
  void init() {
    double al = 0.16, A0 = 0.5 * (1 - al), A1 = 0.5, A2 = 0.5 * al; up.assign(Ku, 0); int h = Ku / 2;
    for (int i = 0; i < Ku; i++) { double s = PI * (i - h + 0.5), sc = s == 0 ? 1 : std::sin(s) / s, x = (i + 0.5) / Ku; up[i] = (float)(sc * (A0 - A1 * std::cos(2 * PI * x) + A2 * std::cos(4 * PI * x))); }
    rk.assign(Kd / 2, 0); int hd = Kd / 2;
    for (int i = 1; i < Kd; i += 2) { double s = 0.5 * PI * (i - hd), sc = (s == 0 ? 1 : std::sin(s) / s) * 0.5, x = (double)i / Kd; rk[(i - 1) / 2] = (float)(sc * (A0 - A1 * std::cos(2 * PI * x) + A2 * std::cos(4 * PI * x))); }
  }
};
struct UpDown {  // one channel, one 2x stage: up (n -> 2n) and down (2n -> n)
  const HalfBand* hb; std::vector<float> uh, dh, oh; int uw = 0;
  explicit UpDown(const HalfBand* h) : hb(h) { uh.assign(hb->Ku + 4096, 0); dh.assign(hb->Kd + 8192, 0); oh.assign(hb->Kd / 2 + 4096, 0); }
  void upP(const float* x, float* y, int n) {   // even = delayed input, odd = interpolated
    int K = hb->Ku, h = K / 2; std::vector<float>& H = uh; // H holds K-1 history then n new
    std::memcpy(&H[K - 1], x, n * sizeof(float));
    for (int i = 0; i < n; i++) { const float* p = &H[K - 1 + i]; double acc = 0; for (int j = 0; j < K; j++) acc += hb->up[j] * p[-j]; y[2 * i] = H[K - 1 + i - h]; y[2 * i + 1] = (float)acc; }
    std::memmove(&H[0], &H[n], (K - 1) * sizeof(float));
  }
  void downP(const float* x, float* y, int n2) {  // n2 input (2x rate) -> n2/2 output
    int Kd = hb->Kd, R = Kd / 2, n = n2 / 2; std::vector<float>& D = dh; std::vector<float>& O = oh;
    std::memcpy(&D[Kd], x, n2 * sizeof(float));
    for (int i = 0; i < n; i++) O[R - 1 + i] = D[Kd + 2 * i - 1];
    for (int i = 0; i < n; i++) { double acc = 0; const float* p = &O[R - 1 + i]; for (int j = 0; j < R; j++) acc += hb->rk[j] * p[-j]; acc += 0.5 * D[Kd + 2 * i - R]; y[i] = (float)acc; }
    std::memmove(&D[0], &D[n2], Kd * sizeof(float)); std::memmove(&O[0], &O[n], (R - 1) * sizeof(float));
  }
};

struct WaveShaperNode : Node {
  int tail() override { return 4; }
  std::shared_ptr<std::vector<float>> curve; int os = 0; HalfBand hb; std::vector<std::unique_ptr<UpDown>> s1, s2; float t2[2 * Q], t4[4 * Q];
  WaveShaperNode() { kind = "WaveShaper"; setup(1, 1); for (int k = 0; k < MAXCH; k++) { s1.push_back(std::make_unique<UpDown>(&hb)); s2.push_back(std::make_unique<UpDown>(&hb)); } }
  void setProp(const std::string& k, const json& v) override { if (k == "oversample") { std::string s = v.get<std::string>(); os = s == "4x" ? 4 : s == "2x" ? 2 : 0; } }
  static inline float shape(const std::vector<float>& c, float x) { int L = (int)c.size(); double v = (L - 1) * 0.5 * (x + 1.0); if (v < 0) return c[0]; if (v >= L - 1) return c[L - 1]; int k = (int)v; double f = v - k; return (float)((1 - f) * c[k] + f * c[k + 1]); }
  void process() override {
    Bus& i = inb[0]; Bus& o = out[0]; o.nch = i.nch; auto cv = curve;
    if (!cv || cv->size() < 2) { for (int k = 0; k < i.nch; k++) std::memcpy(o.c[k], i.c[k], sizeof(o.c[k])); return; }  // null curve: pass straight through (no oversampling delay)
    const auto& c = *cv;
    for (int k = 0; k < i.nch; k++) {
      if (os == 0) { for (int n = 0; n < Q; n++) o.c[k][n] = shape(c, i.c[k][n]); }
      else if (os == 2) { s1[k]->upP(i.c[k], t2, Q); for (int n = 0; n < 2 * Q; n++) t2[n] = shape(c, t2[n]); s1[k]->downP(t2, o.c[k], 2 * Q); }
      else { s1[k]->upP(i.c[k], t2, Q); s2[k]->upP(t2, t4, 2 * Q); for (int n = 0; n < 4 * Q; n++) t4[n] = shape(c, t4[n]); s2[k]->downP(t4, t2, 4 * Q); s1[k]->downP(t2, o.c[k], 2 * Q); }
    }
  }
};

struct IIRNode : Node {
  int tail() override { return 40; }
  std::vector<double> b, a; std::vector<double> z[MAXCH];
  IIRNode(const json& o) { kind = "IIRFilter"; setup(1, 1); for (auto& x : o["feedforward"]) b.push_back(x.get<double>()); for (auto& x : o["feedback"]) a.push_back(x.get<double>());
    double a0 = a.empty() ? 1 : a[0]; for (auto& x : b) x /= a0; for (auto& x : a) x /= a0; size_t N = std::max(a.size(), b.size()); b.resize(N, 0); a.resize(N, 0); for (auto& zz : z) zz.assign(N, 0); }
  void process() override {
    Bus& i = inb[0]; Bus& o = out[0]; o.nch = i.nch; size_t N = b.size();
    for (int k = 0; k < i.nch; k++) { auto& s = z[k]; for (int n = 0; n < Q; n++) { double x = i.c[k][n], y = b[0] * x + s[0];
        for (size_t j = 1; j < N; j++) s[j - 1] = (j < N - 1 ? s[j] : 0) + b[j] * x - a[j] * y; o.c[k][n] = (float)y; }
      for (auto& v : s) if (std::fabs(v) < 1e-30) v = 0; }
  }
};

// Real FFT in single precision, laid out so the compiler can vectorise it.
struct RFFT {
  int N = 0, M = 0; std::vector<int> rev; std::vector<std::vector<float>> wr, wi; std::vector<float> ur, ui; mutable std::vector<float> a, b;
  void init(int n) {
    N = n; M = n / 2; int lg = 0; while ((1 << lg) < M) lg++; rev.resize((size_t)M); for (int i = 0; i < M; i++) { int r = 0; for (int k = 0; k < lg; k++) if (i & (1 << k)) r |= 1 << (lg - 1 - k); rev[(size_t)i] = r; }
    wr.clear(); wi.clear(); for (int h = 1; h < M; h <<= 1) { std::vector<float> c((size_t)h), d((size_t)h); for (int k = 0; k < h; k++) { c[(size_t)k] = (float)std::cos(PI * k / h); d[(size_t)k] = (float)-std::sin(PI * k / h); } wr.push_back(c); wi.push_back(d); }
    ur.resize((size_t)M + 1); ui.resize((size_t)M + 1); for (int k = 0; k <= M; k++) { ur[(size_t)k] = (float)std::cos(2 * PI * k / N); ui[(size_t)k] = (float)-std::sin(2 * PI * k / N); } a.resize((size_t)M); b.resize((size_t)M);
  }
  void core(float* re, float* im) const {   // in bit-reversed order in, natural order out
    size_t st = 0; for (int h = 1; h < M; h <<= 1, st++) { const float *cr = wr[st].data(), *ci = wi[st].data(); for (int i = 0; i < M; i += 2 * h) { float *r0 = re + i, *i0 = im + i, *r1 = re + i + h, *i1 = im + i + h;
      for (int k = 0; k < h; k++) { float vr = r1[k] * cr[k] - i1[k] * ci[k], vi = r1[k] * ci[k] + i1[k] * cr[k]; r1[k] = r0[k] - vr; i1[k] = i0[k] - vi; r0[k] += vr; i0[k] += vi; } } }
  }
  void forward(const float* x, float* re, float* im) const {   // N reals to M + 1 bins
    float *p = a.data(), *q = b.data(); for (int i = 0; i < M; i++) { int r = rev[(size_t)i]; p[i] = x[2 * r]; q[i] = x[2 * r + 1]; } core(p, q);
    re[0] = p[0] + q[0]; im[0] = 0; re[M] = p[0] - q[0]; im[M] = 0;
    for (int k = 1; k < M; k++) { float zr = p[k], zi = q[k], yr = p[M - k], yi = -q[M - k], er = 0.5f * (zr + yr), ei = 0.5f * (zi + yi), dr = 0.5f * (zi - yi), di = -0.5f * (zr - yr); re[k] = er + dr * ur[(size_t)k] - di * ui[(size_t)k]; im[k] = ei + dr * ui[(size_t)k] + di * ur[(size_t)k]; }
  }
  void inverse(const float* re, const float* im, float* x) const {   // scaled so that inverse(forward(x)) = x
    float *p = a.data(), *q = b.data(); const float g = 1.f / (float)M;
    for (int i = 0; i < M; i++) { int k = rev[(size_t)i]; float ar = re[k], ai = im[k], br = re[M - k], bi = -im[M - k], er = 0.5f * (ar + br), ei = 0.5f * (ai + bi), tr = 0.5f * (ar - br), ti = 0.5f * (ai - bi), cr = ur[(size_t)k], ci = -ui[(size_t)k], orr = tr * cr - ti * ci, oi = tr * ci + ti * cr; p[i] = er - oi; q[i] = -(ei + orr); }
    core(p, q); for (int i = 0; i < M; i++) { x[2 * i] = p[i] * g; x[2 * i + 1] = -q[i] * g; }
  }
};
inline void cmac(float* yr, float* yi, const float* ar, const float* ai, const float* br, const float* bi, int n) { for (int k = 0; k < n; k++) { yr[k] += ar[k] * br[k] - ai[k] * bi[k]; yi[k] += ar[k] * bi[k] + ai[k] * br[k]; } }

// Convolution with no delay: 128-sample partitions for the first 4096 samples, 2048-sample partitions after that.
// The long partitions have a whole 2048-sample block to finish in, so their work is shared out evenly and no single block is a heavy one.
struct ConvKernel {
  static constexpr int P = Q, B = 2048, HB = P + 1, TB = B + 1, SL = B / Q; int nch = 0, headParts = 0, tailParts = 0;
  std::vector<float> Hr[2], Hi[2], Tr[2], Ti[2];   // [ch][part * bins + bin]
};
struct ConvState {   // kernel plus all per-node history, built on the UI thread and swapped in whole
  std::shared_ptr<ConvKernel> K; std::vector<float> Xr[MAXCH], Xi[MAXCH], Zr[MAXCH], Zi[MAXCH], prev[MAXCH], tin[MAXCH], tout[MAXCH], tnext[MAXCH], jr[MAXCH], ji[MAXCH]; int xi = 0, zi = 0, fill = 0; bool job = false;
  explicit ConvState(std::shared_ptr<ConvKernel> k) : K(std::move(k)) {
    using CK = ConvKernel; size_t hp = K ? (size_t)std::max(1, K->headParts) : 1, tp = K ? (size_t)K->tailParts : 0;
    for (int c = 0; c < MAXCH; c++) { Xr[c].assign(hp * CK::HB, 0); Xi[c].assign(hp * CK::HB, 0); prev[c].assign(CK::P, 0);
      if (tp) { Zr[c].assign(tp * CK::TB, 0); Zi[c].assign(tp * CK::TB, 0); tin[c].assign(2 * CK::B, 0); tout[c].assign(CK::B, 0); tnext[c].assign(CK::B, 0); jr[c].assign(CK::TB, 0); ji[c].assign(CK::TB, 0); } }
  }
  void clear() { for (int c = 0; c < MAXCH; c++) for (auto* v : {&Xr[c], &Xi[c], &Zr[c], &Zi[c], &prev[c], &tin[c], &tout[c], &tnext[c], &jr[c], &ji[c]}) std::fill(v->begin(), v->end(), 0.f); fill = 0; job = false; }
};
struct ConvNode : Node {
  int tail() override { return S && S->K ? S->K->headParts + (S->K->tailParts + 3) * 16 + 8 : 2; }
  std::unique_ptr<ConvState> S; bool normalize = true; RFFT f1, f2; std::vector<float> yr, yi, x2, big; int silentQ = 1 << 30;
  ConvNode() { using CK = ConvKernel; kind = "Convolver"; setup(1, 1); chMode = 1; f1.init(2 * CK::P); f2.init(2 * CK::B); yr.resize(CK::HB); yi.resize(CK::HB); x2.resize(2 * CK::P); big.resize(2 * CK::B); }
  static std::shared_ptr<ConvKernel> build(const ABuf& b, bool norm, double) {
    auto K = std::make_shared<ConvKernel>(); const int P = K->P, B = K->B; K->nch = std::min<int>(2, (int)b.ch.size()); int L = b.len(); double scale = 1;
    if (norm) { double pw = 0; for (int c = 0; c < (int)b.ch.size(); c++) for (float v : b.ch[(size_t)c]) pw += (double)v * v; pw = std::sqrt(pw / std::max<double>(1, (double)b.ch.size() * L));
      if (!std::isfinite(pw) || pw < 0.000125) pw = 0.000125; double sc = 1 / pw * 0.00125; sc *= 44100.0 / b.sr; if (b.ch.size() == 4) sc *= 0.5; scale = sc; }
    RFFT a, c; a.init(2 * P); c.init(2 * B); int head = std::min(L, 2 * B); K->headParts = (head + P - 1) / P; K->tailParts = L > 2 * B ? (L - 2 * B + B - 1) / B : 0; std::vector<float> t;
    for (int ch = 0; ch < K->nch; ch++) { auto& h = b.ch[(size_t)ch]; auto at = [&](int i) { return i < L ? (float)(h[(size_t)i] * scale) : 0.f; };
      K->Hr[ch].resize((size_t)(K->headParts * K->HB)); K->Hi[ch] = K->Hr[ch]; K->Tr[ch].resize((size_t)(K->tailParts * K->TB)); K->Ti[ch] = K->Tr[ch];
      t.assign((size_t)(2 * P), 0); for (int p = 0; p < K->headParts; p++) { for (int j = 0; j < P; j++) t[(size_t)j] = at(p * P + j); a.forward(t.data(), &K->Hr[ch][(size_t)(p * K->HB)], &K->Hi[ch][(size_t)(p * K->HB)]); }
      t.assign((size_t)(2 * B), 0); for (int p = 0; p < K->tailParts; p++) { for (int j = 0; j < B; j++) t[(size_t)j] = at(2 * B + p * B + j); c.forward(t.data(), &K->Tr[ch][(size_t)(p * K->TB)], &K->Ti[ch][(size_t)(p * K->TB)]); } }
    return K;
  }
  void process() override {
    using CK = ConvKernel; Bus& i = inb[0]; Bus& o = out[0]; ConvState* st = S.get();
    if (!st || !st->K || st->K->nch == 0 || st->K->headParts == 0) { o.silence(i.nch); return; }
    const CK& k = *st->K; if (i.zero) silentQ++; else silentQ = 0;
    int outCh = (i.nch == 1 && k.nch == 1) ? 1 : 2, maxQ = tail(); o.silence(outCh);
    if (silentQ > maxQ) { if (silentQ == maxQ + 1) st->clear(); silentQ = maxQ + 2; return; }
    const int hp = k.headParts, tp = k.tailParts; st->xi = (st->xi + hp - 1) % hp;
    for (int oc = 0; oc < outCh; oc++) {
      const int ic = std::min(oc, i.nch - 1), kc = std::min(oc, k.nch - 1); const float* in = i.c[ic];
      std::memcpy(x2.data(), st->prev[oc].data(), Q * sizeof(float)); std::memcpy(x2.data() + Q, in, Q * sizeof(float)); std::memcpy(st->prev[oc].data(), in, Q * sizeof(float));
      f1.forward(x2.data(), &st->Xr[oc][(size_t)(st->xi * CK::HB)], &st->Xi[oc][(size_t)(st->xi * CK::HB)]);
      std::fill(yr.begin(), yr.end(), 0.f); std::fill(yi.begin(), yi.end(), 0.f);
      for (int p = 0; p < hp; p++) { size_t a = (size_t)(((st->xi + p) % hp) * CK::HB), b = (size_t)(p * CK::HB); cmac(yr.data(), yi.data(), &st->Xr[oc][a], &st->Xi[oc][a], &k.Hr[kc][b], &k.Hi[kc][b], CK::HB); }
      f1.inverse(yr.data(), yi.data(), x2.data()); std::memcpy(o.c[oc], x2.data() + Q, Q * sizeof(float));
      if (tp > 0) {
        const int s = st->fill / Q;   // which sixteenth of the long block this is
        if (st->job) {                // last block's input, worked through a slice at a time
          if (s == 0) { f2.forward(held[oc].data(), &st->Zr[oc][(size_t)(st->zi * CK::TB)], &st->Zi[oc][(size_t)(st->zi * CK::TB)]); std::fill(st->jr[oc].begin(), st->jr[oc].end(), 0.f); std::fill(st->ji[oc].begin(), st->ji[oc].end(), 0.f); }
          else if (s < CK::SL - 1) { int p0 = tp * (s - 1) / (CK::SL - 2), p1 = tp * s / (CK::SL - 2); for (int p = p0; p < p1; p++) { size_t a = (size_t)(((st->zi + p) % tp) * CK::TB), b = (size_t)(p * CK::TB); cmac(st->jr[oc].data(), st->ji[oc].data(), &st->Zr[oc][a], &st->Zi[oc][a], &k.Tr[kc][b], &k.Ti[kc][b], CK::TB); } }
          else { f2.inverse(st->jr[oc].data(), st->ji[oc].data(), big.data()); std::memcpy(st->tnext[oc].data(), big.data() + CK::B, CK::B * sizeof(float)); }
        }
        for (int n = 0; n < Q; n++) o.c[oc][n] += st->tout[oc][(size_t)(st->fill + n)];
        std::memcpy(&st->tin[oc][(size_t)(CK::B + st->fill)], in, Q * sizeof(float));
      }
    }
    if (tp > 0) { st->fill += Q; if (st->fill >= CK::B) { st->fill = 0; st->zi = (st->zi + tp - 1) % tp;
        for (int c = 0; c < outCh; c++) { std::swap(st->tout[c], st->tnext[c]); if (!st->job) std::fill(st->tout[c].begin(), st->tout[c].end(), 0.f); held[c].assign(st->tin[c].begin(), st->tin[c].end()); std::memcpy(st->tin[c].data(), st->tin[c].data() + CK::B, CK::B * sizeof(float)); } st->job = true; } }
  }
  std::vector<float> held[MAXCH];   // the finished long block being worked on
};

struct DelayNode : Node {
  int tail() override { return L / Q + 4; }
  Param* d; std::vector<float> buf[MAXCH]; int L = 0, w = 0; int lastCh = 1; bool wasEarly = false;
  DelayNode(double maxT, double sr) { kind = "Delay"; setup(1, 1); d = addP("delayTime", 0, 0, maxT); L = (int)(maxT * sr) + 2 * Q + 4; for (auto& b : buf) b.assign(L, 0); }
  bool early() override { double mn = 1e9; for (int n = 0; n < Q; n++) mn = std::min(mn, (double)d->buf[n]); return mn * E->sr >= Q; }
  void read(Bus& o, int ch) { o.nch = ch; double sr = E->sr; for (int k = 0; k < ch; k++) for (int n = 0; n < Q; n++) { double pos = (double)(w + n) - d->buf[n] * sr; while (pos < 0) pos += L; int i0 = (int)pos; double fr = pos - i0; int i1 = (i0 + 1) % L; i0 %= L; o.c[k][n] = (float)(buf[k][i0] * (1 - fr) + buf[k][i1] * fr); } }
  void produceEarly() override { read(out[0], lastCh); wasEarly = true; }
  void process() override {
    Bus& i = inb[0]; int ch = i.nch; if (inConn[0]) lastCh = ch;
    for (int k = 0; k < MAXCH; k++) for (int n = 0; n < Q; n++) buf[k][(w + n) % L] = k < ch ? i.c[k][n] : (ch == 1 ? i.c[0][n] : 0.f);
    if (!wasEarly) read(out[0], lastCh);
    wasEarly = false; w = (w + Q) % L;
  }
};
// produceEarly is called before process(): the read uses samples written in previous quanta only

struct PannerNode : Node {
  int tail() override { return 1; }
  Param* p; PannerNode() { kind = "StereoPanner"; setup(1, 1); chMode = 1; p = addP("pan", 0, -1, 1); }
  void process() override { Bus& i = inb[0]; Bus& o = out[0]; o.nch = 2;
    for (int n = 0; n < Q; n++) { double pan = p->buf[n];
      if (i.nch == 1) { double x = (pan + 1) / 2; o.c[0][n] = (float)(i.c[0][n] * std::cos(x * PI / 2)); o.c[1][n] = (float)(i.c[0][n] * std::sin(x * PI / 2)); }
      else if (pan <= 0) { double x = pan + 1; float L = i.c[0][n], R = i.c[1][n]; o.c[0][n] = (float)(L + R * std::cos(x * PI / 2)); o.c[1][n] = (float)(R * std::sin(x * PI / 2)); }
      else { double x = pan; float L = i.c[0][n], R = i.c[1][n]; o.c[0][n] = (float)(L * std::cos(x * PI / 2)); o.c[1][n] = (float)(R + L * std::sin(x * PI / 2)); } } }
};

struct SplitterNode : Node {
  int tail() override { return 1; }
  SplitterNode(int n) { kind = "ChannelSplitter"; setup(1, n); chCount = n; chMode = 2; discrete = true; }
  void process() override { Bus& i = inb[0]; for (int k = 0; k < nOut; k++) { out[k].nch = 1; if (k < i.nch) std::memcpy(out[k].c[0], i.c[k], sizeof(out[k].c[0])); else std::memset(out[k].c[0], 0, sizeof(out[k].c[0])); } }
};
struct MergerNode : Node {
  int tail() override { return 1; }
  MergerNode(int n) { kind = "ChannelMerger"; setup(n, 1); chCount = 1; chMode = 2; }
  void process() override { Bus& o = out[0]; o.nch = std::min(nIn, MAXCH); for (int k = 0; k < o.nch; k++) std::memcpy(o.c[k], inb[k].c[0], sizeof(o.c[k])); }
};

struct Scheduled : Node {  // start/stop scheduling shared by oscillators and buffer sources
  double tStart = -1, tStop = 1e18; bool ended = false;
  void call(const std::string& fn, const json& a) override {
    double t = a.is_array() && a.size() > 0 && a[0].is_number() ? a[0].get<double>() : 0;
    if (fn == "start") { tStart = std::max(0.0, t); onStart(a); } else if (fn == "stop") tStop = std::max(0.0, t);
  }
  virtual void onStart(const json&) {}
  void finish() { if (!ended) { ended = true; E->emit({{"t", "end"}, {"id", id}}); } }
};

struct OscNode : Scheduled {
  Param *f, *det; std::string type = "sine"; double ph = 0;
  OscNode(double sr) { kind = "Oscillator"; setup(0, 1); f = addP("frequency", 440, -sr / 2, sr / 2); det = addP("detune", 0, -153600, 153600); }
  void setProp(const std::string& k, const json& v) override { if (k == "type") type = v.get<std::string>(); }
  void process() override { Bus& o = out[0]; o.nch = 1; double sr = E->sr, t0 = E->now();
    int w = type == "sine" ? 0 : type == "square" ? 1 : type == "sawtooth" ? 2 : 3;
    for (int n = 0; n < Q; n++) { double t = t0 + n / sr; if (t < tStart || tStart < 0 || t >= tStop) { o.c[0][n] = 0; if (t >= tStop && tStart >= 0) finish(); continue; }
      double v; if (w == 0) v = std::sin(2 * PI * ph); else if (w == 1) v = ph < 0.5 ? 0.8482 : -0.8482; else if (w == 2) v = 0.8482 * 2 * (ph - std::floor(ph + 0.5)); else v = ph < 0.25 ? 4 * ph : ph < 0.75 ? 2 - 4 * ph : 4 * ph - 4;  // square/saw scaled like the browser's peak-normalised band-limited tables
      o.c[0][n] = (float)v; ph += f->buf[n] * std::pow(2.0, det->buf[n] / 1200.0) / sr; ph -= std::floor(ph); } }
};

struct ConstNode : Scheduled {
  Param* off; ConstNode() { kind = "ConstantSource"; setup(0, 1); off = addP("offset", 1); }
  void process() override { Bus& o = out[0]; o.nch = 1; double sr = E->sr, t0 = E->now(); for (int n = 0; n < Q; n++) { double t = t0 + n / sr; o.c[0][n] = (tStart >= 0 && t >= tStart && t < tStop) ? off->buf[n] : 0.f; } }
};

struct BufSrcNode : Scheduled {
  Param *rate, *det; std::shared_ptr<ABuf> buf; bool loop = false; double loopStart = 0, loopEnd = 0, pos = 0, offset = 0, dur = -1, played = 0; bool started = false;
  BufSrcNode() { kind = "AudioBufferSource"; setup(0, 1); rate = addP("playbackRate", 1, -3.4e38, 3.4e38, false); det = addP("detune", 0, -3.4e38, 3.4e38, false); }
  void onStart(const json& a) override { offset = a.is_array() && a.size() > 1 && a[1].is_number() ? a[1].get<double>() : 0; dur = a.is_array() && a.size() > 2 && a[2].is_number() ? a[2].get<double>() : -1; }
  void setProp(const std::string& k, const json& v) override { if (k == "loop") loop = v.get<bool>(); else if (k == "loopStart") loopStart = v.get<double>(); else if (k == "loopEnd") loopEnd = v.get<double>(); }
  void process() override { Bus& o = out[0]; auto b = buf; int ch = b ? std::min<int>(MAXCH, (int)b->ch.size()) : 1; o.silence(std::max(1, ch)); if (!b || b->len() == 0 || ended) return;
    double sr = E->sr, t0 = E->now(), step = rate->buf[0] * std::pow(2.0, det->buf[0] / 1200.0) * b->sr / sr; int L = b->len();
    double ls = loopStart * b->sr, le = (loopEnd > 0 ? loopEnd : L / b->sr) * b->sr; if (le <= ls || le > L) { ls = 0; le = L; }
    for (int n = 0; n < Q; n++) { double t = t0 + n / sr; if (tStart < 0 || t < tStart) continue; if (t >= tStop) { finish(); break; }
      if (!started) { started = true; pos = offset * b->sr; }
      if (dur >= 0 && played >= dur * sr) { finish(); break; }
      if (loop) { while (pos >= le) pos -= (le - ls); } else if (pos >= L || pos < 0) { finish(); break; }
      int i0 = (int)pos; double fr = pos - i0; int i1 = std::min(i0 + 1, L - 1);
      for (int k = 0; k < ch; k++) o.c[k][n] = (float)(b->ch[k][i0] * (1 - fr) + b->ch[k][i1] * fr);
      pos += step; played += 1; } }
};

struct AnalyserNode : Node {
  std::vector<float> ring; std::atomic<int> w{0}; int fftSize = 2048;
  AnalyserNode() { kind = "Analyser"; setup(1, 1); ring.assign(32768, 0); }
  bool autoPull() override { return true; }
  void setProp(const std::string& k, const json& v) override { if (k == "fftSize") fftSize = std::min(32768, std::max(32, v.get<int>())); }
  void process() override { Bus& i = inb[0]; Bus& o = out[0]; o.nch = i.nch; int ww = w.load();
    for (int n = 0; n < Q; n++) { float m = i.nch == 2 ? 0.5f * (i.c[0][n] + i.c[1][n]) : i.c[0][n]; ring[(ww + n) & 32767] = m; }
    for (int k = 0; k < i.nch; k++) std::memcpy(o.c[k], i.c[k], sizeof(o.c[k])); w.store((ww + Q) & 32767); }
  std::vector<float> snapshot(int n) const { n = std::min(n, 32768); std::vector<float> s(n); int ww = w.load(); for (int i = 0; i < n; i++) s[i] = ring[(ww - n + i) & 32767]; return s; }
};

// Port of the Chromium/WebKit DynamicsCompressor (6 ms look-ahead, knee curve, adaptive release, automatic makeup gain)
struct CompNode : Node {
  int tail() override { return 400; }
  Param *thr, *knee, *ratio, *att, *rel; std::vector<float> pd[MAXCH]; int pr = 0, pw = 0; double detAvg = 1, cg = 1, maxAtt = -1, dbT = -1e9, dbK = -1, rat = -1, linT = 0, slope = 0, kneeT = 0, kneeTdb = 0, ykneeTdb = 0, Kc = 0;
  CompNode() { kind = "DynamicsCompressor"; setup(1, 1); chMode = 1; thr = addP("threshold", -24, -100, 0, false); knee = addP("knee", 30, 0, 40, false); ratio = addP("ratio", 12, 1, 20, false); att = addP("attack", 0.003, 0, 1, false); rel = addP("release", 0.25, 0, 1, false);
    for (auto& b : pd) b.assign(1024, 0); }
  static double l2d(double x) { return 20 * std::log10(x); } static double d2l(double x) { return std::pow(10.0, x / 20); }
  double kneeCurve(double x, double k) const { if (x < linT) return x; return linT + (1 - std::exp(-k * (x - linT))) / k; }
  double slopeAt(double x, double k) const { if (x < linT) return 1; double x2 = x * 1.001, xd = l2d(x), x2d = l2d(x2), yd = l2d(kneeCurve(x, k)), y2d = l2d(kneeCurve(x2, k)); return (y2d - yd) / (x2d - xd); }
  double kAtSlope(double ds) const { double x = d2l(dbT + dbK), mn = 0.1, mx = 10000, k = 5; for (int i = 0; i < 15; i++) { if (slopeAt(x, k) < ds) mx = k; else mn = k; k = std::sqrt(mn * mx); } return k; }
  double updateCurve(double t, double kn, double r) { if (t != dbT || kn != dbK || r != rat) { dbT = t; linT = d2l(t); dbK = kn; rat = r; slope = 1 / r; double k = kAtSlope(1 / r); kneeTdb = t + kn; kneeT = d2l(kneeTdb); ykneeTdb = l2d(kneeCurve(kneeT, k)); Kc = k; } return Kc; }
  double saturate(double x, double k) const { if (x < kneeT) return kneeCurve(x, k); double xd = l2d(x), yd = ykneeTdb + slope * (xd - kneeTdb); return d2l(yd); }
  void process() override {
    Bus& in = inb[0]; Bus& o = out[0]; o.nch = in.nch; double sr = E->sr; int nch = in.nch;
    double k = updateCurve(thr->buf[0], knee->buf[0], ratio->buf[0]);
    double makeup = std::pow(1 / saturate(1, k), 0.6), master = makeup;
    double atk = std::max(0.001, (double)att->buf[0]) * sr, relF = sr * rel->buf[0], satRel = 0.0025 * sr;
    double y1 = relF * 0.09, y2 = relF * 0.16, y3 = relF * 0.42, y4 = relF * 0.98;
    double kA = 0.9999999999999998 * y1 + 1.8432219684323923e-16 * y2 - 1.9373394351676423e-16 * y3 + 8.824516011816245e-18 * y4;
    double kB = -1.5788320352845888 * y1 + 2.3305837032074286 * y2 - 0.9141194204840429 * y3 + 0.1623677525612032 * y4;
    double kC = 0.5334142869106424 * y1 - 1.272736789213631 * y2 + 0.9258856042207512 * y3 - 0.18656310191776226 * y4;
    double kD = 0.08783463138207234 * y1 - 0.1694162967925622 * y2 + 0.08588057951595272 * y3 - 0.00429891410546283 * y4;
    double kE = -0.042416883008123074 * y1 + 0.1115693827987602 * y2 - 0.09764676325265872 * y3 + 0.028494263462021576 * y4;
    int pdF = (int)(0.006 * sr); if (pdF > 1023) pdF = 1023; pr = (pw - pdF + 1024) & 1023;
    int fi = 0;
    for (int dv = 0; dv < Q / 32; dv++) {
      if (!std::isfinite(detAvg)) detAvg = 1;
      double desired = detAvg, scaled = std::asin(std::min(1.0, desired)) / (PI / 2), envRate; bool releasing = scaled > cg; double diff = l2d(cg / scaled);
      if (releasing) { maxAtt = -1; if (!std::isfinite(diff)) diff = -1; double x = std::min(0.0, std::max(-12.0, diff)); x = 0.25 * (x + 12); double x2 = x * x, x3 = x2 * x, x4 = x2 * x2;
        double rf = kA + kB * x + kC * x2 + kD * x3 + kE * x4; envRate = d2l(5 / rf); }
      else { if (!std::isfinite(diff)) diff = 1; if (maxAtt == -1 || maxAtt < diff) maxAtt = diff; double eff = std::max(0.5, maxAtt); envRate = 1 - std::pow(0.25 / eff, 1 / atk); }
      for (int l = 0; l < 32; l++, fi++) {
        double ci = 0; for (int c = 0; c < nch; c++) { float s = in.c[c][fi]; pd[c][pw] = s; ci = std::max(ci, (double)std::fabs(s)); } if (nch == 1) pd[1][pw] = 0;
        double sh = saturate(ci, k), atten = ci <= 0.0001 ? 1 : sh / ci, adb = std::max(2.0, -l2d(atten)), srr = d2l(adb / satRel) - 1;
        detAvg += (atten - detAvg) * (atten > detAvg ? srr : 1); detAvg = std::min(1.0, detAvg); if (!std::isfinite(detAvg)) detAvg = 1;
        if (envRate < 1) cg += (scaled - cg) * envRate; else { cg *= envRate; cg = std::min(1.0, cg); }
        double g = master * std::sin(PI / 2 * cg);
        for (int c = 0; c < nch; c++) o.c[c][fi] = (float)(pd[c][pr] * g);
        pr = (pr + 1) & 1023; pw = (pw + 1) & 1023;
      }
    }
    if (std::fabs(detAvg) < 1e-30) detAvg = 0; if (std::fabs(cg) < 1e-30) cg = 0;
  }
};

struct StreamSrcNode : Node {   // the audio interface input
  StreamSrcNode() { kind = "MediaStreamSource"; setup(0, 1); }
  void process() override { Bus& o = out[0]; const Bus& d = E->devIn; o.nch = d.nch; std::memcpy(o.c, d.c, sizeof(o.c)); }
};
struct StreamDestNode : Node { StreamDestNode() { kind = "MediaStreamDestination"; setup(1, 0); } bool autoPull() override { return true; } void process() override {} };

// ScriptProcessor: runs in the web view; audio is streamed there and back in blocks (adds two blocks of delay, like the browser)
struct ScriptNode : Node {
  int B = 2048, nin = 1, nout = 1; std::vector<float> acc; int fill = 0; std::mutex om; std::vector<std::vector<float>> q; size_t qh = 0; int rpos = 0;
  ScriptNode(const json& o) { kind = "ScriptProcessor"; B = o.value("bufferSize", 2048); if (B < 256) B = 2048; nin = std::max(1, o.value("nin", 1)); nout = std::max(1, o.value("nout", 1)); setup(1, 1); chCount = std::min(nin, MAXCH); chMode = 2; acc.assign((size_t)B * nin, 0); }
  bool autoPull() override { return true; }
  void onMsg(const json& m) override { auto v = jf32(m); if (v.size() < (size_t)B * nout) v.resize((size_t)B * nout, 0.f); std::lock_guard<std::mutex> l(om); if (q.size() - qh > 6) { q.clear(); qh = 0; rpos = 0; } q.push_back(std::move(v)); }
  void process() override { Bus& i = inb[0]; Bus& o = out[0];
    for (int n = 0; n < Q; n++) { for (int c = 0; c < nin; c++) acc[(size_t)c * B + fill] = c < i.nch ? i.c[c][n] : i.c[0][n]; if (++fill >= B) { fill = 0; E->emitSamples({{"t", "spin"}, {"id", id}}, acc.data(), acc.size()); } }
    int oc = std::min(nout, MAXCH); o.silence(oc); std::unique_lock<std::mutex> l(om, std::try_to_lock); if (!l.owns_lock()) return;
    for (int n = 0; n < Q; n++) { if (qh >= q.size()) break; const auto& blk = q[qh]; for (int c = 0; c < oc; c++) o.c[c][n] = blk[(size_t)c * B + rpos]; if (++rpos >= B) { rpos = 0; qh++; } }
    if (qh > 4) { q.erase(q.begin(), q.begin() + (long)qh); qh = 0; }
  }
};

}  // namespace hx
