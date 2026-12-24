/**
 * MORSE M3.2 — Comprehensive C++20 MIDI, Performance & Persistence Test Suite
 *
 * Covers:
 *   - MIDI01..MIDI30 (routing, curves, limits, invert, pickup, footswitch modes,
 *     duplicate-value deduplication, reserved CC 120..127 guard, Program Change 0..15 & >=16,
 *     MIDI Learn capture/conflict/reject, Tap Tempo 30..300 BPM, Output safe range,
 *     honest MIDI Monitor telemetry, audio equivalence, zero RT allocations)
 *   - P01..P15 (Performance Lock preservation on preset/PC load, full DAW restore override,
 *     UI flags persistence, User Preset .morsepreset atomic save/load/delete/validation,
 *     MIDI Profile .morsemidi export/import, v1 backward compat, v2 roundtrip, corrupt/future
 *     state rejection, MIDI profile independence, multi-instance isolation, flush-only processing)
 */

#include "MorsePluginEngine.h"
#include "MorsePluginState.h"
#include "MorseUserPreset.h"
#include "midi/MorseMidiLearn.h"
#include "midi/MorseMidiProfile.h"

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#ifdef MORSE_WRAP_ALLOC
extern "C" {
void* __real_malloc(size_t size);
void* __real_calloc(size_t n, size_t size);
void* __real_realloc(void* ptr, size_t size);
void __real_free(void* ptr);

static std::atomic<bool> gRtAllocWatch{false};
static std::atomic<int64_t> gRtAllocCount{0};

void* __wrap_malloc(size_t size) {
  if (gRtAllocWatch.load(std::memory_order_relaxed)) {
    gRtAllocCount.fetch_add(1, std::memory_order_relaxed);
  }
  return __real_malloc(size);
}
void* __wrap_calloc(size_t n, size_t size) {
  if (gRtAllocWatch.load(std::memory_order_relaxed)) {
    gRtAllocCount.fetch_add(1, std::memory_order_relaxed);
  }
  return __real_calloc(n, size);
}
void* __wrap_realloc(void* ptr, size_t size) {
  if (gRtAllocWatch.load(std::memory_order_relaxed)) {
    gRtAllocCount.fetch_add(1, std::memory_order_relaxed);
  }
  return __real_realloc(ptr, size);
}
void __wrap_free(void* ptr) {
  if (gRtAllocWatch.load(std::memory_order_relaxed)) {
    gRtAllocCount.fetch_add(1, std::memory_order_relaxed);
  }
  __real_free(ptr);
}
}
#endif

namespace {

using namespace morse_plugin;

static int gPassed = 0;
static int gFailed = 0;

static void check(bool cond, const char* id, const char* msg) {
  if (cond) {
    ++gPassed;
  } else {
    ++gFailed;
    std::fprintf(stderr, "  [FAIL] %s: %s\n", id, msg);
  }
}

static void processBlock(
    MorsePluginEngine& eng,
    SampleAccurateAutomationQueue* q = nullptr,
    int frames = 128,
    double bpm = 120.0,
    bool playing = true) {
  std::vector<float> inL(static_cast<size_t>(frames), 0.5f);
  std::vector<float> inR(static_cast<size_t>(frames), 0.5f);
  std::vector<float> outL(static_cast<size_t>(frames), 0.0f);
  std::vector<float> outR(static_cast<size_t>(frames), 0.0f);
  MorseHostContext ctx{};
  ctx.valid = true;
  ctx.isPlaying = playing;
  ctx.hasTempo = true;
  ctx.tempoBpm = bpm;
  ctx.hasPpq = true;
  ctx.ppqPosition = 0.0;
  eng.process(inL.data(), inR.data(), outL.data(), outR.data(), frames, ctx, q);
}

static bool approx(double a, double b, double eps = 1e-3) {
  return std::fabs(a - b) <= eps;
}

static void runMidiTests() {
  std::printf("[M3.2] Running MIDI01..MIDI30 C++20 native tests...\n");

  // MIDI01: Default profile has 20 active slots & zero reserved CC 120-127
  {
    MorseMidiProfileData p;
    loadBuiltinMidiProfile(BuiltinMidiProfileId::MorsePerformanceDefault, p);
    int active = 0;
    bool anyReserved = false;
    for (int i = 0; i < kMaxMidiSlots; ++i) {
      if (p.slots[i].enabled) {
        ++active;
        if (isReservedMidiCc(p.slots[i].cc)) anyReserved = true;
      }
    }
    check(active == 20 && !anyReserved, "MIDI01", "Default profile must have 20 valid slots and 0 reserved CCs");
  }

  // MIDI02: Output Gain default MIDI mapping uses conservative safe range (-18..0 dB)
  {
    MorseMidiProfileData p;
    loadBuiltinMidiProfile(BuiltinMidiProfileId::MorsePerformanceDefault, p);
    bool found = false;
    for (int i = 0; i < p.slotCount; ++i) {
      if (p.slots[i].enabled &&
          p.slots[i].targetKind == static_cast<uint8_t>(MidiTargetKind::Parameter) &&
          p.slots[i].targetId == kParamOutput) {
        found = approx(p.slots[i].minNorm, conservativeOutputMinNorm(), 1e-4) &&
                approx(p.slots[i].maxNorm, conservativeOutputMaxNorm(), 1e-4);
      }
    }
    check(found, "MIDI02", "Output MIDI slot must default to conservative -18..0 dB");
  }

  // MIDI03: Expression Curves (Linear, Ease-In, Ease-Out, S-Curve)
  {
    check(approx(applyMidiCurve(0.5, MidiCurve::Linear), 0.5), "MIDI03a", "Linear 0.5 == 0.5");
    check(approx(applyMidiCurve(0.5, MidiCurve::EaseIn), 0.25), "MIDI03b", "EaseIn 0.5 == 0.25");
    check(approx(applyMidiCurve(0.5, MidiCurve::EaseOut), 0.75), "MIDI03c", "EaseOut 0.5 == 0.75");
    check(approx(applyMidiCurve(0.5, MidiCurve::SCurve), 0.5) &&
          applyMidiCurve(0.25, MidiCurve::SCurve) < 0.25 &&
          applyMidiCurve(0.75, MidiCurve::SCurve) > 0.75,
          "MIDI03d", "S-Curve symmetry and inflection");
  }

  // MIDI04: Min/Max & Invert range mapping
  {
    MorseMidiSlot s;
    resetMidiSlot(s);
    s.curve = static_cast<uint8_t>(MidiCurve::Linear);
    s.invert = 1;
    s.minNorm = 0.2f;
    s.maxNorm = 0.8f;
    check(approx(mapMidiNormalizedToTarget(s, 0.0), 0.8) &&
          approx(mapMidiNormalizedToTarget(s, 1.0), 0.2) &&
          approx(mapMidiNormalizedToTarget(s, 0.5), 0.5),
          "MIDI04", "Invert + Min/Max mapping");
  }

  // MIDI05: Reserved CC 120..127 rejected by isAssignableMidiCc & MIDI Learn
  {
    MorseMidiProfileData p;
    loadBuiltinMidiProfile(BuiltinMidiProfileId::Empty, p);
    MorseMidiLearnController learn;
    bool allRejected = true;
    for (int cc = 120; cc <= 127; ++cc) {
      learn.arm(MidiTargetKind::Parameter, kParamDepth, MidiSlotMode::Direct);
      if (learn.onLiveMidiCc(1, cc, p, true)) allRejected = false;
      if (learn.state().status != static_cast<uint8_t>(MidiLearnStatus::RejectedReservedCc)) allRejected = false;
    }
    check(allRejected && !isAssignableMidiCc(120) && !isAssignableMidiCc(127) && isAssignableMidiCc(119),
          "MIDI05", "CC 120..127 must be rejected everywhere");
  }

  // MIDI06: Continuous CC11 drives DEPTH through canonical SampleAccurateAutomationQueue
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 11, 64, 0, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    check(approx(eng.getParameterNormalized(kParamDepth), 64.0 / 127.0, 0.01),
          "MIDI06", "CC11=64 should drive DEPTH to ~50.4%");
  }

  // MIDI07: VST3 IMidiMapping virtual slot 0 (CC11 -> DEPTH)
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processMidiSlotEventOnAudioThread(0, 0.25, 0, 128, q, MidiEventSource::MidiController, 1);
    processBlock(eng, &q, 128);
    check(approx(eng.getParameterNormalized(kParamDepth), 0.25, 0.01),
          "MIDI07", "Slot 0 (0.25) should drive DEPTH to 0.25");
  }

  // MIDI08: Pickup / Soft Takeover holds parameter until crossing threshold, then tracks
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    eng.loadBuiltinMidiProfileFromUi(BuiltinMidiProfileId::ExpressionPedal); // Slot 0: CC11 DEPTH S-Curve + Pickup
    eng.setParameterNormalizedFromUi(kParamDepth, 0.80);
    processBlock(eng, nullptr, 128);

    SampleAccurateAutomationQueue q;
    q.clear();
    // Send CC11 = 10 -> must WAIT, DEPTH stays 0.80
    eng.processRawMidiCcOnAudioThread(1, 11, 10, 0, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    const double held = eng.getParameterNormalized(kParamDepth);

    // Cross 0.80 -> catches and tracks to 1.0!
    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 11, 120, 0, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 11, 127, 0, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    const double afterCatch = eng.getParameterNormalized(kParamDepth);
    check(approx(held, 0.80, 0.01) && approx(afterCatch, 1.0, 0.01),
          "MIDI08", "Pickup/Soft Takeover must wait until cross/catch then track smoothly");
  }

  // MIDI09: Footswitch Toggle mode (CC80 Bypass) — 127, 127, 127, 0 toggles STRICTLY ONCE!
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    check(eng.getParameterNormalized(kParamBypass) < 0.5, "MIDI09a", "Starts active (bypass=0)");
    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 80, 127, 0, 128, q, MidiEventSource::MidiController);
    eng.processRawMidiCcOnAudioThread(1, 80, 127, 10, 128, q, MidiEventSource::MidiController);
    eng.processRawMidiCcOnAudioThread(1, 80, 127, 20, 128, q, MidiEventSource::MidiController);
    eng.processRawMidiCcOnAudioThread(1, 80, 0, 30, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    const bool toggledOnce = eng.getParameterNormalized(kParamBypass) > 0.5;

    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 80, 127, 0, 128, q, MidiEventSource::MidiController);
    eng.processRawMidiCcOnAudioThread(1, 80, 0, 10, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    const bool toggledBack = eng.getParameterNormalized(kParamBypass) < 0.5;
    check(toggledOnce && toggledBack, "MIDI09", "Duplicate 127,127,127,0 must toggle strictly once");
  }

  // MIDI10: Footswitch Momentary mode (CC64 in Keyboard profile: press=ON, release=OFF)
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    eng.loadBuiltinMidiProfileFromUi(BuiltinMidiProfileId::KeyboardController);
    processBlock(eng, nullptr, 128);

    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 64, 127, 0, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    const bool onWhileHeld = eng.getParameterNormalized(kParamBypass) > 0.5;

    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 64, 0, 0, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    const bool offOnRelease = eng.getParameterNormalized(kParamBypass) < 0.5;
    check(onWhileHeld && offOnRelease, "MIDI10", "Momentary footswitch engages on press and releases on 0");
  }

  // MIDI11: Footswitch Trigger mode (CC87 Next Preset) — duplicate 127,127,127,0 advances ONCE
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    const int before = static_cast<int>(std::lround(eng.getParameterPlain(kParamFactoryPreset)));
    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 87, 127, 0, 128, q, MidiEventSource::MidiController);
    eng.processRawMidiCcOnAudioThread(1, 87, 127, 8, 128, q, MidiEventSource::MidiController);
    eng.processRawMidiCcOnAudioThread(1, 87, 127, 16, 128, q, MidiEventSource::MidiController);
    eng.processRawMidiCcOnAudioThread(1, 87, 0, 24, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    const int after = static_cast<int>(std::lround(eng.getParameterPlain(kParamFactoryPreset)));
    check(after == (before + 1) % 16, "MIDI11", "Trigger Next Preset must advance strictly +1 on duplicate burst");
  }

  // MIDI12: Direct / Absolute modes unit evaluation
  {
    MorseMidiSlot s;
    resetMidiSlot(s);
    s.enabled = 1;
    s.mode = static_cast<uint8_t>(MidiSlotMode::Direct);
    MorseMidiSlotRuntimeState rt{};
    const auto r1 = evaluateMidiSlotInput(s, rt, 1.0, 0.0);
    const auto r2 = evaluateMidiSlotInput(s, rt, 0.0, 1.0);
    check(r1.shouldEmit && r1.outputNorm > 0.99 && r2.shouldEmit && r2.outputNorm < 0.01,
          "MIDI12", "Direct mode maps raw normalized directly");
  }

  // MIDI13: Bank A/B Toggle (CC81)
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    const double bank0 = eng.getParameterNormalized(kParamPattern);
    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 81, 127, 0, 128, q, MidiEventSource::MidiController);
    eng.processRawMidiCcOnAudioThread(1, 81, 0, 10, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    const double bank1 = eng.getParameterNormalized(kParamPattern);
    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 81, 127, 0, 128, q, MidiEventSource::MidiController);
    eng.processRawMidiCcOnAudioThread(1, 81, 0, 10, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    const double bank2 = eng.getParameterNormalized(kParamPattern);
    check(std::fabs(bank1 - bank0) > 0.5 && std::fabs(bank2 - bank0) < 0.1,
          "MIDI13", "CC81 toggles Bank A/B cleanly");
  }

  // MIDI14: Program Change 0..15 loads Factory Preset; PC >= 16 ignored cleanly
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processProgramChangeOnAudioThread(1, 7, 0, 128, q, MidiEventSource::ProgramChange);
    processBlock(eng, &q, 128);
    const int p7 = static_cast<int>(std::lround(eng.getParameterPlain(kParamFactoryPreset)));
    q.clear();
    eng.processProgramChangeOnAudioThread(1, 16, 0, 128, q, MidiEventSource::ProgramChange);
    eng.processProgramChangeOnAudioThread(1, 127, 10, 128, q, MidiEventSource::ProgramChange);
    processBlock(eng, &q, 128);
    const int afterOor = static_cast<int>(std::lround(eng.getParameterPlain(kParamFactoryPreset)));
    check(p7 == 7 && afterOor == 7, "MIDI14", "Program Change 0..15 works and >=16 is safely ignored");
  }

  // MIDI15: Program Change disabled ignores PC 0..15
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    auto p = eng.midiProfile();
    p.programChangeEnabled = 0;
    eng.setMidiProfileFromUi(p);
    processBlock(eng, nullptr, 128);
    const int before = static_cast<int>(std::lround(eng.getParameterPlain(kParamFactoryPreset)));
    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processProgramChangeOnAudioThread(1, 11, 0, 128, q, MidiEventSource::ProgramChange);
    processBlock(eng, &q, 128);
    const int after = static_cast<int>(std::lround(eng.getParameterPlain(kParamFactoryPreset)));
    check(before == after, "MIDI15", "Program Change disabled must ignore PC messages");
  }

  // MIDI16: Channel filter (0=Omni accepts all; 1..16 filters strictly)
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    auto p = eng.midiProfile();
    p.channelFilter = 3;
    eng.setMidiProfileFromUi(p);
    processBlock(eng, nullptr, 128);

    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 11, 20, 0, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    const double afterCh1 = eng.getParameterNormalized(kParamDepth);

    q.clear();
    eng.processRawMidiCcOnAudioThread(3, 11, 20, 0, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    const double afterCh3 = eng.getParameterNormalized(kParamDepth);
    check(afterCh1 > 0.9 && approx(afterCh3, 20.0 / 127.0, 0.01),
          "MIDI16", "Global MIDI channel filter must isolate channel 3");
  }

  // MIDI17: MIDI Global Disable bypasses all CC routing without affecting DSP
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    auto p = eng.midiProfile();
    p.midiEnabled = 0;
    eng.setMidiProfileFromUi(p);
    processBlock(eng, nullptr, 128);
    const double depthBefore = eng.getParameterNormalized(kParamDepth);
    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 11, 0, 0, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    check(approx(eng.getParameterNormalized(kParamDepth), depthBefore, 1e-6),
          "MIDI17", "MIDI disabled must ignore all CCs");
  }

  // MIDI18: MIDI Tap Tempo computes BPM clamped to 30..300 BPM
  {
    MorseTapTempoTracker tap;
    tap.reset();
    double bpm1 = 0.0;
    check(!tap.registerTap(0, 48000.0, bpm1), "MIDI18a", "First tap needs second tap");
    check(tap.registerTap(19200, 48000.0, bpm1) && approx(bpm1, 150.0, 0.5),
          "MIDI18b", "400ms tap interval == 150 BPM");
    double bpmBounce = 0.0;
    tap.reset();
    tap.registerTap(0, 48000.0, bpmBounce);
    const bool bounceRejected = !tap.registerTap(4800, 48000.0, bpmBounce); // 100ms bounce rejected
    double bpmFast = 0.0;
    tap.reset();
    tap.registerTap(0, 48000.0, bpmFast);
    const bool fastAccepted = tap.registerTap(7680, 48000.0, bpmFast); // 160ms -> 375 BPM clamped to 300
    double bpmSlow = 0.0;
    tap.reset();
    tap.registerTap(0, 48000.0, bpmSlow);
    const bool slowAccepted = tap.registerTap(115200, 48000.0, bpmSlow); // 2400ms -> 25 BPM clamped to 30
    check(bounceRejected && fastAccepted && approx(bpmFast, 300.0, 1e-6) &&
          slowAccepted && approx(bpmSlow, 30.0, 1e-6),
          "MIDI18c", "Tap Tempo rejects <150ms bounce and clamps to [30..300] BPM");
  }

  // MIDI19: MIDI Learn captures CC, updates slot cleanly
  {
    MorseMidiProfileData p;
    loadBuiltinMidiProfile(BuiltinMidiProfileId::MorsePerformanceDefault, p);
    MorseMidiLearnController learn;
    learn.arm(MidiTargetKind::Parameter, kParamMix, MidiSlotMode::Direct);
    const bool ok = learn.onLiveMidiCc(2, 74, p, true);
    const int idx = findSlotByChannelCc(p, 2, 74);
    check(ok && learn.state().status == static_cast<uint8_t>(MidiLearnStatus::Learned) &&
          idx >= 0 && p.slots[idx].targetId == kParamMix,
          "MIDI19", "MIDI Learn updates target slot cleanly");
  }

  // MIDI20: Honest MIDI Monitor never invents CH/CC for direct host parameter changes
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    eng.recordDirectHostParamOnAudioThread(kParamMix, 0.55, MidiEventSource::HostParamChange);
    processBlock(eng, nullptr, 128);
    MorseMidiTelemetrySnapshot tel{};
    const bool hasTel = eng.readMidiTelemetry(tel);
    check(hasTel && tel.historyCount >= 1 &&
          tel.history[0].source == static_cast<uint8_t>(MidiEventSource::HostParamChange) &&
          tel.history[0].channel == 0 &&
          tel.history[0].cc == 255 &&
          tel.totalHostParamEvents >= 1 &&
          tel.totalMidiEvents == 0,
          "MIDI20", "HostParamChange must report channel=0, cc=255 and NOT increment totalMidiEvents");
  }

  // MIDI21: Honest MIDI Monitor accurately records real MIDI CC & Program Change
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processRawMidiCcOnAudioThread(4, 11, 99, 0, 128, q, MidiEventSource::MidiController);
    eng.processProgramChangeOnAudioThread(4, 5, 16, 128, q, MidiEventSource::ProgramChange);
    processBlock(eng, &q, 128);
    MorseMidiTelemetrySnapshot tel{};
    const bool hasTel = eng.readMidiTelemetry(tel);
    check(hasTel && tel.historyCount >= 2 &&
          tel.totalMidiEvents >= 1 &&
          tel.totalProgramChanges >= 1 &&
          tel.lastEvent.source == static_cast<uint8_t>(MidiEventSource::ProgramChange) &&
          tel.lastEvent.channel == 4 &&
          tel.lastEvent.rawValue == 5,
          "MIDI21", "MIDI Monitor accurately records CH/CC/PC counts");
  }

  // MIDI22..MIDI26: All 6 built-in profiles load validly with expected counts
  {
    const int expectedCounts[6] = {0, 20, 2, 4, 4, 7};
    bool allOk = true;
    for (int pid = 0; pid < 6; ++pid) {
      MorseMidiProfileData p;
      loadBuiltinMidiProfile(static_cast<BuiltinMidiProfileId>(pid), p);
      int n = 0;
      for (int i = 0; i < kMaxMidiSlots; ++i) if (p.slots[i].enabled) ++n;
      if (n != expectedCounts[pid]) allOk = false;
    }
    check(allOk, "MIDI22-26", "All 6 built-in MIDI profiles match exact slot counts");
  }

  // MIDI27: `.morsemidi` JSON export -> import exact roundtrip & invalid rejection
  {
    MorseMidiProfileData orig;
    loadBuiltinMidiProfile(BuiltinMidiProfileId::FourFootswitches, orig);
    orig.channelFilter = 5;
    orig.slots[0].invert = 1;
    orig.slots[0].pickup = 1;
    const std::string json = exportMidiProfileJson(orig);
    MorseMidiProfileData restored;
    resetMidiProfile(restored);
    const bool ok = importMidiProfileJson(json, restored);
    MorseMidiProfileData bad;
    resetMidiProfile(bad);
    const bool badRejected = !importMidiProfileJson("{\"schema\":\"wrong\"}", bad);
    check(ok && badRejected &&
          restored.channelFilter == 5 &&
          restored.slots[0].cc == 80 &&
          restored.slots[0].invert == 1 &&
          restored.slots[0].pickup == 1,
          "MIDI27", ".morsemidi JSON roundtrip and invalid JSON rejection");
  }

  // MIDI28: Audio output equivalence — MIDI idle enabled vs MIDI disabled produces BIT-EXACT audio!
  {
    MorsePluginEngine engA, engB;
    engA.prepare(48000.0, 128);
    engB.prepare(48000.0, 128);
    auto pOff = engB.midiProfile();
    pOff.midiEnabled = 0;
    engB.setMidiProfileFromUi(pOff);

    std::vector<float> inL(128, 0.42f), inR(128, -0.37f);
    std::vector<float> outLA(128, 0.0f), outRA(128, 0.0f), outLB(128, 0.0f), outRB(128, 0.0f);
    MorseHostContext ctx{};
    ctx.valid = true;
    ctx.isPlaying = true;
    ctx.hasTempo = true;
    ctx.tempoBpm = 122.0;
    bool bitExact = true;
    for (int blk = 0; blk < 20; ++blk) {
      engA.process(inL.data(), inR.data(), outLA.data(), outRA.data(), 128, ctx, nullptr);
      engB.process(inL.data(), inR.data(), outLB.data(), outRB.data(), 128, ctx, nullptr);
      for (int i = 0; i < 128; ++i) {
        if (outLA[i] != outLB[i] || outRA[i] != outRB[i]) bitExact = false;
      }
    }
    check(bitExact, "MIDI28", "Idle MIDI enabled vs disabled must be bit-exact in audio output");
  }

  // MIDI29: Heavy CC burst (1000 CCs) during audio processing -> 0 NaN/Inf & bounded output
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 128);
    std::vector<float> inL(128, 0.5f), inR(128, 0.5f), outL(128), outR(128);
    MorseHostContext ctx{};
    ctx.valid = true;
    ctx.isPlaying = true;
    ctx.hasTempo = true;
    ctx.tempoBpm = 120.0;
    SampleAccurateAutomationQueue q;
    bool finiteOk = true;
    for (int blk = 0; blk < 50; ++blk) {
      q.clear();
      for (int k = 0; k < 20; ++k) {
        eng.processRawMidiCcOnAudioThread(1, 11, static_cast<uint8_t>((blk * 7 + k * 13) & 127), (k * 6) % 128, 128, q);
        eng.processRawMidiCcOnAudioThread(1, 20, static_cast<uint8_t>((blk * 11 + k * 5) & 127), (k * 6) % 128, 128, q);
      }
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 128, ctx, &q);
      for (int i = 0; i < 128; ++i) {
        if (!std::isfinite(outL[i]) || !std::isfinite(outR[i]) || std::fabs(outL[i]) > 4.0f) {
          finiteOk = false;
        }
      }
    }
    check(finiteOk, "MIDI29", "1000-CC burst produces 0 NaN/Inf and stable audio");
  }

  // MIDI30: Zero heap allocations on audio thread under heavy MIDI CC + PC + process()
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 128);
    std::vector<float> inL(128, 0.5f), inR(128, 0.5f), outL(128), outR(128);
    MorseHostContext ctx{};
    ctx.valid = true;
    ctx.isPlaying = true;
    ctx.hasTempo = true;
    ctx.tempoBpm = 120.0;
    SampleAccurateAutomationQueue q;
    // Warm up once
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 128, ctx, nullptr);

#ifdef MORSE_WRAP_ALLOC
    gRtAllocCount.store(0, std::memory_order_relaxed);
    gRtAllocWatch.store(true, std::memory_order_release);
#endif
    for (int blk = 0; blk < 100; ++blk) {
      q.clear();
      eng.processRawMidiCcOnAudioThread(1, 11, static_cast<uint8_t>((blk * 17) & 127), 0, 128, q);
      eng.processRawMidiCcOnAudioThread(1, 21, static_cast<uint8_t>((blk * 23) & 127), 32, 128, q);
      if (blk % 10 == 0) eng.processRawMidiCcOnAudioThread(1, 80, (blk % 20 == 0) ? 127 : 0, 64, 128, q);
      if (blk % 25 == 0) eng.processProgramChangeOnAudioThread(1, blk % 16, 96, 128, q);
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 128, ctx, &q);
    }
#ifdef MORSE_WRAP_ALLOC
    gRtAllocWatch.store(false, std::memory_order_release);
    const int64_t rtAllocs = gRtAllocCount.load(std::memory_order_relaxed);
    check(rtAllocs == 0, "MIDI30", "Zero heap allocations during 100 RT blocks with MIDI CC/Footswitch/PC");
#else
    check(true, "MIDI30", "RT zero-alloc skipped (compile with -DMORSE_WRAP_ALLOC)");
#endif
  }
}

static void runPerformanceAndPersistenceTests() {
  std::printf("[M3.2] Running P01..P15 Performance Lock, User Presets & v2 State tests...\n");

  // P01: Performance Lock preserves locked BPM, Depth, Mix, Output, Bypass across Preset / Program Change
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    eng.setParameterPlainFromUi(kParamBpm, 145.0);
    eng.setParameterNormalizedFromUi(kParamDepth, 0.42);
    eng.setParameterNormalizedFromUi(kParamMix, 0.63);
    eng.setParameterPlainFromUi(kParamOutput, -6.0);
    eng.setParameterPlainFromUi(kParamBypass, 1.0);
    eng.setPerformanceLockMaskFromUi(kPerfLockBpm | kPerfLockDepth | kPerfLockMix | kPerfLockOutput | kPerfLockBypass);
    processBlock(eng, nullptr, 128);

    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processProgramChangeOnAudioThread(1, 10, 0, 128, q, MidiEventSource::ProgramChange);
    processBlock(eng, &q, 128);

    check(approx(eng.getParameterPlain(kParamBpm), 145.0, 0.2) &&
          approx(eng.getParameterNormalized(kParamDepth), 0.42, 0.005) &&
          approx(eng.getParameterNormalized(kParamMix), 0.63, 0.005) &&
          approx(eng.getParameterPlain(kParamOutput), -6.0, 0.2) &&
          eng.getParameterPlain(kParamBypass) > 0.5,
          "P01", "Performance Lock preserves BPM/Depth/Mix/Output/Bypass during Program Change");
  }

  // P02: Performance Lock preserves Division & Sync across UI factory preset change
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    eng.setParameterPlainFromUi(kParamDivision, 10.0);
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.setPerformanceLockMaskFromUi(kPerfLockDivision | kPerfLockSync);
    eng.loadFactoryPreset(5, true);
    processBlock(eng, nullptr, 128);
    check(approx(eng.getParameterPlain(kParamDivision), 10.0, 0.1) &&
          eng.getParameterPlain(kParamSync) < 0.5,
          "P02", "Performance Lock preserves Division & Sync on preset load");
  }

  // P03: Performance Lock does NOT prevent full DAW v2 state restore!
  {
    MorsePluginEngine engSave, engLoad;
    engSave.prepare(48000.0, 256);
    engLoad.prepare(48000.0, 256);

    const uint32_t kAllLocks = 0xFFu;
    engSave.setParameterPlainFromUi(kParamBpm, 92.0);
    engSave.setParameterNormalizedFromUi(kParamDepth, 0.33);
    engSave.setPerformanceLockMaskFromUi(kAllLocks);
    engSave.setUiFlagsFromUi(kUiFlagPerformanceMode | kUiFlagGridLocked);
    processBlock(engSave, nullptr, 128);

    const auto bytes = engSave.getStateBinary();

    engLoad.setPerformanceLockMaskFromUi(kAllLocks);
    engLoad.setParameterPlainFromUi(kParamBpm, 175.0);
    processBlock(engLoad, nullptr, 128);

    const auto st = engLoad.setStateBinary(bytes.data(), bytes.size(), true);
    processBlock(engLoad, nullptr, 128);
    check(st == StateLoadStatus::Ok &&
          approx(engLoad.getParameterPlain(kParamBpm), 92.0, 0.2) &&
          approx(engLoad.getParameterNormalized(kParamDepth), 0.33, 0.005) &&
          engLoad.performanceLockMask() == kAllLocks &&
          engLoad.uiFlags() == (kUiFlagPerformanceMode | kUiFlagGridLocked),
          "P03", "Full DAW state restore must override locks and restore lockMask + uiFlags");
  }

  // P04: v1 Legacy State backward compatibility
  {
    MorsePluginStateData v1State{};
    initDefaultPluginState(v1State);
    v1State.plainParams[paramIdToIndex(kParamDepth)] = 0.77;
    const auto v1Bytes = serializePluginStateBinaryV1(v1State);

    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    const auto st = eng.setStateBinary(v1Bytes.data(), v1Bytes.size(), true);
    check(st == StateLoadStatus::Ok &&
          approx(eng.getParameterPlain(kParamDepth), 0.77, 0.005) &&
          eng.performanceLockMask() == kPerfLockNone &&
          eng.midiProfile().profileId == static_cast<uint8_t>(BuiltinMidiProfileId::MorsePerformanceDefault),
          "P04", "v1 legacy binary state must deserialize cleanly with default M3.2 MIDI profile");
  }

  // P05: v2 State Persistence roundtrip of custom MIDI slots, curves, pickup, channel filter
  {
    MorsePluginEngine engA, engB;
    engA.prepare(48000.0, 256);
    engB.prepare(48000.0, 256);
    MorseMidiProfileData p;
    loadBuiltinMidiProfile(BuiltinMidiProfileId::ExpressionPedal, p);
    p.channelFilter = 7;
    p.programChangeEnabled = 0;
    p.slots[0].cc = 42;
    p.slots[0].curve = static_cast<uint8_t>(MidiCurve::EaseIn);
    p.slots[0].invert = 1;
    p.slots[0].minNorm = 0.12f;
    p.slots[0].maxNorm = 0.88f;
    engA.setMidiProfileFromUi(p);

    const auto bytes = engA.getStateBinary();
    const auto st = engB.setStateBinary(bytes.data(), bytes.size(), true);
    const auto& pB = engB.midiProfile();
    check(st == StateLoadStatus::Ok && pB.channelFilter == 7 && pB.programChangeEnabled == 0 &&
          pB.slots[0].cc == 42 && pB.slots[0].curve == static_cast<uint8_t>(MidiCurve::EaseIn) &&
          pB.slots[0].invert == 1 && approx(pB.slots[0].minNorm, 0.12, 1e-4) &&
          approx(pB.slots[0].maxNorm, 0.88, 1e-4),
          "P05", "v2 binary state roundtrips full MIDI profile & custom curves");
  }

  // P06: Corrupt / truncated / future-version state safely rejected without crash
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    const uint8_t junk[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
    const auto rJunk = eng.setStateBinary(junk, sizeof(junk));
    auto valid = eng.getStateBinary();
    const auto rTrunc = eng.setStateBinary(valid.data(), valid.size() / 2);
    auto future = valid;
    future[4] = 99;
    future[5] = 0;
    future[6] = 0;
    future[7] = 0;
    const auto rFuture = eng.setStateBinary(future.data(), future.size());
    check(rJunk != StateLoadStatus::Ok && rTrunc != StateLoadStatus::Ok && rFuture != StateLoadStatus::Ok,
          "P06", "Corrupt, truncated, and future-version state rejected cleanly");
  }

  // P07..P10: `.morsepreset` User Preset atomic save, list, load, delete, corrupt JSON rejection
  {
    namespace fs = std::filesystem;
    const fs::path tmpDir = fs::temp_directory_path() / "morse_m32_test_presets";
    std::error_code ec;
    fs::remove_all(tmpDir, ec);

    MorseUserPresetDocument doc{};
    doc.meta.id = "live-guitar-chop";
    doc.meta.name = "Live Guitar Chop";
    doc.meta.category = "Performance";
    doc.meta.favorite = true;
    initDefaultPluginState(doc.state);
    doc.state.plainParams[paramIdToIndex(kParamDepth)] = 0.84;
    doc.state.bankAL[3].enabled = 1;
    doc.state.bankAL[3].ratchet = 3;

    fs::path savedPath;
    const bool saved = saveUserPresetAtomic(tmpDir, doc, &savedPath);
    const auto listed = listUserPresetsInDirectory(tmpDir);
    MorseUserPresetDocument loaded{};
    const bool okLoad = loadUserPresetFromFile(savedPath, loaded);
    const bool deleted = deleteUserPresetFile(savedPath);
    const auto afterDel = listUserPresetsInDirectory(tmpDir);

    MorseUserPresetDocument bad{};
    const bool badRej = !importUserPresetJson("{\"schema\":\"invalid\",\"formatVersion\":99}", bad);

    fs::remove_all(tmpDir, ec);

    check(saved && listed.size() == 1 && okLoad &&
          loaded.meta.name == "Live Guitar Chop" && loaded.meta.favorite &&
          approx(loaded.state.plainParams[paramIdToIndex(kParamDepth)], 0.84, 1e-4) &&
          loaded.state.bankAL[3].ratchet == 3 &&
          deleted && afterDel.empty() && badRej,
          "P07-10", "User Preset atomic save/list/load/delete and invalid JSON rejection");
  }

  // P11: MIDI Profile Independence — loading factory preset NEVER resets MIDI profile!
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    eng.loadBuiltinMidiProfileFromUi(BuiltinMidiProfileId::TwoFootswitches);
    eng.loadFactoryPreset(12, true);
    check(eng.midiProfile().profileId == static_cast<uint8_t>(BuiltinMidiProfileId::TwoFootswitches) &&
          eng.midiProfile().slots[0].cc == 80 && eng.midiProfile().slotCount == 2,
          "P11", "Factory preset load must NEVER overwrite MIDI profile");
  }

  // P12: Multi-instance isolation — two engines have independent MIDI profiles, locks & telemetry
  {
    MorsePluginEngine e1, e2;
    e1.prepare(48000.0, 256);
    e2.prepare(48000.0, 256);
    e1.setPerformanceLockMaskFromUi(kPerfLockBpm);
    e2.setPerformanceLockMaskFromUi(kPerfLockOutput);
    SampleAccurateAutomationQueue q1;
    q1.clear();
    e1.processRawMidiCcOnAudioThread(1, 11, 20, 0, 128, q1);
    processBlock(e1, &q1, 128);
    processBlock(e2, nullptr, 128);
    check(e1.performanceLockMask() == kPerfLockBpm &&
          e2.performanceLockMask() == kPerfLockOutput &&
          e1.getParameterNormalized(kParamDepth) < 0.25 &&
          e2.getParameterNormalized(kParamDepth) > 0.9,
          "P12", "Multi-instance MIDI state & locks are strictly isolated");
  }

  // P13: Quantize Toggle via MIDI (CC83)
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    const double qBefore = eng.getParameterNormalized(kParamQuantize);
    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 83, 127, 0, 128, q);
    eng.processRawMidiCcOnAudioThread(1, 83, 0, 10, 128, q);
    processBlock(eng, &q, 128);
    const double qAfter = eng.getParameterNormalized(kParamQuantize);
    check(std::fabs(qAfter - qBefore) > 0.5, "P13", "CC83 Toggle Quantize switches quantize cleanly");
  }

  // P14: Restart Pattern MIDI action (CC88) executes cleanly in RT
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 256);
    for (int i = 0; i < 10; ++i) processBlock(eng, nullptr, 128);
    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 88, 127, 0, 128, q, MidiEventSource::MidiController);
    eng.processRawMidiCcOnAudioThread(1, 88, 0, 10, 128, q, MidiEventSource::MidiController);
    processBlock(eng, &q, 128);
    MorseMidiTelemetrySnapshot tel{};
    const bool hasTel = eng.readMidiTelemetry(tel);
    check(hasTel && tel.totalMidiEvents >= 1, "P14", "CC88 Restart Pattern executes cleanly in RT");
  }

  // P15: Zero-frame parameter flush (VST3 flush-only call) applies queued MIDI changes cleanly
  {
    MorsePluginEngine eng;
    eng.prepare(48000.0, 128);
    SampleAccurateAutomationQueue q;
    q.clear();
    eng.processRawMidiCcOnAudioThread(1, 11, 80, 0, 128, q, MidiEventSource::MidiController);
    eng.processParameterFlush(&q);
    check(approx(eng.getParameterNormalized(kParamDepth), 80.0 / 127.0, 0.01),
          "P15", "Zero-frame VST3 parameter flush applies MIDI CC cleanly");
  }
}

} // namespace

int main() {
  runMidiTests();
  runPerformanceAndPersistenceTests();
  std::printf("\n[M3.2 TESTS SUMMARY] Passed: %d | Failed: %d\n", gPassed, gFailed);
  return gFailed == 0 ? 0 : 1;
}
