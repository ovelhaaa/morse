/**
 * E10 — Native C++20 Microbenchmark Harness (GeaStack K01..K20 vs Minimal Manual C++20 Reference).
 *
 * Measures median/p95 ns-per-sample, overhead ratio (GeaStack / Manual), numerical equivalence
 * (maxAbsErr), and heap allocations per kernel (via --wrap=malloc/operator new).
 */

#include "kernels_binding.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <new>
#include <string>
#include <vector>

// Allocation counter (only active during measured loops)
namespace {
std::atomic<bool> g_track{false};
std::atomic<uint64_t> g_allocs{0};
std::atomic<uint64_t> g_bytes{0};
thread_local bool g_in_hook = false;

inline void on_alloc(size_t n) {
  if (!g_track.load(std::memory_order_relaxed) || g_in_hook) return;
  g_in_hook = true;
  g_allocs.fetch_add(1, std::memory_order_relaxed);
  g_bytes.fetch_add(n, std::memory_order_relaxed);
  g_in_hook = false;
}
}  // namespace

extern "C" {
void* __real_malloc(size_t s);
void* __real_calloc(size_t a, size_t b);
void* __real_realloc(void* p, size_t s);
void __real_free(void* p);

void* __wrap_malloc(size_t s) { void* p = __real_malloc(s); on_alloc(s); return p; }
void* __wrap_calloc(size_t a, size_t b) { void* p = __real_calloc(a, b); on_alloc(a * b); return p; }
void* __wrap_realloc(void* p, size_t s) { void* q = __real_realloc(p, s); on_alloc(s); return q; }
void __wrap_free(void* p) { __real_free(p); }
}

void* operator new(size_t s) {
  void* p = __real_malloc(s == 0 ? 1 : s);
  if (!p) throw std::bad_alloc();
  on_alloc(s);
  return p;
}
void operator delete(void* p) noexcept { __real_free(p); }
void operator delete(void* p, size_t) noexcept { __real_free(p); }
void* operator new[](size_t s) { return ::operator new(s); }
void operator delete[](void* p) noexcept { __real_free(p); }
void operator delete[](void* p, size_t) noexcept { __real_free(p); }

namespace manual {

constexpr int N = 1024;
constexpr double PI = 3.14159265358979323846;
const double EXP_K = 4.5;
const double EXP_DENOM = 1.0 - std::exp(-EXP_K);

struct Smoother {
  double cur = 0.0;
  double tgt = 1.0;
  double coeff = 0.004158;
  __attribute__((noinline)) double step_method(double x) {
    double d = tgt - cur;
    cur += d * coeff;
    return x * cur;
  }
};

inline double step_free(Smoother& s, double x) {
  double d = s.tgt - s.cur;
  s.cur += d * s.coeff;
  return x * s.cur;
}

struct State {
  float inL[N];
  float inR[N];
  float outL[N];
  float outR[N];
  double f64[N];
  uint8_t mask[32];
  float delayBuf[N];
  Smoother smoother;
  double z1 = 0.0, z2 = 0.0;
  int delayPos = 0;
  double cursor = 0.0;
  int stepIdx = 0;

  State() {
    for (int i = 0; i < N; i++) {
      double t = static_cast<double>(i) / 48000.0;
      double vL = std::sin(2.0 * PI * 440.0 * t) * 0.6;
      double vR = std::cos(2.0 * PI * 330.0 * t) * 0.6;
      inL[i] = static_cast<float>(vL);
      inR[i] = static_cast<float>(vR);
      f64[i] = (static_cast<double>(i) + 0.5) / static_cast<double>(N);
      delayBuf[i] = static_cast<float>(vL * 0.5);
    }
    for (int i = 0; i < 32; i++) mask[i] = (i % 3 == 0) ? 0 : 1;
  }
};

State S;

double k01(int seed) {
  double gain = 0.75 + (seed & 7) * 0.01;
  double acc = 0.0;
  for (int i = 0; i < N; i++) {
    double y = static_cast<double>(S.inL[i]) * gain;
    S.outL[i] = static_cast<float>(y);
    acc += y;
  }
  return acc;
}
double k02(int seed) {
  double bias = (seed & 3) * 1e-4;
  double sum = 0.0;
  for (int i = 0; i < N; i++) {
    double x = S.f64[i] + bias;
    sum += x * x;
  }
  return sum;
}
double k03(int seed) {
  int off = seed & 31;
  double acc = 0.0;
  for (int i = 0; i < N; i++) {
    uint8_t m = S.mask[(i + off) & 31];
    acc += (m != 0) ? static_cast<double>(S.inL[i]) : 0.0;
  }
  return acc;
}
double k04(int seed) {
  S.smoother.cur = 0.1;
  S.smoother.tgt = 0.9 + (seed & 3) * 0.02;
  double acc = 0.0;
  for (int i = 0; i < N; i++) acc += S.smoother.step_method(static_cast<double>(S.inL[i]));
  return acc;
}
double k05(int seed) {
  S.smoother.cur = 0.1;
  S.smoother.tgt = 0.9 + (seed & 3) * 0.02;
  double acc = 0.0;
  for (int i = 0; i < N; i++) acc += step_free(S.smoother, static_cast<double>(S.inL[i]));
  return acc;
}
double k06(int seed) {
  double cur = 0.1;
  double tgt = 0.9 + (seed & 3) * 0.02;
  double coeff = S.smoother.coeff;
  double acc = 0.0;
  for (int i = 0; i < N; i++) {
    cur += (tgt - cur) * coeff;
    acc += static_cast<double>(S.inL[i]) * cur;
  }
  S.smoother.cur = cur;
  return acc;
}
double k07(int seed) {
  S.smoother.cur = 0.1;
  S.smoother.tgt = 0.9 + (seed & 3) * 0.02;
  double acc = 0.0;
  for (int i = 0; i < N; i++) {
    S.smoother.cur += (S.smoother.tgt - S.smoother.cur) * S.smoother.coeff;
    acc += static_cast<double>(S.inL[i]) * S.smoother.cur;
  }
  return acc;
}
double k08(int seed) {
  const double b0 = 0.06745527, b1 = 0.13491055, b2 = 0.06745527;
  const double a1 = -1.1429805, a2 = 0.4128016;
  double z1 = (seed & 1) * 1e-5, z2 = 0.0, acc = 0.0;
  for (int i = 0; i < N; i++) {
    double x = static_cast<double>(S.inL[i]);
    double y = b0 * x + z1;
    z1 = b1 * x - a1 * y + z2;
    z2 = b2 * x - a2 * y;
    S.outL[i] = static_cast<float>(y);
    acc += y;
  }
  S.z1 = z1; S.z2 = z2;
  return acc;
}
double k09(int seed) {
  int mask = N - 1;
  int w = seed & mask;
  double acc = 0.0;
  for (int i = 0; i < N; i++) {
    int r = (w - 257) & mask;
    double y = static_cast<double>(S.inL[i]) * 0.7 + static_cast<double>(S.delayBuf[r]) * 0.3;
    S.delayBuf[w] = static_cast<float>(y);
    S.outL[i] = static_cast<float>(y);
    w = (w + 1) & mask;
    acc += y;
  }
  S.delayPos = w;
  return acc;
}
double k10(int seed) {
  const double depth = 0.85, mix = 0.9, outGain = 1.05, act = 1.0;
  const double envBase = 0.4 + (seed & 3) * 0.05;
  double acc = 0.0;
  for (int i = 0; i < N; i++) {
    double rawL = static_cast<double>(S.inL[i]);
    double rawR = static_cast<double>(S.inR[i]);
    double envL = envBase + (i & 15) * 0.02;
    double envR = 1.0 - envL;
    double egL = 1.0 - depth + depth * envL;
    double egR = 1.0 - depth + depth * envR;
    double pL = ((1.0 - mix) * rawL + mix * (rawL * egL)) * outGain;
    double pR = ((1.0 - mix) * rawR + mix * (rawR * egR)) * outGain;
    double fL = (1.0 - act) * rawL + act * pL;
    double fR = (1.0 - act) * rawR + act * pR;
    S.outL[i] = static_cast<float>(fL);
    S.outR[i] = static_cast<float>(fR);
    acc += fL + fR;
  }
  return acc;
}
double k11(int seed) {
  double shift = (seed & 3) * 0.01, acc = 0.0;
  for (int i = 0; i < N; i++) {
    double x = S.f64[i] * 0.95 + shift;
    acc += 0.5 * (1.0 - std::cos(PI * x));
  }
  return acc;
}
double k12(int seed) {
  double shift = (seed & 3) * 0.01, acc = 0.0;
  for (int i = 0; i < N; i++) {
    double x = S.f64[i] * 0.95 + shift;
    acc += (1.0 - std::exp(-EXP_K * x)) / EXP_DENOM;
  }
  return acc;
}
double k13(int seed) {
  double shift = (seed & 3) * 0.01, acc = 0.0;
  for (int i = 0; i < N; i++) {
    double x = S.f64[i] * 0.95 + shift;
    double u = 1.0 - x;
    double sm = u * u * (3.0 - 2.0 * u);
    acc += std::pow(sm, 1.45);
  }
  return acc;
}
double k14(int seed) {
  double shift = (seed & 3) * 0.01, acc = 0.0;
  for (int i = 0; i < N; i++) {
    double t = S.f64[i] * 0.95 + shift;
    acc += t * t * (3.0 - 2.0 * t);
  }
  return acc;
}
double k15(int seed) {
  double cursor = (seed & 15) * 10.0;
  int step = 0;
  const double stepDur = 317.3333333333333;
  double acc = 0.0;
  for (int i = 0; i < N; i++) {
    acc += cursor / 48000.0;
    cursor += 1.0;
    if (cursor >= stepDur) {
      cursor -= stepDur;
      step += 1;
      if (step >= 16) step = 0;
    }
  }
  S.cursor = cursor; S.stepIdx = step;
  return acc + step;
}
double k16(int seed) {
  double scale = 1.0 + (seed & 1) * 0.01, acc = 0.0;
  for (int i = 0; i < N; i++) {
    double v = static_cast<double>(S.inL[i]) * scale;
    double safe = std::isfinite(v) ? v : 0.0;
    S.outL[i] = static_cast<float>(safe);
    acc += safe;
  }
  return acc;
}
double k17(int seed) {
  double pL = (seed & 1) * 0.001, pR = 0.0, sL = 0.0, sR = 0.0;
  for (int i = 0; i < N; i++) {
    double vL = static_cast<double>(S.inL[i]);
    double vR = static_cast<double>(S.inR[i]);
    double aL = vL < 0 ? -vL : vL;
    double aR = vR < 0 ? -vR : vR;
    if (aL > pL) pL = aL;
    if (aR > pR) pR = aR;
    sL += vL * vL;
    sR += vR * vR;
  }
  return pL + pR + sL + sR;
}
double k18(int seed) {
  static constexpr double vals[4] = {0.25, 0.5, 0.75, 1.0};
  double v = vals[seed & 3];
  double acc = 0.0;
  for (int i = 0; i < N; i++) acc += v;
  return acc;
}
double k19(int seed) {
  int mode = seed & 3;
  double acc = 0.0;
  for (int i = 0; i < N; i++) {
    int m = (mode + i) & 3;
    acc += (m == 0) ? 0.25 : (m == 1) ? 0.5 : (m == 2) ? 0.75 : 1.0;
  }
  return acc;
}
double k20(int seed) {
  double bias = (seed & 3) * 0.001, acc = 0.0;
  for (int i = 0; i < N; i++) {
    acc += static_cast<double>(static_cast<float>(S.f64[i] + bias));
  }
  return acc;
}

}  // namespace manual

template <typename FnG, typename FnM>
void bench_kernel(
  const char* id,
  const char* name,
  FnG&& fn_g,
  FnM&& fn_m,
  bool first_entry
) {
  using Clock = std::chrono::steady_clock;
  constexpr int WARM = 30;
  constexpr int ITERS = 400;
  volatile double sink = 0.0;

  // Check numerical equivalence across 4 varied seeds
  double max_err = 0.0;
  for (int s = 0; s < 4; s++) {
    double vg = fn_g(s);
    double vm = fn_m(s);
    double e = std::fabs(vg - vm);
    if (e > max_err) max_err = e;
  }

  // Warmup + measure GeaStack (tracking allocations during measured iterations)
  for (int i = 0; i < WARM; i++) sink = sink + fn_g(i);
  std::vector<double> g_us;
  g_us.reserve(ITERS);
  g_allocs.store(0, std::memory_order_relaxed);
  g_bytes.store(0, std::memory_order_relaxed);
  g_track.store(true, std::memory_order_seq_cst);
  for (int i = 0; i < ITERS; i++) {
    auto t0 = Clock::now();
    sink = sink + fn_g(i);
    auto t1 = Clock::now();
    g_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
  }
  g_track.store(false, std::memory_order_seq_cst);
  uint64_t g_alloc_cnt = g_allocs.load(std::memory_order_relaxed);
  uint64_t g_alloc_bytes = g_bytes.load(std::memory_order_relaxed);

  // Warmup + measure Manual C++20
  for (int i = 0; i < WARM; i++) sink = sink + fn_m(i);
  std::vector<double> m_us;
  m_us.reserve(ITERS);
  for (int i = 0; i < ITERS; i++) {
    auto t0 = Clock::now();
    sink = sink + fn_m(i);
    auto t1 = Clock::now();
    m_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
  }

  std::sort(g_us.begin(), g_us.end());
  std::sort(m_us.begin(), m_us.end());
  double g_med = g_us[ITERS / 2];
  double g_p95 = g_us[(ITERS * 95) / 100];
  double m_med = m_us[ITERS / 2];
  double m_p95 = m_us[(ITERS * 95) / 100];
  double g_ns = (g_med * 1000.0) / 1024.0;
  double m_ns = (m_med * 1000.0) / 1024.0;
  double ratio = m_med > 0.0 ? (g_med / m_med) : 0.0;

  if (!first_entry) std::printf(",\n");
  std::printf(
    "    {\"id\":\"%s\",\"name\":\"%s\",\"samples\":1024,\"iters\":%d,"
    "\"geaMedianUs\":%.4f,\"geaP95Us\":%.4f,\"geaNsPerSample\":%.3f,"
    "\"manualMedianUs\":%.4f,\"manualP95Us\":%.4f,\"manualNsPerSample\":%.3f,"
    "\"ratioGeaOverManual\":%.2f,\"maxAbsErr\":%.3e,"
    "\"geaAllocsInMeasured\":%llu,\"geaAllocBytesInMeasured\":%llu}",
    id, name, ITERS,
    g_med, g_p95, g_ns,
    m_med, m_p95, m_ns,
    ratio, max_err,
    static_cast<unsigned long long>(g_alloc_cnt),
    static_cast<unsigned long long>(g_alloc_bytes)
  );
  (void)sink;
}

int main() {
  __gea_top_level();
  auto* a = MICROBENCH_API_GLOBAL.get();
  if (!a) return 1;

  auto call = [](const auto& fn, int seed) -> double {
    return fn.invoke(fn.environment, static_cast<double>(seed));
  };

  std::printf("{\n  \"kernelCount\": 20,\n  \"samplesPerCall\": 1024,\n  \"kernels\": [\n");
  bench_kernel("K01", "Float32Array linear gain scaling", [&](int s){ return call(a->k01, s); }, manual::k01, true);
  bench_kernel("K02", "Float64Array energy dot product", [&](int s){ return call(a->k02, s); }, manual::k02, false);
  bench_kernel("K03", "Uint8Array step-gate mask lookup", [&](int s){ return call(a->k03, s); }, manual::k03, false);
  bench_kernel("K04", "Class method call per sample (nativeClassMethodValue)", [&](int s){ return call(a->k04, s); }, manual::k04, false);
  bench_kernel("K05", "Free-function call per sample (direct static call)", [&](int s){ return call(a->k05, s); }, manual::k05, false);
  bench_kernel("K06", "Hoisted scalar one-pole smoother loop", [&](int s){ return call(a->k06, s); }, manual::k06, false);
  bench_kernel("K07", "Unhoisted object-field smoother loop", [&](int s){ return call(a->k07, s); }, manual::k07, false);
  bench_kernel("K08", "Biquad IIR filter (DF-II Transposed)", [&](int s){ return call(a->k08, s); }, manual::k08, false);
  bench_kernel("K09", "Circular delay ring buffer (bitmask)", [&](int s){ return call(a->k09, s); }, manual::k09, false);
  bench_kernel("K10", "Stereo wet/dry/depth/active mix kernel", [&](int s){ return call(a->k10, s); }, manual::k10, false);
  bench_kernel("K11", "Math.cos raised-cosine curve", [&](int s){ return call(a->k11, s); }, manual::k11, false);
  bench_kernel("K12", "Math.exp exponential curve", [&](int s){ return call(a->k12, s); }, manual::k12, false);
  bench_kernel("K13", "Math.pow optical curve", [&](int s){ return call(a->k13, s); }, manual::k13, false);
  bench_kernel("K14", "Cubic smoothstep polynomial", [&](int s){ return call(a->k14, s); }, manual::k14, false);
  bench_kernel("K15", "Sample-accurate clock accumulator + wrap", [&](int s){ return call(a->k15, s); }, manual::k15, false);
  bench_kernel("K16", "Number.isFinite input sanitization", [&](int s){ return call(a->k16, s); }, manual::k16, false);
  bench_kernel("K17", "4-channel Peak + RMS metering pass", [&](int s){ return call(a->k17, s); }, manual::k17, false);
  bench_kernel("K18", "Dynamic string-keyed Record lookup", [&](int s){ return call(a->k18, s); }, manual::k18, false);
  bench_kernel("K19", "Numeric enum/branch dispatch", [&](int s){ return call(a->k19, s); }, manual::k19, false);
  bench_kernel("K20", "Math.fround float32 rounding boundary", [&](int s){ return call(a->k20, s); }, manual::k20, false);
  std::printf("\n  ]\n}\n");
  return 0;
}
