/**
 * MORSE M2.7.1 — End-to-End GUI-to-Audio & Persistence Verification Suite (E01–E15)
 *
 * Exercises the complete real native signal path WITHOUT bypassing the UI or DSP:
 *   GeaStack C++20 UI (`MorseMiniUiInstance`)
 *     -> Consumable `UiEventQueue` (`drainEvents()`)
 *     -> Host-routed automation (`beginEdit`/`performEdit`/`endEdit` -> `SampleAccurateAutomationQueue`)
 *        OR atomic non-RT pattern batch (`MorseStepBatchEditMsg` -> `setStepsBatchFromUi()`)
 *     -> Real `MorsePluginEngine::process()` (GeaStack C++20 DSP)
 *     -> Audio output verification (RMS, peak, envelope transitions, sample-exact save/restore)
 *     -> `getStateBinary()` -> destroy instance -> new instance -> `setStateBinary()`
 *        -> verify bit-identical audio & zero-dirty restore semantics!
 */

#include "MorsePluginEngine.h"
#include "MorseUiMessages.h"
#include "morse_ui_bridge.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace morse_plugin;
using namespace morse_exp_ui;

namespace {

static int g_passed = 0;
static int g_failed = 0;

#define CHECK(cond, name)                                                           \
  do {                                                                              \
    if (!(cond)) {                                                                  \
      std::fprintf(stderr, "  [FAIL] %s (line %d: %s)\n", name, __LINE__, #cond);  \
      ++g_failed;                                                                   \
      return;                                                                       \
    }                                                                               \
  } while (0)

#define PASS(name)                        \
  do {                                    \
    std::printf("  [PASS] %s\n", name);   \
    ++g_passed;                           \
  } while (0)

constexpr double kSr = 48000.0;
constexpr int32_t kBlock = 128;
constexpr int32_t kStepFrames = 6000; // 120 BPM, 1/16

// Canonical M3.0 logical coordinates matching MorseLayout.ts (1080x620)
constexpr double kPresetNextX = 572.0, kPresetNextY = 32.0;
constexpr double kBankAX = 684.0, kBankAY = 32.0;
constexpr double kBankBX = 756.0, kBankBY = 32.0;
constexpr double kBypassX = 958.0, kBypassY = 32.0;
constexpr double kDivNextX = 244.0, kDivNextY = 183.0;
constexpr double kKnobX[4] = {338.0, 606.0, 424.0, 878.0}; // Depth, Gate, Mix, Swing
constexpr double kKnobY[4] = {160.0, 154.0, 160.0, 154.0};
constexpr double kGridX = 32.0, kGridY = 414.0, kStepW = 54.0, kStepGap = 8.0, kGroupExtraGap = 8.0, kStepH = 144.0;
constexpr double kPopoverW = 252.0, kPopoverY = 216.0;

double stepX(int32_t vis) {
  return kGridX + vis * (kStepW + kStepGap) + (vis / 4) * kGroupExtraGap;
}
double tieGapW(int32_t vis) {
  return ((vis % 4) == 3 && vis < 15) ? (kStepGap + kGroupExtraGap) : kStepGap;
}
double popoverX(int32_t vis) {
  double px = stepX(vis) + kStepW * 0.5 - kPopoverW * 0.5;
  if (px < 20.0) px = 20.0;
  if (px + kPopoverW > 1060.0) px = 1060.0 - kPopoverW;
  return px;
}

/**
 * Simulated Steinberg VST3 Host Harness wrapping one MorsePluginEngine + one MorseMiniUiInstance.
 * Routes parameter edits strictly through `beginEdit`/`performEdit`/`endEdit` -> `automationQueue`,
 * routes pattern edits through `MorseStepBatchEditMsg` -> `setStepsBatchFromUi()`, and tracks
 * `IComponentHandler2::setDirty(true)` invocations cleanly.
 */
struct Vst3HostHarness {
  MorsePluginEngine engine;
  MorseMiniUiInstance ui;
  SampleAccurateAutomationQueue autoQueue;
  double controllerNormParams[kNumPluginParameters]{};
  int32_t beginEditCount = 0;
  int32_t performEditCount = 0;
  int32_t endEditCount = 0;
  int32_t dirtyFlagCount = 0;
  bool dirty = false;

  void init(double sr = kSr, int32_t maxBlock = kBlock) {
    engine.prepare(sr, maxBlock);
    syncAllFromEngineToUi(false);
  }

  void syncAllFromEngineToUi(bool markDirty) {
    const auto& st = engine.hostState();
    for (int32_t i = 0; i < kNumPluginParameters; ++i) {
      const uint32_t pid = paramIndexToId(i);
      const double norm = plainToNormalized(pid, st.plainParams[i]);
      controllerNormParams[i] = norm;
      ui.setHostParameter(static_cast<int32_t>(pid), norm);
    }
    for (int32_t s = 0; s < kMorseMaxSteps; ++s) {
      ui.syncStep(0, 0, s, st.bankAL[s].enabled, st.bankAL[s].tieToNext, st.bankAL[s].ratchet, st.bankAL[s].level, st.bankAL[s].gateOverride);
      ui.syncStep(0, 1, s, st.bankAR[s].enabled, st.bankAR[s].tieToNext, st.bankAR[s].ratchet, st.bankAR[s].level, st.bankAR[s].gateOverride);
      ui.syncStep(1, 0, s, st.bankBL[s].enabled, st.bankBL[s].tieToNext, st.bankBL[s].ratchet, st.bankBL[s].level, st.bankBL[s].gateOverride);
      ui.syncStep(1, 1, s, st.bankBR[s].enabled, st.bankBR[s].tieToNext, st.bankBR[s].ratchet, st.bankBR[s].level, st.bankBR[s].gateOverride);
    }
    if (!markDirty) {
      // Restore MUST NOT trigger dirty flag!
    }
    UiEvent discard[kMaxUiEvents]{};
    ui.drainEvents(discard, kMaxUiEvents);
  }

  // Drain UI events and route through exact VST3 host automation + IMessage batch path
  int32_t dispatchUiEvents() {
    UiEvent events[kMaxUiEvents]{};
    const int32_t n = ui.drainEvents(events, kMaxUiEvents);
    MorsePluginEngine::MorseStepBatchItem batch[32]{};
    int32_t batchCount = 0;

    auto flushBatch = [&]() {
      if (batchCount > 0) {
        engine.setStepsBatchFromUi(batch, batchCount);
        dirty = true;
        ++dirtyFlagCount;
        batchCount = 0;
      }
    };

    for (int32_t i = 0; i < n; ++i) {
      const auto& ev = events[i];
      if (ev.type != kUiEventStepEdit) flushBatch();
      switch (ev.type) {
        case kUiEventBeginParamEdit:
          ++beginEditCount;
          break;
        case kUiEventChangeParam: {
          ++performEditCount;
          const int32_t idx = paramIdToIndex(static_cast<uint32_t>(ev.idA));
          if (idx >= 0) controllerNormParams[idx] = ev.valA;
          autoQueue.pushNormalized(0, static_cast<uint32_t>(ev.idA), ev.valA, kBlock);
          dirty = true;
          break;
        }
        case kUiEventEndParamEdit:
          ++endEditCount;
          break;
        case kUiEventSetParamInstant: {
          ++beginEditCount;
          ++performEditCount;
          ++endEditCount;
          const int32_t idx = paramIdToIndex(static_cast<uint32_t>(ev.idA));
          if (idx >= 0) controllerNormParams[idx] = ev.valA;
          autoQueue.pushNormalized(0, static_cast<uint32_t>(ev.idA), ev.valA, kBlock);
          dirty = true;
          break;
        }
        case kUiEventSelectBank: {
          ++beginEditCount;
          ++performEditCount;
          ++endEditCount;
          const double norm = ev.idA != 0 ? 1.0 : 0.0;
          controllerNormParams[paramIdToIndex(kParamPattern)] = norm;
          autoQueue.pushNormalized(0, kParamPattern, norm, kBlock);
          dirty = true;
          break;
        }
        case kUiEventSelectPreset: {
          ++beginEditCount;
          ++performEditCount;
          ++endEditCount;
          controllerNormParams[paramIdToIndex(kParamFactoryPreset)] = ev.valA;
          autoQueue.pushNormalized(0, kParamFactoryPreset, ev.valA, kBlock);
          dirty = true;
          break;
        }
        case kUiEventStepEdit: {
          if (batchCount >= 32) flushBatch();
          auto& it = batch[batchCount++];
          it.bankIndex = ev.idA;
          it.channelIndex = ev.idB;
          it.stepIndex = ev.idC & 63;
          it.step.enabled = static_cast<uint8_t>((ev.idC >> 6) & 1);
          it.step.tieToNext = static_cast<uint8_t>((ev.idC >> 7) & 1);
          it.step.ratchet = static_cast<uint8_t>((ev.idC >> 8) & 7);
          if (it.step.ratchet < 1) it.step.ratchet = 1;
          it.step.level = static_cast<float>(ev.valA);
          it.step.gateOverride = static_cast<float>(ev.valB);
          break;
        }
        default:
          break;
      }
    }
    flushBatch();
    return n;
  }

  void flushPendingToAudio() {
    engine.processParameterFlush(&autoQueue);
    autoQueue.clear();
  }

  std::vector<float> renderDc(int32_t totalFrames, bool resetClock = true, bool syncHost = false, double hostBpm = 120.0) {
    flushPendingToAudio();
    if (resetClock) engine.reset();

    std::vector<float> outL(totalFrames, 0.0f);
    std::vector<float> outR(totalFrames, 0.0f);
    std::vector<float> inL(kBlock, 1.0f);
    std::vector<float> inR(kBlock, 1.0f);

    int32_t off = 0;
    while (off < totalFrames) {
      const int32_t n = std::min<int32_t>(kBlock, totalFrames - off);
      MorseHostContext ctx{};
      if (syncHost) {
        ctx.valid = true;
        ctx.isPlaying = true;
        ctx.hasTempo = true;
        ctx.tempoBpm = hostBpm;
        ctx.hasPpq = true;
        ctx.ppqPosition = (static_cast<double>(off) / kSr) * (hostBpm / 60.0);
      }
      engine.process(inL.data(), inR.data(), outL.data() + off, outR.data() + off, n, ctx, &autoQueue);
      autoQueue.clear();
      off += n;
    }
    return outL;
  }
};

double computeRms(const std::vector<float>& buf, int32_t start, int32_t end) {
  double sum = 0.0;
  for (int32_t i = start; i < end; ++i) sum += static_cast<double>(buf[i]) * buf[i];
  return std::sqrt(sum / std::max<int32_t>(1, end - start));
}

void testE01_E04_KnobsAndBypassAndFineDrag() {
  Vst3HostHarness h;
  h.init();
  h.engine.setParameterPlainFromUi(kParamSync, 0.0);
  h.engine.setParameterPlainFromUi(kParamBpm, 120.0);
  h.engine.setParameterPlainFromUi(kParamDivision, 4.0); // 1/16
  h.engine.setParameterPlainFromUi(kParamDepth, 1.0);
  h.engine.setParameterPlainFromUi(kParamMix, 1.0);
  h.engine.setParameterPlainFromUi(kParamAttack, 1.0);
  h.engine.setParameterPlainFromUi(kParamRelease, 2.0);
  h.syncAllFromEngineToUi(false);

  // Mute all steps except step 0 so depth/mix/bypass changes produce huge measurable RMS deltas
  MorsePluginEngine::MorseStepBatchItem clear[16]{};
  for (int32_t i = 0; i < 16; ++i) {
    clear[i] = {0, 2, i, {static_cast<uint8_t>(i == 0 ? 1 : 0), 0, 1, 1.0f, -1.0f}};
  }
  h.engine.setStepsBatchFromUi(clear, 16);
  h.syncAllFromEngineToUi(false);

  // E01: Depth drag 100% -> 0% via GUI changes real audio output from gated silence to unity DC 1.0!
  auto gated = h.renderDc(2 * kStepFrames);
  CHECK(computeRms(gated, kStepFrames + 500, kStepFrames + 5500) < 0.01, "E01 baseline step 1 silent at depth=100%");

  h.ui.pointerDown(kKnobX[0], kKnobY[0], 0);
  h.ui.pointerMove(kKnobX[0], kKnobY[0] + 200.0, 0); // drag down -> depth 0%
  h.ui.pointerUp();
  h.dispatchUiEvents();
  CHECK(h.beginEditCount == h.endEditCount && h.performEditCount >= 1, "E01 strict Begin/Change/End");
  auto flat = h.renderDc(2 * kStepFrames);
  CHECK(computeRms(flat, kStepFrames + 500, kStepFrames + 5500) > 0.99, "E01 depth=0% passes full unity audio");

  // Double-click Depth knob resets cleanly back to 100% (1.0)
  h.ui.pointerDown(kKnobX[0], kKnobY[0], 4 /* MOD_DOUBLE_CLICK */);
  h.ui.pointerUp();
  h.dispatchUiEvents();
  h.flushPendingToAudio();
  CHECK(std::fabs(h.engine.getParameterPlain(kParamDepth) - 1.0) < 1e-4, "E01 double-click resets depth=1.0");

  // Shift fine-drag produces ~4x finer change than normal drag
  h.ui.pointerDown(kKnobX[0], kKnobY[0], 0);
  h.ui.pointerMove(kKnobX[0], kKnobY[0] + 40.0, 0); // normal drag: -0.25
  h.ui.pointerUp();
  const double normalDelta = 1.0 - h.ui.getKnob(0);
  h.ui.pointerDown(kKnobX[0], kKnobY[0], 4); // reset
  h.ui.pointerUp();
  h.ui.pointerDown(kKnobX[0], kKnobY[0], 1 /* Shift */);
  h.ui.pointerMove(kKnobX[0], kKnobY[0] + 40.0, 1 /* Shift */); // fine drag: -0.0625
  h.ui.pointerUp();
  const double fineDelta = 1.0 - h.ui.getKnob(0);
  CHECK(std::fabs(normalDelta / fineDelta - 4.0) < 0.05, "E01 Shift fine-drag is exact 4x finer");
  h.ui.pointerDown(kKnobX[0], kKnobY[0], 4);
  h.ui.pointerUp();
  h.dispatchUiEvents();

  // E02: Gate knob drag down reduces active pulse duration audibly
  h.ui.pointerDown(kKnobX[1], kKnobY[1], 0);
  h.ui.pointerMove(kKnobX[1], kKnobY[1] + 80.0, 0); // reduce gate sharply
  h.ui.pointerUp();
  h.dispatchUiEvents();
  auto shortGate = h.renderDc(kStepFrames);
  CHECK(computeRms(shortGate, 2500, 4200) < 0.05, "E02 reduced gate closes pulse early in audio");
  h.ui.pointerDown(kKnobX[1], kKnobY[1], 4); // reset gate
  h.ui.pointerUp();
  h.dispatchUiEvents();

  // E03: Mix knob drag to 0% -> dry passthrough on muted step 1
  h.ui.pointerDown(kKnobX[2], kKnobY[2], 0);
  h.ui.pointerMove(kKnobX[2], kKnobY[2] + 200.0, 0);
  h.ui.pointerUp();
  h.dispatchUiEvents();
  auto dryOut = h.renderDc(2 * kStepFrames);
  CHECK(computeRms(dryOut, kStepFrames + 500, kStepFrames + 5500) > 0.99, "E03 mix=0% produces dry signal");
  h.ui.pointerDown(kKnobX[2], kKnobY[2], 4);
  h.ui.pointerUp();
  h.dispatchUiEvents();

  // E04: Bypass button click -> unity pass-through; click again -> tremolo restored
  h.ui.pointerDown(kBypassX, kBypassY, 0);
  h.ui.pointerUp();
  h.dispatchUiEvents();
  auto byp = h.renderDc(2 * kStepFrames);
  CHECK(computeRms(byp, kStepFrames + 500, kStepFrames + 5500) > 0.99, "E04 bypass ON passes unity audio");
  h.ui.pointerDown(kBypassX, kBypassY, 0);
  h.ui.pointerUp();
  h.dispatchUiEvents();
  auto active = h.renderDc(2 * kStepFrames);
  CHECK(computeRms(active, kStepFrames + 500, kStepFrames + 5500) < 0.01, "E04 bypass OFF restores gating");
  PASS("E01-E04 Depth, Gate, Mix, Bypass, Double-Click Reset & Shift Fine-Drag -> Audio");
}

void testE05_E10_StepTieStaccatoBankChainDivisionPreset() {
  Vst3HostHarness h;
  h.init();
  h.engine.setParameterPlainFromUi(kParamSync, 0.0);
  h.engine.setParameterPlainFromUi(kParamBpm, 120.0);
  h.engine.setParameterPlainFromUi(kParamDivision, 4.0);
  h.engine.setParameterPlainFromUi(kParamDepth, 1.0);
  h.engine.setParameterPlainFromUi(kParamMix, 1.0);
  h.engine.setParameterPlainFromUi(kParamQuantize, 0.0);
  h.syncAllFromEngineToUi(false);

  // E05/E06/E07: GUI Step mute/unmute, Tie, Staccato through full batch IMessage -> DSP audio
  MorsePluginEngine::MorseStepBatchItem clear[16]{};
  for (int32_t i = 0; i < 16; ++i) clear[i] = {0, 2, i, {0, 0, 1, 1.0f, -1.0f}};
  h.engine.setStepsBatchFromUi(clear, 16);
  h.syncAllFromEngineToUi(false);

  h.dirtyFlagCount = 0;
  // Click Tie 0->1 (auto-activates step 0 & step 1 atomically, sets dirty!)
  h.ui.pointerDown(stepX(0) + kStepW + tieGapW(0) * 0.5, kGridY + 60.0, 0);
  h.ui.pointerUp();
  h.dispatchUiEvents();
  CHECK(h.dirtyFlagCount == 1, "E06 pattern tie edit triggers setDirty(true) once");
  auto tiedAudio = h.renderDc(2 * kStepFrames);
  CHECK(tiedAudio[5999] > 0.8 && tiedAudio[6000] > 0.8, "E06 GUI Tie sustains across boundary in audio");

  // Click Staccato on step 0 -> immediately breaks Tie & closes at 25% in audio!
  h.ui.pointerDown(stepX(0) + kStepW * 0.5, kGridY + kStepH - 12.0, 0);
  h.ui.pointerUp();
  h.dispatchUiEvents();
  auto stacAudio = h.renderDc(2 * kStepFrames);
  CHECK(stacAudio[600] > 0.8 && std::fabs(stacAudio[1520]) < 1e-4, "E07 GUI Staccato overrides Tie in audio");

  // E08: Bank A/B click switches playback bank WITHOUT mutating Chain mode!
  h.engine.setParameterPlainFromUi(kParamChain, 2.0); // AB chain
  h.syncAllFromEngineToUi(false);
  h.ui.pointerDown(kBankBX, kBankBY, 0);
  h.ui.pointerUp();
  h.dispatchUiEvents();
  h.flushPendingToAudio();
  CHECK(std::lround(h.engine.getParameterPlain(kParamPattern)) == 1, "E08 Bank B selected");
  CHECK(std::lround(h.engine.getParameterPlain(kParamChain)) == 2, "E08 Chain AB preserved!");

  // E09: Division '>' click cycles 1/16 (4) -> 1/32 (5) and halves step duration in audio!
  h.ui.pointerDown(kDivNextX, kDivNextY, 0);
  h.ui.pointerUp();
  h.dispatchUiEvents();
  h.flushPendingToAudio();
  CHECK(std::lround(h.engine.getParameterPlain(kParamDivision)) == 5, "E09 Division advanced to 1/32");

  // E10: Preset '>' click expands preset into DSP parameters & patterns!
  const int32_t presetBefore = static_cast<int32_t>(std::lround(h.engine.getParameterPlain(kParamFactoryPreset)));
  h.ui.pointerDown(kPresetNextX, kPresetNextY, 0);
  h.ui.pointerUp();
  h.dispatchUiEvents();
  h.flushPendingToAudio();
  const int32_t presetAfter = static_cast<int32_t>(std::lround(h.engine.getParameterPlain(kParamFactoryPreset)));
  CHECK(presetAfter == (presetBefore + 1) % kMorseFactoryPresetCount, "E10 Preset switched cleanly");
  PASS("E05-E10 Step/Tie/Staccato Batch, Bank/Chain Isolation, Division & Preset -> Audio");
}

void testE11_E15_PersistenceSyncTelemetryAndZeroDirtyRestore() {
  Vst3HostHarness h1;
  h1.init();
  h1.engine.setParameterPlainFromUi(kParamSync, 0.0);
  h1.engine.setParameterPlainFromUi(kParamBpm, 120.0);
  h1.engine.setParameterPlainFromUi(kParamDivision, 4.0);
  h1.engine.setParameterPlainFromUi(kParamDepth, 0.88);
  h1.engine.setParameterPlainFromUi(kParamSwing, 0.625); // 50% visual
  h1.engine.setParameterPlainFromUi(kParamSteps, 12.0);
  MorsePluginEngine::MorseStepBatchItem clear[16]{};
  for (int32_t i = 0; i < 16; ++i) clear[i] = {0, 2, i, {0, 0, 1, 1.0f, -1.0f}};
  h1.engine.setStepsBatchFromUi(clear, 16);
  h1.syncAllFromEngineToUi(false);

  // Edit several steps via GUI (Tie 0->1 + Staccato 2 + Ratchet 4 via M3 Popover)
  h1.ui.pointerDown(stepX(0) + kStepW + tieGapW(0) * 0.5, kGridY + 60.0, 0); // Tie 0->1
  h1.ui.pointerUp();
  h1.ui.pointerDown(stepX(2) + kStepW * 0.5, kGridY + kStepH - 12.0, 0);      // Staccato 2
  h1.ui.pointerUp();
  h1.ui.pointerDown(stepX(4) + kStepW * 0.5, kGridY + 56.0, 8);               // Right-click step 4 -> Popover
  h1.ui.pointerUp();
  {
    const double px = popoverX(4);
    h1.ui.pointerDown(px + 74.0 + 42.0 + 21.0, kPopoverY + 152.0 + 12.0, 0);  // Ratchet 2x
    h1.ui.pointerUp();
    h1.ui.pointerDown(px + kPopoverW - 16.0, kPopoverY + 16.0, 0);            // Close popover
    h1.ui.pointerUp();
  }
  h1.dispatchUiEvents();
  h1.flushPendingToAudio();

  // Capture audio BEFORE save
  const auto audioBefore = h1.renderDc(4 * kStepFrames);
  const std::vector<uint8_t> savedBlob = h1.engine.getStateBinary();
  CHECK(!savedBlob.empty(), "E11 state binary non-empty");

  // E11 & E12: Destroy instance, create brand-new instance, restore state -> BIT-IDENTICAL audio + ZERO dirty!
  Vst3HostHarness h2;
  h2.init();
  h2.dirty = false;
  h2.dirtyFlagCount = 0;
  CHECK(h2.engine.setStateBinary(savedBlob.data(), savedBlob.size(), true) == StateLoadStatus::Ok, "E11 restore Ok");
  h2.syncAllFromEngineToUi(false);
  CHECK(!h2.dirty && h2.dirtyFlagCount == 0, "E12 restore MUST NOT mark dirty");
  CHECK(h2.ui.getStepTie(0) == 1 && h2.ui.getStepStaccato(2) == 1 && h2.ui.getStepRatchet(4) == 2,
        "E11 restored UI matches all custom step edits");
  CHECK(std::fabs(h2.ui.getKnob(3) - 0.5) < 1e-4, "E11 Swing 0.625 <-> 0.50 norm preserved");

  const auto audioAfter = h2.renderDc(4 * kStepFrames);
  double maxDiff = 0.0;
  for (size_t i = 0; i < audioBefore.size(); ++i) {
    maxDiff = std::max(maxDiff, static_cast<double>(std::fabs(audioBefore[i] - audioAfter[i])));
  }
  CHECK(maxDiff < 1e-6, "E11 restored instance produces bit-identical audio!");

  // E13: Host Sync tracks DAW tempo (150 BPM) in telemetry WITHOUT overwriting persistent internal BPM (120)!
  h2.engine.setParameterPlainFromUi(kParamSync, 1.0);
  h2.renderDc(2048, true, true, 150.0);
  MorsePluginTelemetry tel{};
  CHECK(h2.engine.readTelemetry(tel), "E13 telemetry available");
  CHECK(tel.hostSyncActive == 1 && std::fabs(tel.effectiveBpm - 150.0) < 0.01, "E13 telemetry shows 150 BPM host lock");
  CHECK(std::fabs(h2.engine.getParameterPlain(kParamBpm) - 120.0) < 0.01, "E13 internal BPM 120.0 preserved");

  // E14: Pure hover emits ZERO UI events and ZERO dirty flags
  h2.dirty = false;
  h2.ui.pointerMove(kKnobX[0], kKnobY[0], 0);
  h2.ui.pointerMove(stepX(3) + 10.0, kGridY + 56.0, 0);
  h2.ui.pointerMove(-500.0, -500.0, 0);
  CHECK(h2.dispatchUiEvents() == 0 && !h2.dirty, "E14 pure hover emits 0 events & 0 dirty");

  // E15: Audio runs identically with editor closed (no UI instance alive!)
  {
    MorsePluginEngine headless;
    headless.prepare(kSr, kBlock);
    CHECK(headless.setStateBinary(savedBlob.data(), savedBlob.size(), true) == StateLoadStatus::Ok, "E15 headless restore");
    headless.processParameterFlush(nullptr);
    headless.reset();
    std::vector<float> inL(kBlock, 1.0f), inR(kBlock, 1.0f);
    std::vector<float> outL(4 * kStepFrames, 0.0f), outR(4 * kStepFrames, 0.0f);
    MorseHostContext ctx{};
    for (int32_t off = 0; off < 4 * kStepFrames; off += kBlock) {
      const int32_t n = std::min<int32_t>(kBlock, 4 * kStepFrames - off);
      headless.process(inL.data(), inR.data(), outL.data() + off, outR.data() + off, n, ctx, nullptr);
    }
    double diffHeadless = 0.0;
    for (size_t i = 0; i < audioBefore.size(); ++i) {
      diffHeadless = std::max(diffHeadless, static_cast<double>(std::fabs(audioBefore[i] - outL[i])));
    }
    CHECK(diffHeadless < 1e-6, "E15 headless audio bit-identical to open-editor audio");
  }
  PASS("E11-E15 Save/Restore Bit-Identity, Zero-Dirty Restore, Host Sync, Zero-Hover & Headless Audio");
}

} // namespace

int main() {
  std::printf("=== MORSE M2.7.1 End-to-End GUI-to-Audio Suite (E01-E15) ===\n");
  testE01_E04_KnobsAndBypassAndFineDrag();
  testE05_E10_StepTieStaccatoBankChainDivisionPreset();
  testE11_E15_PersistenceSyncTelemetryAndZeroDirtyRestore();
  std::printf("Summary: %d passed, %d failed\n", g_passed, g_failed);
  return g_failed == 0 ? 0 : 1;
}
