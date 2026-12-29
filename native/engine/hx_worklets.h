// HEXTONE native ports of the web app's AudioWorklet processors (same names, same parameters, same messages).
#pragma once
#include <chrono>
#include "hx_engine.h"
#include "hx_effects.h"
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
  std::string name; int outCh = 1; bool follow = false; double srate = 48000; std::unique_ptr<Proc> proc;
  WorkletNode(const json& o, double sr);
  bool autoPull() override { return true; }
  int tail() override { return keepOn ? 0 : (int)(6.0 * srate / Q); }   // echoes and reverbs get six seconds of silence before they rest
  bool keepOn = false;
  void process() override;
  void onMsg(const json& m) override { if (proc) proc->msg(*this, m); WorkletNode* me = this; E->enqueue([me] { me->asleep = false; me->quiet = 0; }); }
  void post(json m) { E->emit({{"t", "pm"}, {"id", id}, {"d", std::move(m)}}); }
  float* x() { return inb[0].c[0]; }                       // channel 0 of input 0, as the JS processors read it
  bool hasIn() { return inConn[0] != 0; }
  void fanOut() { Bus& o = out[0]; for (int c = 1; c < o.nch; c++) std::memcpy(o.c[c], o.c[0], sizeof(o.c[0])); }
};

// ---------------------------------------------------------------- the page's own effects (hx_effects.h is made from the page by tools/jsc.mjs)
inline jsr::V toV(const json& j) {
  using namespace jsr;
  if (j.is_null()) return V::null();
  if (j.is_boolean()) return V(j.get<bool>());
  if (j.is_number()) return V(j.get<double>());
  if (j.is_string()) return V(j.get<std::string>());
  if (j.is_object() && j.contains("$f32")) { auto f = jf32(j); V a = mkT<float>((double)f.size()); if (!f.empty()) std::memcpy(T<float>(a)->d, f.data(), f.size() * 4); return a; }
  if (j.is_array()) { V a = mkArr(); for (auto& x : j) A(a)->a.push_back(toV(x)); return a; }
  Dyn* d = new Dyn(); V v(K::Dyn, d); if (j.is_object()) for (auto it = j.begin(); it != j.end(); ++it) d->m[it.key()] = toV(it.value());
  return v;
}
inline json fromV(const jsr::V& v) {
  using namespace jsr;
  switch (v.t) {
    case K::Num: return std::isfinite(v.d) ? json(v.d) : json(nullptr);
    case K::Bool: return v.d != 0;
    case K::Str: return ((Str*)v.p)->s;
    case K::F32: return {{"$f32", f32b64(T<float>(v)->d, (size_t)T<float>(v)->n)}};
    case K::F64: case K::I32: case K::I8: { std::vector<float> f((size_t)len(v)); for (int i = 0; i < len(v); i++) f[(size_t)i] = (float)numAt(v, i); return {{"$f32", f32b64(f.data(), f.size())}}; }
    case K::Arr: { json a = json::array(); for (auto& x : A(v)->a) a.push_back(fromV(x)); return a; }
    case K::Obj: { json o = json::object(); ((Obj*)v.p)->each([&](const char* k, const V& x) { if (x.t != K::Undef) o[k] = fromV(x); }); return o; }
    case K::Dyn: { json o = json::object(); for (auto& kv : ((Dyn*)v.p)->m) o[kv.first] = fromV(kv.second); return o; }
    default: return nullptr;
  }
}
struct FxProc : Proc {
#ifdef HX_PROF
  static std::map<std::string, double>& prof() { static std::map<std::string, double> m; return m; }
#endif
  const jsr::ProcDef* def; jsr::V self, ins, outs, par, inCh[MAXCH], outChs[MAXCH]; std::vector<Param*> ps; std::vector<jsr::V> pv; bool linked = false;
  static const jsr::ProcDef* find(const std::string& n) { for (auto& d : jsr::procDefs()) if (n == d.name) return &d; return nullptr; }
  FxProc(const jsr::ProcDef* d, WorkletNode& W, const json& opt) : def(d) {
    using namespace jsr;
    G().sr = W.srate; G().ct = 0; Dyn* o = new Dyn(); V ov(K::Dyn, o); if (opt.contains("processorOptions")) o->m["processorOptions"] = toV(opt["processorOptions"]);
    self = def->make(ov);
    for (int c = 0; c < MAXCH; c++) { inCh[c] = view(nullptr, Q); outChs[c] = view(nullptr, Q); }
    ins = arrOf({mkArr()}); outs = arrOf({mkArr()}); par = mkArr();
    for (auto& pd : def->par) { Param* p = W.P(pd.name); ps.push_back(p); V a = p ? view(p->buf, 1) : mkT<float>(1.0); if (!p) T<float>(a)->d[0] = (float)pd.def; pv.push_back(a); A(par)->a.push_back(a); }
  }
  static jsr::V view(float* d, int n) { auto* t = new jsr::F32(); t->d = d; t->n = n; t->own = false; return jsr::V(jsr::K::F32, t); }
  jsr::ProcBase* base() { return (jsr::ProcBase*)self.p; }
  void msg(WorkletNode& W, const json& m) override {   // built on the screen's thread, handed over whole to the audio thread
    auto v = std::make_shared<jsr::V>(toV(m)); FxProc* me = this; double sr = W.srate;
    W.E->enqueue([me, v, sr] { jsr::G().sr = sr; if (me->base()->onmsg) me->base()->onmsg(*v); *v = jsr::V(); });
  }
  void process(WorkletNode& W) override {
    using namespace jsr;
    if (!linked) { linked = true; WorkletNode* w = &W; base()->post = [w](const V& v) { w->post(fromV(v)); }; }
    G().sr = W.srate; G().ct = W.E->now();
    Bus& o = W.out[0]; o.silence(W.outCh); Bus& i = W.inb[0];
    auto& il = A(at(ins, 0))->a; int nc = W.hasIn() ? i.nch : 0; if ((int)il.size() != nc) { il.clear(); for (int c = 0; c < nc; c++) il.push_back(inCh[c]); }
    for (int c = 0; c < nc; c++) T<float>(inCh[c])->d = i.c[c];
    auto& ol = A(at(outs, 0))->a; if ((int)ol.size() != W.outCh) { ol.clear(); for (int c = 0; c < W.outCh; c++) ol.push_back(outChs[c]); }
    for (int c = 0; c < W.outCh; c++) T<float>(outChs[c])->d = o.c[c];
    for (size_t k = 0; k < ps.size(); k++) if (ps[k]) { bool vary = false; if (ps[k]->arate) for (int n = 1; n < Q; n++) if (ps[k]->buf[n] != ps[k]->buf[0]) { vary = true; break; } T<float>(pv[k])->n = vary ? Q : 1; }   // one value while nothing moves, as the browser does
#ifdef HX_PROF
    auto t0_ = std::chrono::steady_clock::now(); def->run(self.p, ins, outs, par); auto& pr_ = prof()[std::string(def->name) + "#" + std::to_string(W.id)]; pr_ += std::chrono::duration<double>(std::chrono::steady_clock::now() - t0_).count();
#else
    def->run(self.p, ins, outs, par);
#endif
    for (int c = 0; c < W.outCh; c++) for (int n = 0; n < Q; n++) if (!(std::fabs(o.c[c][n]) < 1e6f)) o.c[c][n] = 0;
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
inline WorkletNode::WorkletNode(const json& o, double sr) {
  srate = sr;
  kind = "Worklet"; name = o.value("name", ""); keepOn = name == "hx-rec" || name == "hx-listen" || name == "hx-clock"; int ni = o.value("numberOfInputs", 1), no = o.value("numberOfOutputs", 1); setup(ni, no);
  if (o.contains("outputChannelCount") && o["outputChannelCount"].is_array() && !o["outputChannelCount"].empty()) outCh = std::max(1, std::min(MAXCH, o["outputChannelCount"][0].get<int>()));
  else { outCh = 1; follow = ni == 1 && no == 1; }   // no count given: as many channels as come in
  if (o.contains("params")) for (auto& p : o["params"]) addP(p.value("name", "p").c_str(), p.value("defaultValue", 0.0), p.value("minValue", -3.4e38), p.value("maxValue", 3.4e38), p.value("automationRate", std::string("a-rate")) != "k-rate");
#ifndef HX_NO_NAM
  if (name == "hx-nam") { if (!P("inGain")) addP("inGain", 1); if (!P("outGain")) addP("outGain", 1); proc = std::make_unique<NamProc>(); return; }
#endif
  if (auto* d = FxProc::find(name)) proc = std::make_unique<FxProc>(d, *this, o);
}
inline void WorkletNode::process() {
  if (follow) outCh = hasIn() ? inb[0].nch : 1;
  if (proc) { proc->process(*this); return; }
  Bus& i = inb[0]; Bus& o = out[0]; o.silence(outCh);      // not ported yet: pass the sound through unchanged
  if (outCh == 2 && i.nch == 2) { std::memcpy(o.c, i.c, sizeof(o.c)); }
  else { const float* x = i.c[0]; for (int c = 0; c < outCh; c++) std::memcpy(o.c[c], x, sizeof(o.c[c])); }
}

}  // namespace hx
