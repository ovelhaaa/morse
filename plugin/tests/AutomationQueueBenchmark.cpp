#include "MorseAutomation.h"
#include "MorseParameterIds.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#ifndef MORSE_ALLOC_NO_WRAP
extern "C" {
void* __real_malloc(size_t size);
void* __real_calloc(size_t nmemb, size_t size);
void* __real_realloc(void* ptr, size_t size);
void __real_free(void* ptr);
}
static std::atomic<bool> gTrack{false};
static std::atomic<uint64_t> gAllocs{0};
static std::atomic<uint64_t> gDeallocs{0};
extern "C" {
void* __wrap_malloc(size_t s) {
  if (gTrack.load(std::memory_order_relaxed)) gAllocs.fetch_add(1, std::memory_order_relaxed);
  return __real_malloc(s);
}
void* __wrap_calloc(size_t n, size_t s) {
  if (gTrack.load(std::memory_order_relaxed)) gAllocs.fetch_add(1, std::memory_order_relaxed);
  return __real_calloc(n, s);
}
void* __wrap_realloc(void* p, size_t s) {
  if (gTrack.load(std::memory_order_relaxed)) gAllocs.fetch_add(1, std::memory_order_relaxed);
  return __real_realloc(p, s);
}
void __wrap_free(void* p) {
  if (p && gTrack.load(std::memory_order_relaxed)) gDeallocs.fetch_add(1, std::memory_order_relaxed);
  __real_free(p);
}
}
#else
static std::atomic<bool> gTrack{false};
static std::atomic<uint64_t> gAllocs{0};
static std::atomic<uint64_t> gDeallocs{0};
#endif

using namespace morse_plugin;

struct BenchStats {
  std::string name;
  int32_t eventCount = 0;
  int32_t blockFrames = 128;
  double medianUs = 0.0;
  double p95Us = 0.0;
  double p99Us = 0.0;
  double maxUs = 0.0;
  uint64_t allocs = 0;
  uint64_t deallocs = 0;
  int32_t finalQueueCount = 0;
  uint32_t coalesced = 0;
  uint32_t overflow = 0;
};

static double percentile(const std::vector<double>& sorted, double pct) {
  if (sorted.empty()) return 0.0;
  const double idx = (pct / 100.0) * static_cast<double>(sorted.size() - 1);
  const size_t lo = static_cast<size_t>(idx);
  const size_t hi = std::min(sorted.size() - 1, lo + 1);
  const double frac = idx - static_cast<double>(lo);
  return sorted[lo] * (1.0 - frac) + sorted[hi] * frac;
}

enum class PatternKind {
  DistributedMultiParam,
  SameFrameBurst,
  RealisticRamps,
  MixedDiscreteContinuous,
};

struct InputEvent {
  int32_t offset;
  uint32_t paramId;
  double value;
};

static std::vector<InputEvent> buildWorkload(int32_t eventCount, int32_t blockFrames, PatternKind kind) {
  std::vector<InputEvent> evs;
  evs.reserve(static_cast<size_t>(eventCount));

  // Exclude kParamFactoryPreset (118) for standard multi-param sweeps
  static constexpr uint32_t kContinuousParams[] = {
    kParamBpm, kParamGate, kParamAttack, kParamRelease,
    kParamDepth, kParamSwing, kParamMix, kParamOutput, kParamStereoOffset
  };
  static constexpr int32_t kNumCont = static_cast<int32_t>(sizeof(kContinuousParams) / sizeof(kContinuousParams[0]));
  static constexpr uint32_t kDiscreteParams[] = {
    kParamBypass, kParamSync, kParamDivision, kParamSteps,
    kParamShape, kParamStereoMode, kParamPattern, kParamChain, kParamQuantize
  };
  static constexpr int32_t kNumDisc = static_cast<int32_t>(sizeof(kDiscreteParams) / sizeof(kDiscreteParams[0]));

  for (int32_t i = 0; i < eventCount; ++i) {
    InputEvent e{};
    const double frac = eventCount > 1 ? static_cast<double>(i) / static_cast<double>(eventCount - 1) : 0.5;
    if (kind == PatternKind::DistributedMultiParam) {
      // Spread across all 18 non-preset params & all frames (matches 19*128 = 2432 worst-case!)
      const int32_t pIdx = i % (kNumPluginParameters - 1);
      e.paramId = paramIndexToId(pIdx);
      e.offset = (i / (kNumPluginParameters - 1)) % blockFrames;
      e.value = frac;
    } else if (kind == PatternKind::SameFrameBurst) {
      const int32_t pIdx = i % (kNumPluginParameters - 1);
      e.paramId = paramIndexToId(pIdx);
      e.offset = blockFrames / 2;
      e.value = frac;
    } else if (kind == PatternKind::RealisticRamps) {
      // 4 simultaneous continuous LFO/ramp lanes across the block
      static constexpr uint32_t kRampParams[4] = { kParamDepth, kParamGate, kParamMix, kParamAttack };
      e.paramId = kRampParams[i & 3];
      e.offset = ((i >> 2) * blockFrames) / std::max(1, (eventCount + 3) >> 2);
      if (e.offset >= blockFrames) e.offset = blockFrames - 1;
      e.value = 0.1 + 0.8 * frac;
    } else {
      // Mixed: 85% continuous ramps + 15% discrete transitions
      if ((i % 7) == 0) {
        e.paramId = kDiscreteParams[(i / 7) % kNumDisc];
      } else {
        e.paramId = kContinuousParams[i % kNumCont];
      }
      e.offset = (i * 37) % blockFrames; // out-of-order host delivery
      e.value = frac;
    }
    evs.push_back(e);
  }
  return evs;
}

static BenchStats runScenario(
    const std::string& name,
    int32_t eventCount,
    int32_t blockFrames,
    PatternKind kind,
    int32_t iterations) {
  BenchStats st{};
  st.name = name;
  st.eventCount = eventCount;
  st.blockFrames = blockFrames;

  const auto workload = buildWorkload(eventCount, blockFrames, kind);
  SampleAccurateAutomationQueue q;

  // Warmup
  for (int w = 0; w < 20; ++w) {
    q.clear();
    for (const auto& e : workload) {
      q.pushNormalized(e.offset, e.paramId, e.value, blockFrames);
    }
    q.sortBySampleOffset();
  }

  std::vector<double> samplesUs;
  samplesUs.reserve(static_cast<size_t>(iterations));
  volatile double sink = 0.0;

  gAllocs.store(0, std::memory_order_seq_cst);
  gDeallocs.store(0, std::memory_order_seq_cst);
  gTrack.store(true, std::memory_order_seq_cst);

  for (int it = 0; it < iterations; ++it) {
    const auto t0 = std::chrono::steady_clock::now();
    q.clear();
    for (const auto& e : workload) {
      q.pushNormalized(e.offset, e.paramId, e.value, blockFrames);
    }
    q.sortBySampleOffset();
    const auto t1 = std::chrono::steady_clock::now();
    if (q.count() > 0) sink = sink + q.at(q.count() - 1).value;
    const double us = std::chrono::duration<double, std::micro>(t1 - t0).count();
    samplesUs.push_back(us);
  }

  gTrack.store(false, std::memory_order_seq_cst);
  (void)sink;

  st.allocs = gAllocs.load(std::memory_order_seq_cst);
  st.deallocs = gDeallocs.load(std::memory_order_seq_cst);
  st.finalQueueCount = q.count();
  st.coalesced = q.coalescedCount();
  st.overflow = q.overflowCount();

  std::sort(samplesUs.begin(), samplesUs.end());
  st.medianUs = percentile(samplesUs, 50.0);
  st.p95Us = percentile(samplesUs, 95.0);
  st.p99Us = percentile(samplesUs, 99.0);
  st.maxUs = samplesUs.empty() ? 0.0 : samplesUs.back();
  return st;
}

int main(int argc, char** argv) {
  const char* tag = "baseline";
  int32_t iters = 300;
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--tag") == 0 && i + 1 < argc) tag = argv[++i];
    else if (std::strcmp(argv[i], "--iters") == 0 && i + 1 < argc) iters = std::atoi(argv[++i]);
  }

  std::printf("=== MORSE SampleAccurateAutomationQueue Microbenchmark [%s] ===\n", tag);
  std::printf("sizeof(SampleAccurateAutomationQueue) = %zu bytes | kMaxBlockEvents = %d | iters = %d\n\n",
              sizeof(SampleAccurateAutomationQueue),
              SampleAccurateAutomationQueue::kMaxBlockEvents,
              iters);

  std::vector<BenchStats> results;

  // 1. Primary scaling sweep at 128 frames (distributed multi-param)
  const int32_t counts[] = { 0, 16, 64, 128, 256, 512, 1024, 2432 };
  for (int32_t c : counts) {
    results.push_back(runScenario(
        "dist_128f_" + std::to_string(c) + "ev",
        c, 128, PatternKind::DistributedMultiParam, iters));
  }

  // 2. Block-size matrix (32, 64, 128, 256, 512 frames) with 256 & 1024 events
  const int32_t blockSizes[] = { 32, 64, 128, 256, 512 };
  for (int32_t bs : blockSizes) {
    results.push_back(runScenario(
        "dist_" + std::to_string(bs) + "f_512ev",
        512, bs, PatternKind::DistributedMultiParam, iters));
  }

  // 3. Same-frame bursts, realistic continuous ramps, and mixed discrete+continuous
  results.push_back(runScenario("sameframe_128f_512ev", 512, 128, PatternKind::SameFrameBurst, iters));
  results.push_back(runScenario("sameframe_128f_2432ev", 2432, 128, PatternKind::SameFrameBurst, iters));
  results.push_back(runScenario("ramps_128f_128ev", 128, 128, PatternKind::RealisticRamps, iters));
  results.push_back(runScenario("ramps_128f_512ev", 512, 128, PatternKind::RealisticRamps, iters));
  results.push_back(runScenario("mixed_128f_256ev", 256, 128, PatternKind::MixedDiscreteContinuous, iters));
  results.push_back(runScenario("mixed_128f_1024ev", 1024, 128, PatternKind::MixedDiscreteContinuous, iters));
  results.push_back(runScenario("mixed_128f_2432ev", 2432, 128, PatternKind::MixedDiscreteContinuous, iters));

  std::printf("%-26s | %5s | %4s | %9s | %9s | %9s | %9s | %5s | %5s | %6s | %5s\n",
              "Scenario", "Evts", "Frm", "Med(us)", "p95(us)", "p99(us)", "Max(us)", "QOut", "Coal", "Ovfl", "Alloc");
  std::printf("---------------------------+-------+------+-----------+-----------+-----------+-----------+-------+-------+--------+------\n");
  for (const auto& s : results) {
    std::printf("%-26s | %5d | %4d | %9.3f | %9.3f | %9.3f | %9.3f | %5d | %5u | %6u | %5llu\n",
                s.name.c_str(), s.eventCount, s.blockFrames,
                s.medianUs, s.p95Us, s.p99Us, s.maxUs,
                s.finalQueueCount, s.coalesced, s.overflow,
                static_cast<unsigned long long>(s.allocs + s.deallocs));
  }
  return 0;
}
