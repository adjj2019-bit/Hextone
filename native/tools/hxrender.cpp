// Offline renderer for testing: plays a JSON command script through the native engine and writes interleaved stereo float32.
#include "../engine/hx_engine.h"
#include <cstdio>
#include <fstream>
#include <iostream>
using namespace hx;
int main(int argc, char** argv) {
  if (argc < 3) { std::fprintf(stderr, "usage: hxrender script.json out.f32 [in.f32]\n"); return 1; }
  std::ifstream f(argv[1]); json S = json::parse(f);
  double sr = S.value("sr", 48000.0), dur = S.value("dur", 2.0);
  std::vector<float> in; if (argc > 3) { FILE* fi = std::fopen(argv[3], "rb"); float v; while (fi && std::fread(&v, 4, 1, fi) == 1) in.push_back(v); if (fi) std::fclose(fi); }
  Engine E(sr); auto& steps = S["steps"]; size_t si = 0; int total = (int)(dur * sr); std::vector<float> out((size_t)total * 2);
  std::vector<float> a(Q), b(Q), oL(Q), oR(Q);
  for (int pos = 0; pos < total; pos += Q) {
    double t = pos / sr;
    while (si < steps.size() && steps[si].value("t", 0.0) <= t + 1e-9) { E.post(steps[si]["cmds"]); si++; }
    for (int n = 0; n < Q; n++) { size_t k = (size_t)pos + n; a[n] = k < in.size() ? in[k] : 0.f; }
    const float* ins[1] = {a.data()}; float* outs[2] = {oL.data(), oR.data()};
    E.processDevice(ins, 1, outs, 2, Q);
    for (int n = 0; n < Q && pos + n < total; n++) { out[(size_t)(pos + n) * 2] = oL[n]; out[(size_t)(pos + n) * 2 + 1] = oR[n]; }
    for (auto& ev : E.takeEvents()) { std::string ty = ev.value("t", ""); if (ty == "pm" || ty == "end") std::cerr << ev.dump().substr(0, 200) << "\n"; }
  }
  FILE* fo = std::fopen(argv[2], "wb"); std::fwrite(out.data(), 4, out.size(), fo); std::fclose(fo);
  return 0;
}
