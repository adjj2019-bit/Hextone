// Test host: the engine driven from stdin (JSON lines), events to stdout, audio appended to a file. Lets the real web app drive it.
#include "../engine/hx_engine.h"
#include <cstdio>
#include <iostream>
using namespace hx;
int main(int argc, char** argv) {
  Engine E(48000); std::string line; FILE* fo = std::fopen(argc > 1 ? argv[1] : "/tmp/hxhost_out.f32", "wb");
  std::vector<float> a(Q, 0.f), oL(Q), oR(Q), il(2 * Q);
  std::ios::sync_with_stdio(false);
  while (std::getline(std::cin, line)) {
    json j = json::parse(line, nullptr, false); if (j.is_discarded()) continue;
    if (j.contains("cmd")) { json b = json::parse(j["cmd"].get<std::string>(), nullptr, false); if (!b.is_discarded()) E.post(b); }
    if (j.contains("render")) { int n = j["render"].get<int>(); for (int k = 0; k < n; k += Q) { const float* ins[1] = {a.data()}; float* outs[2] = {oL.data(), oR.data()}; E.processDevice(ins, 1, outs, 2, Q); for (int i = 0; i < Q; i++) { il[2 * i] = oL[i]; il[2 * i + 1] = oR[i]; } std::fwrite(il.data(), 4, il.size(), fo); } std::fflush(fo); }
    E.freeRetired(); if (j.contains("pull")) { auto v = E.packEvents({}); v.resize((v.size() + 3) / 4 * 4); std::vector<float> f(v.size() / 4); std::memcpy(f.data(), v.data(), v.size()); std::cout << f32b64(f.data(), f.size()) << "\n" << std::flush; }
  }
  std::fclose(fo); return 0;
}
