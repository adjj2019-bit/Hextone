// HEXTONE native ports of the web app's AudioWorklet processors (same names, same parameters, same messages).
#pragma once
#include <chrono>
#include "hx_engine.h"
#ifndef HX_NO_NAM
#include "NAM/get_dsp.h"
#include "NAM/slimmable.h"
#endif

namespace hx {

struct WorkletNode;
struct Proc {
  virtual ~Proc() {}
  virtual void process(WorkletNode& w) = 0;
  virtual void msg(WorkletNode&, const json&) {}
};

struct WorkletNode : Node {
  std::string name; int outCh = 1; std::unique_ptr<Proc> proc;
  WorkletNode(const json& o, double sr);
  bool autoPull() override { return true; }
  void process() override;
  void onMsg(const json& m) override { if (proc) proc->msg(*this, m); }
  void post(json m) { E->emit({{"t", "pm"}, {"id", id}, {"d", std::move(m)}}); }
  float* x() { return inb[0].c[0]; }                       // channel 0 of input 0, as the JS processors read it
  bool hasIn() { return inConn[0] != 0; }
  void fanOut() { Bus& o = out[0]; for (int c = 1; c < o.nch; c++) std::memcpy(o.c[c], o.c[0], sizeof(o.c[0])); }
};

// ---------------------------------------------------------------- hx-gate
struct GateProc : Proc {
  double env = 0, g = 1, hold = 0; bool open = true; int cnt = 0;
  void process(WorkletNode& W) override {
    Bus& o = W.out[0]; o.silence(W.outCh); if (!W.hasIn()) return;
    const float* x = W.x(); double sr = W.E->sr; double thr = W.P("thr")->buf[0], on = W.P("on")->buf[0];
    double aE = std::exp(-1 / (sr * .0015)), rE = std::exp(-1 / (sr * .04)), at = 1 - std::exp(-1 / (sr * .001)), rl = 1 - std::exp(-1 / (sr * .12)), hs = sr * .06, tO = std::pow(10.0, thr / 20), tC = tO * .5;
    for (int n = 0; n < Q; n++) { double a = std::fabs(x[n]); env = a > env ? a + (env - a) * aE : a + (env - a) * rE;
      if (env > tO) { open = true; hold = hs; } else if (env < tC) { if (hold > 0) hold--; else open = false; }
      double tg = (on < .5 || open) ? 1 : 0; g += (tg - g) * (tg > g ? at : rl); o.c[0][n] = (float)(x[n] * g); }
    W.fanOut(); cnt += Q; if (cnt >= 1920) { cnt = 0; W.post(20 * std::log10(env + 1e-9)); }
  }
};

// ---------------------------------------------------------------- hx-tube (anti-aliased triode and push-pull stages with bias shift and sag)
struct TubeProc : Proc {
  double xp = 0, Fp = 0, cb = 0, env = 0, gs = 1; bool first = true;
  static double lc(double z) { double a = std::fabs(z); return a + std::log1p(std::exp(-2 * a)) - 0.6931471805599453; }
  void process(WorkletNode& W) override {
    Bus& o = W.out[0]; o.silence(W.outCh); if (!W.hasIn()) return;
    const float* x = W.x(); double sr = W.E->sr;
    double k = std::max(0.05, (double)W.P("k")->buf[0]), mode = W.P("mode")->buf[0], sag = W.P("sag")->buf[0], bi = W.P("bias")->buf[0], blk = W.P("blk")->buf[0];
    double leak = std::exp(-1 / (sr * 0.035)), chg = (1 - std::exp(-1 / (sr * 0.003))) * blk, eA = 1 - std::exp(-1 / (sr * 0.006)), eR = 1 - std::exp(-1 / (sr * 0.09)), gR = 1 - std::exp(-1 / (sr * 0.14)), gA = 1 - std::exp(-1 / (sr * 0.012));
    double tb = std::tanh(k * bi);
    auto f0 = [&](double v) { return v >= 0 ? std::tanh(k * v) : -(1 - std::exp(1.5 * k * v)) / 1.5; };
    auto F0 = [&](double v) { return v >= 0 ? lc(k * v) / k : -v / 1.5 + (std::exp(1.5 * k * v) - 1) / (2.25 * k); };
    auto f1 = [&](double v) { return std::tanh(k * (v + bi)) - tb; };
    auto F1 = [&](double v) { return lc(k * (v + bi)) / k - tb * v; };
    for (int n = 0; n < Q; n++) {
      double v = x[n], out;
      if (mode < 0.5) { v -= cb; double F = F0(v), d = v - xp; out = first ? f0(v) : (d > 1e-5 || d < -1e-5) ? (F - Fp) / d : f0(0.5 * (v + xp));
        if (v > 0) cb += v * chg; cb *= leak; Fp = F0(v); xp = v; first = false; o.c[0][n] = (float)out; }
      else { double g = gs; v = v / g; double F = F1(v), d = v - xp; out = (first ? f1(v) : (d > 1e-5 || d < -1e-5) ? (F - Fp) / d : f1(0.5 * (v + xp))) * g;
        double a = std::fabs(out); env += (a - env) * (a > env ? eA : eR); double tg = 1 / (1 + sag * 0.9 * env); gs += (tg - gs) * (tg < gs ? gA : gR);
        Fp = F; xp = v; first = false; o.c[0][n] = (float)out; }
    }
    W.fanOut();
  }
};

#ifndef HX_NO_NAM
// ---------------------------------------------------------------- hx-nam (the official NAM core engine)
struct NamProc : Proc {
  std::atomic<nam::DSP*> cur{nullptr}; std::vector<nam::DSP*> old; std::mutex om; double t = 0; int nfr = 0;
  std::vector<NAM_SAMPLE> bi, bo;
  NamProc() { bi.resize(Q); bo.resize(Q); }
  ~NamProc() override { delete cur.load(); for (auto* m : old) delete m; }
  void msg(WorkletNode& W, const json& d) override {   // UI thread
    std::string ty = d.value("type", "");
    if (ty == "load") {
      try {
        json j; j["version"] = "0.7.0"; j["architecture"] = d.value("arch", "WaveNet"); j["config"] = d["config"]; auto w = jf32(d["weights"]);
        j["weights"] = w; if (d.contains("sample_rate")) j["sample_rate"] = d["sample_rate"];
        auto m = nam::get_dsp(j); if (!m) throw std::runtime_error("this capture could not be read");
        m->Reset(W.E->sr, Q);
        nam::DSP* nm = m.release(); nam::DSP* prev = cur.exchange(nm);
        { std::lock_guard<std::mutex> l(om); while (old.size() > 1) { delete old.front(); old.erase(old.begin()); } if (prev) old.push_back(prev); }  // retired models are freed a load later, never while the audio thread might hold them
        W.post({{"type", "ok"}, {"rf", 0}, {"arch", d.value("arch", "WaveNet")}});
      } catch (std::exception& e) { W.post({{"type", "error"}, {"msg", std::string("HEXTONE couldn't load this capture: ") + e.what()}}); }
    } else if (ty == "clear") { nam::DSP* prev = cur.exchange(nullptr); std::lock_guard<std::mutex> l(om); if (prev) old.push_back(prev); }
  }
  void process(WorkletNode& W) override {
    Bus& o = W.out[0]; o.silence(W.outCh); if (!W.hasIn()) return; const float* x = W.x();
    nam::DSP* m = cur.load();
    if (!m) { std::memcpy(o.c[0], x, sizeof(o.c[0])); W.fanOut(); return; }
    auto t0 = std::chrono::steady_clock::now();
    double ig = W.P("inGain")->buf[0], og = W.P("outGain")->buf[0];
    for (int n = 0; n < Q; n++) bi[n] = (NAM_SAMPLE)(x[n] * ig);
    NAM_SAMPLE* ip = bi.data(); NAM_SAMPLE* op = bo.data(); m->process(&ip, &op, Q);
    bool bad = false; for (int n = 0; n < Q; n++) { double v = bo[n] * og; if (!(v == v) || v > 40 || v < -40) { bad = true; break; } o.c[0][n] = (float)v; }
    if (bad) { std::memset(o.c[0], 0, sizeof(o.c[0])); m->Reset(W.E->sr, Q); }
    W.fanOut();
    t += std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count(); nfr += Q;
    if (nfr >= (int)W.E->sr) { W.post({{"type", "cpu"}, {"load", t}}); t = 0; nfr = 0; }
  }
};
#endif

// ---------------------------------------------------------------- the node
inline WorkletNode::WorkletNode(const json& o, double) {
  kind = "Worklet"; name = o.value("name", ""); int ni = o.value("numberOfInputs", 1), no = o.value("numberOfOutputs", 1); setup(ni, no);
  if (o.contains("outputChannelCount") && o["outputChannelCount"].is_array() && !o["outputChannelCount"].empty()) outCh = std::max(1, std::min(MAXCH, o["outputChannelCount"][0].get<int>()));
  else outCh = 1;
  if (o.contains("params")) for (auto& p : o["params"]) addP(p.value("name", "p").c_str(), p.value("defaultValue", 0.0), p.value("minValue", -3.4e38), p.value("maxValue", 3.4e38), p.value("automationRate", std::string("a-rate")) != "k-rate");
  {  // the page's parameter defaults, in case a descriptor list didn't come through: a missing parameter must never stop the sound
    static const std::map<std::string, std::vector<std::pair<const char*, double>>> D = {
      {"hx-gate", {{"thr", -62}, {"on", 1}}}, {"hx-nam", {{"inGain", 1}, {"outGain", 1}}}, {"hx-warp", {{"shift", 12}, {"mix", 1}, {"ramp", 0}, {"full", 0}}},
      {"hx-tube", {{"k", 2}, {"mode", 0}, {"sag", .4}, {"bias", .04}, {"blk", .5}}}, {"hx-deity", {{"mode", 0}, {"amt", .6}, {"time", .5}, {"mix", .6}, {"hell", 0}}},
      {"hx-clean", {{"on", 1}, {"amt", .75}}}, {"hx-chamber", {{"decay", .5}, {"echo", .3}, {"prism", .5}, {"mix", .4}, {"big", 0}}},
      {"hx-violin", {{"bow", .45}, {"vib", .5}, {"tone", .5}}}, {"hx-aurora", {{"sound", 0}, {"color", .5}, {"motion", .5}, {"mix", .6}, {"hold", 0}}}};
    auto it = D.find(name); if (it != D.end()) for (auto& d : it->second) if (!P(d.first)) addP(d.first, d.second);
  }
  if (name == "hx-gate") proc = std::make_unique<GateProc>();
  else if (name == "hx-tube") proc = std::make_unique<TubeProc>();
#ifndef HX_NO_NAM
  else if (name == "hx-nam") proc = std::make_unique<NamProc>();
#endif
}
inline void WorkletNode::process() {
  if (proc) { proc->process(*this); return; }
  Bus& i = inb[0]; Bus& o = out[0]; o.silence(outCh);      // not ported yet: pass the sound through unchanged
  if (outCh == 2 && i.nch == 2) { std::memcpy(o.c, i.c, sizeof(o.c)); }
  else { const float* x = i.c[0]; for (int c = 0; c < outCh; c++) std::memcpy(o.c[c], x, sizeof(o.c[c])); }
}

}  // namespace hx
