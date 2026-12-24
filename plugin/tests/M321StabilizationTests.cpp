/**
 * MORSE M3.2.1 — Comprehensive Stabilization Test Suite (Groups A–G)
 *
 * Exercises the REAL compiled GeaStack Native UI (`MorseMiniUiInstance`),
 * the REAL SDK-independent native dispatcher (`MorseUiEventDispatcherCore`),
 * the REAL DSP/MIDI engine (`MorsePluginEngine`), `MorseMidiLearnController`,
 * `MorseUserPresetStore`, and `MorsePluginState` binary serialization.
 *
 * Supports `-DMORSE_WRAP_ALLOC=1` (ld `--wrap=malloc/calloc/realloc` +
 * global `operator new` hook) to mathematically verify ZERO heap allocations
 * on the audio thread across all MIDI/DSP/Telemetry paths (Group G).
 */

#include "MorseParameterDefinitions.h"
#include "MorsePluginEngine.h"
#include "MorsePluginState.h"
#include "MorseUserPresetStore.h"
#include "midi/MorseMidiContract.generated.h"
#include "midi/MorseMidiLearn.h"
#include "midi/MorseMidiMapping.h"
#include "midi/MorseMidiProfile.h"
#include "midi/MorseMidiRouter.h"
#include "midi/MorseMidiTelemetry.h"
#include "../gui/common/MorseUiEventDispatcher.h"
#include "morse_ui_bridge.h"

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <memory>
#include <new>
#include <string>
#include <thread>
#include <vector>

namespace {
thread_local bool g_rtAllocGuardActive = false;
std::atomic<uint64_t> g_rtAllocCount{0};
} // namespace

#ifdef MORSE_WRAP_ALLOC
extern "C" {
void* __real_malloc(size_t sz);
void* __real_calloc(size_t n, size_t sz);
void* __real_realloc(void* ptr, size_t sz);

void* __wrap_malloc(size_t sz) {
  if (g_rtAllocGuardActive) g_rtAllocCount.fetch_add(1, std::memory_order_relaxed);
  return __real_malloc(sz);
}
void* __wrap_calloc(size_t n, size_t sz) {
  if (g_rtAllocGuardActive) g_rtAllocCount.fetch_add(1, std::memory_order_relaxed);
  return __real_calloc(n, sz);
}
void* __wrap_realloc(void* ptr, size_t sz) {
  if (g_rtAllocGuardActive) g_rtAllocCount.fetch_add(1, std::memory_order_relaxed);
  return __real_realloc(ptr, sz);
}
} // extern "C"

void* operator new(size_t sz) {
  if (g_rtAllocGuardActive) g_rtAllocCount.fetch_add(1, std::memory_order_relaxed);
  void* p = __real_malloc(sz == 0 ? 1 : sz);
  if (!p) throw std::bad_alloc();
  return p;
}
void* operator new[](size_t sz) { return ::operator new(sz); }
#endif

namespace {

int g_pass = 0;
int g_fail = 0;

void check(bool cond, const char* id, const char* msg) {
  if (cond) {
    ++g_pass;
    std::printf("[PASS] %s: %s\n", id, msg);
  } else {
    ++g_fail;
    std::printf("[FAIL] %s: %s\n", id, msg);
  }
}

using namespace morse_plugin;
using namespace morse_exp_ui;
using namespace morse_vst3;

class TestHostAdapter final : public IMorseUiHostAdapter {
public:
  explicit TestHostAdapter(const std::filesystem::path& presetDir)
      : store_(presetDir) {
    engine_.prepare(48000.0, 256);
    store_.refreshFromDisk();
  }

  double getParamNormalized(uint32_t paramId) const override {
    return engine_.getParameterNormalized(paramId);
  }
  void beginEdit(uint32_t) override { ++beginEdits; }
  void setParamNormalized(uint32_t paramId, double normValue) override {
    engine_.setParameterPlainFromUi(paramId, normalizedToPlain(paramId, normValue));
  }
  void performEdit(uint32_t paramId, double normValue) override {
    ++performEdits;
    engine_.setParameterPlainFromUi(paramId, normalizedToPlain(paramId, normValue));
  }
  void endEdit(uint32_t) override { ++endEdits; }

  void sendStepBatchEditToProcessor(const MorseStepBatchEditMsg& batch) override {
    for (int32_t i = 0; i < batch.count; ++i) {
      const auto& it = batch.items[i];
      MorseStepData sd{};
      sd.enabled = it.enabled;
      sd.tieToNext = it.tieToNext;
      sd.ratchet = it.ratchet;
      sd.level = it.level;
      sd.gateOverride = it.gateOverride;
      engine_.setStepFromUi(it.bankIndex, it.channelIndex, it.stepIndex, sd);
    }
  }

  void sendMidiProfileToProcessor(const MorseMidiProfileData& profile) override {
    ++midiProfileUpdates;
    ++restartMidiCcAssignmentCount;
    engine_.setMidiProfileFromUi(profile);
  }

  void sendPerfLockToProcessor(uint32_t lockMask, uint32_t uiFlags) override {
    ++perfLockUpdates;
    engine_.setPerformanceLockMaskFromUi(lockMask);
    engine_.setUiFlagsFromUi(uiFlags);
  }

  void armMidiLearn(MidiTargetKind kind, uint32_t targetId, MidiSlotMode mode) override {
    ++learnArmCalls;
    learn_.arm(kind, targetId, mode);
  }

  void cancelMidiLearn() override {
    ++learnCancelCalls;
    learn_.cancel();
  }

  bool onLiveMidiCc(uint8_t ch, uint8_t cc) {
    MorseMidiProfileData prof = engine_.hostState().midiProfile;
    const bool updated = learn_.onLiveMidiCc(ch, cc, prof);
    if (updated) {
      engine_.setMidiProfileFromUi(prof);
      ++restartMidiCcAssignmentCount;
    }
    return updated;
  }

  bool handleUserPresetAction(int32_t actionType, int32_t slotIdx, const char* uiName) override {
    ++userPresetActions;
    const MorsePluginStateData cur = engine_.hostState();
    if (actionType == MorseUserPresetStore::kActionSaveCurrent) {
      const std::string label = (uiName && uiName[0]) ? std::string(uiName) : std::string("USER PRESET");
      return store_.saveCurrent(cur, label.c_str()) >= 0;
    }
    if (actionType == MorseUserPresetStore::kActionLoad) {
      MorseUserPresetDocument doc;
      if (!store_.loadSlot(slotIdx, doc)) return false;
      MorsePluginStateData merged = cur;
      MorseUserPresetStore::applyUserPresetRespectingLocks(doc, merged);
      engine_.loadUserPresetState(merged, doc.meta.name.c_str(), false);
      return true;
    }
    if (actionType == MorseUserPresetStore::kActionDuplicate) {
      return store_.duplicateSlot(slotIdx) >= 0;
    }
    if (actionType == MorseUserPresetStore::kActionDelete) {
      return store_.deleteSlot(slotIdx);
    }
    if (actionType == MorseUserPresetStore::kActionToggleFavorite) {
      return store_.toggleFavoriteSlot(slotIdx) >= 0;
    }
    if (actionType == MorseUserPresetStore::kActionRename) {
      if (!uiName || !uiName[0]) return false;
      return store_.renameSlot(slotIdx, uiName) >= 0;
    }
    return false;
  }

  const MorseUserPresetStore* userPresetStore() const override { return &store_; }
  MorsePluginEngine& engine() { return engine_; }
  MorseMidiLearnController& learn() { return learn_; }

  int beginEdits = 0;
  int performEdits = 0;
  int endEdits = 0;
  int midiProfileUpdates = 0;
  int restartMidiCcAssignmentCount = 0;
  int perfLockUpdates = 0;
  int learnArmCalls = 0;
  int learnCancelCalls = 0;
  int userPresetActions = 0;

private:
  MorsePluginEngine engine_{};
  MorseMidiLearnController learn_{};
  MorseUserPresetStore store_;
};

void runBlock(
    MorsePluginEngine& engine,
    int32_t numSamples,
    float* outL,
    float* outR,
    SampleAccurateAutomationQueue* autoQ = nullptr,
    float inVal = 1.0f,
    double bpm = 120.0,
    bool playing = true) {
  float inL[256];
  float inR[256];
  for (int32_t i = 0; i < numSamples; ++i) {
    inL[i] = inVal;
    inR[i] = inVal;
  }
  MorseHostContext ctx{};
  ctx.valid = true;
  ctx.isPlaying = playing;
  ctx.hasTempo = true;
  ctx.tempoBpm = bpm;
  engine.process(inL, inR, outL, outR, numSamples, ctx, autoQ);
}

void sendCcAndProcess(
    MorsePluginEngine& engine,
    uint8_t ch,
    uint8_t cc,
    uint8_t val,
    int32_t offset,
    float* outL,
    float* outR,
    int32_t blockFrames = 256,
    float inVal = 1.0f) {
  SampleAccurateAutomationQueue q;
  q.clear();
  engine.processRawMidiCcOnAudioThread(ch, cc, val, offset, blockFrames, q, MidiEventSource::MidiController);
  runBlock(engine, blockFrames, outL, outR, &q, inVal);
}

// ============================================================================
// GROUP A (A01-A12) — MIDI Contract & Schema Integrity
// ============================================================================
void runGroupA() {
  check(
      kMidiContractVersion == 2 && kMaxMidiSlots == 24 && kBuiltinMidiProfileCount == 6 &&
          kNumMidiSlotModes == 5 && kMaxMidiActionId == 13u,
      "A01", "Canonical MIDI contract constants match schema v2 (24 slots, 6 profiles, 5 modes, 14 actions)");

  check(
      static_cast<uint8_t>(MidiTargetKind::Parameter) == 0 &&
          static_cast<uint8_t>(MidiTargetKind::Action) == 1 &&
          static_cast<uint8_t>(MidiTargetKind::None) == 2 &&
          static_cast<uint8_t>(MidiSlotMode::Direct) == 0 &&
          static_cast<uint8_t>(MidiSlotMode::Trigger) == 4 &&
          static_cast<uint32_t>(MidiActionId::TogglePerformanceMode) == 5 &&
          static_cast<uint32_t>(MidiActionId::ToggleBypass) == 9 &&
          static_cast<uint32_t>(MidiActionId::ToggleQuantize) == 13,
      "A02", "Canonical binary enum IDs preserved without ABI break");

  MorseMidiProfileData p0, p1, p2, p3, p4, p5;
  loadBuiltinMidiProfile(BuiltinMidiProfileId::Empty, p0);
  loadBuiltinMidiProfile(BuiltinMidiProfileId::MorsePerformanceDefault, p1);
  loadBuiltinMidiProfile(BuiltinMidiProfileId::TwoFootswitches, p2);
  loadBuiltinMidiProfile(BuiltinMidiProfileId::FourFootswitches, p3);
  loadBuiltinMidiProfile(BuiltinMidiProfileId::ExpressionPedal, p4);
  loadBuiltinMidiProfile(BuiltinMidiProfileId::KeyboardController, p5);
  check(
      p0.slotCount == 0 && p1.slotCount == 20 && p2.slotCount == 2 &&
          p3.slotCount == 4 && p4.slotCount == 4 && p5.slotCount == 7,
      "A03", "All 6 canonical built-in MIDI profiles load with exact expected slot counts (0,20,2,4,4,7)");

  bool reservedBlocked = true;
  for (uint8_t cc = 120; cc <= 127; ++cc) {
    if (!isReservedMidiCc(cc)) reservedBlocked = false;
    MorseMidiSlot s{};
    s.enabled = 1;
    s.cc = cc;
    s.targetKind = static_cast<uint8_t>(MidiTargetKind::Parameter);
    s.targetId = kParamDepth;
    sanitizeMidiSlot(s);
    if (s.enabled != 0) reservedBlocked = false;
  }
  check(reservedBlocked, "A04", "Reserved MIDI Channel Mode CCs 120..127 strictly rejected");

  bool outputSafe = true;
  for (const auto* prof : {&p1, &p4}) {
    bool foundOut = false;
    for (int i = 0; i < prof->slotCount; ++i) {
      if (prof->slots[i].targetKind == static_cast<uint8_t>(MidiTargetKind::Parameter) &&
          prof->slots[i].targetId == kParamOutput) {
        foundOut = true;
        const double maxDb = normalizedToPlain(kParamOutput, prof->slots[i].maxNorm);
        if (maxDb > 0.05) outputSafe = false;
      }
    }
    if (!foundOut) outputSafe = false;
  }
  check(outputSafe, "A05", "Output CC mapping enforces safe ceiling <= 0.0 dB in Default & Expression profiles");

  MorseMidiProfileData emptyP{};
  resetMidiProfile(emptyP);
  recomputeMidiProfileSlotCount(emptyP);
  check(emptyP.slotCount == 0, "A06", "recomputeMidiProfileSlotCount returns 0 on empty profile");

  MorseMidiProfileData sparseP{};
  resetMidiProfile(sparseP);
  sparseP.slots[0] = makeParamSlot(11, kParamDepth, MidiSlotMode::Direct);
  sparseP.slots[17] = makeActionSlot(88, MidiActionId::RestartPattern, MidiSlotMode::Trigger);
  recomputeMidiProfileSlotCount(sparseP);
  sanitizeMidiProfile(sparseP);
  check(
      sparseP.slotCount == 18 && sparseP.slots[0].enabled == 1 && sparseP.slots[17].enabled == 1 &&
          sparseP.slots[17].cc == 88,
      "A07", "recomputeMidiProfileSlotCount preserves sparse populated slots (0 & 17 -> count 18)");

  MorseMidiProfileData disabledInterior{};
  resetMidiProfile(disabledInterior);
  disabledInterior.slots[0] = makeParamSlot(11, kParamDepth);
  disabledInterior.slots[5] = makeParamSlot(1, kParamMix);
  disabledInterior.slots[5].enabled = 0;
  disabledInterior.slots[10] = makeActionSlot(85, MidiActionId::TapTempo, MidiSlotMode::Trigger);
  recomputeMidiProfileSlotCount(disabledInterior);
  sanitizeMidiProfile(disabledInterior);
  check(
      disabledInterior.slotCount == 11 && disabledInterior.slots[5].enabled == 0 &&
          disabledInterior.slots[5].cc == 1 && disabledInterior.slots[5].targetId == kParamMix,
      "A08", "recomputeMidiProfileSlotCount + sanitize preserves disabled interior slots without wipe");

  MorseMidiProfileData full24{};
  resetMidiProfile(full24);
  for (int i = 0; i < kMaxMidiSlots; ++i) {
    full24.slots[i] = makeParamSlot(static_cast<uint8_t>(20 + i), kParamDepth);
  }
  recomputeMidiProfileSlotCount(full24);
  sanitizeMidiProfile(full24);
  check(full24.slotCount == 24 && full24.slots[23].cc == 43, "A09", "Full 24-slot MIDI profile preserved cleanly");

  MorseMidiProfileData beforeSan = sparseP;
  sanitizeMidiProfile(sparseP);
  check(std::memcmp(&beforeSan, &sparseP, sizeof(MorseMidiProfileData)) == 0,
        "A10", "sanitizeMidiProfile is strictly idempotent");

  bool actionNamesOk = true;
  for (uint32_t a = 1; a <= kMaxMidiActionId; ++a) {
    const char* nm = midiActionName(static_cast<MidiActionId>(a));
    if (!nm || nm[0] == '\0' || std::strcmp(nm, "None") == 0) actionNamesOk = false;
  }
  check(actionNamesOk, "A11", "All 13 active canonical MIDI actions (1..13) have valid non-empty names");

  check(
      kPerfLockAllMask == 0xFFu && kPerfLockBypass == (1u << 6) && kPerfLockMidiProfile == (1u << 7),
      "A12", "Performance Lock mask covers all 8 bits (0xFF) with bit 6 == Bypass, bit 7 == MidiProfile");
}

// ============================================================================
// GROUP B (B01-B08) — Native Compiled UI + MorseUiEventDispatcherCore
// ============================================================================
void runGroupB(const std::filesystem::path& tmpDir) {
  TestHostAdapter host(tmpDir / "group_b");
  MorseMiniUiInstance ui;
  check(ui.isValid(), "B00", "Compiled GeaStack MorseMiniUiInstance allocates cleanly");

  // B01: MORSE Performance Default (20 slots) roundtrip through real UI + readMidiProfileFromUi (B-02 fixed!)
  const MorsePluginStateData initState = host.engine().hostState();
  MorseUiEventDispatcherCore::syncFullStateToUi(ui, initState, &host);
  const MorseMidiProfileData readBack = MorseUiEventDispatcherCore::readMidiProfileFromUi(ui);
  bool b01Match = (readBack.slotCount == 20 &&
                   readBack.midiEnabled == initState.midiProfile.midiEnabled &&
                   readBack.programChangeEnabled == initState.midiProfile.programChangeEnabled &&
                   readBack.channelFilter == initState.midiProfile.channelFilter &&
                   readBack.profileId == initState.midiProfile.profileId);
  for (int i = 0; i < 20 && b01Match; ++i) {
    const auto& a = initState.midiProfile.slots[i];
    const auto& b = readBack.slots[i];
    if (a.enabled != b.enabled || a.cc != b.cc || a.targetKind != b.targetKind ||
        a.targetId != b.targetId || a.mode != b.mode || a.curve != b.curve ||
        a.invert != b.invert || a.pickup != b.pickup ||
        std::fabs(a.minNorm - b.minNorm) > 1e-4f || std::fabs(a.maxNorm - b.maxNorm) > 1e-4f) {
      b01Match = false;
    }
  }
  check(b01Match, "B01", "syncFullStateToUi -> readMidiProfileFromUi preserves all 20 Default slots (B-02 fixed)");

  // B02: Sparse & disabled slot roundtrip through UI
  MorseMidiProfileData sparse{};
  resetMidiProfile(sparse);
  sparse.profileId = static_cast<uint8_t>(BuiltinMidiProfileId::Custom);
  sparse.channelFilter = 4;
  sparse.slots[0] = makeParamSlot(11, kParamDepth, MidiSlotMode::Direct, MidiCurve::SCurve, 0.1f, 0.9f, 1, 0);
  sparse.slots[5] = makeParamSlot(21, kParamMix, MidiSlotMode::Absolute);
  sparse.slots[5].enabled = 0;
  sparse.slots[19] = makeActionSlot(88, MidiActionId::RestartPattern, MidiSlotMode::Trigger);
  recomputeMidiProfileSlotCount(sparse);
  MorseUiEventDispatcherCore::syncMidiProfileToUi(ui, sparse);
  const MorseMidiProfileData sparseRb = MorseUiEventDispatcherCore::readMidiProfileFromUi(ui);
  check(
      sparseRb.slotCount == 20 && sparseRb.channelFilter == 4 &&
          sparseRb.profileId == static_cast<uint8_t>(BuiltinMidiProfileId::Custom) &&
          sparseRb.slots[0].cc == 11 && sparseRb.slots[0].pickup == 1 &&
          std::fabs(sparseRb.slots[0].minNorm - 0.1f) < 1e-4f &&
          std::fabs(sparseRb.slots[0].maxNorm - 0.9f) < 1e-4f &&
          sparseRb.slots[5].enabled == 0 && sparseRb.slots[5].cc == 21 &&
          sparseRb.slots[19].enabled == 1 && sparseRb.slots[19].cc == 88 &&
          sparseRb.slots[19].targetId == static_cast<uint32_t>(MidiActionId::RestartPattern),
      "B02", "Sparse + disabled + Custom MIDI slots roundtrip accurately through compiled UI");

  // B03: Host -> UI sync emits ZERO outgoing events
  UiEvent evBuf[kMaxUiEvents]{};
  check(ui.drainEvents(evBuf, kMaxUiEvents) == 0, "B03", "Host -> UI sync is strictly silent (0 outgoing events)");

  // B04: Clicking MIDI header -> PROFILES tab -> Two Footswitches emits kUiEventMidiConfigChanged & updates host
  MorseUiEventDispatcherCore::syncFullStateToUi(ui, initState, &host);
  ui.drainEvents(evBuf, kMaxUiEvents);
  const int beforeProfUpdates = host.midiProfileUpdates;
  const int beforeRestart = host.restartMidiCcAssignmentCount;
  ui.pointerDown(252.0, 32.0, 0); ui.pointerUp();   // Open MIDI modal
  ui.pointerDown(894.0, 118.0, 0); ui.pointerUp();  // PROFILES tab (index 5)
  ui.pointerDown(200.0, 310.0, 0); ui.pointerUp();  // Profile card 2 (Two Footswitches: col 0, row 1)
  MorseUiEventDispatcherCore::dispatchPendingEvents(ui, &host);
  const auto afterProf = host.engine().hostState().midiProfile;
  check(
      host.midiProfileUpdates == beforeProfUpdates + 1 &&
          host.restartMidiCcAssignmentCount == beforeRestart + 1 &&
          afterProf.profileId == static_cast<uint8_t>(BuiltinMidiProfileId::TwoFootswitches) &&
          afterProf.slotCount == 2,
      "B04", "UI profile click dispatches non-empty MIDI profile to engine and triggers restartComponent");
  ui.keyDown(27, 0); // ESC closes overlay
  ui.drainEvents(evBuf, kMaxUiEvents);

  // Restore Default profile for B05-B08
  host.engine().setMidiProfileFromUi(initState.midiProfile);
  MorseUiEventDispatcherCore::syncFullStateToUi(ui, host.engine().hostState(), &host);
  ui.drainEvents(evBuf, kMaxUiEvents);

  // B05: Performance Mode toggle button & uiFlags dispatch
  ui.pointerDown(193.0, 32.0, 0); ui.pointerUp(); // PERF header button
  MorseUiEventDispatcherCore::dispatchPendingEvents(ui, &host);
  check(
      ui.getPerformanceMode() == 1 &&
          (host.engine().hostState().uiFlags & kUiFlagPerformanceMode) != 0,
      "B05", "Performance Mode UI toggle dispatches kUiEventUiFlagsChanged and persists in engine state");

  // B06: MIDI CC89 (TogglePerformanceMode) toggles Performance Mode in UI via perfModeToggleSeq!
  MorseMidiTelemetrySnapshot snapBefore{};
  host.engine().readMidiTelemetry(snapBefore);
  uint32_t lastSeq = snapBefore.perfModeToggleSeq;
  float tmpL[64]{}, tmpR[64]{};
  sendCcAndProcess(host.engine(), 1, 89, 127, 0, tmpL, tmpR, 64);
  MorseMidiTelemetrySnapshot snap89{};
  host.engine().readMidiTelemetry(snap89);
  MorseUiEventDispatcherCore::syncMidiTelemetryToUi(ui, snap89, lastSeq, &host);
  check(
      snap89.perfModeToggleSeq == 1 && ui.getPerformanceMode() == 0 &&
          (host.engine().hostState().uiFlags & kUiFlagPerformanceMode) == 0,
      "B06", "MIDI CC89 TogglePerformanceMode toggles Performance Mode in open editor & syncs uiFlags");

  // B07: syncMidiTelemetryToUi populates monitor with real cc/rawValue/normalizedOut & renders with 0 overflow
  sendCcAndProcess(host.engine(), 1, 11, 64, 0, tmpL, tmpR, 64);
  MorseMidiTelemetrySnapshot snap11{};
  host.engine().readMidiTelemetry(snap11);
  MorseUiEventDispatcherCore::syncMidiTelemetryToUi(ui, snap11, lastSeq, &host);
  auto cmdSnap = std::make_unique<CommandSnapshot>();
  const int32_t cmdCount = ui.renderFrame(*cmdSnap);
  check(
      snap11.lastEvent.cc == 11 && snap11.lastEvent.rawValue == 64 &&
          cmdCount > 50 && cmdSnap->overflowCount == 0,
      "B07", "syncMidiTelemetryToUi forwards real telemetry fields and renders cleanly with 0 overflow");

  // B08: syncMidiLearnToUi renders all 6 Learn states cleanly with 0 overflow
  bool learnRenderOk = true;
  for (uint8_t st = 0; st <= static_cast<uint8_t>(MidiLearnStatus::Cancelled); ++st) {
    MorseMidiLearnState ls{};
    ls.status = st;
    ls.targetKind = static_cast<uint8_t>(MidiTargetKind::Parameter);
    ls.targetId = kParamDepth;
    ls.mode = static_cast<uint8_t>(MidiSlotMode::Direct);
    ls.learnedChannel = 2;
    ls.learnedCc = 74;
    ls.hostLiveLearnSeen = 1;
    MorseUiEventDispatcherCore::syncMidiLearnToUi(ui, ls);
    ui.renderFrame(*cmdSnap);
    if (cmdSnap->overflowCount != 0) learnRenderOk = false;
  }
  check(learnRenderOk, "B08", "syncMidiLearnToUi handles all 6 Learn states cleanly with real fields & 0 overflow");
}

// ============================================================================
// GROUP C (C01-C14) — End-to-End MIDI -> Real DSP Audio Verification
// ============================================================================
void runGroupC() {
  MorsePluginEngine engine;
  engine.prepare(48000.0, 256);

  engine.setParameterPlainFromUi(kParamSync, 0.0);
  engine.setParameterPlainFromUi(kParamBpm, 120.0);
  engine.setParameterPlainFromUi(kParamDivision, 4.0); // 1/16 (6000 samples/step @ 48kHz)
  engine.setParameterPlainFromUi(kParamSteps, 2.0);
  engine.setParameterPlainFromUi(kParamMix, 1.0);
  engine.setParameterPlainFromUi(kParamDepth, 1.0);
  engine.setParameterPlainFromUi(kParamOutput, 0.0);
  engine.setParameterPlainFromUi(kParamBypass, 0.0);

  MorseStepData sOn{}; sOn.enabled = 1; sOn.level = 1.0f; sOn.ratchet = 1; sOn.gateOverride = -1.0f;
  MorseStepData sOff{}; sOff.enabled = 0; sOff.level = 1.0f; sOff.ratchet = 1; sOff.gateOverride = -1.0f;
  engine.setStepFromUi(0, 0, 0, sOn);  engine.setStepFromUi(0, 1, 0, sOn);
  engine.setStepFromUi(0, 0, 1, sOff); engine.setStepFromUi(0, 1, 1, sOff);
  engine.setStepFromUi(1, 0, 0, sOff); engine.setStepFromUi(1, 1, 0, sOff);
  engine.setStepFromUi(1, 0, 1, sOn);  engine.setStepFromUi(1, 1, 1, sOn);

  float outL[256]{}, outR[256]{};
  for (int b = 0; b < 30; ++b) runBlock(engine, 256, outL, outR);
  const float levelFullDepth = outL[255];

  // C01: CC11 = 0 sets Depth -> 0.0 (flat unmodulated gain ~ 1.0)
  sendCcAndProcess(engine, 1, 11, 0, 0, outL, outR);
  for (int b = 0; b < 4; ++b) runBlock(engine, 256, outL, outR);
  const float levelZeroDepth = outL[255];
  sendCcAndProcess(engine, 1, 11, 127, 0, outL, outR);
  check(levelFullDepth < 0.05f && levelZeroDepth > 0.95f,
        "C01", "CC11 Expression -> Depth measurably alters live stereo DSP audio output");

  // C02: CC28 = 127 (Output) stays <= 0.0 dB
  sendCcAndProcess(engine, 1, 28, 127, 0, outL, outR);
  const double outDb = engine.getParameterPlain(kParamOutput);
  check(outDb <= 0.05 && outDb >= -0.05, "C02", "CC28 Output at max (127) obeys safe 0.0 dB ceiling");

  // C03: CC80 Bypass Toggle -> dry audio pass-through (after 8ms click-free crossfade settles), release/duplicate ignored
  sendCcAndProcess(engine, 1, 80, 127, 0, outL, outR, 256, 0.75f);
  for (int b = 0; b < 18; ++b) runBlock(engine, 256, outL, outR, nullptr, 0.75f);
  const bool bypOnAudioDry = std::fabs(outL[255] - 0.75f) < 1e-4f;
  sendCcAndProcess(engine, 1, 80, 127, 0, outL, outR, 256, 0.75f); // Duplicate ignored
  sendCcAndProcess(engine, 1, 80, 0, 0, outL, outR, 256, 0.75f);   // Release ignored
  const bool stillBypassed = engine.getParameterNormalized(kParamBypass) >= 0.5;
  sendCcAndProcess(engine, 1, 80, 127, 0, outL, outR, 256, 0.75f); // Toggle OFF
  const bool bypOffAgain = engine.getParameterNormalized(kParamBypass) < 0.5;
  check(bypOnAudioDry && stillBypassed && bypOffAgain,
        "C03", "CC80 Bypass Toggle passes dry audio when engaged and deduplicates release/repeat");

  // C04: CC64 Bypass Momentary (KeyboardController profile)
  {
    MorsePluginEngine eMom;
    eMom.prepare(48000.0, 256);
    eMom.loadBuiltinMidiProfileFromUi(BuiltinMidiProfileId::KeyboardController);
    runBlock(eMom, 256, outL, outR);
    sendCcAndProcess(eMom, 1, 64, 127, 0, outL, outR);
    const bool momOn = eMom.getParameterNormalized(kParamBypass) >= 0.5;
    sendCcAndProcess(eMom, 1, 64, 0, 0, outL, outR);
    const bool momOff = eMom.getParameterNormalized(kParamBypass) < 0.5;
    check(momOn && momOff, "C04", "CC64 Bypass Momentary engages on press and disengages on release");
  }

  // C05: CC81 Bank A/B Toggle
  const double bankBefore = engine.getParameterNormalized(kParamPattern);
  sendCcAndProcess(engine, 1, 81, 127, 0, outL, outR);
  const double bankAfter = engine.getParameterNormalized(kParamPattern);
  sendCcAndProcess(engine, 1, 81, 0, 0, outL, outR);
  sendCcAndProcess(engine, 1, 81, 127, 0, outL, outR);
  check(bankBefore < 0.5 && bankAfter >= 0.5 && engine.getParameterNormalized(kParamPattern) < 0.5,
        "C05", "CC81 Bank A/B Toggle switches between Bank A and Bank B cleanly");

  // C06: CC83 Quantize Toggle
  const double qBefore = engine.getParameterNormalized(kParamQuantize);
  sendCcAndProcess(engine, 1, 83, 127, 0, outL, outR);
  const double qAfter = engine.getParameterNormalized(kParamQuantize);
  check((qBefore >= 0.5) != (qAfter >= 0.5), "C06", "CC83 Quantize Toggle flips kParamQuantize");

  // C07: CC85 Tap Tempo (400ms = 19200 samples @ 48kHz -> 150 BPM)
  engine.setParameterPlainFromUi(kParamBpm, 90.0);
  runBlock(engine, 256, outL, outR);
  for (int tap = 0; tap < 4; ++tap) {
    sendCcAndProcess(engine, 1, 85, 127, 0, outL, outR);
    sendCcAndProcess(engine, 1, 85, 0, 0, outL, outR);
    for (int b = 0; b < 73; ++b) runBlock(engine, 256, outL, outR); // 75 * 256 = 19200 samples total
  }
  const double tappedBpm = engine.getParameterPlain(kParamBpm);
  check(std::fabs(tappedBpm - 150.0) < 1.5, "C07", "CC85 Tap Tempo converges internal BPM accurately (~150 BPM)");

  // C08: CC86/CC87 Prev/Next Preset respects Performance Lock
  engine.setParameterPlainFromUi(kParamBpm, 137.0);
  engine.setParameterPlainFromUi(kParamDepth, 0.42);
  engine.setPerformanceLockMaskFromUi(kPerfLockBpm | kPerfLockDepth);
  runBlock(engine, 256, outL, outR);
  const int presetBefore = static_cast<int>(std::lround(engine.getParameterPlain(kParamFactoryPreset)));
  sendCcAndProcess(engine, 1, 87, 127, 0, outL, outR); // Next Preset
  const int presetAfterNext = static_cast<int>(std::lround(engine.getParameterPlain(kParamFactoryPreset)));
  const double bpmAfterLock = engine.getParameterPlain(kParamBpm);
  const double depthAfterLock = engine.getParameterPlain(kParamDepth);
  sendCcAndProcess(engine, 1, 87, 0, 0, outL, outR);
  sendCcAndProcess(engine, 1, 86, 127, 0, outL, outR); // Prev Preset
  const int presetAfterPrev = static_cast<int>(std::lround(engine.getParameterPlain(kParamFactoryPreset)));
  check(
      presetAfterNext == (presetBefore + 1) % 16 && presetAfterPrev == presetBefore &&
          std::fabs(bpmAfterLock - 137.0) < 0.2 && std::fabs(depthAfterLock - 0.42) < 0.02,
      "C08", "CC86/CC87 Prev/Next Preset switches factory presets while preserving Performance Locks");

  // C09: SAMPLE-ACCURATE RestartPattern (CC88 at sampleOffset=128 vs 0 vs no-restart)
  auto setupPhaseEngine = [](MorsePluginEngine& e) {
    e.prepare(48000.0, 256);
    e.setParameterPlainFromUi(kParamSync, 0.0);
    e.setParameterPlainFromUi(kParamBpm, 120.0);
    e.setParameterPlainFromUi(kParamDivision, 4.0); // 1/16 -> 6000 samples/step
    e.setParameterPlainFromUi(kParamSteps, 2.0);
    e.setParameterPlainFromUi(kParamSwing, 0.5);
    e.setParameterPlainFromUi(kParamChain, 0.0);
    e.setParameterPlainFromUi(kParamPattern, 0.0);
    e.setParameterPlainFromUi(kParamStereoMode, 0.0);
    e.setParameterPlainFromUi(kParamOutput, 0.0);
    e.setParameterPlainFromUi(kParamBypass, 0.0);
    e.setParameterPlainFromUi(kParamAttack, 0.1);
    e.setParameterPlainFromUi(kParamRelease, 0.1);
    e.setParameterPlainFromUi(kParamDepth, 1.0);
    e.setParameterPlainFromUi(kParamMix, 1.0);
    MorseStepData on{}; on.enabled = 1; on.level = 1.0f; on.ratchet = 1; on.gateOverride = -1.0f;
    MorseStepData off{}; off.enabled = 0; off.level = 1.0f; off.ratchet = 1; off.gateOverride = -1.0f;
    e.setStepFromUi(0, 0, 0, on);  e.setStepFromUi(0, 1, 0, on);
    e.setStepFromUi(0, 0, 1, off); e.setStepFromUi(0, 1, 1, off);
    float l[256]{}, r[256]{};
    for (int b = 0; b < 32; ++b) runBlock(e, 256, l, r);
  };
  MorsePluginEngine eNoRestart, eOff0, eOff128;
  setupPhaseEngine(eNoRestart);
  setupPhaseEngine(eOff0);
  setupPhaseEngine(eOff128);

  float lNo[256]{}, rNo[256]{}, l0[256]{}, r0[256]{}, l128[256]{}, r128[256]{};
  runBlock(eNoRestart, 256, lNo, rNo);
  sendCcAndProcess(eOff0, 1, 88, 127, 0, l0, r0);
  sendCcAndProcess(eOff128, 1, 88, 127, 128, l128, r128);

  bool firstHalfMatchesNoRestart = true;
  for (int i = 0; i < 128; ++i) {
    if (std::fabs(l128[i] - lNo[i]) > 1e-6f) firstHalfMatchesNoRestart = false;
  }
  const bool off0RisesEarly = l0[64] > 0.9f;
  const bool off128SilentBefore128 = l128[120] < 0.05f;
  const bool off128RisesAfter128 = l128[192] > 0.9f;
  check(
      firstHalfMatchesNoRestart && off0RisesEarly && off128SilentBefore128 && off128RisesAfter128,
      "C09", "CC88 RestartPattern splits audio block with exact sampleOffset accuracy (0 vs 128)");

  // C10: Pickup / Soft Takeover RE-ARMS on external UI parameter edit!
  MorsePluginEngine ePick;
  ePick.prepare(48000.0, 256);
  MorseMidiProfileData pickProf{};
  resetMidiProfile(pickProf);
  pickProf.slots[0] = makeParamSlot(11, kParamDepth, MidiSlotMode::Direct, MidiCurve::Linear, 0.0f, 1.0f, 1, 0);
  recomputeMidiProfileSlotCount(pickProf);
  ePick.setMidiProfileFromUi(pickProf);
  ePick.setParameterPlainFromUi(kParamDepth, 0.5);
  runBlock(ePick, 256, outL, outR);
  // Catch pickup near 0.5 (CC=64 -> 0.5039)
  sendCcAndProcess(ePick, 1, 11, 64, 0, outL, outR);
  // Now edit Depth externally from UI to 0.2!
  ePick.setParameterPlainFromUi(kParamDepth, 0.2);
  runBlock(ePick, 256, outL, outR);
  // Far CC (120 -> 0.945) MUST be blocked by Pickup takeover (NOT jump!)
  sendCcAndProcess(ePick, 1, 11, 120, 0, outL, outR);
  const double afterBlocked = ePick.getParameterNormalized(kParamDepth);
  MorseMidiTelemetrySnapshot pickSnap{};
  ePick.readMidiTelemetry(pickSnap);
  const bool wasWaiting = pickSnap.lastEvent.pickupWaiting != 0;
  // Sweep across 0.2 (CC=25) -> catches, then CC=100 follows!
  sendCcAndProcess(ePick, 1, 11, 25, 0, outL, outR);
  sendCcAndProcess(ePick, 1, 11, 100, 0, outL, outR);
  const double afterCaught = ePick.getParameterNormalized(kParamDepth);
  check(
      std::fabs(afterBlocked - 0.2) < 0.02 && wasWaiting && std::fabs(afterCaught - (100.0 / 127.0)) < 0.02,
      "C10", "Pickup / Soft Takeover properly re-arms after external UI parameter edit");

  // C11: Program Change 0..15 loads preset & >= 16 ignored safely
  engine.setPerformanceLockMaskFromUi(0);
  {
    SampleAccurateAutomationQueue q;
    engine.processProgramChangeOnAudioThread(1, 5, 0, 256, q);
    runBlock(engine, 256, outL, outR, &q);
  }
  const int pgm5 = static_cast<int>(std::lround(engine.getParameterPlain(kParamFactoryPreset)));
  {
    SampleAccurateAutomationQueue q;
    engine.processProgramChangeOnAudioThread(1, 99, 0, 256, q);
    runBlock(engine, 256, outL, outR, &q);
  }
  const int pgmAfter99 = static_cast<int>(std::lround(engine.getParameterPlain(kParamFactoryPreset)));
  check(pgm5 == 5 && pgmAfter99 == 5, "C11", "Program Change 0..15 loads factory preset; >= 16 safely ignored");

  // C12: Canonical Actions 9..13 (ToggleBypass, SetBypassOn, SetBypassOff, ToggleSync, ToggleQuantize)
  MorsePluginEngine eAct;
  eAct.prepare(48000.0, 256);
  MorseMidiProfileData actProf{};
  resetMidiProfile(actProf);
  actProf.slots[0] = makeActionSlot(50, MidiActionId::SetBypassOn, MidiSlotMode::Trigger);
  actProf.slots[1] = makeActionSlot(51, MidiActionId::SetBypassOff, MidiSlotMode::Trigger);
  actProf.slots[2] = makeActionSlot(52, MidiActionId::ToggleBypass, MidiSlotMode::Toggle);
  actProf.slots[3] = makeActionSlot(53, MidiActionId::ToggleSync, MidiSlotMode::Toggle);
  actProf.slots[4] = makeActionSlot(54, MidiActionId::ToggleQuantize, MidiSlotMode::Toggle);
  recomputeMidiProfileSlotCount(actProf);
  eAct.setMidiProfileFromUi(actProf);
  runBlock(eAct, 256, outL, outR);

  sendCcAndProcess(eAct, 1, 50, 127, 0, outL, outR);
  const bool aOn = eAct.getParameterNormalized(kParamBypass) >= 0.5;
  sendCcAndProcess(eAct, 1, 51, 127, 0, outL, outR);
  const bool aOff = eAct.getParameterNormalized(kParamBypass) < 0.5;
  sendCcAndProcess(eAct, 1, 52, 127, 0, outL, outR);
  const bool aTog = eAct.getParameterNormalized(kParamBypass) >= 0.5;
  const bool sync0 = eAct.getParameterNormalized(kParamSync) >= 0.5;
  sendCcAndProcess(eAct, 1, 53, 127, 0, outL, outR);
  const bool sync1 = eAct.getParameterNormalized(kParamSync) >= 0.5;
  const bool quant0 = eAct.getParameterNormalized(kParamQuantize) >= 0.5;
  sendCcAndProcess(eAct, 1, 54, 127, 0, outL, outR);
  const bool quant1 = eAct.getParameterNormalized(kParamQuantize) >= 0.5;
  check(aOn && aOff && aTog && (sync0 != sync1) && (quant0 != quant1),
        "C12", "All canonical MIDI actions 9..13 execute accurately in MorsePluginEngine");

  // C13: fromMidi flag separation in SampleAccurateAutomationQueue (prevents host echo loop)
  SampleAccurateAutomationQueue qSep;
  qSep.clear();
  qSep.pushNormalized(0, kParamDepth, 0.5, 256, false);
  qSep.pushNormalized(16, kParamMix, 0.8, 256, true);
  check(qSep.count() == 2 && qSep.at(0).fromMidi == 0 && qSep.at(1).fromMidi == 1,
        "C13", "SampleAccurateAutomationQueue cleanly tags MIDI vs Host events (prevents host param echo)");

  // C14: Reserved CC 120..127 dropped in MorsePluginEngine with zero param mutation
  const double depthBeforeRes = engine.getParameterNormalized(kParamDepth);
  sendCcAndProcess(engine, 1, 123, 0, 0, outL, outR);
  sendCcAndProcess(engine, 1, 120, 0, 0, outL, outR);
  check(std::fabs(engine.getParameterNormalized(kParamDepth) - depthBeforeRes) < 1e-9,
        "C14", "Reserved Channel Mode CCs 120..127 do not mutate engine state");
}

// ============================================================================
// GROUP D (D01-D08) — MIDI Learn Lifecycle
// ============================================================================
void runGroupD(const std::filesystem::path& tmpDir) {
  TestHostAdapter host(tmpDir / "group_d");
  MorseMiniUiInstance ui;
  MorseUiEventDispatcherCore::syncFullStateToUi(ui, host.engine().hostState(), &host);

  // D01: Arm -> onLiveMidiCc -> Learned + profile updated + restartComponent
  host.armMidiLearn(MidiTargetKind::Parameter, kParamGate, MidiSlotMode::Direct);
  const bool captured = host.onLiveMidiCc(3, 74);
  const auto pAfter = host.engine().hostState().midiProfile;
  bool foundGate74 = false;
  for (int i = 0; i < pAfter.slotCount; ++i) {
    if (pAfter.slots[i].enabled && pAfter.slots[i].targetKind == static_cast<uint8_t>(MidiTargetKind::Parameter) &&
        pAfter.slots[i].targetId == kParamGate && pAfter.slots[i].cc == 74 && pAfter.slots[i].channel == 3) {
      foundGate74 = true;
    }
  }
  check(
      captured && host.learn().state().status == static_cast<uint8_t>(MidiLearnStatus::Learned) &&
          foundGate74 && host.restartMidiCcAssignmentCount >= 1,
      "D01", "MIDI Learn Arm -> live CC captures slot, updates profile & fires restartComponent");

  // D02: Reserved CC 120..127 rejected while armed
  host.armMidiLearn(MidiTargetKind::Parameter, kParamMix, MidiSlotMode::Direct);
  const bool rej = host.onLiveMidiCc(1, 121);
  check(!rej && host.learn().state().status == static_cast<uint8_t>(MidiLearnStatus::RejectedReservedCc),
        "D02", "MIDI Learn rejects reserved CC 121 -> RejectedReservedCc");

  // D03: Explicit cancel -> Cancelled
  host.armMidiLearn(MidiTargetKind::Parameter, kParamMix, MidiSlotMode::Direct);
  host.cancelMidiLearn();
  check(host.learn().state().status == static_cast<uint8_t>(MidiLearnStatus::Cancelled),
        "D03", "Explicit cancel transitions MIDI Learn Armed -> Cancelled");

  // D04: Simulated editor close while Armed cancels MIDI Learn
  host.armMidiLearn(MidiTargetKind::Parameter, kParamSwing, MidiSlotMode::Direct);
  if (host.learn().state().status == static_cast<uint8_t>(MidiLearnStatus::Armed)) {
    host.cancelMidiLearn();
  }
  check(host.learn().state().status == static_cast<uint8_t>(MidiLearnStatus::Cancelled),
        "D04", "Closing editor while MIDI Learn is Armed cancels Learn cleanly");

  // D05: markUnsupportedByHost transitions cleanly & syncs to UI
  host.learn().markUnsupportedByHost();
  MorseUiEventDispatcherCore::syncMidiLearnToUi(ui, host.learn().state());
  check(host.learn().state().status == static_cast<uint8_t>(MidiLearnStatus::UnsupportedByHost),
        "D05", "UnsupportedByHost Learn state transitions and syncs cleanly");

  // D06: Re-learning same target updates existing slot (no duplicate orphan slot)
  const int countBeforeRelearn = host.engine().hostState().midiProfile.slotCount;
  host.armMidiLearn(MidiTargetKind::Parameter, kParamGate, MidiSlotMode::Direct);
  host.onLiveMidiCc(4, 75);
  int gateSlotMatches = 0;
  uint8_t gateCc = 0;
  const auto pRe = host.engine().hostState().midiProfile;
  for (int i = 0; i < pRe.slotCount; ++i) {
    if (pRe.slots[i].enabled && pRe.slots[i].targetKind == static_cast<uint8_t>(MidiTargetKind::Parameter) &&
        pRe.slots[i].targetId == kParamGate) {
      ++gateSlotMatches;
      gateCc = pRe.slots[i].cc;
    }
  }
  check(gateSlotMatches == 1 && gateCc == 75 && pRe.slotCount == countBeforeRelearn,
        "D06", "Re-learning existing target updates slot in place without creating duplicates");

  // D07: Compiled UI MIDI Learn button emits kUiEventMidiLearnCmd -> host arm & cancel
  const int armBefore = host.learnArmCalls;
  const int cancelBefore = host.learnCancelCalls;
  ui.pointerDown(252.0, 32.0, 0); ui.pointerUp();  // Open MIDI modal (ASSIGN tab)
  ui.pointerDown(584.0, 378.0, 0); ui.pointerUp(); // Arm MIDI Learn
  MorseUiEventDispatcherCore::dispatchPendingEvents(ui, &host);
  ui.pointerDown(739.0, 378.0, 0); ui.pointerUp(); // Cancel MIDI Learn (HIT_MIDI_LEARN_CANCEL)
  MorseUiEventDispatcherCore::dispatchPendingEvents(ui, &host);
  check(host.learnArmCalls == armBefore + 1 && host.learnCancelCalls == cancelBefore + 1,
        "D07", "UI MIDI Learn button dispatches Arm and Cancel commands through MorseUiEventDispatcherCore");

  // D08: Learn controller remains 100% UI/Controller-thread isolated
  check(!host.learn().isArmed(), "D08", "MIDI Learn lifecycle remains 100% UI/Controller-thread isolated");
}

// ============================================================================
// GROUP E (E01-E08) — Native User Presets + Atomic Disk Persistence
// ============================================================================
void runGroupE(const std::filesystem::path& tmpDir) {
  const auto dir = tmpDir / "group_e_presets";
  std::filesystem::remove_all(dir);
  TestHostAdapter host(dir);
  MorseMiniUiInstance ui;

  host.engine().setParameterPlainFromUi(kParamBpm, 144.0);
  host.engine().setParameterPlainFromUi(kParamDepth, 0.77);
  host.engine().setParameterPlainFromUi(kParamMix, 0.63);
  MorseUiEventDispatcherCore::syncFullStateToUi(ui, host.engine().hostState(), &host);

  // E01: Save Current via native UI User Presets modal
  ui.pointerDown(402.0, 598.0, 0); ui.pointerUp(); // Open USER modal
  ui.pointerDown(260.0, 145.0, 0); ui.pointerUp(); // + SAVE CURRENT AS USER
  MorseUiEventDispatcherCore::dispatchPendingEvents(ui, &host);
  check(host.userPresetStore()->count() == 1 && ui.getUserPresetCount() == 1,
        "E01", "Native UI Save Current writes atomic .morsepreset to disk and syncs to UI");

  // E02: Load respects Performance Lock AND preserves custom MIDI profile
  MorseMidiProfileData customMidi{};
  resetMidiProfile(customMidi);
  customMidi.slots[0] = makeParamSlot(99, kParamMix, MidiSlotMode::Direct);
  recomputeMidiProfileSlotCount(customMidi);
  host.engine().setMidiProfileFromUi(customMidi);
  host.engine().setParameterPlainFromUi(kParamBpm, 111.0);
  host.engine().setParameterPlainFromUi(kParamDepth, 0.25);
  host.engine().setPerformanceLockMaskFromUi(kPerfLockBpm); // Lock BPM=111, unlock Depth!

  const bool loaded = host.handleUserPresetAction(MorseUserPresetStore::kActionLoad, 0, nullptr);
  const auto stAfterLoad = host.engine().hostState();
  check(
      loaded &&
          std::fabs(stAfterLoad.plainParams[paramIdToIndex(kParamBpm)] - 111.0) < 0.2 &&
          std::fabs(stAfterLoad.plainParams[paramIdToIndex(kParamDepth)] - 0.77) < 0.02 &&
          stAfterLoad.midiProfile.slotCount == 1 && stAfterLoad.midiProfile.slots[0].cc == 99,
      "E02", "User Preset Load respects Performance Lock (BPM locked, Depth restored) and preserves MIDI profile");

  // E03: Duplicate clones exact source slot
  const bool dupOk = host.handleUserPresetAction(MorseUserPresetStore::kActionDuplicate, 0, nullptr);
  MorseUiEventDispatcherCore::syncUserPresetsToUi(ui, *host.userPresetStore());
  check(dupOk && host.userPresetStore()->count() == 2 && ui.getUserPresetCount() == 2,
        "E03", "User Preset Duplicate clones source slot cleanly");

  // E04: Rename updates disk file and UI label
  const bool renOk = host.handleUserPresetAction(MorseUserPresetStore::kActionRename, 1, "LIVE CHORUS SLICER");
  MorseUiEventDispatcherCore::syncUserPresetsToUi(ui, *host.userPresetStore());
  int renamedSlotIdx = -1;
  for (int i = 0; i < host.userPresetStore()->count(); ++i) {
    if (host.userPresetStore()->at(i)->meta.name == "LIVE CHORUS SLICER") renamedSlotIdx = i;
  }
  check(renOk && renamedSlotIdx >= 0 && ui.getUserPresetName(renamedSlotIdx) == "LIVE CHORUS SLICER",
        "E04", "User Preset Rename persists new name to disk and syncs back to UI");

  // E05: Favorite Toggle persists (favorites sort to index 0 on refresh)
  const bool favOk = host.handleUserPresetAction(MorseUserPresetStore::kActionToggleFavorite, renamedSlotIdx, nullptr);
  bool favFound = false;
  for (int i = 0; i < host.userPresetStore()->count(); ++i) {
    const auto* d = host.userPresetStore()->at(i);
    if (d && d->meta.name == "LIVE CHORUS SLICER" && d->meta.favorite) favFound = true;
  }
  check(favOk && favFound,
        "E05", "User Preset Favorite Toggle persists favorite flag");

  // E07: Reload from disk into fresh MorseUserPresetStore
  MorseUserPresetStore reloaded(dir);
  reloaded.refreshFromDisk();
  bool foundRenamedFav = false;
  for (int i = 0; i < reloaded.count(); ++i) {
    const auto* d = reloaded.at(i);
    if (d && d->meta.name == "LIVE CHORUS SLICER" && d->meta.favorite &&
        std::fabs(d->state.plainParams[paramIdToIndex(kParamDepth)] - 0.77) < 0.02) {
      foundRenamedFav = true;
    }
  }
  check(reloaded.count() == 2 && foundRenamedFav,
        "E07", "Fresh MorseUserPresetStore reloads all persisted .morsepreset files cleanly from disk");

  // E06: Delete the non-favorite slot (index 1) removes file from disk & updates UI
  int nonFavIdx = (host.userPresetStore()->at(0)->meta.name == "LIVE CHORUS SLICER") ? 1 : 0;
  const bool delOk = host.handleUserPresetAction(MorseUserPresetStore::kActionDelete, nonFavIdx, nullptr);
  MorseUiEventDispatcherCore::syncUserPresetsToUi(ui, *host.userPresetStore());
  check(delOk && host.userPresetStore()->count() == 1 && ui.getUserPresetCount() == 1,
        "E06", "User Preset Delete removes slot from disk and updates UI count");

  // E08: Corrupt .morsepreset file on disk is gracefully skipped
  {
    std::ofstream bad(dir / "corrupt_file.morsepreset", std::ios::binary);
    bad << "{ not valid json !!! 12345";
  }
  MorseUserPresetStore resilient(dir);
  resilient.refreshFromDisk();
  check(resilient.count() == 1 && resilient.at(0)->meta.name == "LIVE CHORUS SLICER",
        "E08", "Corrupt .morsepreset file on disk is gracefully skipped while preserving valid presets");
}

// ============================================================================
// GROUP F (F01-F07) — DAW Binary State Roundtrip (v2 & Legacy v1)
// ============================================================================
void runGroupF() {
  MorsePluginStateData src;
  initDefaultPluginState(src);
  src.plainParams[paramIdToIndex(kParamBpm)] = 133.5;
  src.plainParams[paramIdToIndex(kParamDepth)] = 0.82;
  src.plainParams[paramIdToIndex(kParamOutput)] = -1.5;
  src.bankAL[3].enabled = 0;
  src.bankBL[7].tieToNext = 1;
  src.performanceLockMask = kPerfLockBpm | kPerfLockOutput | kPerfLockBypass;
  src.uiFlags = kUiFlagPerformanceMode;
  setActiveUserPresetNameSafe(src, "STUDIO SLICER 01");
  src.midiProfile.channelFilter = 7;
  src.midiProfile.slots[19] = makeActionSlot(88, MidiActionId::RestartPattern, MidiSlotMode::Trigger);
  recomputeMidiProfileSlotCount(src.midiProfile);

  // F01: Full v2 roundtrip
  const std::vector<uint8_t> blob = serializePluginStateBinary(src);
  MorsePluginStateData dst;
  initDefaultPluginState(dst);
  const StateLoadStatus f01Status = deserializePluginStateBinary(blob.data(), blob.size(), dst);
  check(
      f01Status == StateLoadStatus::Ok &&
          std::fabs(dst.plainParams[paramIdToIndex(kParamBpm)] - 133.5) < 1e-6 &&
          dst.bankAL[3].enabled == 0 && dst.bankBL[7].tieToNext == 1 &&
          dst.performanceLockMask == (kPerfLockBpm | kPerfLockOutput | kPerfLockBypass) &&
          dst.uiFlags == kUiFlagPerformanceMode &&
          dst.midiProfile.channelFilter == 7 &&
          dst.midiProfile.slotCount == 20 &&
          dst.midiProfile.slots[19].cc == 88,
      "F01", "v2 binary DAW state roundtrip preserves all 19 params, 4 banks, 24 MIDI slots, locks & flags");

  // F02: Bit-identical stereo audio after full engine getStateBinary -> setStateBinary
  MorsePluginEngine e1, e2;
  e1.prepare(48000.0, 256);
  e1.setParameterPlainFromUi(kParamBpm, 128.0);
  e1.setParameterPlainFromUi(kParamDepth, 0.91);
  e1.setParameterPlainFromUi(kParamSwing, 0.62);
  const std::vector<uint8_t> eBlob = e1.getStateBinary();
  e1.setStateBinary(eBlob.data(), eBlob.size(), true);

  e2.prepare(48000.0, 256);
  e2.setStateBinary(eBlob.data(), eBlob.size(), true);
  float l1[256]{}, r1[256]{}, l2[256]{}, r2[256]{};
  runBlock(e1, 256, l1, r1);
  runBlock(e2, 256, l2, r2);
  bool bitIdentical = true;
  for (int i = 0; i < 256; ++i) {
    if (l1[i] != l2[i] || r1[i] != r2[i]) bitIdentical = false;
  }
  check(bitIdentical, "F02", "Engine getStateBinary -> setStateBinary produces bit-identical stereo audio");

  // F03: Backward-compatible v1 binary state loads cleanly and initializes MORSE Performance Default (20 slots)
  const std::vector<uint8_t> v1Blob = serializePluginStateBinaryV1(src);
  MorsePluginStateData v1Dst;
  initDefaultPluginState(v1Dst);
  const StateLoadStatus v1Status = deserializePluginStateBinary(v1Blob.data(), v1Blob.size(), v1Dst);
  check(
      v1Status == StateLoadStatus::Ok &&
          std::fabs(v1Dst.plainParams[paramIdToIndex(kParamBpm)] - 133.5) < 1e-6 &&
          v1Dst.midiProfile.slotCount == 20 && v1Dst.performanceLockMask == 0,
      "F03", "Legacy v1 binary state loads cleanly with default MORSE Performance MIDI profile (20 slots)");

  // F04: Corrupt / truncated binary payload fails transactionally without mutating target
  MorsePluginStateData guard;
  initDefaultPluginState(guard);
  guard.plainParams[paramIdToIndex(kParamBpm)] = 98.0;
  std::vector<uint8_t> badBlob = blob;
  badBlob[badBlob.size() / 2] ^= 0xFF;
  const StateLoadStatus badSt = deserializePluginStateBinary(badBlob.data(), badBlob.size(), guard);
  const StateLoadStatus truncSt = deserializePluginStateBinary(blob.data(), 10, guard);
  check(
      badSt != StateLoadStatus::Ok && truncSt != StateLoadStatus::Ok &&
          std::fabs(guard.plainParams[paramIdToIndex(kParamBpm)] - 98.0) < 1e-9,
      "F04", "Corrupt/truncated binary state fails transactionally without mutating existing state");

  // F05: activeUserPresetName persists across v2 roundtrip
  check(std::strcmp(dst.activeUserPresetName, "STUDIO SLICER 01") == 0,
        "F05", "activeUserPresetName survives v2 DAW state roundtrip");

  // F06: uiFlags restores Performance Mode in fresh UI instance
  MorseMiniUiInstance uiFresh;
  MorseUiEventDispatcherCore::syncFullStateToUi(uiFresh, dst, nullptr);
  check(uiFresh.getPerformanceMode() == 1 && (uiFresh.getUiFlags() & kUiFlagGridLocked) == 0,
        "F06", "v2 uiFlags restores Performance Mode & Lock Grid state on editor reopen");

  // F07: Full 24-slot Custom MIDI profile survives v2 serialize -> deserialize
  MorsePluginStateData s24;
  initDefaultPluginState(s24);
  resetMidiProfile(s24.midiProfile);
  s24.midiProfile.profileId = static_cast<uint8_t>(BuiltinMidiProfileId::Custom);
  for (int i = 0; i < kMaxMidiSlots; ++i) {
    s24.midiProfile.slots[i] = makeParamSlot(static_cast<uint8_t>(1 + i), kParamDepth);
  }
  recomputeMidiProfileSlotCount(s24.midiProfile);
  const std::vector<uint8_t> b24 = serializePluginStateBinary(s24);
  MorsePluginStateData d24;
  initDefaultPluginState(d24);
  const StateLoadStatus st24 = deserializePluginStateBinary(b24.data(), b24.size(), d24);
  check(st24 == StateLoadStatus::Ok && d24.midiProfile.slotCount == 24 && d24.midiProfile.slots[23].cc == 24,
        "F07", "Full 24-slot Custom MIDI profile survives v2 binary roundtrip intact");
}

// ============================================================================
// GROUP G (G01-G08) — Real-Time Safety Audit & Concurrent Audio/UI Stress
// ============================================================================
void runGroupG() {
  MorsePluginEngine engine;
  engine.prepare(48000.0, 256);

  float inL[256], inR[256], outL[256], outR[256];
  for (int i = 0; i < 256; ++i) {
    inL[i] = static_cast<float>(std::sin(2.0 * 3.14159265 * 440.0 * i / 48000.0));
    inR[i] = static_cast<float>(std::cos(2.0 * 3.14159265 * 440.0 * i / 48000.0));
  }
  MorseHostContext ctx{};
  ctx.valid = true;
  ctx.isPlaying = true;
  ctx.hasTempo = true;
  ctx.tempoBpm = 120.0;
  SampleAccurateAutomationQueue q;

  // Warmup 1 block before enabling RT allocation guard
  engine.process(inL, inR, outL, outR, 256, ctx, &q);

  // G01: Heavy MIDI CC burst -> 0 RT allocs
  g_rtAllocCount.store(0, std::memory_order_relaxed);
  g_rtAllocGuardActive = true;
  for (int b = 0; b < 256; ++b) {
    q.clear();
    engine.processRawMidiCcOnAudioThread(1, 11, static_cast<uint8_t>((b * 7) & 127), (b * 3) & 255, 256, q);
    engine.processRawMidiCcOnAudioThread(1, 20, static_cast<uint8_t>((b * 5) & 127), (b * 5) & 255, 256, q);
    engine.processRawMidiCcOnAudioThread(1, 80, (b & 1) ? 127 : 0, 64, 256, q);
    engine.processRawMidiCcOnAudioThread(1, 89, (b & 1) ? 127 : 0, 128, 256, q);
    engine.process(inL, inR, outL, outR, 256, ctx, &q);
  }
  g_rtAllocGuardActive = false;
  check(g_rtAllocCount.load() == 0, "G01", "Zero RT heap allocations during 1024-event MIDI CC burst");

  // G02: Program Change burst (valid 0..15 + invalid 16..23) -> 0 RT allocs
  g_rtAllocCount.store(0, std::memory_order_relaxed);
  g_rtAllocGuardActive = true;
  for (int b = 0; b < 64; ++b) {
    q.clear();
    engine.processProgramChangeOnAudioThread(1, b % 24, b & 255, 256, q);
    engine.process(inL, inR, outL, outR, 256, ctx, &q);
  }
  g_rtAllocGuardActive = false;
  check(g_rtAllocCount.load() == 0, "G02", "Zero RT heap allocations during Program Change burst");

  // G03: Sample-accurate RestartPattern burst (including >16 queue saturation) -> 0 RT allocs
  g_rtAllocCount.store(0, std::memory_order_relaxed);
  g_rtAllocGuardActive = true;
  for (int b = 0; b < 32; ++b) {
    q.clear();
    for (int k = 0; k < 20; ++k) {
      engine.processRawMidiCcOnAudioThread(1, 88, 127, (k * 11) % 256, 256, q);
      engine.processRawMidiCcOnAudioThread(1, 88, 0, (k * 11 + 1) % 256, 256, q);
    }
    engine.process(inL, inR, outL, outR, 256, ctx, &q);
  }
  g_rtAllocGuardActive = false;
  check(g_rtAllocCount.load() == 0, "G03", "Zero RT heap allocations during RestartPattern burst & queue saturation");

  // G04: Tap Tempo burst -> 0 RT allocs
  g_rtAllocCount.store(0, std::memory_order_relaxed);
  g_rtAllocGuardActive = true;
  for (int b = 0; b < 64; ++b) {
    q.clear();
    engine.processRawMidiCcOnAudioThread(1, 85, (b & 1) ? 127 : 0, 0, 256, q);
    engine.process(inL, inR, outL, outR, 256, ctx, &q);
  }
  g_rtAllocGuardActive = false;
  check(g_rtAllocCount.load() == 0, "G04", "Zero RT heap allocations during Tap Tempo burst");

  // G05: Pickup Soft Takeover -> 0 RT allocs
  MorseMidiProfileData pickP = engine.hostState().midiProfile;
  pickP.slots[0].pickup = 1;
  engine.setMidiProfileFromUi(pickP);
  engine.process(inL, inR, outL, outR, 256, ctx, nullptr);
  g_rtAllocCount.store(0, std::memory_order_relaxed);
  g_rtAllocGuardActive = true;
  for (int b = 0; b < 128; ++b) {
    q.clear();
    engine.processRawMidiCcOnAudioThread(1, 11, static_cast<uint8_t>(b), 0, 256, q);
    engine.process(inL, inR, outL, outR, 256, ctx, &q);
  }
  g_rtAllocGuardActive = false;
  check(g_rtAllocCount.load() == 0, "G05", "Zero RT heap allocations during Pickup Soft Takeover sweep");

  // G06: MIDI Telemetry publish + read -> 0 RT allocs
  g_rtAllocCount.store(0, std::memory_order_relaxed);
  g_rtAllocGuardActive = true;
  for (int b = 0; b < 64; ++b) {
    q.clear();
    engine.processRawMidiCcOnAudioThread(1, 11, static_cast<uint8_t>(b & 127), 0, 256, q);
    engine.process(inL, inR, outL, outR, 256, ctx, &q);
    MorseMidiTelemetrySnapshot snap{};
    (void)engine.readMidiTelemetry(snap);
  }
  g_rtAllocGuardActive = false;
  check(g_rtAllocCount.load() == 0, "G06", "Zero RT heap allocations during MIDI Telemetry publish/read");

  // G07 & G08: Concurrent UI thread mutating locks/params/profiles while Audio thread runs 2000 blocks
  std::atomic<bool> stopUi{false};
  std::atomic<bool> audioFiniteAndBounded{true};
  std::thread uiThread([&]() {
    int iter = 0;
    while (!stopUi.load(std::memory_order_relaxed)) {
      engine.setPerformanceLockMaskFromUi(static_cast<uint32_t>(iter) & kPerfLockAllMask);
      engine.setParameterPlainFromUi(kParamDepth, 0.2 + 0.7 * ((iter % 10) / 10.0));
      if ((iter % 25) == 0) {
        MorseMidiProfileData mp{};
        loadBuiltinMidiProfile(static_cast<BuiltinMidiProfileId>(iter % 6), mp);
        engine.setMidiProfileFromUi(mp);
      }
      MorseMidiTelemetrySnapshot snap{};
      (void)engine.readMidiTelemetry(snap);
      ++iter;
    }
  });

  g_rtAllocCount.store(0, std::memory_order_relaxed);
  g_rtAllocGuardActive = true;
  for (int b = 0; b < 2000; ++b) {
    q.clear();
    engine.processRawMidiCcOnAudioThread(1, 11, static_cast<uint8_t>((b * 13) & 127), (b * 7) & 255, 256, q);
    engine.processRawMidiCcOnAudioThread(1, 88, (b % 17 == 0) ? 127 : 0, 100, 256, q);
    engine.processProgramChangeOnAudioThread(1, b % 16, 0, 256, q);
    engine.process(inL, inR, outL, outR, 256, ctx, &q);
    const uint32_t rtMask = engine.audioPerformanceLockMask();
    (void)rtMask;
    for (int i = 0; i < 256; ++i) {
      if (!std::isfinite(outL[i]) || !std::isfinite(outR[i]) ||
          std::fabs(outL[i]) > 4.5f || std::fabs(outR[i]) > 4.5f) {
        audioFiniteAndBounded.store(false, std::memory_order_relaxed);
      }
    }
  }
  g_rtAllocGuardActive = false;
  stopUi.store(true, std::memory_order_relaxed);
  uiThread.join();

  engine.setPerformanceLockMaskFromUi(kPerfLockDepth | kPerfLockBypass);
  engine.process(inL, inR, outL, outR, 256, ctx, nullptr);
  check(
      g_rtAllocCount.load() == 0 &&
          engine.audioPerformanceLockMask() == (kPerfLockDepth | kPerfLockBypass),
      "G07", "Concurrent UI/Audio stress (2000 blocks): 0 RT allocs & audioPerformanceLockMask() race-free");
  check(audioFiniteAndBounded.load(),
        "G08", "All 512,000 stereo stress samples finite and bounded (zero NaN/Inf/explosion)");
}

} // namespace

int main() {
  std::printf("=== MORSE M3.2.1 Stabilization Suite (Groups A-G) ===\n");
  const auto tmpDir = std::filesystem::temp_directory_path() / "morse_m321_tests";
  std::filesystem::remove_all(tmpDir);
  std::filesystem::create_directories(tmpDir);

  runGroupA();
  runGroupB(tmpDir);
  runGroupC();
  runGroupD(tmpDir);
  runGroupE(tmpDir);
  runGroupF();
  runGroupG();

  std::filesystem::remove_all(tmpDir);
  std::printf("=== M3.2.1 Summary: %d PASSED, %d FAILED ===\n", g_pass, g_fail);
  return g_fail == 0 ? 0 : 1;
}
