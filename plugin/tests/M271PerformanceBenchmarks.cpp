/**
 * MORSE M2.7.1 Performance & Real-Time Predictability Benchmark Suite
 * Measures Scenarios A-G at 48 kHz / 128 frames (2666.67 us block budget):
 *   A: Audio DSP only (editor closed, steady playback)
 *   B: Audio DSP + editor open (idle, 30 FPS telemetry polling)
 *   C: Audio DSP + editor open + continuous knob drag & step edits routed to SAME engine
 *   D: Audio DSP + dense sample-accurate automation (64 events/block)
 *   E: Audio DSP + Host Sync + mid-block Division/Swing/Steps changes
 *   F: 4 concurrent instances (4 RT threads + shared GUI thread)
 *   G: 8 concurrent instances (8 RT threads + shared GUI thread)
 *
 * Outputs exact p50, p95, p99, p99.9, max, mean us/block, ns/frame, % audio budget,
 * RT alloc count, UI renderFrame percentiles, and instance/editor footprint to JSON.
 */

#include "MorseParameterDefinitions.h"
#include "MorsePluginEngine.h"
#include "morse_ui_bridge.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#ifdef MORSE_M27_WRAP_MALLOC
extern "C" {
void* __real_malloc(size_t size);
void* __real_calloc(size_t nmemb, size_t size);
void* __real_realloc(void* ptr, size_t size);
void __real_free(void* ptr);
}

static thread_local bool t_traceAllocs = false;
static thread_local uint64_t t_allocCalls = 0;
static thread_local uint64_t t_allocBytes = 0;

extern "C" {
void* __wrap_malloc(size_t size) {
  if (t_traceAllocs) {
    ++t_allocCalls;
    t_allocBytes += size;
  }
  return __real_malloc(size);
}
void* __wrap_calloc(size_t nmemb, size_t size) {
  if (t_traceAllocs) {
    ++t_allocCalls;
    t_allocBytes += nmemb * size;
  }
  return __real_calloc(nmemb, size);
}
void* __wrap_realloc(void* ptr, size_t size) {
  if (t_traceAllocs) {
    ++t_allocCalls;
    t_allocBytes += size;
  }
  return __real_realloc(ptr, size);
}
void __wrap_free(void* ptr) {
  __real_free(ptr);
}
}
#else
static thread_local bool t_traceAllocs = false;
static thread_local uint64_t t_allocCalls = 0;
static thread_local uint64_t t_allocBytes = 0;
#endif

namespace {

using Clock = std::chrono::steady_clock;

constexpr double kSampleRate = 48000.0;
constexpr int32_t kBlockSize = 128;
constexpr double kBudgetUs = (static_cast<double>(kBlockSize) / kSampleRate) * 1e6; // 2666.6667 us

struct LatencyStats {
  std::string id;
  std::string label;
  int instances = 1;
  uint64_t samples = 0;
  double meanUs = 0.0;
  double p50Us = 0.0;
  double p95Us = 0.0;
  double p99Us = 0.0;
  double p999Us = 0.0;
  double maxUs = 0.0;
  double meanNsPerFrame = 0.0;
  double p99NsPerFrame = 0.0;
  double meanBudgetPct = 0.0;
  double p99BudgetPct = 0.0;
  double maxBudgetPct = 0.0;
  uint64_t rtAllocs = 0;
};

double percentileNsToUs(const std::vector<uint64_t>& sortedNs, double pct) {
  if (sortedNs.empty()) return 0.0;
  const double pos = (pct / 100.0) * static_cast<double>(sortedNs.size() - 1);
  const size_t lo = static_cast<size_t>(std::floor(pos));
  const size_t hi = std::min(sortedNs.size() - 1, lo + 1);
  const double frac = pos - static_cast<double>(lo);
  const double ns = static_cast<double>(sortedNs[lo]) * (1.0 - frac) +
                    static_cast<double>(sortedNs[hi]) * frac;
  return ns / 1000.0;
}

LatencyStats summarize(
    const char* id,
    const char* label,
    int instances,
    std::vector<uint64_t>& latenciesNs,
    uint64_t rtAllocs) {
  LatencyStats st{};
  st.id = id;
  st.label = label;
  st.instances = instances;
  st.samples = static_cast<uint64_t>(latenciesNs.size());
  st.rtAllocs = rtAllocs;
  if (latenciesNs.empty()) return st;

  double sumNs = 0.0;
  for (uint64_t v : latenciesNs) sumNs += static_cast<double>(v);
  std::sort(latenciesNs.begin(), latenciesNs.end());

  st.meanUs = (sumNs / static_cast<double>(latenciesNs.size())) / 1000.0;
  st.p50Us = percentileNsToUs(latenciesNs, 50.0);
  st.p95Us = percentileNsToUs(latenciesNs, 95.0);
  st.p99Us = percentileNsToUs(latenciesNs, 99.0);
  st.p999Us = percentileNsToUs(latenciesNs, 99.9);
  st.maxUs = static_cast<double>(latenciesNs.back()) / 1000.0;
  st.meanNsPerFrame = (st.meanUs * 1000.0) / static_cast<double>(kBlockSize);
  st.p99NsPerFrame = (st.p99Us * 1000.0) / static_cast<double>(kBlockSize);
  st.meanBudgetPct = (st.meanUs / kBudgetUs) * 100.0;
  st.p99BudgetPct = (st.p99Us / kBudgetUs) * 100.0;
  st.maxBudgetPct = (st.maxUs / kBudgetUs) * 100.0;
  return st;
}

void syncEngineToUi(const morse_plugin::MorsePluginEngine& eng, morse_exp_ui::MorseMiniUiInstance& ui) {
  for (int32_t i = 0; i < morse_plugin::kNumPluginParameters; ++i) {
    const uint32_t id = morse_plugin::paramIndexToId(i);
    ui.setHostParameter(static_cast<int32_t>(id), eng.getParameterNormalized(id));
  }
  const auto& st = eng.hostState();
  for (int32_t s = 0; s < morse_plugin::kMorseMaxSteps; ++s) {
    ui.syncStep(0, 0, s, st.bankAL[s].enabled, st.bankAL[s].tieToNext, st.bankAL[s].ratchet,
                st.bankAL[s].level, st.bankAL[s].gateOverride);
    ui.syncStep(0, 1, s, st.bankAR[s].enabled, st.bankAR[s].tieToNext, st.bankAR[s].ratchet,
                st.bankAR[s].level, st.bankAR[s].gateOverride);
  }
}

void routeUiToEngine(morse_exp_ui::MorseMiniUiInstance& ui, morse_plugin::MorsePluginEngine& eng) {
  morse_exp_ui::UiEvent evs[morse_exp_ui::kMaxUiEvents]{};
  const int32_t n = ui.drainEvents(evs, morse_exp_ui::kMaxUiEvents);
  for (int32_t i = 0; i < n; ++i) {
    const auto& ev = evs[i];
    if (ev.type == morse_exp_ui::kUiEventChangeParam ||
        ev.type == morse_exp_ui::kUiEventSetParamInstant ||
        ev.type == morse_exp_ui::kUiEventSelectPreset) {
      const uint32_t pid =
          (ev.type == morse_exp_ui::kUiEventSelectPreset)
              ? morse_plugin::kParamFactoryPreset
              : static_cast<uint32_t>(ev.idA);
      eng.setParameterNormalizedFromUi(pid, ev.valA);
    } else if (ev.type == morse_exp_ui::kUiEventSelectBank) {
      eng.setParameterPlainFromUi(morse_plugin::kParamPattern, ev.idA != 0 ? 1.0 : 0.0);
    } else if (ev.type == morse_exp_ui::kUiEventStepEdit) {
      constexpr int32_t kMaxBatch = 16;
      morse_plugin::MorsePluginEngine::MorseStepBatchItem items[kMaxBatch]{};
      int32_t batchCount = 0;
      int32_t j = i;
      while (j < n && evs[j].type == morse_exp_ui::kUiEventStepEdit &&
             batchCount + 2 <= kMaxBatch) {
        const auto& se = evs[j];
        morse_plugin::MorseStepData step{};
        step.enabled = static_cast<uint8_t>((se.idC >> 6) & 1);
        step.tieToNext = static_cast<uint8_t>((se.idC >> 7) & 1);
        step.ratchet = static_cast<uint8_t>((se.idC >> 8) & 7);
        if (step.ratchet < 1) step.ratchet = 1;
        step.level = static_cast<float>(se.valA);
        step.gateOverride = static_cast<float>(se.valB);
        const int32_t stepIdx = se.idC & 63;
        if (se.idB == 2) {
          items[batchCount++] = {se.idA, 0, stepIdx, step};
          items[batchCount++] = {se.idA, 1, stepIdx, step};
        } else {
          items[batchCount++] = {se.idA, se.idB, stepIdx, step};
        }
        ++j;
      }
      eng.setStepsBatchFromUi(items, batchCount);
      i = j - 1;
    }
  }
}

void fillTestSignal(std::vector<float>& inL, std::vector<float>& inR) {
  for (int i = 0; i < kBlockSize; ++i) {
    inL[i] = static_cast<float>(0.5 * std::sin(2.0 * 3.141592653589793 * 220.0 * i / kSampleRate));
    inR[i] = static_cast<float>(0.5 * std::cos(2.0 * 3.141592653589793 * 330.0 * i / kSampleRate));
  }
}

LatencyStats benchScenarioA(int blocks) {
  morse_plugin::MorsePluginEngine eng;
  eng.prepare(kSampleRate, kBlockSize);
  eng.setParameterPlainFromUi(morse_plugin::kParamSync, 0.0);
  std::vector<float> inL(kBlockSize), inR(kBlockSize), outL(kBlockSize), outR(kBlockSize);
  fillTestSignal(inL, inR);
  morse_plugin::MorseHostContext ctx{};

  // Warmup
  for (int i = 0; i < 64; ++i) {
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), kBlockSize, ctx, nullptr);
  }

  std::vector<uint64_t> lats;
  lats.reserve(static_cast<size_t>(blocks));
  t_allocCalls = 0;
  t_traceAllocs = true;
  for (int i = 0; i < blocks; ++i) {
    const auto t0 = Clock::now();
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), kBlockSize, ctx, nullptr);
    const auto t1 = Clock::now();
    lats.push_back(static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count()));
  }
  t_traceAllocs = false;
  return summarize("A", "DSP only (editor closed)", 1, lats, t_allocCalls);
}

LatencyStats benchScenarioBorC(int blocks, bool activeEdits, LatencyStats& uiRenderStatsOut) {
  morse_plugin::MorsePluginEngine eng;
  eng.prepare(kSampleRate, kBlockSize);
  eng.setParameterPlainFromUi(morse_plugin::kParamSync, 0.0);
  std::vector<float> inL(kBlockSize), inR(kBlockSize), outL(kBlockSize), outR(kBlockSize);
  fillTestSignal(inL, inR);
  morse_plugin::MorseHostContext ctx{};

  for (int i = 0; i < 64; ++i) {
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), kBlockSize, ctx, nullptr);
  }

  std::atomic<bool> stop{false};
  std::vector<uint64_t> uiFrameLats;
  uiFrameLats.reserve(2000);

  std::thread uiThread([&]() {
    morse_exp_ui::MorseMiniUiInstance ui;
    syncEngineToUi(eng, ui);
    auto snap = std::make_unique<morse_exp_ui::CommandSnapshot>();
    int iter = 0;
    while (!stop.load(std::memory_order_acquire)) {
      morse_plugin::MorsePluginTelemetry tel{};
      if (eng.readTelemetry(tel)) {
        ui.updateTelemetry(tel.stepIndex, tel.stepPhase, tel.cycleProgress,
                           tel.playingBank, tel.pendingBank, false, true, 120.0, 0.5, 0.5);
      }
      if (activeEdits) {
        if (iter % 2 == 0) {
          ui.pointerDown(338.0, 160.0, 0);
          ui.pointerMove(338.0, 160.0 + ((iter % 40) - 20), 0);
          ui.pointerUp();
        } else {
          ui.pointerDown(90.0, 474.0, 0); // Tie bridge 0->1
          ui.pointerUp();
        }
        routeUiToEngine(ui, eng);
      }
      const auto f0 = Clock::now();
      ui.renderFrame(*snap);
      const auto f1 = Clock::now();
      uiFrameLats.push_back(static_cast<uint64_t>(
          std::chrono::duration_cast<std::chrono::nanoseconds>(f1 - f0).count()));
      ++iter;
      if (!activeEdits) {
        std::this_thread::sleep_for(std::chrono::microseconds(1000));
      }
    }
  });

  std::vector<uint64_t> lats;
  lats.reserve(static_cast<size_t>(blocks));
  t_allocCalls = 0;
  t_traceAllocs = true;
  for (int i = 0; i < blocks; ++i) {
    const auto t0 = Clock::now();
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), kBlockSize, ctx, nullptr);
    const auto t1 = Clock::now();
    lats.push_back(static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count()));
  }
  t_traceAllocs = false;
  const uint64_t allocs = t_allocCalls;

  stop.store(true, std::memory_order_release);
  uiThread.join();

  uiRenderStatsOut = summarize(activeEdits ? "UI_C" : "UI_B",
                               activeEdits ? "UI renderFrame (active drag/edit)" : "UI renderFrame (idle 30fps)",
                               1, uiFrameLats, 0);
  return summarize(activeEdits ? "C" : "B",
                   activeEdits ? "DSP + Editor open + live knob/step edits"
                               : "DSP + Editor open (idle telemetry)",
                   1, lats, allocs);
}

LatencyStats benchScenarioD(int blocks) {
  morse_plugin::MorsePluginEngine eng;
  eng.prepare(kSampleRate, kBlockSize);
  eng.setParameterPlainFromUi(morse_plugin::kParamSync, 0.0);
  std::vector<float> inL(kBlockSize), inR(kBlockSize), outL(kBlockSize), outR(kBlockSize);
  fillTestSignal(inL, inR);
  morse_plugin::MorseHostContext ctx{};
  morse_plugin::SampleAccurateAutomationQueue q;

  for (int i = 0; i < 64; ++i) {
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), kBlockSize, ctx, nullptr);
  }

  std::vector<uint64_t> lats;
  lats.reserve(static_cast<size_t>(blocks));
  t_allocCalls = 0;
  t_traceAllocs = true;
  for (int i = 0; i < blocks; ++i) {
    q.clear();
    for (int k = 0; k < 64; ++k) {
      const int32_t off = (k * kBlockSize) / 64;
      const uint32_t pid = (k % 3 == 0) ? morse_plugin::kParamDepth
                         : (k % 3 == 1) ? morse_plugin::kParamGate
                                        : morse_plugin::kParamMix;
      q.pushNormalized(off, pid, static_cast<double>((i + k) % 100) / 99.0, kBlockSize);
    }
    const auto t0 = Clock::now();
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), kBlockSize, ctx, &q);
    const auto t1 = Clock::now();
    lats.push_back(static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count()));
  }
  t_traceAllocs = false;
  return summarize("D", "DSP + dense sample-accurate automation (64 ev/blk)", 1, lats, t_allocCalls);
}

LatencyStats benchScenarioE(int blocks) {
  morse_plugin::MorsePluginEngine eng;
  eng.prepare(kSampleRate, kBlockSize);
  eng.setParameterPlainFromUi(morse_plugin::kParamSync, 1.0);
  std::vector<float> inL(kBlockSize), inR(kBlockSize), outL(kBlockSize), outR(kBlockSize);
  fillTestSignal(inL, inR);
  morse_plugin::SampleAccurateAutomationQueue q;

  double ppq = 0.0;
  std::vector<uint64_t> lats;
  lats.reserve(static_cast<size_t>(blocks));
  t_allocCalls = 0;
  t_traceAllocs = true;
  for (int i = 0; i < blocks; ++i) {
    morse_plugin::MorseHostContext ctx{};
    ctx.valid = true;
    ctx.isPlaying = true;
    ctx.hasTempo = true;
    ctx.tempoBpm = 110.0 + static_cast<double>((i % 40));
    ctx.hasPpq = true;
    if (i % 64 == 0) ppq = 0.0; // Loop wrap
    ctx.ppqPosition = ppq;
    ppq += (static_cast<double>(kBlockSize) / kSampleRate) * (ctx.tempoBpm / 60.0);

    q.clear();
    if (i % 8 == 0) {
      q.pushNormalized(32, morse_plugin::kParamDivision, static_cast<double>((i / 8) % 8) / 7.0, kBlockSize);
      q.pushNormalized(64, morse_plugin::kParamSwing, static_cast<double>(i % 100) / 100.0, kBlockSize);
      q.pushNormalized(96, morse_plugin::kParamSteps, static_cast<double>(7 + (i % 25)) / 31.0, kBlockSize);
    }

    const auto t0 = Clock::now();
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), kBlockSize, ctx, &q);
    const auto t1 = Clock::now();
    lats.push_back(static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count()));
  }
  t_traceAllocs = false;
  return summarize("E", "DSP + Host Sync + mid-block Division/Swing/Steps changes", 1, lats, t_allocCalls);
}

LatencyStats benchMultiInstance(const char* id, const char* label, int numInstances, int blocksPerInstance) {
  std::vector<std::unique_ptr<morse_plugin::MorsePluginEngine>> engines;
  engines.reserve(static_cast<size_t>(numInstances));
  for (int i = 0; i < numInstances; ++i) {
    auto e = std::make_unique<morse_plugin::MorsePluginEngine>();
    e->prepare(kSampleRate, kBlockSize);
    e->setParameterPlainFromUi(morse_plugin::kParamSync, 0.0);
    e->setParameterPlainFromUi(morse_plugin::kParamFactoryPreset, static_cast<double>(i % 16));
    engines.push_back(std::move(e));
  }

  std::atomic<bool> stop{false};
  std::thread uiThread([&]() {
    morse_exp_ui::MorseMiniUiInstance ui;
    syncEngineToUi(*engines[0], ui);
    auto snap = std::make_unique<morse_exp_ui::CommandSnapshot>();
    int iter = 0;
    while (!stop.load(std::memory_order_acquire)) {
      auto& eng = *engines[iter % numInstances];
      morse_plugin::MorsePluginTelemetry tel{};
      if (eng.readTelemetry(tel)) {
        ui.updateTelemetry(tel.stepIndex, tel.stepPhase, tel.cycleProgress,
                           tel.playingBank, tel.pendingBank, false, true, 120.0, 0.5, 0.5);
      }
      ui.pointerDown(338.0, 160.0, 0);
      ui.pointerMove(338.0, 160.0 + ((iter % 24) - 12), 0);
      ui.pointerUp();
      routeUiToEngine(ui, eng);
      ui.renderFrame(*snap);
      ++iter;
    }
  });

  std::vector<std::vector<uint64_t>> perThreadLats(static_cast<size_t>(numInstances));
  std::atomic<uint64_t> totalAllocs{0};
  std::vector<std::thread> threads;
  threads.reserve(static_cast<size_t>(numInstances));
  for (int i = 0; i < numInstances; ++i) {
    threads.emplace_back([&, i]() {
      auto& eng = *engines[i];
      std::vector<float> inL(kBlockSize), inR(kBlockSize), outL(kBlockSize), outR(kBlockSize);
      fillTestSignal(inL, inR);
      morse_plugin::MorseHostContext ctx{};
      for (int w = 0; w < 32; ++w) {
        eng.process(inL.data(), inR.data(), outL.data(), outR.data(), kBlockSize, ctx, nullptr);
      }
      auto& lats = perThreadLats[static_cast<size_t>(i)];
      lats.reserve(static_cast<size_t>(blocksPerInstance));
      t_allocCalls = 0;
      t_traceAllocs = true;
      for (int b = 0; b < blocksPerInstance; ++b) {
        const auto t0 = Clock::now();
        eng.process(inL.data(), inR.data(), outL.data(), outR.data(), kBlockSize, ctx, nullptr);
        const auto t1 = Clock::now();
        lats.push_back(static_cast<uint64_t>(
            std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count()));
      }
      t_traceAllocs = false;
      totalAllocs.fetch_add(t_allocCalls, std::memory_order_relaxed);
    });
  }

  for (auto& t : threads) t.join();
  stop.store(true, std::memory_order_release);
  uiThread.join();

  std::vector<uint64_t> merged;
  merged.reserve(static_cast<size_t>(numInstances * blocksPerInstance));
  for (const auto& v : perThreadLats) {
    merged.insert(merged.end(), v.begin(), v.end());
  }
  return summarize(id, label, numInstances, merged, totalAllocs.load());
}

void printRow(const LatencyStats& s) {
  std::printf("  [%s] %-52s | p50=%6.2f | p95=%6.2f | p99=%6.2f | p99.9=%6.2f | max=%7.2f us | %.1f ns/fr | p99=%.2f%% bud | allocs=%llu\n",
              s.id.c_str(), s.label.c_str(),
              s.p50Us, s.p95Us, s.p99Us, s.p999Us, s.maxUs,
              s.meanNsPerFrame, s.p99BudgetPct,
              static_cast<unsigned long long>(s.rtAllocs));
}

void writeStatsJson(FILE* f, const LatencyStats& s, bool trailingComma) {
  std::fprintf(f,
               "    {\n"
               "      \"id\": \"%s\",\n"
               "      \"label\": \"%s\",\n"
               "      \"instances\": %d,\n"
               "      \"samples\": %llu,\n"
               "      \"meanUs\": %.3f,\n"
               "      \"p50Us\": %.3f,\n"
               "      \"p95Us\": %.3f,\n"
               "      \"p99Us\": %.3f,\n"
               "      \"p999Us\": %.3f,\n"
               "      \"maxUs\": %.3f,\n"
               "      \"meanNsPerFrame\": %.2f,\n"
               "      \"p99NsPerFrame\": %.2f,\n"
               "      \"meanBudgetPct\": %.3f,\n"
               "      \"p99BudgetPct\": %.3f,\n"
               "      \"maxBudgetPct\": %.3f,\n"
               "      \"rtAllocs\": %llu\n"
               "    }%s\n",
               s.id.c_str(), s.label.c_str(), s.instances,
               static_cast<unsigned long long>(s.samples),
               s.meanUs, s.p50Us, s.p95Us, s.p99Us, s.p999Us, s.maxUs,
               s.meanNsPerFrame, s.p99NsPerFrame,
               s.meanBudgetPct, s.p99BudgetPct, s.maxBudgetPct,
               static_cast<unsigned long long>(s.rtAllocs),
               trailingComma ? "," : "");
}

} // namespace

int main(int argc, char** argv) {
  const std::string outPath = (argc >= 2) ? argv[1] : "experiments/geastack-ui/artifacts/m271_benchmarks.json";
  constexpr int kBlocks = 4000;

  std::printf("[M2.7.1 Performance Benchmarks @ 48 kHz / 128 frames (budget = %.2f us)]\n", kBudgetUs);

  // Measure per-instance memory & editor open/close latency
  t_allocCalls = 0;
  t_allocBytes = 0;
  t_traceAllocs = true;
  const auto e0 = Clock::now();
  auto testEng = std::make_unique<morse_plugin::MorsePluginEngine>();
  testEng->prepare(kSampleRate, kBlockSize);
  const auto e1 = Clock::now();
  t_traceAllocs = false;
  const double engineInitUs =
      static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(e1 - e0).count()) / 1000.0;
  const uint64_t engineHeapBytes = t_allocBytes;
  const size_t engineObjectBytes = sizeof(morse_plugin::MorsePluginEngine);
  testEng.reset();

  auto snap = std::make_unique<morse_exp_ui::CommandSnapshot>();
  constexpr int kUiCycles = 100;
  t_allocCalls = 0;
  t_allocBytes = 0;
  t_traceAllocs = true;
  const auto u0 = Clock::now();
  for (int i = 0; i < kUiCycles; ++i) {
    auto ui = std::make_unique<morse_exp_ui::MorseMiniUiInstance>();
    ui->renderFrame(*snap);
  }
  const auto u1 = Clock::now();
  t_traceAllocs = false;
  const double uiOpenCloseAvgUs =
      static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(u1 - u0).count()) /
      static_cast<double>(kUiCycles) / 1000.0;
  const uint64_t uiHeapBytesPerOpen = t_allocBytes / kUiCycles;

  LatencyStats uiIdleStats{}, uiActiveStats{};
  std::vector<LatencyStats> rows;
  rows.push_back(benchScenarioA(kBlocks));
  rows.push_back(benchScenarioBorC(kBlocks, false, uiIdleStats));
  rows.push_back(benchScenarioBorC(kBlocks, true, uiActiveStats));
  rows.push_back(benchScenarioD(kBlocks));
  rows.push_back(benchScenarioE(kBlocks));
  rows.push_back(benchMultiInstance("F", "4 concurrent instances + shared GUI thread", 4, 2000));
  rows.push_back(benchMultiInstance("G", "8 concurrent instances + shared GUI thread", 8, 1500));

  for (const auto& r : rows) printRow(r);
  std::printf("\n[UI RenderFrame & Footprint]\n");
  printRow(uiIdleStats);
  printRow(uiActiveStats);
  std::printf("  Engine sizeof=%zu B | Engine init+prepare=%.1f us (heap=%llu B)\n",
              engineObjectBytes, engineInitUs, static_cast<unsigned long long>(engineHeapBytes));
  std::printf("  Editor open+1stFrame+close avg=%.1f us (heap=%llu B) | CommandSnapshot=%zu B\n",
              uiOpenCloseAvgUs, static_cast<unsigned long long>(uiHeapBytesPerOpen),
              sizeof(morse_exp_ui::CommandSnapshot));

  FILE* f = std::fopen(outPath.c_str(), "wb");
  if (f) {
    std::fprintf(f, "{\n");
    std::fprintf(f, "  \"sampleRate\": %.1f,\n", kSampleRate);
    std::fprintf(f, "  \"blockSize\": %d,\n", kBlockSize);
    std::fprintf(f, "  \"blockBudgetUs\": %.4f,\n", kBudgetUs);
    std::fprintf(f, "  \"engineObjectBytes\": %zu,\n", engineObjectBytes);
    std::fprintf(f, "  \"engineInitUs\": %.2f,\n", engineInitUs);
    std::fprintf(f, "  \"engineHeapBytes\": %llu,\n", static_cast<unsigned long long>(engineHeapBytes));
    std::fprintf(f, "  \"uiOpenCloseAvgUs\": %.2f,\n", uiOpenCloseAvgUs);
    std::fprintf(f, "  \"uiHeapBytesPerOpen\": %llu,\n", static_cast<unsigned long long>(uiHeapBytesPerOpen));
    std::fprintf(f, "  \"commandSnapshotBytes\": %zu,\n", sizeof(morse_exp_ui::CommandSnapshot));
    std::fprintf(f, "  \"scenarios\": [\n");
    for (size_t i = 0; i < rows.size(); ++i) {
      writeStatsJson(f, rows[i], i + 1 < rows.size());
    }
    std::fprintf(f, "  ],\n");
    std::fprintf(f, "  \"uiRenderStats\": [\n");
    writeStatsJson(f, uiIdleStats, true);
    writeStatsJson(f, uiActiveStats, false);
    std::fprintf(f, "  ]\n");
    std::fprintf(f, "}\n");
    std::fclose(f);
    std::printf("Wrote benchmark JSON: %s\n", outPath.c_str());
  }

  // Verify zero RT allocations across ALL scenarios A-G
  uint64_t anyAlloc = 0;
  for (const auto& r : rows) anyAlloc += r.rtAllocs;
  return anyAlloc == 0 ? 0 : 1;
}
