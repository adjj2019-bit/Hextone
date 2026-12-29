// Runtime for HEXTONE's audio effects, translated from the page's JavaScript to C++ by native/tools/jsc.mjs.
// Values carry their type, objects are reference counted, and everything here runs on the audio thread only.
#pragma once
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <limits>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace jsr {
enum class K : uint8_t { Num, Bool, Undef, Null, Str, Obj, Arr, F32, F64, I32, I8, Fn, Dyn };
struct Ref { int rc = 0; virtual ~Ref() {} };
static constexpr double NaN = std::numeric_limits<double>::quiet_NaN();
struct Global { double sr = 48000, ct = 0; };
inline Global& G() { static thread_local Global g; return g; }

struct V {
  union { double d; Ref* p; }; K t;
  V() : d(0), t(K::Undef) {}
  V(double x) : d(x), t(K::Num) {}
  V(int x) : d(x), t(K::Num) {}
  V(bool x) : d(x ? 1 : 0), t(K::Bool) {}
  V(K k, Ref* r) : t(k) { p = r; if (r) r->rc++; }
  V(const char* s);
  V(const std::string& s);
  V(const V& o) : t(o.t) { d = o.d; if (isRef()) { p = o.p; p->rc++; } }
  V(V&& o) noexcept : t(o.t) { d = o.d; if (isRef()) p = o.p; o.t = K::Undef; }
  V& operator=(const V& o) { if (o.isRef()) o.p->rc++; V old(std::move(*this)); t = o.t; if (isRef()) p = o.p; else d = o.d; return *this; }
  V& operator=(V&& o) noexcept { if (this != &o) { drop(); t = o.t; if (isRef()) p = o.p; else d = o.d; o.t = K::Undef; } return *this; }
  ~V() { drop(); }
  bool isRef() const { return t >= K::Str; }
  void drop() { if (isRef()) { Ref* r = p; t = K::Undef; if (r && --r->rc == 0) delete r; } }
  static V null() { V v; v.t = K::Null; return v; }
};
struct Str : Ref { std::string s; explicit Str(std::string x) : s(std::move(x)) {} };
inline V::V(const char* s) : t(K::Str) { p = new Str(s); p->rc++; }
inline V::V(const std::string& s) : t(K::Str) { p = new Str(s); p->rc++; }
struct Arr : Ref { std::vector<V> a; };
template <class E> struct TA : Ref { E* d = nullptr; int n = 0; bool own = false; TA() {} explicit TA(int N) : n(N < 0 ? 0 : N), own(true) { d = new E[(size_t)(n ? n : 1)](); } ~TA() override { if (own) delete[] d; } };
using F32 = TA<float>; using F64 = TA<double>; using I32 = TA<int32_t>; using I8 = TA<int8_t>;
template <class E> struct KindOf; template <> struct KindOf<float> { static constexpr K k = K::F32; }; template <> struct KindOf<double> { static constexpr K k = K::F64; };
template <> struct KindOf<int32_t> { static constexpr K k = K::I32; }; template <> struct KindOf<int8_t> { static constexpr K k = K::I8; };
struct Obj : Ref { virtual V get(const char*) { return V(); } virtual void each(const std::function<void(const char*, const V&)>&) {} };
struct Dyn : Ref { std::map<std::string, V> m; };
struct Fn : Ref { std::function<V(const V&)> f; };

// ---------------------------------------------------------------- conversions
inline double num(const V& v) { return v.t <= K::Bool ? v.d : v.t == K::Null ? 0 : NaN; }
inline double num(double v) { return v; }
inline double num(int v) { return v; }
inline double num(bool v) { return v ? 1 : 0; }
inline bool tru(double v) { return v == v && v != 0; }
inline bool tru(int v) { return v != 0; }
inline bool tru(bool v) { return v; }
inline bool tru(const V& v) { switch (v.t) { case K::Num: case K::Bool: return tru(v.d); case K::Undef: case K::Null: return false; case K::Str: return !((Str*)v.p)->s.empty(); default: return true; } }
inline int32_t i32(double d) { if (d > -2147483649.0 && d < 2147483648.0) return (int32_t)d; if (!(std::fabs(d) < 9.2e18)) return 0; return (int32_t)(uint32_t)(uint64_t)(int64_t)d; }
inline int32_t i32(int v) { return v; }
inline int32_t i32(const V& v) { return i32(num(v)); }
inline double fmodj(double a, double b) { double q = a / b; if (q > -1e9 && q < 1e9) { double r = a - b * std::trunc(q); if (r * a < 0) r = 0; if (std::fabs(r) >= std::fabs(b)) r = 0; return r; } return std::fmod(a, b); }
inline double roundj(double x) { return std::floor(x + 0.5); }
inline double powj(double a, double b) { return b == 2 ? a * a : std::pow(a, b); }
inline double minj(double a, double b) { return (a != a || b != b) ? NaN : a < b ? a : b; }
inline double maxj(double a, double b) { return (a != a || b != b) ? NaN : a > b ? a : b; }
template <class... R> inline double minj(double a, double b, R... r) { return minj(minj(a, b), r...); }
template <class... R> inline double maxj(double a, double b, R... r) { return maxj(maxj(a, b), r...); }
inline double nowms() { return (double)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count(); }
inline std::string fixed(double v, int n) { char b[64]; std::snprintf(b, sizeof b, "%.*f", n, v); return b; }
inline std::string str(const V& v) { if (v.t == K::Str) return ((Str*)v.p)->s; if (v.t == K::Bool) return v.d ? "true" : "false"; if (v.t == K::Undef) return "undefined"; if (v.t == K::Null) return "null"; if (v.t == K::Num) { char b[40]; std::snprintf(b, sizeof b, "%.15g", v.d); return b; } return "[object]"; }
inline V add(const V& a, const V& b) { if (a.t == K::Str || b.t == K::Str) return V(str(a) + str(b)); return V(num(a) + num(b)); }
inline bool seq(const V& a, const V& b) { if (a.t != b.t) return false; if (a.t <= K::Bool) return a.d == b.d; if (a.t == K::Undef || a.t == K::Null) return true; if (a.t == K::Str) return ((Str*)a.p)->s == ((Str*)b.p)->s; return a.p == b.p; }
inline bool nil(const V& a) { return a.t == K::Undef || a.t == K::Null; }

// ---------------------------------------------------------------- arrays
inline V mkArr() { return V(K::Arr, new Arr()); }
inline V arrOf(std::initializer_list<V> l) { Arr* a = new Arr(); a->a.assign(l); return V(K::Arr, a); }
inline V arrN(double n) { Arr* a = new Arr(); a->a.resize((size_t)std::max(0.0, n)); return V(K::Arr, a); }
inline Arr* A(const V& v) { return (Arr*)v.p; }
template <class E> inline TA<E>* T(const V& v) { return (TA<E>*)v.p; }
inline const V& undef() { static thread_local V u; return u; }
inline const V& at(const V& v, int i) { Arr* a = A(v); return (i >= 0 && (size_t)i < a->a.size()) ? a->a[(size_t)i] : undef(); }
inline V& slot(const V& v, int i) { Arr* a = A(v); if (i < 0) i = 0; if ((size_t)i >= a->a.size()) a->a.resize((size_t)i + 1); return a->a[(size_t)i]; }
template <class E> inline double tat(const V& v, int i) { TA<E>* a = T<E>(v); return (unsigned)i < (unsigned)a->n ? (double)a->d[i] : NaN; }
template <class E> inline E cv(double x) { return (E)x; }
template <> inline int32_t cv<int32_t>(double x) { return i32(x); }
template <> inline int8_t cv<int8_t>(double x) { return (int8_t)i32(x); }
template <class E> inline double tset(const V& v, int i, double x) { TA<E>* a = T<E>(v); if ((unsigned)i < (unsigned)a->n) a->d[i] = cv<E>(x); return x; }
inline int len(const V& v) { switch (v.t) { case K::Arr: return (int)A(v)->a.size(); case K::F32: return ((F32*)v.p)->n; case K::F64: return ((F64*)v.p)->n; case K::I32: return ((I32*)v.p)->n; case K::I8: return ((I8*)v.p)->n; case K::Str: return (int)((Str*)v.p)->s.size(); default: return 0; } }
inline double numAt(const V& v, int i) { switch (v.t) { case K::Arr: return num(at(v, i)); case K::F32: return tat<float>(v, i); case K::F64: return tat<double>(v, i); case K::I32: return tat<int32_t>(v, i); case K::I8: return tat<int8_t>(v, i); default: return NaN; } }
inline V atAny(const V& v, int i) { if (v.t == K::Arr) return at(v, i); if (v.t >= K::F32 && v.t <= K::I8) return i < 0 || i >= len(v) ? V() : V(numAt(v, i)); return V(); }
template <class E> inline V mkT(double n) { return V(KindOf<E>::k, new TA<E>(i32(n))); }
template <class E> inline V mkT(const V& s) { if (s.t <= K::Bool) return mkT<E>(s.d); int n = len(s); TA<E>* a = new TA<E>(n); for (int i = 0; i < n; i++) a->d[i] = cv<E>(numAt(s, i)); return V(KindOf<E>::k, a); }
template <class E> inline V mkT(int n) { return mkT<E>((double)n); }
template <class E> inline void tcopy(const V& dst, const V& src, int off) { TA<E>* a = T<E>(dst); int n = len(src); if (off < 0) off = 0; if (src.t == KindOf<E>::k) { TA<E>* b = T<E>(src); n = std::min(n, a->n - off); if (n > 0) std::memmove(a->d + off, b->d, sizeof(E) * (size_t)n); } else for (int i = 0; i < n && off + i < a->n; i++) a->d[off + i] = cv<E>(numAt(src, i)); }
template <class E> inline V tfill(const V& v, double x, int s = 0, int e = 1 << 30) { TA<E>* a = T<E>(v); if (s < 0) s = std::max(0, a->n + s); if (e < 0) e += a->n; e = std::min(e, a->n); for (int i = s; i < e; i++) a->d[i] = cv<E>(x); return v; }
template <class E> inline V tslice(const V& v, int s = 0, int e = 1 << 30) { TA<E>* a = T<E>(v); if (s < 0) s = std::max(0, a->n + s); if (e < 0) e += a->n; e = std::min(e, a->n); int n = std::max(0, e - s); TA<E>* b = new TA<E>(n); if (n) std::memcpy(b->d, a->d + s, sizeof(E) * (size_t)n); return V(KindOf<E>::k, b); }
inline V afill(const V& v, const V& x) { for (auto& e : A(v)->a) e = x; return v; }
inline V pop(const V& v) { auto& a = A(v)->a; if (a.empty()) return V(); V r = std::move(a.back()); a.pop_back(); return r; }
inline V shift(const V& v) { auto& a = A(v)->a; if (a.empty()) return V(); V r = std::move(a.front()); a.erase(a.begin()); return r; }
inline V aslice(const V& v, int s = 0, int e = 1 << 30) { auto& a = A(v)->a; int n = (int)a.size(); if (s < 0) s = std::max(0, n + s); if (e < 0) e += n; e = std::min(e, n); Arr* b = new Arr(); for (int i = s; i < e; i++) b->a.push_back(a[(size_t)i]); return V(K::Arr, b); }
inline V aconcat(const V& v, const V& w) { Arr* b = new Arr(); b->a = A(v)->a; for (auto& x : A(w)->a) b->a.push_back(x); return V(K::Arr, b); }
inline V splice(const V& v, int s, int n = 1 << 30) { auto& a = A(v)->a; int L = (int)a.size(); if (s < 0) s = std::max(0, L + s); s = std::min(s, L); n = std::max(0, std::min(n, L - s)); Arr* b = new Arr(); for (int i = 0; i < n; i++) b->a.push_back(a[(size_t)(s + i)]); a.erase(a.begin() + s, a.begin() + s + n); return V(K::Arr, b); }
inline double indexOf(const V& v, const V& x) { auto& a = A(v)->a; for (size_t i = 0; i < a.size(); i++) if (seq(a[i], x)) return (double)i; return -1; }
template <class F> inline V mapA(const V& v, F f) { Arr* b = new Arr(); V r(K::Arr, b); for (size_t i = 0; i < A(v)->a.size(); i++) b->a.push_back(V(f(V(A(v)->a[i]), (int)i))); return r; }
template <class F> inline V filterA(const V& v, F f) { Arr* b = new Arr(); V r(K::Arr, b); for (size_t i = 0; i < A(v)->a.size(); i++) { V x = A(v)->a[i]; if (tru(f(x, (int)i))) b->a.push_back(x); } return r; }
template <class F> inline void eachA(const V& v, F f) { for (size_t i = 0; i < A(v)->a.size(); i++) f(V(A(v)->a[i]), (int)i); }
template <class F> inline V sortA(const V& v, F f) { auto& a = A(v)->a; for (size_t i = 1; i < a.size(); i++) { V x = std::move(a[i]); size_t j = i; while (j > 0 && num(f(a[j - 1], x)) > 0) { a[j] = std::move(a[j - 1]); j--; } a[j] = std::move(x); } return v; }   // stable, like the browser's
template <class E, class F> inline V sortT(const V& v, F f) { TA<E>* a = T<E>(v); for (int i = 1; i < a->n; i++) { E x = a->d[i]; int j = i; while (j > 0 && num(f((double)a->d[j - 1], (double)x)) > 0) { a->d[j] = a->d[j - 1]; j--; } a->d[j] = x; } return v; }

inline V dget(const V& v, const char* k) { if (v.t == K::Dyn) { auto& m = ((Dyn*)v.p)->m; auto it = m.find(k); return it == m.end() ? V() : it->second; } if (v.t == K::Obj) return ((Obj*)v.p)->get(k); if (!std::strcmp(k, "length") && v.isRef()) return V(len(v)); return V(); }
template <class C> inline C* O(const V& v) { return (C*)v.p; }
}  // namespace jsr
