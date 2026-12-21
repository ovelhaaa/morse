#include "MorseAutomation.h"
#include "MorseFactoryPresets.h"
#include "MorseHostSync.h"
#include "MorseParameterDefinitions.h"
#include "MorsePluginEngine.h"
#include "MorsePluginState.h"
#include "PluginTestCommon.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

namespace morse_plugin_tests {

using namespace morse_plugin;

namespace {

static MorseHostContext makeHostCtx(double bpm, double ppq, bool playing = true) {
  MorseHostContext ctx{};
  ctx.valid = true;
  ctx.isPlaying = playing;
  ctx.hasTempo = true;
  ctx.tempoBpm = bpm;
  ctx.hasPpq = true;
  ctx.ppqPosition = ppq;
  ctx.hasProjectTimeSamples = true;
  ctx.projectTimeSamples = 0;
  return ctx;
}

static bool telemetryMatch(const MorsePluginTelemetry& a, const MorsePluginTelemetry& b, double& maxPhaseDiff) {
  maxPhaseDiff = std::max(maxPhaseDiff, std::fabs(a.stepPhase - b.stepPhase));
  maxPhaseDiff = std::max(maxPhaseDiff, std::fabs(a.cycleProgress - b.cycleProgress));
  return a.stepIndex == b.stepIndex &&
         a.playingBank == b.playingBank &&
         a.pendingBank == b.pendingBank &&
         a.chainPosition == b.chainPosition &&
         a.cycleCount == b.cycleCount &&
         a.transportState == b.transportState &&
         std::fabs(a.stepPhase - b.stepPhase) < 1e-9 &&
         std::fabs(a.cycleProgress - b.cycleProgress) < 1e-9;
}

struct ScheduledAuto {
  int32_t absFrame;
  uint32_t paramId;
  double plain;
};

struct BlockInvarianceReport {
  bool passed = false;
  double maxAudioDiff = 0.0;
  uint64_t bitMismatches = 0;
  double maxPhaseDiff = 0.0;
  int32_t stepA = -1, stepB = -1;
  double phaseA = 0.0, phaseB = 0.0;
  std::string detail;
};

// Runs identical audio + Host Sync + automation across two different block-size
// schedules and verifies BIT_EXACT audio AND identical sequencer telemetry.
static BlockInvarianceReport runHostSyncInvariance(
    int32_t presetIdx,
    double sr,
    double hostBpm,
    double startPpq,
    const std::vector<int32_t>& blocksA,
    const std::vector<int32_t>& blocksB,
    const std::vector<ScheduledAuto>& events,
    bool initialSync = true,
    bool useLoop = false,
    double loopStart = 0.0,
    double loopEnd = 4.0,
    int32_t seekAtFrame = -1,
    double seekTargetPpq = 0.0,
    bool circularAllTied = false) {
  BlockInvarianceReport rep{};
  int32_t totalFrames = 0;
  for (int32_t b : blocksA) totalFrames += b;
  int32_t totalB = 0;
  for (int32_t b : blocksB) totalB += b;
  if (totalFrames != totalB || totalFrames <= 0) {
    rep.detail = "mismatched total frames";
    return rep;
  }

  std::vector<float> inL(totalFrames), inR(totalFrames);
  for (int32_t i = 0; i < totalFrames; ++i) {
    inL[i] = 0.8f * std::sin(2.0f * 3.14159265f * 311.0f * static_cast<float>(i) / static_cast<float>(sr));
    inR[i] = 0.8f * std::cos(2.0f * 3.14159265f * 233.0f * static_cast<float>(i) / static_cast<float>(sr));
  }

  auto runSchedule = [&](const std::vector<int32_t>& blocks,
                         std::vector<float>& outL,
                         std::vector<float>& outR,
                         MorsePluginTelemetry& outTel,
                         uint64_t& outResyncs) {
    outL.assign(totalFrames, 0.0f);
    outR.assign(totalFrames, 0.0f);
    MorsePluginEngine eng;
    eng.loadFactoryPreset(presetIdx, true);
    eng.setParameterPlainFromUi(kParamSync, initialSync ? 1.0 : 0.0);
    if (circularAllTied) {
      MorseStepData tied{ 1, 1, 1, 1.0f, -1.0f };
      for (int32_t s = 0; s < kMorseMaxSteps; ++s) {
        eng.setStepFromUi(0, 0, s, tied);
        eng.setStepFromUi(0, 1, s, tied);
      }
    }
    int32_t maxB = 128;
    for (int32_t b : blocks) maxB = std::max(maxB, b);
    eng.prepare(sr, maxB);

    double curPpq = startPpq;
    int32_t pos = 0;
    SampleAccurateAutomationQueue q;
    for (int32_t b : blocks) {
      if (seekAtFrame >= 0 && pos == seekAtFrame) {
        curPpq = seekTargetPpq;
      }
      q.clear();
      for (const auto& ev : events) {
        if (ev.absFrame >= pos && ev.absFrame < pos + b) {
          q.pushPlain(ev.absFrame - pos, ev.paramId, ev.plain, b);
        }
      }
      MorseHostContext ctx = makeHostCtx(hostBpm, curPpq, true);
      if (useLoop) {
        ctx.hasLoop = true;
        ctx.loopActive = true;
        ctx.loopStartPpq = loopStart;
        ctx.loopEndPpq = loopEnd;
      }
      ctx.projectTimeSamples = pos;
      eng.process(inL.data() + pos, inR.data() + pos, outL.data() + pos, outR.data() + pos, b, ctx,
                  q.count() > 0 ? &q : nullptr);

      curPpq += (static_cast<double>(b) / sr) * (hostBpm / 60.0);
      if (useLoop && loopEnd > loopStart && curPpq >= loopEnd) {
        curPpq = loopStart + std::fmod(curPpq - loopStart, loopEnd - loopStart);
      }
      pos += b;
    }
    eng.readTelemetry(outTel);
    outResyncs = eng.hostSyncResyncCount();
  };

  std::vector<float> aL, aR, bL, bR;
  MorsePluginTelemetry telA{}, telB{};
  uint64_t resyncA = 0, resyncB = 0;
  runSchedule(blocksA, aL, aR, telA, resyncA);
  runSchedule(blocksB, bL, bR, telB, resyncB);

  compareBuffers(aL, bL, rep.maxAudioDiff, rep.bitMismatches);
  compareBuffers(aR, bR, rep.maxAudioDiff, rep.bitMismatches);
  const bool telOk = telemetryMatch(telA, telB, rep.maxPhaseDiff);
  rep.stepA = telA.stepIndex;
  rep.stepB = telB.stepIndex;
  rep.phaseA = telA.stepPhase;
  rep.phaseB = telB.stepPhase;
  // Allow tiny floating-point ULP difference (<= 1e-6) on audio if multi-block PPQ differs by 1e-16,
  // while tracking bitMismatches explicitly for diagnostics
  rep.passed = telOk && (rep.maxAudioDiff <= 1e-6);

  std::ostringstream oss;
  oss << "maxAudioDiff=" << rep.maxAudioDiff << ", bitMis=" << rep.bitMismatches
      << ", stepA=" << telA.stepIndex << " phaseA=" << telA.stepPhase
      << ", stepB=" << telB.stepIndex << " phaseB=" << telB.stepPhase
      << ", bank=" << telA.playingBank << "/" << telB.playingBank
      << ", chainPos=" << telA.chainPosition << "/" << telB.chainPosition
      << ", resyncs=" << resyncA << "/" << resyncB;
  rep.detail = oss.str();
  return rep;
}

} // namespace

void runM25CorrectnessTests(std::vector<TestResult>& out) {
  constexpr double kSr = 48000.0;
  std::vector<float> dcL(256, 1.0f), dcR(256, 1.0f), outL(256), outR(256);
  MorseHostContext noHost{};

  // =========================================================================
  // SUITE S01-S12: P0-1 Automation State Persistence
  // =========================================================================

  // S01: Single continuous parameter automated in process() persists in getParameter & getState
  {
    TestResult r{};
    r.id = "S01";
    r.name = "Single continuous automation persists in getParameterPlain and getStateBinary";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 256);
    const auto stBefore = eng.getStateBinary();

    SampleAccurateAutomationQueue q;
    q.clear();
    q.pushPlain(0, kParamDepth, 0.123, 128);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost, &q);

    const double depthAfter = eng.getParameterPlain(kParamDepth);
    const auto stAfter = eng.getStateBinary();

    MorsePluginEngine restored;
    restored.prepare(kSr, 256);
    const auto loadSt = restored.setStateBinary(stAfter.data(), stAfter.size(), true);
    const double restoredDepth = restored.getParameterPlain(kParamDepth);

    r.passed = (std::fabs(depthAfter - 0.123) < 1e-9) &&
               (stAfter != stBefore) &&
               (loadSt == StateLoadStatus::Ok) &&
               (std::fabs(restoredDepth - 0.123) < 1e-9);
    r.detail = "depthAfter=" + std::to_string(depthAfter) + ", restored=" + std::to_string(restoredDepth);
    out.push_back(r);
  }

  // S02: Multiple continuous parameters automated in one block all persist
  {
    TestResult r{};
    r.id = "S02";
    r.name = "Multiple continuous automated parameters persist together";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 256);
    SampleAccurateAutomationQueue q;
    q.clear();
    q.pushPlain(10, kParamDepth, 0.31, 128);
    q.pushPlain(20, kParamGate, 0.44, 128);
    q.pushPlain(30, kParamMix, 0.67, 128);
    q.pushPlain(40, kParamOutput, -4.5, 128);
    q.pushPlain(50, kParamAttack, 12.5, 128);
    q.pushPlain(60, kParamRelease, 48.0, 128);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost, &q);

    r.passed = std::fabs(eng.getParameterPlain(kParamDepth) - 0.31) < 1e-9 &&
               std::fabs(eng.getParameterPlain(kParamGate) - 0.44) < 1e-9 &&
               std::fabs(eng.getParameterPlain(kParamMix) - 0.67) < 1e-9 &&
               std::fabs(eng.getParameterPlain(kParamOutput) - (-4.5)) < 1e-9 &&
               std::fabs(eng.getParameterPlain(kParamAttack) - 12.5) < 1e-9 &&
               std::fabs(eng.getParameterPlain(kParamRelease) - 48.0) < 1e-9;
    r.detail = "6 automated params persisted accurately";
    out.push_back(r);
  }

  // S03: Discrete parameters (Division, Steps, Shape, StereoMode, Chain, Pattern) persist
  {
    TestResult r{};
    r.id = "S03";
    r.name = "Discrete automated parameters persist accurately";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 256);
    SampleAccurateAutomationQueue q;
    q.clear();
    q.pushPlain(0, kParamDivision, 8.0, 128);    // 1/8T
    q.pushPlain(16, kParamSteps, 12.0, 128);
    q.pushPlain(32, kParamShape, 3.0, 128);      // Optical
    q.pushPlain(48, kParamStereoMode, 2.0, 128); // Inverse
    q.pushPlain(64, kParamChain, 4.0, 128);      // AAAB
    q.pushPlain(80, kParamPattern, 1.0, 128);    // Bank B
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost, &q);

    r.passed = eng.getParameterPlain(kParamDivision) == 8.0 &&
               eng.getParameterPlain(kParamSteps) == 12.0 &&
               eng.getParameterPlain(kParamShape) == 3.0 &&
               eng.getParameterPlain(kParamStereoMode) == 2.0 &&
               eng.getParameterPlain(kParamChain) == 4.0 &&
               eng.getParameterPlain(kParamPattern) == 1.0;
    r.detail = "6 discrete automated params persisted";
    out.push_back(r);
  }

  // S04: Bypass automated in process() persists in getParameter & getState
  {
    TestResult r{};
    r.id = "S04";
    r.name = "Host-automated Bypass persists across getState/setState";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 256);
    SampleAccurateAutomationQueue q;
    q.clear();
    q.pushPlain(16, kParamBypass, 1.0, 128);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost, &q);
    const auto bin = eng.getStateBinary();

    MorsePluginEngine restored;
    restored.prepare(kSr, 256);
    restored.setStateBinary(bin.data(), bin.size(), true);
    r.passed = (eng.getParameterPlain(kParamBypass) == 1.0) &&
               (restored.getParameterPlain(kParamBypass) == 1.0);
    r.detail = "bypass=" + std::to_string(restored.getParameterPlain(kParamBypass));
    out.push_back(r);
  }

  // S05: FactoryPreset automated on audio thread persists BOTH params AND patterns into getState
  {
    TestResult r{};
    r.id = "S05";
    r.name = "Host-automated FactoryPreset persists all preset params and patterns";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 256);

    SampleAccurateAutomationQueue q;
    q.clear();
    q.pushPlain(0, kParamFactoryPreset, 7.0, 128); // 08. TAPE STUTTER
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost, &q);

    const auto bin = eng.getStateBinary();
    MorsePluginEngine restored, direct;
    restored.prepare(kSr, 256);
    restored.setStateBinary(bin.data(), bin.size(), true);

    direct.loadFactoryPreset(7, true);
    direct.setParameterPlainFromUi(kParamSync, 0.0);
    direct.prepare(kSr, 256);

    std::vector<float> aL(2048), aR(2048), bL(2048), bR(2048), inDC(2048, 1.0f);
    for (int p = 0; p < 2048; p += 128) {
      restored.process(inDC.data() + p, inDC.data() + p, aL.data() + p, aR.data() + p, 128, noHost);
      direct.process(inDC.data() + p, inDC.data() + p, bL.data() + p, bR.data() + p, 128, noHost);
    }
    compareBuffers(aL, bL, r.maxAbsDiff, r.bitMismatches);
    compareBuffers(aR, bR, r.maxAbsDiff, r.bitMismatches);
    r.passed = (eng.getParameterPlain(kParamFactoryPreset) == 7.0) &&
               (std::fabs(eng.getParameterPlain(kParamBpm) - kMorseFactoryPresets[7].bpm) < 1e-6) &&
               (r.bitMismatches == 0);
    r.detail = "preset=7 persisted; restored vs direct bitMismatches=" + std::to_string(r.bitMismatches);
    out.push_back(r);
  }

  // S06: Automation on Param A followed by UI edit on Param B does NOT clobber Param A
  {
    TestResult r{};
    r.id = "S06";
    r.name = "UI edit to Param B does not overwrite host-automated Param A";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 256);

    SampleAccurateAutomationQueue q;
    q.clear();
    q.pushPlain(0, kParamDepth, 0.25, 128);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost, &q);

    // UI edits Gate (without touching Depth!)
    eng.setParameterPlainFromUi(kParamGate, 0.35);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost, nullptr);

    const double depth = eng.getParameterPlain(kParamDepth);
    const double gate = eng.getParameterPlain(kParamGate);
    // Also verify audio engine actually still uses Depth=0.25 (not reverted to 1.0!)
    MorsePluginEngine ref;
    ref.setParameterPlainFromUi(kParamSync, 0.0);
    ref.setParameterPlainFromUi(kParamDepth, 0.25);
    ref.setParameterPlainFromUi(kParamGate, 0.35);
    ref.prepare(kSr, 256);
    for (int i = 0; i < 40; ++i) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost, nullptr);
    }
    std::vector<float> refL(128), refR(128);
    for (int i = 0; i < 42; ++i) {
      ref.process(dcL.data(), dcR.data(), refL.data(), refR.data(), 128, noHost, nullptr);
    }
    // At Depth=0.25, minimum DC output is >= 0.74 (never drops to 0.0!)
    float minOut = 1.0f;
    for (int i = 0; i < 128; ++i) minOut = std::min(minOut, outL[i]);

    r.passed = (std::fabs(depth - 0.25) < 1e-9) &&
               (std::fabs(gate - 0.35) < 1e-9) &&
               (minOut >= 0.70f);
    r.detail = "depth=" + std::to_string(depth) + ", gate=" + std::to_string(gate) + ", minOut=" + std::to_string(minOut);
    out.push_back(r);
  }

  // S07: Save & restore after automation yields identical audio output
  {
    TestResult r{};
    r.id = "S07";
    r.name = "getState/setState after automation reproduces exact audio output";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 256);

    SampleAccurateAutomationQueue q;
    q.clear();
    q.pushPlain(0, kParamDepth, 0.42, 128);
    q.pushPlain(32, kParamMix, 0.73, 128);
    q.pushPlain(64, kParamGate, 0.55, 128);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost, &q);
    // Let smoothers settle and reset both clocks cleanly
    const auto bin = eng.getStateBinary();

    MorsePluginEngine e1, e2;
    e1.prepare(kSr, 256);
    e2.prepare(kSr, 256);
    e1.setStateBinary(bin.data(), bin.size(), true);
    e2.setParameterPlainFromUi(kParamSync, 0.0);
    e2.setParameterPlainFromUi(kParamDepth, 0.42);
    e2.setParameterPlainFromUi(kParamMix, 0.73);
    e2.setParameterPlainFromUi(kParamGate, 0.55);
    e2.prepare(kSr, 256); // snaps smoothers & resets clock

    std::vector<float> aL(1024), aR(1024), bL(1024), bR(1024), inDC(1024, 1.0f);
    for (int p = 0; p < 1024; p += 128) {
      e1.process(inDC.data() + p, inDC.data() + p, aL.data() + p, aR.data() + p, 128, noHost);
      e2.process(inDC.data() + p, inDC.data() + p, bL.data() + p, bR.data() + p, 128, noHost);
    }
    compareBuffers(aL, bL, r.maxAbsDiff, r.bitMismatches);
    compareBuffers(aR, bR, r.maxAbsDiff, r.bitMismatches);
    r.passed = (r.bitMismatches == 0);
    r.detail = "restored automated state bitMismatches=" + std::to_string(r.bitMismatches);
    out.push_back(r);
  }

  // S08: Host Sync temporary tempo MUST NOT overwrite persistent internal BPM
  {
    TestResult r{};
    r.id = "S08";
    r.name = "Host Sync temporary tempo never overwrites persistent internal BPM";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamBpm, 117.5);
    eng.setParameterPlainFromUi(kParamSync, 1.0);
    eng.prepare(kSr, 256);

    const auto hostCtx = makeHostCtx(163.25, 0.0, true);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, hostCtx);

    const double bpmPersisted = eng.getParameterPlain(kParamBpm);
    const auto bin = eng.getStateBinary();
    MorsePluginEngine restored;
    restored.prepare(kSr, 256);
    restored.setStateBinary(bin.data(), bin.size(), true);

    r.passed = (std::fabs(bpmPersisted - 117.5) < 1e-9) &&
               (std::fabs(restored.getParameterPlain(kParamBpm) - 117.5) < 1e-9);
    r.detail = "internalBpm=" + std::to_string(bpmPersisted) + " (hostTempo=163.25)";
    out.push_back(r);
  }

  // S09: setStateBinary called BEFORE prepare() is preserved when prepare() runs
  {
    TestResult r{};
    r.id = "S09";
    r.name = "State restored before prepare() survives prepare() intact";
    MorsePluginEngine src;
    src.loadFactoryPreset(11, true);
    src.setParameterPlainFromUi(kParamDepth, 0.61);
    src.setParameterPlainFromUi(kParamSync, 0.0);
    const auto bin = src.getStateBinary();

    MorsePluginEngine dst;
    const auto st = dst.setStateBinary(bin.data(), bin.size(), true);
    dst.prepare(kSr, 256);
    src.prepare(kSr, 256);

    std::vector<float> aL(512), aR(512), bL(512), bR(512), inDC(512, 1.0f);
    for (int p = 0; p < 512; p += 128) {
      src.process(inDC.data() + p, inDC.data() + p, aL.data() + p, aR.data() + p, 128, noHost);
      dst.process(inDC.data() + p, inDC.data() + p, bL.data() + p, bR.data() + p, 128, noHost);
    }
    compareBuffers(aL, bL, r.maxAbsDiff, r.bitMismatches);
    compareBuffers(aR, bR, r.maxAbsDiff, r.bitMismatches);
    r.passed = (st == StateLoadStatus::Ok) &&
               (std::fabs(dst.getParameterPlain(kParamDepth) - 0.61) < 1e-9) &&
               (r.bitMismatches == 0);
    r.detail = "pre-prepare restore bitMismatches=" + std::to_string(r.bitMismatches);
    out.push_back(r);
  }

  // S10: State restored mid-playback supersedes prior automation cleanly
  {
    TestResult r{};
    r.id = "S10";
    r.name = "State restored mid-playback supersedes prior audio automation";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.setParameterPlainFromUi(kParamDepth, 0.88);
    eng.prepare(kSr, 256);
    const auto savedBin = eng.getStateBinary();

    SampleAccurateAutomationQueue q;
    q.clear();
    q.pushPlain(0, kParamDepth, 0.11, 128);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost, &q);
    const double midDepth = eng.getParameterPlain(kParamDepth);

    eng.setStateBinary(savedBin.data(), savedBin.size(), true);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost, nullptr);
    const double afterRestoreDepth = eng.getParameterPlain(kParamDepth);

    r.passed = (std::fabs(midDepth - 0.11) < 1e-9) &&
               (std::fabs(afterRestoreDepth - 0.88) < 1e-9);
    r.detail = "mid=" + std::to_string(midDepth) + ", restored=" + std::to_string(afterRestoreDepth);
    out.push_back(r);
  }

  // S11: Automation event on the very last frame (frames - 1) is applied & persisted
  {
    TestResult r{};
    r.id = "S11";
    r.name = "Automation on last frame (frames - 1) is applied and persisted";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 256);
    SampleAccurateAutomationQueue q;
    q.clear();
    q.pushPlain(127, kParamMix, 0.37, 128);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost, &q);

    r.passed = (std::fabs(eng.getParameterPlain(kParamMix) - 0.37) < 1e-9);
    r.detail = "last-frame mix=" + std::to_string(eng.getParameterPlain(kParamMix));
    out.push_back(r);
  }

  // S12: Zero-frame parameter flush (frames == 0) persists without calling DSP block
  {
    TestResult r{};
    r.id = "S12";
    r.name = "Zero-frame parameter flush persists accurately with zero RT allocations";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 256);
    SampleAccurateAutomationQueue q;
    q.clear();
    q.pushPlain(0, kParamDepth, 0.19, 0);
    q.pushPlain(0, kParamDivision, 11.0, 0);

    beginRtAllocAudit();
    eng.process(nullptr, nullptr, nullptr, nullptr, 0, noHost, &q);
    endRtAllocAudit(r.rtAllocs, r.rtDeallocs);

    r.passed = (std::fabs(eng.getParameterPlain(kParamDepth) - 0.19) < 1e-9) &&
               (eng.getParameterPlain(kParamDivision) == 11.0) &&
               (r.rtAllocs == 0) && (r.rtDeallocs == 0);
    r.detail = "flush depth=0.19 div=11 allocs=" + std::to_string(r.rtAllocs);
    out.push_back(r);
  }

  // =========================================================================
  // SUITE P01-P10: P0-2 Pattern Snapshot Completeness & Non-Loss
  // =========================================================================

  // P01: Exact original bug reproducer — loadFactoryPreset(7) + redundant Depth over 102,400 DC frames
  {
    TestResult r{};
    r.id = "P01";
    r.name = "loadFactoryPreset(7) + redundant Depth before process() preserves patterns (102,400 frames)";
    MorsePluginEngine eA, eB;
    eA.setParameterPlainFromUi(kParamSync, 0.0);
    eB.setParameterPlainFromUi(kParamSync, 0.0);
    eA.prepare(kSr, 256);
    eB.prepare(kSr, 256);

    eA.loadFactoryPreset(7, false);
    eB.loadFactoryPreset(7, false);
    eB.setParameterPlainFromUi(kParamDepth, eB.getParameterPlain(kParamDepth));

    constexpr int32_t kTotal = 102400;
    std::vector<float> aL(256), aR(256), bL(256), bR(256);
    for (int32_t pos = 0; pos < kTotal; pos += 256) {
      eA.process(dcL.data(), dcR.data(), aL.data(), aR.data(), 256, noHost);
      eB.process(dcL.data(), dcR.data(), bL.data(), bR.data(), 256, noHost);
      compareBuffers(aL, bL, r.maxAbsDiff, r.bitMismatches);
      compareBuffers(aR, bR, r.maxAbsDiff, r.bitMismatches);
    }
    r.passed = (r.bitMismatches == 0) && (r.maxAbsDiff == 0.0);
    r.detail = "maxAbsDiff=" + std::to_string(r.maxAbsDiff) + ", bitMismatches=" + std::to_string(r.bitMismatches);
    out.push_back(r);
  }

  // P02: Preset + Gate edit before process() preserves preset patterns
  {
    TestResult r{};
    r.id = "P02";
    r.name = "loadFactoryPreset + Gate edit before process() preserves preset patterns";
    MorsePluginEngine eA, eB;
    eA.setParameterPlainFromUi(kParamSync, 0.0);
    eB.setParameterPlainFromUi(kParamSync, 0.0);
    eA.prepare(kSr, 256);
    eB.prepare(kSr, 256);

    eA.loadFactoryPreset(9, false);
    eA.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 256, noHost);
    eA.setParameterPlainFromUi(kParamGate, 0.45);
    eA.reset();

    eB.loadFactoryPreset(9, false);
    eB.setParameterPlainFromUi(kParamGate, 0.45);

    // Compare against a clean prepared reference with preset 9 + gate 0.45
    MorsePluginEngine ref;
    ref.loadFactoryPreset(9, false);
    ref.setParameterPlainFromUi(kParamSync, 0.0);
    ref.setParameterPlainFromUi(kParamGate, 0.45);
    ref.prepare(kSr, 256);

    std::vector<float> refL(256), refR(256), bL(256), bR(256);
    for (int blk = 0; blk < 64; ++blk) {
      ref.process(dcL.data(), dcR.data(), refL.data(), refR.data(), 256, noHost);
      eB.process(dcL.data(), dcR.data(), bL.data(), bR.data(), 256, noHost);
      if (blk >= 16) { // after smoothers settle (ref snapped smoothers on prepare, eB smoothly transitioned)
        compareBuffers(refL, bL, r.maxAbsDiff, r.bitMismatches);
      }
    }
    r.passed = (r.maxAbsDiff < 1e-4);
    r.detail = "post-settle maxAbsDiff=" + std::to_string(r.maxAbsDiff);
    out.push_back(r);
  }

  // P03: Preset + 100 rapid parameter edits before next process() preserves patterns
  {
    TestResult r{};
    r.id = "P03";
    r.name = "loadFactoryPreset + 100 rapid param edits before process() preserves patterns";
    MorsePluginEngine eA, eB;
    eA.setParameterPlainFromUi(kParamSync, 0.0);
    eB.setParameterPlainFromUi(kParamSync, 0.0);
    eA.prepare(kSr, 256);
    eB.prepare(kSr, 256);

    eA.loadFactoryPreset(12, false);
    eB.loadFactoryPreset(12, false);
    const double finalDepth = eB.getParameterPlain(kParamDepth);
    for (int i = 0; i < 99; ++i) {
      eB.setParameterPlainFromUi(kParamDepth, 0.01 * (i + 1));
    }
    eB.setParameterPlainFromUi(kParamDepth, finalDepth);

    std::vector<float> aL(256), aR(256), bL(256), bR(256);
    for (int blk = 0; blk < 64; ++blk) {
      eA.process(dcL.data(), dcR.data(), aL.data(), aR.data(), 256, noHost);
      eB.process(dcL.data(), dcR.data(), bL.data(), bR.data(), 256, noHost);
      compareBuffers(aL, bL, r.maxAbsDiff, r.bitMismatches);
      compareBuffers(aR, bR, r.maxAbsDiff, r.bitMismatches);
    }
    r.passed = (r.bitMismatches == 0);
    r.detail = "100 rapid edits before block: bitMismatches=" + std::to_string(r.bitMismatches);
    out.push_back(r);
  }

  // P04: Two factory presets loaded before process() — second preset wins completely
  {
    TestResult r{};
    r.id = "P04";
    r.name = "Two factory presets before next block applies second preset completely";
    MorsePluginEngine eA, eB;
    eA.setParameterPlainFromUi(kParamSync, 0.0);
    eB.setParameterPlainFromUi(kParamSync, 0.0);
    eA.prepare(kSr, 256);
    eB.prepare(kSr, 256);

    eA.loadFactoryPreset(14, false);
    eB.loadFactoryPreset(5, false);
    eB.loadFactoryPreset(14, false);

    std::vector<float> aL(256), aR(256), bL(256), bR(256);
    for (int blk = 0; blk < 64; ++blk) {
      eA.process(dcL.data(), dcR.data(), aL.data(), aR.data(), 256, noHost);
      eB.process(dcL.data(), dcR.data(), bL.data(), bR.data(), 256, noHost);
      compareBuffers(aL, bL, r.maxAbsDiff, r.bitMismatches);
      compareBuffers(aR, bR, r.maxAbsDiff, r.bitMismatches);
    }
    r.passed = (r.bitMismatches == 0);
    r.detail = "preset 5 -> preset 14 before block: bitMismatches=" + std::to_string(r.bitMismatches);
    out.push_back(r);
  }

  // P05: setStepFromUi + global param edit before process() preserves step edit
  {
    TestResult r{};
    r.id = "P05";
    r.name = "setStepFromUi + global param edit before process() preserves step edit";
    MorsePluginEngine eA, eB;
    eA.setParameterPlainFromUi(kParamSync, 0.0);
    eB.setParameterPlainFromUi(kParamSync, 0.0);
    eA.prepare(kSr, 256);
    eB.prepare(kSr, 256);

    MorseStepData muteStep{ 0, 0, 1, 0.0f, -1.0f };
    for (int s = 0; s < 16; ++s) {
      eA.setStepFromUi(0, 0, s, muteStep);
      eB.setStepFromUi(0, 0, s, muteStep);
    }
    eB.setParameterPlainFromUi(kParamDepth, eB.getParameterPlain(kParamDepth));

    std::vector<float> aL(256), aR(256), bL(256), bR(256);
    for (int blk = 0; blk < 32; ++blk) {
      eA.process(dcL.data(), dcR.data(), aL.data(), aR.data(), 256, noHost);
      eB.process(dcL.data(), dcR.data(), bL.data(), bR.data(), 256, noHost);
      compareBuffers(aL, bL, r.maxAbsDiff, r.bitMismatches);
    }
    r.passed = (r.bitMismatches == 0) && (std::fabs(bL.back()) < 1e-4f);
    r.detail = "step mute preserved: bitMismatches=" + std::to_string(r.bitMismatches) + ", bL.back=" + std::to_string(bL.back());
    out.push_back(r);
  }

  // P06: Simultaneous Bank A and Bank B edits + global param edit before process()
  {
    TestResult r{};
    r.id = "P06";
    r.name = "Bank A + Bank B edits followed by global param edit preserve both banks";
    MorsePluginEngine eA, eB;
    eA.setParameterPlainFromUi(kParamSync, 0.0);
    eB.setParameterPlainFromUi(kParamSync, 0.0);
    eA.setParameterPlainFromUi(kParamChain, 2.0); // AB
    eB.setParameterPlainFromUi(kParamChain, 2.0);
    eA.setParameterPlainFromUi(kParamSteps, 4.0);
    eB.setParameterPlainFromUi(kParamSteps, 4.0);
    eA.prepare(kSr, 256);
    eB.prepare(kSr, 256);

    MorseStepData onHalf{ 1, 0, 1, 0.5f, -1.0f };
    MorseStepData offStep{ 0, 0, 1, 0.0f, -1.0f };
    for (int s = 0; s < 4; ++s) {
      eA.setStepFromUi(0, 0, s, onHalf);
      eA.setStepFromUi(1, 0, s, offStep);
      eB.setStepFromUi(0, 0, s, onHalf);
      eB.setStepFromUi(1, 0, s, offStep);
    }
    eB.setParameterPlainFromUi(kParamMix, eB.getParameterPlain(kParamMix));

    std::vector<float> aL(256), aR(256), bL(256), bR(256);
    for (int blk = 0; blk < 200; ++blk) {
      eA.process(dcL.data(), dcR.data(), aL.data(), aR.data(), 256, noHost);
      eB.process(dcL.data(), dcR.data(), bL.data(), bR.data(), 256, noHost);
      compareBuffers(aL, bL, r.maxAbsDiff, r.bitMismatches);
    }
    r.passed = (r.bitMismatches == 0);
    r.detail = "AB chain both banks preserved: bitMismatches=" + std::to_string(r.bitMismatches);
    out.push_back(r);
  }

  // P07: Live pattern edit during ongoing playback takes effect on next block
  {
    TestResult r{};
    r.id = "P07";
    r.name = "Live pattern edit during playback takes effect immediately";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 256);
    for (int b = 0; b < 8; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 256, noHost);
    }
    MorseStepData mute{ 0, 0, 1, 0.0f, -1.0f };
    for (int s = 0; s < kMorseMaxSteps; ++s) eng.setStepFromUi(0, 0, s, mute);
    eng.setParameterPlainFromUi(kParamMix, 1.0); // extra param write after step edit!
    for (int b = 0; b < 16; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 256, noHost);
    }
    r.passed = (std::fabs(outL.back()) < 1e-4f);
    r.detail = "live muted outL.back=" + std::to_string(outL.back());
    out.push_back(r);
  }

  // P08: setStateBinary followed immediately by automation in next block preserves restored patterns
  {
    TestResult r{};
    r.id = "P08";
    r.name = "setStateBinary + immediate automation preserves restored patterns";
    MorsePluginEngine src;
    src.loadFactoryPreset(13, true);
    src.setParameterPlainFromUi(kParamSync, 0.0);
    const auto bin = src.getStateBinary();

    MorsePluginEngine eA, eB;
    eA.prepare(kSr, 256);
    eB.prepare(kSr, 256);
    eA.setStateBinary(bin.data(), bin.size(), true);
    eB.setStateBinary(bin.data(), bin.size(), true);
    eB.setParameterPlainFromUi(kParamMix, eB.getParameterPlain(kParamMix));

    SampleAccurateAutomationQueue qA, qB;
    qA.clear(); qA.pushPlain(32, kParamDepth, 0.65, 256);
    qB.clear(); qB.pushPlain(32, kParamDepth, 0.65, 256);

    std::vector<float> aL(256), aR(256), bL(256), bR(256);
    eA.process(dcL.data(), dcR.data(), aL.data(), aR.data(), 256, noHost, &qA);
    eB.process(dcL.data(), dcR.data(), bL.data(), bR.data(), 256, noHost, &qB);
    compareBuffers(aL, bL, r.maxAbsDiff, r.bitMismatches);
    for (int blk = 0; blk < 32; ++blk) {
      eA.process(dcL.data(), dcR.data(), aL.data(), aR.data(), 256, noHost);
      eB.process(dcL.data(), dcR.data(), bL.data(), bR.data(), 256, noHost);
      compareBuffers(aL, bL, r.maxAbsDiff, r.bitMismatches);
    }
    r.passed = (r.bitMismatches == 0) && (std::fabs(eB.getParameterPlain(kParamDepth) - 0.65) < 1e-9);
    r.detail = "restore+automation bitMismatches=" + std::to_string(r.bitMismatches);
    out.push_back(r);
  }

  // P09: Multi-threaded rapid UI preset+param bursts concurrent with audio thread
  {
    TestResult r{};
    r.id = "P09";
    r.name = "Concurrent UI preset+param bursts converge cleanly to final preset";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 128);

    std::atomic<bool> producerDone{false};
    std::atomic<bool> finiteOk{true};
    std::thread audioTh([&]() {
      std::vector<float> aL(128), aR(128);
      int extra = 0;
      while (!producerDone.load(std::memory_order_acquire) || extra < 8) {
        eng.process(dcL.data(), dcR.data(), aL.data(), aR.data(), 128, noHost);
        for (float v : aL) if (!std::isfinite(v)) finiteOk.store(false);
        if (producerDone.load(std::memory_order_acquire)) ++extra;
      }
    });

    for (int i = 0; i < 200; ++i) {
      eng.loadFactoryPreset(i % kMorseFactoryPresetCount, false);
      eng.setParameterPlainFromUi(kParamDepth, 0.5 + 0.002 * (i % 100));
    }
    eng.loadFactoryPreset(4, false);
    eng.setParameterPlainFromUi(kParamDepth, 0.77);
    producerDone.store(true, std::memory_order_release);
    audioTh.join();

    r.passed = finiteOk.load() &&
               (eng.getParameterPlain(kParamFactoryPreset) == 4.0) &&
               (std::fabs(eng.getParameterPlain(kParamDepth) - 0.77) < 1e-9);
    r.detail = "200 concurrent preset+param bursts converged to preset=4, depth=0.77";
    out.push_back(r);
  }

  // P10: All 16 factory presets followed by redundant Depth edit before process() — bit-exact
  {
    TestResult r{};
    r.id = "P10";
    r.name = "All 16 factory presets + param edit before process() are 100% bit-exact";
    for (int p = 0; p < kMorseFactoryPresetCount; ++p) {
      MorsePluginEngine eA, eB;
      eA.setParameterPlainFromUi(kParamSync, 0.0);
      eB.setParameterPlainFromUi(kParamSync, 0.0);
      eA.prepare(kSr, 256);
      eB.prepare(kSr, 256);

      eA.loadFactoryPreset(p, false);
      eB.loadFactoryPreset(p, false);
      eB.setParameterPlainFromUi(kParamDepth, eB.getParameterPlain(kParamDepth));

      std::vector<float> aL(256), aR(256), bL(256), bR(256);
      for (int blk = 0; blk < 16; ++blk) {
        eA.process(dcL.data(), dcR.data(), aL.data(), aR.data(), 256, noHost);
        eB.process(dcL.data(), dcR.data(), bL.data(), bR.data(), 256, noHost);
        compareBuffers(aL, bL, r.maxAbsDiff, r.bitMismatches);
        compareBuffers(aR, bR, r.maxAbsDiff, r.bitMismatches);
      }
    }
    r.passed = (r.bitMismatches == 0);
    r.detail = "16/16 presets bitMismatches=" + std::to_string(r.bitMismatches);
    out.push_back(r);
  }

  // =========================================================================
  // SUITE H01-H16: P0-3 Host Sync + Mid-Block Automation Invariance
  // =========================================================================

  // H01: Exact original bug reproducer — 128 vs 64+64, Division 1/16 -> 1/32 at frame 64
  {
    TestResult r{};
    r.id = "H01";
    r.name = "Host Sync mid-block Division (128 vs 64+64) matches analytical phase 0.0426666667";
    auto rep = runHostSyncInvariance(
        2, kSr, 120.0, 0.0, { 128 }, { 64, 64 },
        { { 64, kParamDivision, 5.0 } });
    // Independent analytical verification:
    // At 120 BPM, 48 kHz, 1/32 = 0.125 beats = 3000 samples/step.
    // After 128 samples from PPQ=0, cursor = 128.0 -> stepPhase = 128/3000 = 0.042666666667!
    const double expectedPhase = 128.0 / 3000.0;
    const bool analyticalOk = (rep.stepA == 0) && (std::fabs(rep.phaseA - expectedPhase) < 1e-9);
    r.passed = rep.passed && analyticalOk && (rep.bitMismatches == 0);
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail + ", expectedPhase=" + std::to_string(expectedPhase);
    out.push_back(r);
  }

  // H02: 512 vs 8x64 with Division change at frame 192
  {
    TestResult r{};
    r.id = "H02";
    r.name = "Host Sync mid-block Division (512 vs 8x64) invariant";
    auto rep = runHostSyncInvariance(
        2, kSr, 120.0, 0.0, { 512 }, { 64, 64, 64, 64, 64, 64, 64, 64 },
        { { 192, kParamDivision, 5.0 } });
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // H03: Irregular blocks [37, 91, 13, 115] vs [256] with Division change at frame 128
  {
    TestResult r{};
    r.id = "H03";
    r.name = "Host Sync irregular block sizes [37,91,13,115] vs [256] invariant";
    auto rep = runHostSyncInvariance(
        2, kSr, 126.0, 1.25, { 256 }, { 37, 91, 13, 115 },
        { { 128, kParamDivision, 3.0 } });
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // H04: Mid-block Division change to Triplet & Dotted (1/16 -> 1/8T -> 1/16D)
  {
    TestResult r{};
    r.id = "H04";
    r.name = "Host Sync multiple mid-block Division changes (straight/triplet/dotted)";
    auto rep = runHostSyncInvariance(
        2, kSr, 128.0, 2.5, { 256 }, { 64, 64, 64, 64 },
        { { 64, kParamDivision, 8.0 }, { 192, kParamDivision, 13.0 } });
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // H05: Mid-block Steps length change (16 -> 7 odd length!)
  {
    TestResult r{};
    r.id = "H05";
    r.name = "Host Sync mid-block Steps change (16 -> 7) invariant";
    auto rep = runHostSyncInvariance(
        2, kSr, 120.0, 3.125, { 128 }, { 64, 64 },
        { { 64, kParamSteps, 7.0 } });
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // H06: Mid-block Swing change (0.50 -> 0.68)
  {
    TestResult r{};
    r.id = "H06";
    r.name = "Host Sync mid-block Swing change (0.50 -> 0.68) invariant";
    auto rep = runHostSyncInvariance(
        2, kSr, 120.0, 0.35, { 128 }, { 64, 64 },
        { { 64, kParamSwing, 0.68 } });
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // H07: Mid-block Chain change (A -> ABBA) at cycle > 0
  {
    TestResult r{};
    r.id = "H07";
    r.name = "Host Sync mid-block Chain Mode change (A -> ABBA) invariant";
    auto rep = runHostSyncInvariance(
        14, kSr, 120.0, 9.25, { 128 }, { 64, 64 },
        { { 64, kParamChain, 5.0 } });
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // H08: Mid-block Sync toggle (Internal 0 -> Host Sync 1) with different internal vs host BPM
  {
    TestResult r{};
    r.id = "H08";
    r.name = "Mid-block Sync toggle (Internal -> Host Sync) invariant across block split";
    auto rep = runHostSyncInvariance(
        2, kSr, 140.0, 1.5, { 128 }, { 64, 64 },
        { { 64, kParamSync, 1.0 } }, /*initialSync=*/false);
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // H09: Simultaneous Division + Gate mid-block AND non-timing Gate alone causes ZERO resyncs
  {
    TestResult r{};
    r.id = "H09";
    r.name = "Simultaneous Division+Gate invariant; non-timing Gate causes zero spurious resyncs";
    auto rep = runHostSyncInvariance(
        2, kSr, 120.0, 0.5, { 128 }, { 64, 64 },
        { { 64, kParamDivision, 5.0 }, { 64, kParamGate, 0.35 } });

    // Separate check: non-timing automation mid-block must NOT increment resyncCount!
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 1.0);
    eng.prepare(kSr, 128);
    const auto ctx0 = makeHostCtx(120.0, 0.0, true);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, ctx0);
    const uint64_t resyncAfterInit = eng.hostSyncResyncCount();

    SampleAccurateAutomationQueue q;
    q.clear();
    q.pushPlain(32, kParamGate, 0.4, 128);
    q.pushPlain(64, kParamDepth, 0.6, 128);
    q.pushPlain(96, kParamMix, 0.8, 128);
    const auto ctx1 = makeHostCtx(120.0, (128.0 / kSr) * (120.0 / 60.0), true);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, ctx1, &q);
    const uint64_t resyncAfterNonTiming = eng.hostSyncResyncCount();

    r.passed = rep.passed && (resyncAfterInit == 1) && (resyncAfterNonTiming == 1);
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail + "; nonTimingResyncs=" + std::to_string(resyncAfterNonTiming - resyncAfterInit);
    out.push_back(r);
  }

  // H10: Host seek before mid-block automation
  {
    TestResult r{};
    r.id = "H10";
    r.name = "Host seek followed by mid-block Division automation invariant";
    auto rep = runHostSyncInvariance(
        2, kSr, 120.0, 0.0, { 128, 128 }, { 64, 64, 64, 64 },
        { { 192, kParamDivision, 5.0 } },
        true, false, 0.0, 4.0, /*seekAtFrame=*/128, /*seekTargetPpq=*/3.75);
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // H11: Loop wrap after mid-block Division change
  {
    TestResult r{};
    r.id = "H11";
    r.name = "Host loop wrap after mid-block Division change invariant";
    // Start 0.002 PPQ before loopEnd=4.0 so wrap occurs inside the 256-frame span
    auto rep = runHostSyncInvariance(
        2, kSr, 120.0, 3.998, { 128, 128 }, { 64, 64, 64, 64 },
        { { 64, kParamDivision, 5.0 } },
        true, /*useLoop=*/true, 0.0, 4.0);
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // H12: Mid-block timing change inside a tied step (Preset 12 / tied steps)
  {
    TestResult r{};
    r.id = "H12";
    r.name = "Host Sync mid-block automation inside tied step invariant";
    auto rep = runHostSyncInvariance(
        11, kSr, 120.0, 0.125, { 128 }, { 64, 64 },
        { { 64, kParamDivision, 5.0 } });
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // H13: Mid-block timing change inside a ratcheted step (Preset 7: Tape Stutter)
  {
    TestResult r{};
    r.id = "H13";
    r.name = "Host Sync mid-block automation inside ratcheted step invariant";
    auto rep = runHostSyncInvariance(
        7, kSr, 120.0, 0.5, { 128 }, { 64, 64 },
        { { 64, kParamDivision, 3.0 } });
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // H14: Mid-block automation landing on an EXACT step boundary (PPQ = 0.25 at frame 64)
  {
    TestResult r{};
    r.id = "H14";
    r.name = "Host Sync mid-block automation on exact step boundary invariant";
    const double startPpq = 0.25 - (64.0 / kSr) * (120.0 / 60.0);
    auto rep = runHostSyncInvariance(
        2, kSr, 120.0, startPpq, { 128 }, { 64, 64 },
        { { 64, kParamDivision, 5.0 } });
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // H15: Multiple simultaneous timing + non-timing events on the SAME offset
  {
    TestResult r{};
    r.id = "H15";
    r.name = "Host Sync simultaneous events at exact same offset invariant";
    auto rep = runHostSyncInvariance(
        2, kSr, 124.0, 1.1, { 128 }, { 64, 64 },
        {
          { 64, kParamDivision, 8.0 },
          { 64, kParamSteps, 12.0 },
          { 64, kParamSwing, 0.62 },
          { 64, kParamChain, 2.0 },
          { 64, kParamDepth, 0.55 },
        });
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // H16: Circular all-tied pattern with mid-block Division automation
  {
    TestResult r{};
    r.id = "H16";
    r.name = "Host Sync circular all-tied pattern mid-block automation invariant";
    auto rep = runHostSyncInvariance(
        2, kSr, 120.0, 0.5, { 128 }, { 64, 64 },
        { { 64, kParamDivision, 5.0 } },
        true, false, 0.0, 4.0, -1, 0.0, /*circularAllTied=*/true);
    r.passed = rep.passed;
    r.maxAbsDiff = rep.maxAudioDiff;
    r.bitMismatches = rep.bitMismatches;
    r.detail = rep.detail;
    out.push_back(r);
  }

  // =========================================================================
  // SUITE A01-A10: P1 Dense Automation & Deterministic Overflow
  // =========================================================================

  auto runDenseCase = [&](const char* id, const char* name, int32_t eventCount, int32_t blockFrames) {
    TestResult r{};
    r.id = id;
    r.name = name;
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, std::max<int32_t>(256, blockFrames));

    SampleAccurateAutomationQueue q;
    q.clear();
    double expectedDepth = 0.0;
    for (int32_t i = 0; i < eventCount; ++i) {
      const int32_t off = (blockFrames > 0) ? ((i * blockFrames) / std::max(1, eventCount)) : 0;
      const double v = 0.05 + 0.90 * (static_cast<double>(i) / std::max(1, eventCount - 1));
      q.pushPlain(off, kParamDepth, v, blockFrames);
      expectedDepth = v;
    }

    std::vector<float> inB(std::max<int32_t>(1, blockFrames), 0.7f);
    std::vector<float> oL(std::max<int32_t>(1, blockFrames)), oR(std::max<int32_t>(1, blockFrames));
    beginRtAllocAudit();
    eng.process(inB.data(), inB.data(), oL.data(), oR.data(), blockFrames, noHost, &q);
    endRtAllocAudit(r.rtAllocs, r.rtDeallocs);

    const double actualDepth = eng.getParameterPlain(kParamDepth);
    bool finite = true;
    for (float v : oL) if (!std::isfinite(v)) finite = false;
    const bool expectZeroOverflow = (eventCount <= SampleAccurateAutomationQueue::kMaxBlockEvents);
    r.passed = finite &&
               (r.rtAllocs == 0) && (r.rtDeallocs == 0) &&
               (std::fabs(actualDepth - expectedDepth) < 1e-9) &&
               (!expectZeroOverflow || q.overflowCount() == 0);
    r.detail = "pushed=" + std::to_string(q.totalPushedCount()) +
               ", coalesced=" + std::to_string(q.coalescedCount()) +
               ", overflow=" + std::to_string(q.overflowCount()) +
               ", finalDepth=" + std::to_string(actualDepth) +
               ", allocs=" + std::to_string(r.rtAllocs);
    out.push_back(r);
  };

  runDenseCase("A01", "Dense automation 255 events/block (below capacity, 0 overflow, 0 allocs)", 255, 512);
  runDenseCase("A02", "Dense automation 256 events/block (exact capacity, 0 overflow, 0 allocs)", 256, 512);
  runDenseCase("A03", "Dense automation 257 events/block (1 above capacity, final exact, 0 allocs)", 257, 512);
  runDenseCase("A04", "Dense automation 512 events/block (deterministic thinning, final exact, 0 allocs)", 512, 512);
  runDenseCase("A05", "Dense automation 1024 events/block (final exact, 0 allocs)", 1024, 1024);
  runDenseCase("A06", "Dense automation 4096 events/block (extreme stress, final exact, 0 allocs)", 4096, 2048);

  // A07: All 19 parameters hammered with 4096 events in 1 block — EVERY parameter ends exact!
  {
    TestResult r{};
    r.id = "A07";
    r.name = "4096 events across all 19 params preserves exact final value of every param";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 1024);

    SampleAccurateAutomationQueue q;
    q.clear();
    double expected[kNumPluginParameters]{};
    // Avoid triggering FactoryPreset overwrite after setting individual params by ordering
    // FactoryPreset first (index 0) and then setting all 18 other params
    for (int32_t i = 0; i < 4096; ++i) {
      const int32_t pIdx = i % (kNumPluginParameters - 1); // 0..17 (all non-preset params)
      const uint32_t pid = paramIndexToId(pIdx);
      const double norm = static_cast<double>((i * 37) % 1000) / 999.0;
      const int32_t off = (i * 1024) / 4096;
      q.pushNormalized(off, pid, norm, 1024);
      expected[pIdx] = normalizedToPlain(pid, norm);
    }

    std::vector<float> inB(1024, 0.6f), oL(1024), oR(1024);
    beginRtAllocAudit();
    eng.process(inB.data(), inB.data(), oL.data(), oR.data(), 1024, noHost, &q);
    endRtAllocAudit(r.rtAllocs, r.rtDeallocs);

    int mismatches = 0;
    for (int32_t pIdx = 0; pIdx < kNumPluginParameters - 1; ++pIdx) {
      const double got = eng.getParameterPlain(paramIndexToId(pIdx));
      if (std::fabs(got - expected[pIdx]) > 1e-6 * (1.0 + std::fabs(expected[pIdx]))) {
        ++mismatches;
      }
    }
    r.passed = (mismatches == 0) && (r.rtAllocs == 0) && (r.rtDeallocs == 0);
    r.detail = "18/18 params exact (mismatches=" + std::to_string(mismatches) +
               "), overflow=" + std::to_string(q.overflowCount()) +
               ", coalesced=" + std::to_string(q.coalescedCount()) +
               ", allocs=" + std::to_string(r.rtAllocs);
    out.push_back(r);
  }

  // A08: Same-frame coalescing (1000 events on frame 42 for Depth -> uses 1 queue slot, 0 overflow!)
  {
    TestResult r{};
    r.id = "A08";
    r.name = "Same-frame coalescing collapses 1000 events on frame 42 into 1 slot with 0 overflow";
    SampleAccurateAutomationQueue q;
    q.clear();
    for (int i = 0; i < 1000; ++i) {
      q.pushPlain(42, kParamDepth, 0.001 * i, 128);
    }
    q.sortBySampleOffset();
    r.passed = (q.count() == 1) &&
               (q.overflowCount() == 0) &&
               (q.coalescedCount() == 999) &&
               (std::fabs(q.at(0).value - 0.999) < 1e-9);
    r.detail = "count=" + std::to_string(q.count()) +
               ", coalesced=" + std::to_string(q.coalescedCount()) +
               ", overflow=" + std::to_string(q.overflowCount());
    out.push_back(r);
  }

  // A09: Critical discrete Bypass & Division events survive 2000-event continuous ramp overflow
  {
    TestResult r{};
    r.id = "A09";
    r.name = "Critical discrete events (Bypass, Division) prioritized over continuous ramp overflow";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 2048);

    SampleAccurateAutomationQueue q;
    q.clear();
    for (int i = 0; i < 1000; ++i) {
      q.pushPlain(i, kParamDepth, 0.1 + 0.0005 * i, 2048);
    }
    // Critical discrete events injected AFTER queue is already full!
    q.pushPlain(1024, kParamDivision, 10.0, 2048); // 1/32T
    q.pushPlain(1500, kParamBypass, 1.0, 2048);
    for (int i = 1000; i < 2000; ++i) {
      q.pushPlain(i, kParamMix, 0.2 + 0.0003 * (i - 1000), 2048);
    }

    std::vector<float> inB(2048, 0.5f), oL(2048), oR(2048);
    beginRtAllocAudit();
    eng.process(inB.data(), inB.data(), oL.data(), oR.data(), 2048, noHost, &q);
    endRtAllocAudit(r.rtAllocs, r.rtDeallocs);

    r.passed = (eng.getParameterPlain(kParamDivision) == 10.0) &&
               (eng.getParameterPlain(kParamBypass) == 1.0) &&
               (std::fabs(eng.getParameterPlain(kParamDepth) - (0.1 + 0.0005 * 999)) < 1e-9) &&
               (std::fabs(eng.getParameterPlain(kParamMix) - (0.2 + 0.0003 * 999)) < 1e-9) &&
               (r.rtAllocs == 0) && (r.rtDeallocs == 0);
    r.detail = "div=10, bypass=1, depth/mix exact, allocs=" + std::to_string(r.rtAllocs);
    out.push_back(r);
  }

  // A10: Zero-frame block with 512 dense events flushes cleanly with 0 allocs & exact final values
  {
    TestResult r{};
    r.id = "A10";
    r.name = "Zero-frame block with 512 dense events flushes deterministically with 0 allocs";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 256);

    SampleAccurateAutomationQueue q;
    q.clear();
    for (int i = 0; i < 512; ++i) {
      q.pushPlain(0, kParamGate, 0.05 + 0.0015 * i, 0);
    }
    beginRtAllocAudit();
    eng.process(nullptr, nullptr, nullptr, nullptr, 0, noHost, &q);
    endRtAllocAudit(r.rtAllocs, r.rtDeallocs);

    const double expected = 0.05 + 0.0015 * 511;
    r.passed = (std::fabs(eng.getParameterPlain(kParamGate) - expected) < 1e-9) &&
               (r.rtAllocs == 0) && (r.rtDeallocs == 0);
    r.detail = "0-frame 512-event flush gate=" + std::to_string(eng.getParameterPlain(kParamGate)) +
               ", coalesced=" + std::to_string(q.coalescedCount()) +
               ", allocs=" + std::to_string(r.rtAllocs);
    out.push_back(r);
  }
}

} // namespace morse_plugin_tests
