#include "hx_engine.h"
#include "hx_worklets.h"
#include <chrono>

namespace hx {

static std::vector<Node*>& allNodes(Engine* e) { return e->all; }

Engine::Engine(double sampleRate) : sr(sampleRate) {
  auto d = std::make_unique<DestNode>(); d->E = this; d->id = 0; dest = d.get(); nodes[0] = std::move(d); allNodes(this).push_back(dest);
  devIn.silence(1);
  for (int c = 0; c < MAXCH; c++) { inF[c].assign(8192, 0); outF[c].assign(8192 + 2 * Q, 0); }
}

Node* Engine::make(const std::string& t, const json& o) {
  Node* n = nullptr;
  if (t == "Gain") n = new GainNode();
  else if (t == "BiquadFilter") n = new BiquadNode(sr);
  else if (t == "WaveShaper") n = new WaveShaperNode();
  else if (t == "IIRFilter") n = new IIRNode(o);
  else if (t == "Convolver") n = new ConvNode();
  else if (t == "Delay") n = new DelayNode(o.value("maxDelayTime", 1.0), sr);
  else if (t == "StereoPanner") n = new PannerNode();
  else if (t == "ChannelSplitter") n = new SplitterNode(std::max(1, std::min(MAXCH, o.value("numberOfOutputs", 2))));
  else if (t == "ChannelMerger") n = new MergerNode(std::max(1, std::min(MAXCH, o.value("numberOfInputs", 2))));
  else if (t == "Oscillator") n = new OscNode(sr);
  else if (t == "ConstantSource") n = new ConstNode();
  else if (t == "AudioBufferSource") n = new BufSrcNode();
  else if (t == "Analyser") n = new AnalyserNode();
  else if (t == "DynamicsCompressor") n = new CompNode();
  else if (t == "MediaStreamSource") n = new StreamSrcNode();
  else if (t == "MediaStreamDestination") n = new StreamDestNode();
  else if (t == "ScriptProcessor") n = new ScriptNode(o);
  else if (t == "Worklet") n = new WorkletNode(o, sr);
  else n = new GainNode();   // unknown: behave as a wire
  n->E = this;
  return n;
}

static void detach(Engine* E, Node* n) {
  for (Node* m : allNodes(E)) {
    for (auto& L : m->ins) L.erase(std::remove_if(L.begin(), L.end(), [n](const std::pair<Node*, int>& s) { return s.first == n; }), L.end());
    for (auto& p : m->params) p->in.erase(std::remove_if(p->in.begin(), p->in.end(), [n](const std::pair<Node*, int>& s) { return s.first == n; }), p->in.end());
  }
  for (auto& L : n->ins) L.clear();
  for (auto& p : n->params) p->in.clear();
}

void Engine::post(const json& batch) {
  if (!batch.is_array()) return;
  for (const auto& c : batch) {
    if (!c.is_array() || c.empty() || !c[0].is_string()) continue;
    std::string op = c[0].get<std::string>();
    try {
      if (op == "new") {
        int id = c[1].get<int>(); std::string t = c[2].get<std::string>(); json o = c.size() > 3 ? c[3] : json::object();
        if (nodes.count(id) && nodes[id].get() != dest) retire(nodes[id].get());
        Node* n = make(t, o.is_null() ? json::object() : o); n->id = id; nodes[id].reset(n);
        enqueue([this, n] { allNodes(this).push_back(n); if (n->autoPull()) pullList.push_back(n); });
      } else if (op == "con") {
        Node *a = get(c[1].get<int>()), *b = get(c[2].get<int>()); if (!a || !b) continue; int o = c.size() > 3 && c[3].is_number() ? c[3].get<int>() : 0, i = c.size() > 4 && c[4].is_number() ? c[4].get<int>() : 0;
        if (o >= a->nOut || i >= b->nIn) continue;
        enqueue([a, b, o, i] { auto& L = b->ins[i]; for (auto& s : L) if (s.first == a && s.second == o) return; L.push_back({a, o}); });
      } else if (op == "conp") {
        Node *a = get(c[1].get<int>()), *b = get(c[2].get<int>()); if (!a || !b) continue; Param* p = b->P(c[3].get<std::string>()); if (!p) continue; int o = c.size() > 4 && c[4].is_number() ? c[4].get<int>() : 0;
        if (o >= a->nOut) continue;
        enqueue([a, p, o] { for (auto& s : p->in) if (s.first == a && s.second == o) return; p->in.push_back({a, o}); });
      } else if (op == "dis") {
        Node* a = get(c[1].get<int>()); if (!a) continue;
        Node* b = c.size() > 2 && c[2].is_number() ? get(c[2].get<int>()) : nullptr; int o = c.size() > 3 && c[3].is_number() ? c[3].get<int>() : -1, i = c.size() > 4 && c[4].is_number() ? c[4].get<int>() : -1;
        bool all = !(c.size() > 2 && c[2].is_number());
        enqueue([this, a, b, o, i, all] {
          auto strip = [&](Node* m, bool params) {
            for (int k = 0; k < (int)m->ins.size(); k++) { if (i >= 0 && k != i) continue; auto& L = m->ins[k]; L.erase(std::remove_if(L.begin(), L.end(), [&](const std::pair<Node*, int>& s) { return s.first == a && (o < 0 || s.second == o); }), L.end()); }
            if (params) for (auto& p : m->params) p->in.erase(std::remove_if(p->in.begin(), p->in.end(), [&](const std::pair<Node*, int>& s) { return s.first == a && (o < 0 || s.second == o); }), p->in.end());
          };
          if (all) { for (Node* m : allNodes(this)) strip(m, true); } else if (b) strip(b, false);
        });
      } else if (op == "disp") {
        Node *a = get(c[1].get<int>()), *b = get(c[2].get<int>()); if (!a || !b) continue; Param* p = b->P(c[3].get<std::string>()); if (!p) continue;
        enqueue([a, p] { p->in.erase(std::remove_if(p->in.begin(), p->in.end(), [a](const std::pair<Node*, int>& s) { return s.first == a; }), p->in.end()); });
      } else if (op == "set") {
        Node* n = get(c[1].get<int>()); if (!n) continue; std::string k = c[2].get<std::string>(); json v = c.size() > 3 ? c[3] : json();
        if (k == "curve") { std::shared_ptr<std::vector<float>> cv; if (!v.is_null()) cv = std::make_shared<std::vector<float>>(jf32(v)); auto* w = dynamic_cast<WaveShaperNode*>(n); if (w) enqueue([w, cv] { w->curve = cv; }); }
        else if (k == "normalize") { auto* cn = dynamic_cast<ConvNode*>(n); if (cn) cn->normalize = v.get<bool>(); }
        else if (k == "buffer") {
          std::shared_ptr<ABuf> b; if (v.is_number()) { auto it = bufs.find(v.get<int>()); if (it != bufs.end()) b = it->second; }
          if (auto* cn = dynamic_cast<ConvNode*>(n)) { ConvState* st = b ? new ConvState(ConvNode::build(*b, cn->normalize, sr)) : nullptr;
            enqueue([this, cn, st] { ConvState* oldS = cn->S.release(); cn->S.reset(st); cn->silentQ = 0; if (oldS) { std::lock_guard<std::mutex> l(dm); deadConv.push_back(oldS); } }); }
          else if (auto* bs = dynamic_cast<BufSrcNode*>(n)) enqueue([bs, b] { bs->buf = b; });
        }
        else if (k == "channelCount") { int cc = std::max(1, std::min(MAXCH, v.get<int>())); enqueue([n, cc] { n->chCount = cc; }); }
        else if (k == "channelCountMode") { std::string s = v.get<std::string>(); int m = s == "explicit" ? 2 : s == "clamped-max" ? 1 : 0; enqueue([n, m] { n->chMode = m; }); }
        else if (k == "channelInterpretation") { bool d = v.get<std::string>() == "discrete"; enqueue([n, d] { n->discrete = d; }); }
        else enqueue([n, k, v] { n->setProp(k, v); });
      } else if (op == "pv") {
        Node* n = get(c[1].get<int>()); if (!n) continue; Param* p = n->P(c[2].get<std::string>()); if (!p) continue; double v = c[3].get<double>();
        enqueue([this, p, v] { if (p->ev.empty() && p->act == 0) p->value = v; else p->insert({0, now(), v, 0, 0}); });
      } else if (op == "ps") {
        Node* n = get(c[1].get<int>()); if (!n) continue; Param* p = n->P(c[2].get<std::string>()); if (!p) continue; std::string m = c[3].get<std::string>();
        double a1 = c.size() > 4 && c[4].is_number() ? c[4].get<double>() : 0, a2 = c.size() > 5 && c[5].is_number() ? c[5].get<double>() : 0, a3 = c.size() > 6 && c[6].is_number() ? c[6].get<double>() : 0;
        enqueue([this, p, m, a1, a2, a3] { double t = now(); double a2c = std::min(a2, t + 5.0); (void)a2c;
          if (m == "st") p->insert({3, std::min(std::max(a2, 0.0), t + 5.0), a1, a3, 0});
          else if (m == "sv") p->insert({0, std::min(std::max(a2, 0.0), t + 5.0), a1, 0, 0});
          else if (m == "lr") p->insert({1, a2, a1, 0, p->lastEventTime(t)});
          else if (m == "er") p->insert({2, a2, a1, 0, p->lastEventTime(t)});
          else if (m == "cs") p->cancel(a1); });
      } else if (op == "call") {
        Node* n = get(c[1].get<int>()); if (!n) continue; std::string fn = c[2].get<std::string>(); json a = c.size() > 3 ? c[3] : json::array();
        enqueue([n, fn, a] { n->call(fn, a); });
      } else if (op == "buf") {
        auto b = std::make_shared<ABuf>(); b->sr = c[2].get<double>(); for (auto& ch : c[3]) b->ch.push_back(jf32(ch)); bufs[c[1].get<int>()] = b;
      } else if (op == "fbuf") { bufs.erase(c[1].get<int>()); }
      else if (op == "msg") { Node* n = get(c[1].get<int>()); if (n) n->onMsg(c[2]); }
      else if (op == "anreq") {   // analyser snapshots for the meters, tuner and EQ display (read directly, UI thread)
        for (auto& a : c[1]) { Node* n = get(a[0].get<int>()); auto* an = dynamic_cast<AnalyserNode*>(n); if (!an) continue; int fs = a.size() > 1 ? a[1].get<int>() : an->fftSize;
          auto snap = an->snapshot(fs); emitSamples({{"t", "an"}, {"id", n->id}}, snap.data(), snap.size()); }
      }
      else if (op == "reset") {   // a new page or a new AudioContext: drop every node but keep the clock running
        std::vector<Node*> victims; for (auto& kv : nodes) if (kv.second.get() != dest) victims.push_back(kv.second.get());
        bufs.clear(); for (Node* n : victims) retire(n);
      }
      else if (op == "free") { Node* n = get(c[1].get<int>()); if (n && n != dest) retire(n); }
    } catch (std::exception&) { /* a malformed command is skipped, never fatal */ }
  }
}

void Engine::retire(Node* n) {   // take it out of the id table now (the id may be reused); free it once the audio thread has detached it
  auto it = nodes.find(n->id); if (it != nodes.end() && it->second.get() == n) { retired.push_back(std::move(it->second)); nodes.erase(it); }
  enqueue([this, n] { detach(this, n); auto& A = allNodes(this); A.erase(std::remove(A.begin(), A.end(), n), A.end()); pullList.erase(std::remove(pullList.begin(), pullList.end(), n), pullList.end());
    std::lock_guard<std::mutex> l(dm); dead.push_back(n); });
}

std::vector<json> Engine::takeEvents() {
  std::vector<json> e; { std::lock_guard<std::mutex> l(em); e.swap(events); blobs.clear(); }
  freeRetired(); return e;
}

std::vector<char> Engine::packEvents(std::vector<json> extra) {
  std::vector<json> e; std::vector<std::vector<float>> b; { std::lock_guard<std::mutex> l(em); e.swap(events); b.swap(blobs); }
  json all = json::array(); for (auto& j : e) all.push_back(std::move(j)); for (auto& j : extra) all.push_back(std::move(j));
  std::string s = all.dump(-1, ' ', false, json::error_handler_t::replace); while (s.size() % 4) s.push_back(' ');
  size_t n = 0; for (auto& v : b) n += v.size(); std::vector<char> o(4 + s.size() + n * 4); uint32_t len = (uint32_t)s.size(); std::memcpy(o.data(), &len, 4); std::memcpy(o.data() + 4, s.data(), s.size());
  size_t p = 4 + s.size(); for (auto& v : b) { if (!v.empty()) std::memcpy(o.data() + p, v.data(), v.size() * 4); p += v.size() * 4; }
  return o;
}

void Engine::freeRetired() {
  std::vector<Node*> d; std::vector<ConvState*> dc; { std::lock_guard<std::mutex> l(dm); d.swap(dead); dc.swap(deadConv); }
  for (auto* n : d) retired.erase(std::remove_if(retired.begin(), retired.end(), [n](const std::unique_ptr<Node>& u) { return u.get() == n; }), retired.end());
  for (auto* c : dc) delete c;
}

void Engine::renderQuantum() {
  { std::unique_lock<std::mutex> l(qm, std::try_to_lock); if (l.owns_lock()) running.swap(pending); }
  for (auto& f : running) f(); running.clear();
  pull(dest);
  for (Node* n : pullList) { bool any = false; for (auto& L : n->ins) if (!L.empty()) { any = true; break; } if (any) pull(n); }
  qid++;
  if ((qid & 31) == 0) emit({{"t", "time"}, {"ct", now()}, {"cpu", cpu.load()}});
}

void Engine::processDevice(const float* const* in, int nin, float* const* outp, int nout, int n) {
  auto t0 = std::chrono::steady_clock::now();
  if (n != lastN) { lastN = n; inFill = 0; int pad = (n % Q == 0) ? 0 : Q; for (int c = 0; c < MAXCH; c++) { std::fill(outF[c].begin(), outF[c].end(), 0.f); } outFill = pad; outRead = 0;
    size_t need = (size_t)n + 2 * Q + 8; for (int c = 0; c < MAXCH; c++) { if (inF[c].size() < need) inF[c].assign(need, 0); if (outF[c].size() < need + Q) outF[c].assign(need + Q, 0); } }
  const int mode = inMode.load(std::memory_order_relaxed);
  const bool two = nin >= 2 && in && in[0] && in[1];
  if (two && mode != 3) {
    if (mode == 0) {   // follow the input that is actually being played; switch only on a clear difference, with a 20 ms crossfade
      double dec = std::exp(-(double)n / (sr * 1.5));
      for (int c = 0; c < 2; c++) { float m = 0; const float* x = in[c]; for (int i = 0; i < n; i++) m = std::max(m, std::fabs(x[i])); inEnv[c] = std::max(m, (float)(inEnv[c] * dec)); }
      int other = 1 - inSel;
      if (xfLeft == 0 && inEnv[other] > 2.f * inEnv[inSel] && inEnv[other] > 0.003f) { xfFrom = inSel; inSel = other; xfLen = xfLeft = std::max(1, (int)(0.02 * sr)); inSelPub.store(inSel + 1); }
    } else if (inSel != mode - 1 && xfLeft == 0) { xfFrom = inSel; inSel = mode - 1; xfLen = xfLeft = std::max(1, (int)(0.02 * sr)); inSelPub.store(inSel + 1); }
    devInCh = 1;
    for (int i = 0; i < n; i++) { float v = in[inSel][i]; if (xfLeft > 0) { float g = (float)xfLeft / (float)xfLen; v = v * (1.f - g) + in[xfFrom][i] * g; xfLeft--; } inF[0][inFill + i] = v; inF[1][inFill + i] = v; }
  } else {
    devInCh = std::max(1, std::min(MAXCH, nin));
    for (int c = 0; c < MAXCH; c++) { const float* src = (c < nin && in && in[c]) ? in[c] : ((nin > 0 && in && in[0]) ? in[0] : nullptr); for (int i = 0; i < n; i++) inF[c][inFill + i] = src ? src[i] : 0.f; }
  }
  inFill += n;
  while (inFill >= Q) {
    devIn.nch = devInCh; for (int c = 0; c < MAXCH; c++) std::memcpy(devIn.c[c], inF[c].data(), Q * sizeof(float));
    renderQuantum();
    Bus& r = dest->inb[0];
    for (int c = 0; c < MAXCH; c++) { const float* src = r.c[std::min(c, r.nch - 1)]; std::memcpy(&outF[c][outFill], src, Q * sizeof(float)); }
    outFill += Q;
    for (int c = 0; c < MAXCH; c++) std::memmove(inF[c].data(), inF[c].data() + Q, (inFill - Q) * sizeof(float));
    inFill -= Q;
  }
  int avail = outFill;
  for (int c = 0; c < nout; c++) { if (!outp[c]) continue; if (c >= MAXCH) { std::memset(outp[c], 0, sizeof(float) * (size_t)n); continue; } for (int i = 0; i < n; i++) outp[c][i] = i < avail ? outF[c][i] : 0.f; }   // the rig plays on outputs 1 and 2
  if (nout == 1 && outp[0]) for (int i = 0; i < n && i < avail; i++) outp[0][i] = 0.5f * (outF[0][i] + outF[1][i]);
  int used = std::min(n, avail); for (int c = 0; c < MAXCH; c++) std::memmove(outF[c].data(), outF[c].data() + used, (outFill - used) * sizeof(float));
  outFill -= used;
  double el = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count(); cpuAcc += el / (n / sr); if (++cpuN >= 64) { cpu.store(cpuAcc / cpuN); cpuAcc = 0; cpuN = 0; }
}

}  // namespace hx
