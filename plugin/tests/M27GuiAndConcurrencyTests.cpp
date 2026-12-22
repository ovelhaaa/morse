/**
 * MORSE M2.7 Canonical GUI Bindings (G01-G20), Multi-Thread DSP+GUI Concurrency
 * Stress (G21-G24 across 1/2/4/8 instances + RT malloc trap), and GUI Benchmarks (G25).
 */

#include "MorseParameterDefinitions.h"
#include "MorsePluginEngine.h"
#include "morse_rasterizer.h"
#include "morse_ui_bridge.h"

#include <atomic>
#include <chrono>
#include <cmath>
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

int g_passed = 0;
int g_failed = 0;

void check(bool cond, const char* id, const char* desc) {
  if (cond) {
    ++g_passed;
  } else {
    ++g_failed;
    std::printf("[M2.7 FAIL] %s: %s\n", id, desc);
  }
}

bool approx(double a, double b, double eps = 1e-6) {
  return std::fabs(a - b) <= eps;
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
    ui.syncStep(1, 0, s, st.bankBL[s].enabled, st.bankBL[s].tieToNext, st.bankBL[s].ratchet,
                st.bankBL[s].level, st.bankBL[s].gateOverride);
    ui.syncStep(1, 1, s, st.bankBR[s].enabled, st.bankBR[s].tieToNext, st.bankBR[s].ratchet,
                st.bankBR[s].level, st.bankBR[s].gateOverride);
  }
}

void applyEventsToEngine(
    morse_exp_ui::MorseMiniUiInstance& ui,
    morse_plugin::MorsePluginEngine& eng,
    std::vector<morse_exp_ui::UiEvent>* logOut = nullptr) {
  morse_exp_ui::UiEvent evs[morse_exp_ui::kMaxUiEvents]{};
  const int32_t n = ui.drainEvents(evs, morse_exp_ui::kMaxUiEvents);
  for (int32_t i = 0; i < n; ++i) {
    if (logOut) logOut->push_back(evs[i]);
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
      morse_plugin::MorseStepData step{};
      step.enabled = static_cast<uint8_t>((ev.idC >> 6) & 1);
      step.tieToNext = static_cast<uint8_t>((ev.idC >> 7) & 1);
      step.ratchet = static_cast<uint8_t>((ev.idC >> 8) & 7);
      if (step.ratchet < 1) step.ratchet = 1;
      step.level = static_cast<float>(ev.valA);
      step.gateOverride = static_cast<float>(ev.valB);
      const int32_t stepIdx = ev.idC & 63;
      if (ev.idB == 2) {
        eng.setStepFromUi(ev.idA, 0, stepIdx, step);
        eng.setStepFromUi(ev.idA, 1, stepIdx, step);
      } else {
        eng.setStepFromUi(ev.idA, ev.idB, stepIdx, step);
      }
    }
  }
}

void runG01toG20() {
  morse_plugin::MorsePluginEngine engine;
  engine.prepare(48000.0, 128);
  morse_exp_ui::MorseMiniUiInstance ui;
  auto snap = std::make_unique<morse_exp_ui::CommandSnapshot>();

  syncEngineToUi(engine, ui);
  const int32_t cmdCount = ui.renderFrame(*snap);
  const std::string textDump(snap->textArena, static_cast<size_t>(snap->textArenaUsed));
  check(cmdCount > 100 && cmdCount < morse_exp_ui::kMaxCommands, "G01a", "command count in bounds");
  check(textDump.find("POC") == std::string::npos && textDump.find("GEASTACK") == std::string::npos,
        "G01b", "zero PoC placeholder strings in rendered text arena");

  morse_exp_ui::UiEvent evs[64]{};
  check(ui.drainEvents(evs, 64) == 0, "G02", "host->GUI sync emits 0 outgoing events");

  ui.pointerMove(357.0, 146.0);
  ui.pointerMove(507.0, 146.0);
  ui.pointerMove(570.0, 28.0);
  ui.pointerMove(660.0, 28.0);
  ui.pointerMove(160.0, 290.0);
  check(ui.drainEvents(evs, 64) == 0, "G03", "hover never emits host parameter edits");

  std::vector<morse_exp_ui::UiEvent> log;
  ui.pointerDown(357.0, 146.0, 0);
  ui.pointerMove(357.0, 186.0);
  ui.pointerMove(357.0, 206.0);
  ui.pointerUp();
  applyEventsToEngine(ui, engine, &log);
  check(log.size() == 4 &&
            log[0].type == morse_exp_ui::kUiEventBeginParamEdit &&
            log[0].idA == static_cast<int32_t>(morse_plugin::kParamDepth) &&
            log[1].type == morse_exp_ui::kUiEventChangeParam &&
            log[2].type == morse_exp_ui::kUiEventChangeParam &&
            log[3].type == morse_exp_ui::kUiEventEndParamEdit,
        "G04", "Depth drag emits Begin -> Change -> Change -> End");
  check(engine.getParameterPlain(morse_plugin::kParamDepth) < 0.8, "G04b", "DSP received Depth drag");

  ui.pointerMove(358.0, 146.0);
  check(ui.drainEvents(evs, 64) == 0, "G05", "consumed drag event never re-emits on hover");

  log.clear();
  ui.pointerDown(507.0, 146.0, 0);
  ui.cancelInteraction();
  applyEventsToEngine(ui, engine, &log);
  check(log.size() == 2 &&
            log[0].type == morse_exp_ui::kUiEventBeginParamEdit &&
            log[1].type == morse_exp_ui::kUiEventEndParamEdit,
        "G06", "cancelInteraction emits matching EndParameterEdit");

  const double swingNorms[5] = { 0.0, 0.25, 0.5, 0.75, 1.0 };
  const double swingPlains[5] = { 0.5000, 0.5625, 0.6250, 0.6875, 0.7500 };
  bool swingOk = true;
  for (int i = 0; i < 5; ++i) {
    engine.setParameterPlainFromUi(morse_plugin::kParamSwing, swingPlains[i]);
    syncEngineToUi(engine, ui);
    if (!approx(ui.getKnob(3), swingNorms[i], 1e-5)) swingOk = false;
    const double backPlain = morse_plugin::normalizedToPlain(morse_plugin::kParamSwing, ui.getKnob(3));
    if (!approx(backPlain, swingPlains[i], 1e-5)) swingOk = false;
  }
  check(swingOk, "G07", "Swing 0/25/50/75/100% <-> 0.5000/0.5625/0.6250/0.6875/0.7500 exact");

  engine.setParameterPlainFromUi(morse_plugin::kParamChain, 3.0);
  syncEngineToUi(engine, ui);
  ui.drainEvents(evs, 64);
  log.clear();
  ui.pointerDown(570.0, 28.0, 0);
  applyEventsToEngine(ui, engine, &log);
  check(log.size() == 1 && log[0].type == morse_exp_ui::kUiEventSelectBank && log[0].idA == 1,
        "G08a", "Bank B emits SelectBank(1)");
  check(approx(engine.getParameterPlain(morse_plugin::kParamPattern), 1.0), "G08b", "kParamPattern==1");
  check(approx(engine.getParameterPlain(morse_plugin::kParamChain), 3.0), "G08c", "kParamChain preserved at AABB (3)");

  log.clear();
  ui.pointerDown(660.0, 28.0, 0);
  applyEventsToEngine(ui, engine, &log);
  check(approx(engine.getParameterPlain(morse_plugin::kParamChain), 4.0), "G09", "Chain cycled to AAAB (4)");

  engine.setParameterPlainFromUi(morse_plugin::kParamDivision, 0.0);
  syncEngineToUi(engine, ui);
  bool divsOk = true;
  for (int d = 1; d <= 14; ++d) {
    ui.pointerDown(190.0, 120.0, 0);
    applyEventsToEngine(ui, engine);
    const int expected = d % 14;
    if (ui.getDivision() != expected ||
        static_cast<int>(std::lround(engine.getParameterPlain(morse_plugin::kParamDivision))) != expected) {
      divsOk = false;
    }
  }
  check(divsOk, "G10", "All 14 canonical divisions cycle & forward to DSP");

  engine.setParameterPlainFromUi(morse_plugin::kParamSteps, 16.0);
  engine.setParameterPlainFromUi(morse_plugin::kParamPattern, 0.0);
  syncEngineToUi(engine, ui);
  ui.pointerDown(235.0, 175.0, 0);
  applyEventsToEngine(ui, engine);
  check(static_cast<int>(std::lround(engine.getParameterPlain(morse_plugin::kParamSteps))) == 17,
        "G11a", "Length '+' forwarded 17 to DSP");
  ui.pointerDown(420.0, 232.0, 0);
  const uint8_t beforeStep16 = engine.hostState().bankAL[16].enabled;
  ui.pointerDown(56.0, 290.0, 0);
  applyEventsToEngine(ui, engine);
  const uint8_t afterStep16 = engine.hostState().bankAL[16].enabled;
  check(afterStep16 != beforeStep16 || engine.hostState().bankAL[16].gateOverride > 0.0,
        "G11b", "Page 2 step #17 edit forwarded to DSP hostState().bankAL[16]");

  ui.pointerDown(365.0, 232.0, 0);
  const uint8_t tieBefore = engine.hostState().bankAL[0].tieToNext;
  ui.pointerDown(80.0, 290.0, 0);
  applyEventsToEngine(ui, engine);
  check(engine.hostState().bankAL[0].tieToNext != tieBefore, "G12", "Tie toggle forwarded to DSP bankAL[0]");

  engine.setParameterPlainFromUi(morse_plugin::kParamStereoMode, 3.0);
  morse_plugin::MorseStepData customR{ 1, 0, 1, 0.9f, 0.33f };
  engine.setStepFromUi(0, 1, 3, customR);
  syncEngineToUi(engine, ui);
  ui.pointerDown(475.0, 232.0, 0);
  ui.pointerDown(212.0, 290.0, 0);
  applyEventsToEngine(ui, engine);
  check(approx(engine.hostState().bankAR[3].gateOverride, 0.33, 1e-5),
        "G13", "Independent stereo L edit preserved independent R step");

  ui.pointerDown(820.0, 28.0, 0);
  applyEventsToEngine(ui, engine);
  check(engine.getParameterPlain(morse_plugin::kParamBypass) >= 0.5, "G14", "Bypass toggle forwarded");
  ui.pointerDown(820.0, 28.0, 0);
  applyEventsToEngine(ui, engine);

  const int prevPreset = static_cast<int>(std::lround(engine.getParameterPlain(morse_plugin::kParamFactoryPreset)));
  ui.pointerDown(446.0, 28.0, 0);
  applyEventsToEngine(ui, engine);
  check(static_cast<int>(std::lround(engine.getParameterPlain(morse_plugin::kParamFactoryPreset))) ==
            (prevPreset + 1) % 16,
        "G15", "Preset '>' forwarded to DSP");

  const double syncBefore = engine.getParameterPlain(morse_plugin::kParamSync);
  ui.pointerDown(210.0, 90.0, 0);
  applyEventsToEngine(ui, engine);
  check(engine.getParameterPlain(morse_plugin::kParamSync) != syncBefore, "G16a", "Sync toggle forwarded");
  const double qBefore = engine.getParameterPlain(morse_plugin::kParamQuantize);
  ui.pointerDown(735.0, 28.0, 0);
  applyEventsToEngine(ui, engine);
  check(engine.getParameterPlain(morse_plugin::kParamQuantize) != qBefore, "G16b", "Quantize toggle forwarded");

  log.clear();
  ui.wheel(657.0, 146.0, 1.0);
  applyEventsToEngine(ui, engine, &log);
  check(log.size() == 3 &&
            log[0].type == morse_exp_ui::kUiEventBeginParamEdit &&
            log[1].type == morse_exp_ui::kUiEventChangeParam &&
            log[2].type == morse_exp_ui::kUiEventEndParamEdit &&
            engine.getParameterPlain(morse_plugin::kParamMix) < 1.0,
        "G17", "Wheel on Mix knob emits Begin/Change/End and updates DSP");

  // G18: Steady-state partial dirty rects
  ui.updateTelemetry(4, 0.20, 0.25, 0, -1, true, true, 128.0, 0.5, 0.5);
  ui.renderFrame(*snap);
  check(!ui.isDirty(), "G18a", "clean after renderFrame");
  ui.updateTelemetry(5, 0.35, 0.30, 0, -1, true, true, 128.0, 0.6, 0.5);
  const auto drPlayhead = ui.dirtyRect();
  check(drPlayhead.dirty && !drPlayhead.full && drPlayhead.w < 900.0 && drPlayhead.h < 220.0,
        "G18b", "playhead-only telemetry produces partial dirty rect (sequencer band only)");

  ui.renderFrame(*snap);
  ui.setKnob(0, 0.55);
  const auto drKnob = ui.dirtyRect();
  check(drKnob.dirty && !drKnob.full && drKnob.w < 700.0 && drKnob.h < 160.0,
        "G18c", "single-knob update produces partial dirty rect (knob panel only)");

  // G19: Telemetry effectiveBpm reflects Host Sync 137 BPM without mutating internalBpm
  engine.setParameterPlainFromUi(morse_plugin::kParamSync, 1.0);
  engine.setParameterPlainFromUi(morse_plugin::kParamBpm, 118.0);
  std::vector<float> inL(128, 0.5f), inR(128, 0.5f), outL(128), outR(128);
  morse_plugin::MorseHostContext ctx{};
  ctx.valid = true;
  ctx.isPlaying = true;
  ctx.hasTempo = true;
  ctx.tempoBpm = 137.0;
  ctx.hasPpq = true;
  ctx.ppqPosition = 0.0;
  engine.process(inL.data(), inR.data(), outL.data(), outR.data(), 128, ctx, nullptr);
  morse_plugin::MorsePluginTelemetry tel{};
  check(engine.readTelemetry(tel) && approx(tel.effectiveBpm, 137.0, 1e-4) &&
            approx(engine.getParameterPlain(morse_plugin::kParamBpm), 118.0, 1e-4),
        "G19", "Telemetry effectiveBpm=137 while internalBpm preserved at 118");

  // G20: Real UI step edit alters actual DSP audio output
  morse_plugin::MorsePluginEngine engBefore, engAfter;
  engBefore.prepare(48000.0, 128);
  engAfter.prepare(48000.0, 128);
  engBefore.setParameterPlainFromUi(morse_plugin::kParamSync, 0.0);
  engAfter.setParameterPlainFromUi(morse_plugin::kParamSync, 0.0);
  morse_exp_ui::MorseMiniUiInstance gridUi;
  syncEngineToUi(engAfter, gridUi);
  for (int s = 0; s < 4; ++s) {
    const double sx = 34.0 + s * (44.5 + 8.0) + 22.0;
    for (int clicks = 0; clicks < 4; ++clicks) {
      if (gridUi.getStepMode(s) == 0) break;
      gridUi.pointerDown(sx, 290.0, 0);
      applyEventsToEngine(gridUi, engAfter);
    }
  }
  std::vector<float> bL(128), bR(128), aL(128), aR(128);
  morse_plugin::MorseHostContext freeCtx{};
  double sumDiff = 0.0;
  for (int blk = 0; blk < 20; ++blk) {
    engBefore.process(inL.data(), inR.data(), bL.data(), bR.data(), 128, freeCtx, nullptr);
    engAfter.process(inL.data(), inR.data(), aL.data(), aR.data(), 128, freeCtx, nullptr);
    for (int i = 0; i < 128; ++i) sumDiff += std::fabs(bL[i] - aL[i]);
  }
  check(sumDiff > 5.0, "G20", "UI step edits measurably alter DSP audio output");
}

struct StressResult {
  int instances = 0;
  double maxBitExactDiff = 0.0;
  uint64_t rtAllocs = 0;
  uint64_t uiFramesRendered = 0;
  uint64_t stateRestores = 0;
  uint64_t openCloseCycles = 0;
};

StressResult runMultiThreadStress(int numInstances, int audioBlocks) {
  StressResult res{};
  res.instances = numInstances;

  // Deterministic reference audio per instance (solo, no concurrent UI)
  constexpr int kBlock = 128;
  std::vector<float> inL(kBlock), inR(kBlock);
  for (int i = 0; i < kBlock; ++i) {
    inL[i] = static_cast<float>(0.6 * std::sin(2.0 * 3.141592653589793 * 440.0 * i / 48000.0));
    inR[i] = static_cast<float>(0.6 * std::cos(2.0 * 3.141592653589793 * 330.0 * i / 48000.0));
  }
  morse_plugin::MorseHostContext ctx{};

  std::vector<std::vector<float>> refOutL(numInstances), refOutR(numInstances);
  for (int inst = 0; inst < numInstances; ++inst) {
    morse_plugin::MorsePluginEngine ref;
    ref.prepare(48000.0, kBlock);
    ref.loadFactoryPreset(inst % 16, true);
    ref.setParameterPlainFromUi(morse_plugin::kParamSync, 0.0);
    refOutL[inst].resize(static_cast<size_t>(audioBlocks * kBlock));
    refOutR[inst].resize(static_cast<size_t>(audioBlocks * kBlock));
    for (int b = 0; b < audioBlocks; ++b) {
      ref.process(inL.data(), inR.data(),
                  refOutL[inst].data() + b * kBlock,
                  refOutR[inst].data() + b * kBlock,
                  kBlock, ctx, nullptr);
    }
  }

  // Live concurrent instances:
  //  - Audio threads (one per instance) process deterministic audio + trap malloc
  //  - UI thread runs open/close cycles, gestures, telemetry reads, and renders
  //  - State thread runs getStateBinary() on parallel engines (separate non-audio instances)
  std::vector<std::unique_ptr<morse_plugin::MorsePluginEngine>> audioEngines(numInstances);
  std::vector<std::unique_ptr<morse_plugin::MorsePluginEngine>> stateEngines(numInstances);
  for (int i = 0; i < numInstances; ++i) {
    audioEngines[i] = std::make_unique<morse_plugin::MorsePluginEngine>();
    audioEngines[i]->prepare(48000.0, kBlock);
    audioEngines[i]->loadFactoryPreset(i % 16, true);
    audioEngines[i]->setParameterPlainFromUi(morse_plugin::kParamSync, 0.0);

    stateEngines[i] = std::make_unique<morse_plugin::MorsePluginEngine>();
    stateEngines[i]->prepare(48000.0, kBlock);
    stateEngines[i]->loadFactoryPreset((i + 3) % 16, true);
  }

  std::atomic<bool> stopWorkers{false};
  std::atomic<uint64_t> totalRtAllocs{0};
  std::atomic<uint64_t> uiFrames{0};
  std::atomic<uint64_t> uiCycles{0};
  std::atomic<uint64_t> stateOps{0};
  std::vector<double> maxDiffs(numInstances, 0.0);

  // UI thread: 100+ open/close cycles + live telemetry reads + rendering across all instances
  std::thread uiThread([&]() {
    auto snap = std::make_unique<morse_exp_ui::CommandSnapshot>();
    std::vector<std::unique_ptr<morse_exp_ui::MorseMiniUiInstance>> editors(numInstances);
    for (int i = 0; i < numInstances; ++i) {
      editors[i] = std::make_unique<morse_exp_ui::MorseMiniUiInstance>();
    }
    int iter = 0;
    while (!stopWorkers.load(std::memory_order_acquire) || uiCycles.load() < 100) {
      const int idx = iter % numInstances;
      if (uiCycles.load() < 100) {
        editors[idx].reset();
        editors[idx] = std::make_unique<morse_exp_ui::MorseMiniUiInstance>();
        uiCycles.fetch_add(1, std::memory_order_relaxed);
      }
      morse_plugin::MorsePluginTelemetry tel{};
      if (audioEngines[idx]->readTelemetry(tel)) {
        editors[idx]->updateTelemetry(
            tel.stepIndex, tel.stepPhase, tel.cycleProgress,
            tel.playingBank, tel.pendingBank,
            tel.hostSyncActive != 0, tel.hostPlaying != 0,
            tel.effectiveBpm, tel.envL, tel.envR);
      }
      editors[idx]->pointerDown(357.0, 146.0, 0);
      editors[idx]->pointerMove(357.0, 130.0 + (iter % 30));
      editors[idx]->pointerUp();
      morse_exp_ui::UiEvent discard[16]{};
      editors[idx]->drainEvents(discard, 16);
      editors[idx]->renderFrame(*snap);
      uiFrames.fetch_add(1, std::memory_order_relaxed);
      ++iter;
      if (stopWorkers.load(std::memory_order_acquire) && uiCycles.load() >= 100) break;
    }
  });

  // State/Host thread: save/restore & preset queries while audio & UI hammer GeaStack
  std::thread stateThread([&]() {
    int iter = 0;
    while (!stopWorkers.load(std::memory_order_acquire) || iter < 100) {
      const int idx = iter % numInstances;
      auto bin = stateEngines[idx]->getStateBinary();
      stateEngines[idx]->setStateBinary(bin.data(), bin.size(), false);
      stateOps.fetch_add(1, std::memory_order_relaxed);
      ++iter;
      if (stopWorkers.load(std::memory_order_acquire) && iter >= 100) break;
    }
  });

  // Audio threads (1 per plugin instance, all running simultaneously!)
  std::vector<std::thread> audioThreads;
  audioThreads.reserve(numInstances);
  for (int inst = 0; inst < numInstances; ++inst) {
    audioThreads.emplace_back([&, inst]() {
      std::vector<float> oL(kBlock), oR(kBlock);
      t_allocCalls = 0;
      t_traceAllocs = true;
      double localMax = 0.0;
      for (int b = 0; b < audioBlocks; ++b) {
        audioEngines[inst]->process(inL.data(), inR.data(), oL.data(), oR.data(), kBlock, ctx, nullptr);
        for (int i = 0; i < kBlock; ++i) {
          const double dL = std::fabs(oL[i] - refOutL[inst][b * kBlock + i]);
          const double dR = std::fabs(oR[i] - refOutR[inst][b * kBlock + i]);
          if (dL > localMax) localMax = dL;
          if (dR > localMax) localMax = dR;
        }
      }
      t_traceAllocs = false;
      totalRtAllocs.fetch_add(t_allocCalls, std::memory_order_relaxed);
      maxDiffs[inst] = localMax;
    });
  }

  for (auto& th : audioThreads) th.join();
  stopWorkers.store(true, std::memory_order_release);
  uiThread.join();
  stateThread.join();

  for (double d : maxDiffs) {
    if (d > res.maxBitExactDiff) res.maxBitExactDiff = d;
  }
  res.rtAllocs = totalRtAllocs.load();
  res.uiFramesRendered = uiFrames.load();
  res.stateRestores = stateOps.load();
  res.openCloseCycles = uiCycles.load();
  return res;
}

void runBenchmarksAndWriteJson(const std::string& jsonPath) {
  using Clock = std::chrono::steady_clock;

  morse_exp_ui::MorseMiniUiInstance ui;
  auto snap = std::make_unique<morse_exp_ui::CommandSnapshot>();
  ui.renderFrame(*snap);

  struct ScaleRow {
    double scale;
    int w;
    int h;
    int cmds;
    double cmdUs;
    double rasterUs;
    double totalUs;
    uint64_t allocsPerFrame;
  };
  std::vector<ScaleRow> scaleRows;
  const double scales[4] = { 1.0, 1.25, 1.5, 2.0 };
  for (double sc : scales) {
    const int w = static_cast<int>(std::lround(900.0 * sc));
    const int h = static_cast<int>(std::lround(420.0 * sc));
    morse_exp_ui::Framebuffer fb;
    fb.resize(w, h);
    constexpr int kIters = 50;
    double cmdNs = 0.0, rastNs = 0.0;
    t_allocCalls = 0;
    t_traceAllocs = true;
    int cmds = 0;
    for (int i = 0; i < kIters; ++i) {
      ui.setPlayhead(i % 16);
      const auto t0 = Clock::now();
      cmds = ui.renderFrame(*snap);
      const auto t1 = Clock::now();
      morse_exp_ui::rasterizeCommands(*snap, fb, sc);
      const auto t2 = Clock::now();
      cmdNs += static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count());
      rastNs += static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(t2 - t1).count());
    }
    t_traceAllocs = false;
    scaleRows.push_back({
        sc, w, h, cmds,
        (cmdNs / kIters) / 1000.0,
        (rastNs / kIters) / 1000.0,
        ((cmdNs + rastNs) / kIters) / 1000.0,
        t_allocCalls / kIters,
    });
  }

  // Steady-state partial dirty area reduction
  ui.updateTelemetry(3, 0.25, 0.20, 0, -1, true, true, 120.0, 0.35, 0.35);
  ui.renderFrame(*snap);
  ui.updateTelemetry(4, 0.50, 0.25, 0, -1, true, true, 120.0, 0.40, 0.40);
  const auto drPlay = ui.dirtyRect();
  const double playAreaPct = (drPlay.w * drPlay.h) / (900.0 * 420.0) * 100.0;

  ui.renderFrame(*snap);
  ui.setKnob(0, 0.42);
  const auto drKnob = ui.dirtyRect();
  const double knobAreaPct = (drKnob.w * drKnob.h) / (900.0 * 420.0) * 100.0;

  ui.renderFrame(*snap);
  ui.pointerDown(160.0, 290.0, 0);
  const auto drStep = ui.dirtyRect();
  const double stepAreaPct = (drStep.w * drStep.h) / (900.0 * 420.0) * 100.0;

  // Open+FirstFrame+Close latency & heap footprint
  constexpr int kLC = 100;
  t_allocCalls = 0;
  t_allocBytes = 0;
  t_traceAllocs = true;
  const auto lc0 = Clock::now();
  for (int i = 0; i < kLC; ++i) {
    auto inst = std::make_unique<morse_exp_ui::MorseMiniUiInstance>();
    inst->renderFrame(*snap);
  }
  const auto lc1 = Clock::now();
  t_traceAllocs = false;
  const double openCloseUs =
      static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(lc1 - lc0).count()) /
      static_cast<double>(kLC) / 1000.0;
  const uint64_t uiSlotBytes = t_allocBytes / kLC;

  // Audio thread CPU impact: closed vs GUI open
  morse_plugin::MorsePluginEngine audioEng;
  audioEng.prepare(48000.0, 128);
  audioEng.setParameterPlainFromUi(morse_plugin::kParamSync, 0.0);
  std::vector<float> inL(128, 0.5f), inR(128, 0.5f), outL(128), outR(128);
  morse_plugin::MorseHostContext ctx{};
  constexpr int kAudioBlocks = 1500;

  const auto a0 = Clock::now();
  for (int b = 0; b < kAudioBlocks; ++b) {
    audioEng.process(inL.data(), inR.data(), outL.data(), outR.data(), 128, ctx, nullptr);
  }
  const auto a1 = Clock::now();
  const double audioClosedUs =
      static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(a1 - a0).count()) /
      static_cast<double>(kAudioBlocks) / 1000.0;

  std::atomic<bool> guiBusy{true};
  std::thread guiWorker([&]() {
    morse_exp_ui::MorseMiniUiInstance bgUi;
    auto bgSnap = std::make_unique<morse_exp_ui::CommandSnapshot>();
    int step = 0;
    while (guiBusy.load(std::memory_order_acquire)) {
      morse_plugin::MorsePluginTelemetry tel{};
      if (audioEng.readTelemetry(tel)) {
        bgUi.updateTelemetry(tel.stepIndex, tel.stepPhase, tel.cycleProgress,
                             tel.playingBank, tel.pendingBank, false, true, 122.0, 0.5, 0.5);
      } else {
        bgUi.setPlayhead(step++ % 16);
      }
      bgUi.renderFrame(*bgSnap);
    }
  });
  const auto a2 = Clock::now();
  for (int b = 0; b < kAudioBlocks; ++b) {
    audioEng.process(inL.data(), inR.data(), outL.data(), outR.data(), 128, ctx, nullptr);
  }
  const auto a3 = Clock::now();
  guiBusy.store(false, std::memory_order_release);
  guiWorker.join();
  const double audioOpenUs =
      static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(a3 - a2).count()) /
      static_cast<double>(kAudioBlocks) / 1000.0;

  FILE* f = std::fopen(jsonPath.c_str(), "wb");
  if (f) {
    std::fprintf(f, "{\n");
    std::fprintf(f, "  \"openCloseAvgUs\": %.2f,\n", openCloseUs);
    std::fprintf(f, "  \"uiSlotAllocBytes\": %llu,\n", static_cast<unsigned long long>(uiSlotBytes));
    std::fprintf(f, "  \"commandSnapshotBytes\": %zu,\n", sizeof(morse_exp_ui::CommandSnapshot));
    std::fprintf(f, "  \"closedEditorCpuUs\": 0.0,\n");
    std::fprintf(f, "  \"audioBlock128ClosedUs\": %.2f,\n", audioClosedUs);
    std::fprintf(f, "  \"audioBlock128OpenUs\": %.2f,\n", audioOpenUs);
    std::fprintf(f, "  \"partialDirtyAreaPct\": {\n");
    std::fprintf(f, "    \"playheadOnly\": %.2f,\n", playAreaPct);
    std::fprintf(f, "    \"knobOnly\": %.2f,\n", knobAreaPct);
    std::fprintf(f, "    \"stepOnly\": %.2f\n", stepAreaPct);
    std::fprintf(f, "  },\n");
    std::fprintf(f, "  \"scaleBenchmarks\": [\n");
    for (size_t i = 0; i < scaleRows.size(); ++i) {
      const auto& r = scaleRows[i];
      std::fprintf(f,
                   "    {\"scale\": %.2f, \"width\": %d, \"height\": %d, \"commands\": %d, "
                   "\"cmdGenUs\": %.2f, \"rasterUs\": %.2f, \"totalUs\": %.2f, \"allocsPerFrame\": %llu}%s\n",
                   r.scale, r.w, r.h, r.cmds, r.cmdUs, r.rasterUs, r.totalUs,
                   static_cast<unsigned long long>(r.allocsPerFrame),
                   (i + 1 < scaleRows.size()) ? "," : "");
    }
    std::fprintf(f, "  ]\n");
    std::fprintf(f, "}\n");
    std::fclose(f);
  }

  std::printf("[M2.7 Benchmarks]\n");
  std::printf("  Open+FirstFrame+Close: %.2f us | uiSlot=%llu B | snapshot=%zu B | closedCPU=0.0 us\n",
              openCloseUs, static_cast<unsigned long long>(uiSlotBytes),
              sizeof(morse_exp_ui::CommandSnapshot));
  std::printf("  Audio 128-frame block: closed=%.2f us vs GUI-open=%.2f us\n",
              audioClosedUs, audioOpenUs);
  std::printf("  Partial dirty area: playhead=%.1f%% | knob=%.1f%% | step=%.1f%%\n",
              playAreaPct, knobAreaPct, stepAreaPct);
  for (const auto& r : scaleRows) {
    std::printf("  DPI %3.0f%% (%4dx%-3d) | cmds=%3d | cmdGen=%6.2f us | offscreenRaster=%7.2f us | allocs/frame=%llu\n",
                r.scale * 100.0, r.w, r.h, r.cmds, r.cmdUs, r.rasterUs,
                static_cast<unsigned long long>(r.allocsPerFrame));
  }
}

} // namespace

int main(int argc, char** argv) {
  const std::string benchOut = (argc >= 2) ? argv[1] : "experiments/geastack-ui/artifacts/m27_gui_benchmarks.json";
  const bool quickSanitizerMode = (argc >= 3 && std::strcmp(argv[2], "--sanitizer") == 0);

  runG01toG20();

  const int counts[4] = { 1, 2, 4, 8 };
  const int blocks = quickSanitizerMode ? 48 : 120;
  for (int c = 0; c < 4; ++c) {
    const auto st = runMultiThreadStress(counts[c], blocks);
    char id[32];
    std::snprintf(id, sizeof(id), "G%d(%d-inst)", 21 + c, counts[c]);
    check(st.maxBitExactDiff == 0.0, id, "BIT_EXACT audio invariance under concurrent UI+State threads");
    check(st.rtAllocs == 0, id, "ZERO RT allocations under concurrent UI+State threads");
    check(st.openCloseCycles >= 100, id, "100+ UI open/close cycles completed concurrently");
    std::printf("  [Concurrency %d-inst] BIT_EXACT diff=%.12g | rtAllocs=%llu | uiFrames=%llu | stateOps=%llu | openClose=%llu\n",
                st.instances, st.maxBitExactDiff,
                static_cast<unsigned long long>(st.rtAllocs),
                static_cast<unsigned long long>(st.uiFramesRendered),
                static_cast<unsigned long long>(st.stateRestores),
                static_cast<unsigned long long>(st.openCloseCycles));
  }

  if (!quickSanitizerMode) {
    runBenchmarksAndWriteJson(benchOut);
  }

  std::printf("[M2.7 Suite] %d passed, %d failed\n", g_passed, g_failed);
  return g_failed == 0 ? 0 : 1;
}
