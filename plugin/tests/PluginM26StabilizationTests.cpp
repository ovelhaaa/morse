#include "MorseAutomation.h"
#include "MorseFactoryPresets.h"
#include "MorseHostSync.h"
#include "MorseParameterDefinitions.h"
#include "MorsePluginEngine.h"
#include "MorsePluginState.h"
#include "PluginTestCommon.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <sstream>
#include <string>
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

// Configures clearly distinguishable audio patterns on Bank A vs Bank B:
//   Bank A: all steps ON (tied circularly, level 1.0 -> steady gain ~1.0)
//   Bank B: all steps OFF (muted, level 0.0 -> gain ~0.0 with Depth=1, Mix=1)
static void configureDistinctABPatterns(MorsePluginEngine& eng) {
  MorseStepData stepOn{ 1, 1, 1, 1.0f, -1.0f };
  MorseStepData stepOff{ 0, 0, 1, 0.0f, -1.0f };
  for (int32_t s = 0; s < kMorseMaxSteps; ++s) {
    eng.setStepFromUi(0, 0, s, stepOn);
    eng.setStepFromUi(0, 1, s, stepOn);
    eng.setStepFromUi(1, 0, s, stepOff);
    eng.setStepFromUi(1, 1, s, stepOff);
  }
  eng.setParameterPlainFromUi(kParamDepth, 1.0);
  eng.setParameterPlainFromUi(kParamMix, 1.0);
  eng.setParameterPlainFromUi(kParamOutput, 0.0);
  eng.setParameterPlainFromUi(kParamAttack, 0.5);
  eng.setParameterPlainFromUi(kParamRelease, 0.5);
  eng.setParameterPlainFromUi(kParamSteps, 4.0);
  eng.setParameterPlainFromUi(kParamDivision, 4.0); // 1/16
  eng.setParameterPlainFromUi(kParamBpm, 120.0);
}

static float measureRms(const std::vector<float>& buf) {
  double sumSq = 0.0;
  for (float v : buf) sumSq += static_cast<double>(v) * static_cast<double>(v);
  return buf.empty() ? 0.0f : static_cast<float>(std::sqrt(sumSq / static_cast<double>(buf.size())));
}

} // namespace

void runM26StabilizationTests(std::vector<TestResult>& out) {
  constexpr double kSr = 48000.0;
  std::vector<float> dcL(128, 1.0f), dcR(128, 1.0f), outL(128), outR(128);
  MorseHostContext noHost{};

  // =========================================================================
  // B01: EXACT AUDIT REPRODUCER (M2.6 Section 3)
  // =========================================================================
  {
    TestResult r{};
    r.id = "B01";
    r.name = "Audit repro: Sync=0 -> prepare -> 1 block -> Quantize=0 + Pattern=1 switches Bank A->B immediately";
    MorsePluginEngine eng;
    configureDistinctABPatterns(eng);
    eng.setParameterPlainFromUi(kParamChain, 0.0);   // Chain A
    eng.setParameterPlainFromUi(kParamPattern, 0.0); // Bank A
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 128);

    // Process 1 block on Bank A (should be ~1.0)
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    const float rmsBankA = measureRms(outL);

    // Now disable quantize and switch to Bank B from UI
    eng.setParameterPlainFromUi(kParamQuantize, 0.0);
    eng.setParameterPlainFromUi(kParamPattern, 1.0);

    // Process 6 blocks (768 samples = 16ms -> plenty for 0.5ms smoother to settle to 0.0 on Bank B!)
    for (int b = 0; b < 6; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }
    const float rmsBankB = measureRms(outL);

    MorsePluginTelemetry tel{};
    eng.readTelemetry(tel);
    const double paramPattern = eng.getParameterPlain(kParamPattern);

    r.passed = (paramPattern == 1.0) &&
               (tel.playingBank == 1) &&
               (tel.pendingBank == -1) &&
               (rmsBankA > 0.85f) &&
               (rmsBankB < 0.05f);

    std::ostringstream oss;
    oss << "paramPattern=" << paramPattern
        << ", playingBank=" << tel.playingBank
        << ", pendingBank=" << tel.pendingBank
        << ", rmsA=" << rmsBankA
        << ", rmsB=" << rmsBankB;
    r.detail = oss.str();
    out.push_back(r);
  }

  // =========================================================================
  // B02: Bank A->B and B->A round-trip via UI (Quantize OFF, internal clock)
  // =========================================================================
  {
    TestResult r{};
    r.id = "B02";
    r.name = "UI Bank A->B->A with Quantize=0 updates telemetry and audio cleanly";
    MorsePluginEngine eng;
    configureDistinctABPatterns(eng);
    eng.setParameterPlainFromUi(kParamChain, 0.0);
    eng.setParameterPlainFromUi(kParamPattern, 0.0);
    eng.setParameterPlainFromUi(kParamQuantize, 0.0);
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 128);

    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    const float rmsA1 = measureRms(outL);

    eng.setParameterPlainFromUi(kParamPattern, 1.0);
    for (int b = 0; b < 6; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }
    MorsePluginTelemetry telB{};
    eng.readTelemetry(telB);
    const float rmsB = measureRms(outL);

    eng.setParameterPlainFromUi(kParamPattern, 0.0);
    for (int b = 0; b < 6; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }
    MorsePluginTelemetry telA{};
    eng.readTelemetry(telA);
    const float rmsA2 = measureRms(outL);

    r.passed = (telB.playingBank == 1 && telB.pendingBank == -1 && rmsB < 0.05f) &&
               (telA.playingBank == 0 && telA.pendingBank == -1 && rmsA1 > 0.85f && rmsA2 > 0.85f);
    std::ostringstream oss;
    oss << "rmsA1=" << rmsA1 << ", rmsB=" << rmsB << ", rmsA2=" << rmsA2
        << ", bankB=" << telB.playingBank << ", bankA=" << telA.playingBank;
    r.detail = oss.str();
    out.push_back(r);
  }

  // =========================================================================
  // B03: Quantized Bank A->B switch waits for cycle boundary, then stays on B
  // =========================================================================
  {
    TestResult r{};
    r.id = "B03";
    r.name = "UI Bank A->B with Quantize=1 queues pendingBank and commits at cycle wrap";
    MorsePluginEngine eng;
    configureDistinctABPatterns(eng);
    eng.setParameterPlainFromUi(kParamChain, 0.0);
    eng.setParameterPlainFromUi(kParamPattern, 0.0);
    eng.setParameterPlainFromUi(kParamQuantize, 1.0);
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 128);

    // 4 steps @ 1/16, 120 BPM, 48kHz = 24000 samples/cycle (~187.5 blocks of 128)
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    eng.setParameterPlainFromUi(kParamPattern, 1.0);

    // 4 blocks in (still cycle 0): must be pendingBank=1, playingBank=0, audio still Bank A (~1.0)
    for (int b = 0; b < 4; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }
    MorsePluginTelemetry telMid{};
    eng.readTelemetry(telMid);
    const float rmsMid = measureRms(outL);

    // Run past cycle boundary (200 blocks = 25600 samples > 24000)
    for (int b = 0; b < 200; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }
    MorsePluginTelemetry telAfter{};
    eng.readTelemetry(telAfter);
    const float rmsAfter = measureRms(outL);

    r.passed = (telMid.playingBank == 0 && telMid.pendingBank == 1 && rmsMid > 0.85f) &&
               (telAfter.playingBank == 1 && telAfter.pendingBank == -1 && rmsAfter < 0.05f);
    std::ostringstream oss;
    oss << "mid(play=" << telMid.playingBank << ",pend=" << telMid.pendingBank << ",rms=" << rmsMid
        << ") -> after(play=" << telAfter.playingBank << ",pend=" << telAfter.pendingBank << ",rms=" << rmsAfter << ")";
    r.detail = oss.str();
    out.push_back(r);
  }

  // =========================================================================
  // B04: Chain=B with manual override to Bank A (symmetry check)
  // =========================================================================
  {
    TestResult r{};
    r.id = "B04";
    r.name = "Chain=B with manual Pattern=A switches cleanly in internal and Host Sync modes";
    MorsePluginEngine eng;
    configureDistinctABPatterns(eng);
    eng.setParameterPlainFromUi(kParamChain, 1.0);   // Chain B
    eng.setParameterPlainFromUi(kParamQuantize, 0.0);
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 128);

    // Should start on Bank B (muted)
    for (int b = 0; b < 4; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }
    MorsePluginTelemetry telB{};
    eng.readTelemetry(telB);
    const float rmsB = measureRms(outL);

    // Manually select Bank A while Chain is B
    eng.setParameterPlainFromUi(kParamPattern, 0.0);
    for (int b = 0; b < 6; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }
    MorsePluginTelemetry telA{};
    eng.readTelemetry(telA);
    const float rmsA = measureRms(outL);

    // Now enable Host Sync and seek to PPQ=1.0 -> Chain=B + Pattern=0 must stay on Bank A!
    eng.setParameterPlainFromUi(kParamSync, 1.0);
    auto ctx = makeHostCtx(120.0, 1.0, true);
    for (int b = 0; b < 6; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, ctx);
      ctx.ppqPosition += (128.0 / kSr) * (120.0 / 60.0);
    }
    MorsePluginTelemetry telSync{};
    eng.readTelemetry(telSync);
    const float rmsSyncA = measureRms(outL);

    r.passed = (telB.playingBank == 1 && rmsB < 0.05f) &&
               (telA.playingBank == 0 && rmsA > 0.85f) &&
               (telSync.playingBank == 0 && rmsSyncA > 0.85f);
    std::ostringstream oss;
    oss << "bankB=" << telB.playingBank << "(rms=" << rmsB
        << "), manualA=" << telA.playingBank << "(rms=" << rmsA
        << "), hostSyncA=" << telSync.playingBank << "(rms=" << rmsSyncA << ")";
    r.detail = oss.str();
    out.push_back(r);
  }

  // =========================================================================
  // B05: UI Bank A->B under Host Sync (continuous playback + seek invariance)
  // =========================================================================
  {
    TestResult r{};
    r.id = "B05";
    r.name = "UI Bank A->B under Host Sync holds Bank B across continuous blocks and seek";
    MorsePluginEngine eng;
    configureDistinctABPatterns(eng);
    eng.setParameterPlainFromUi(kParamChain, 0.0);
    eng.setParameterPlainFromUi(kParamPattern, 0.0);
    eng.setParameterPlainFromUi(kParamQuantize, 0.0);
    eng.setParameterPlainFromUi(kParamSync, 1.0);
    eng.prepare(kSr, 128);

    auto ctx = makeHostCtx(120.0, 0.0, true);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, ctx);
    ctx.ppqPosition += (128.0 / kSr) * (120.0 / 60.0);
    const float rmsA = measureRms(outL);

    eng.setParameterPlainFromUi(kParamPattern, 1.0);
    for (int b = 0; b < 6; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, ctx);
      ctx.ppqPosition += (128.0 / kSr) * (120.0 / 60.0);
    }
    MorsePluginTelemetry telCont{};
    eng.readTelemetry(telCont);
    const float rmsCont = measureRms(outL);

    // Seek forward to PPQ=5.25 -> must remain Bank B
    ctx.ppqPosition = 5.25;
    for (int b = 0; b < 4; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, ctx);
      ctx.ppqPosition += (128.0 / kSr) * (120.0 / 60.0);
    }
    MorsePluginTelemetry telSeek{};
    eng.readTelemetry(telSeek);
    const float rmsSeek = measureRms(outL);

    r.passed = (rmsA > 0.85f) &&
               (telCont.playingBank == 1 && rmsCont < 0.05f) &&
               (telSeek.playingBank == 1 && rmsSeek < 0.05f);
    std::ostringstream oss;
    oss << "rmsA=" << rmsA << ", contBank=" << telCont.playingBank << "(rms=" << rmsCont
        << "), seekBank=" << telSeek.playingBank << "(rms=" << rmsSeek << ")";
    r.detail = oss.str();
    out.push_back(r);
  }

  // =========================================================================
  // B06: Pattern=1 set BEFORE prepare() survives prepare() (Chain=A)
  // =========================================================================
  {
    TestResult r{};
    r.id = "B06";
    r.name = "Manual Pattern=1 configured BEFORE prepare() survives prepare() and plays Bank B";
    MorsePluginEngine eng;
    configureDistinctABPatterns(eng);
    eng.setParameterPlainFromUi(kParamChain, 0.0);
    eng.setParameterPlainFromUi(kParamQuantize, 0.0);
    eng.setParameterPlainFromUi(kParamPattern, 1.0);
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 128);

    for (int b = 0; b < 4; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }
    MorsePluginTelemetry tel{};
    eng.readTelemetry(tel);
    const float rms = measureRms(outL);

    r.passed = (eng.getParameterPlain(kParamPattern) == 1.0) &&
               (tel.playingBank == 1) && (tel.pendingBank == -1) &&
               (rms < 0.05f);
    std::ostringstream oss;
    oss << "playingBank=" << tel.playingBank << ", rms=" << rms;
    r.detail = oss.str();
    out.push_back(r);
  }

  // =========================================================================
  // B07: Multiple rapid UI changes before the same block (A->B->A->B)
  // =========================================================================
  {
    TestResult r{};
    r.id = "B07";
    r.name = "Multiple UI bank/quantize toggles before the same block converge to final Bank B";
    MorsePluginEngine eng;
    configureDistinctABPatterns(eng);
    eng.setParameterPlainFromUi(kParamChain, 0.0);
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 128);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);

    eng.setParameterPlainFromUi(kParamQuantize, 1.0);
    eng.setParameterPlainFromUi(kParamPattern, 1.0);
    eng.setParameterPlainFromUi(kParamPattern, 0.0);
    eng.setParameterPlainFromUi(kParamQuantize, 0.0);
    eng.setParameterPlainFromUi(kParamPattern, 1.0);

    for (int b = 0; b < 6; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }
    MorsePluginTelemetry tel{};
    eng.readTelemetry(tel);
    const float rms = measureRms(outL);

    r.passed = (tel.playingBank == 1 && tel.pendingBank == -1 && rms < 0.05f);
    r.detail = "playingBank=" + std::to_string(tel.playingBank) + ", rms=" + std::to_string(rms);
    out.push_back(r);
  }

  // =========================================================================
  // B08: Automation A->B and B->A matches UI A->B and B->A bit-for-bit
  // =========================================================================
  {
    TestResult r{};
    r.id = "B08";
    r.name = "UI vs Automation Bank A->B switch produces identical audio and state";
    MorsePluginEngine eUi, eAuto;
    configureDistinctABPatterns(eUi);
    configureDistinctABPatterns(eAuto);
    eUi.setParameterPlainFromUi(kParamChain, 0.0);
    eAuto.setParameterPlainFromUi(kParamChain, 0.0);
    eUi.setParameterPlainFromUi(kParamQuantize, 0.0);
    eAuto.setParameterPlainFromUi(kParamQuantize, 0.0);
    eUi.setParameterPlainFromUi(kParamSync, 0.0);
    eAuto.setParameterPlainFromUi(kParamSync, 0.0);
    eUi.prepare(kSr, 128);
    eAuto.prepare(kSr, 128);

    std::vector<float> aL(128), aR(128), bL(128), bR(128);
    // Block 0 on Bank A
    eUi.process(dcL.data(), dcR.data(), aL.data(), aR.data(), 128, noHost);
    eAuto.process(dcL.data(), dcR.data(), bL.data(), bR.data(), 128, noHost);

    // Block 1: switch at offset 0 via UI vs Automation
    eUi.setParameterPlainFromUi(kParamPattern, 1.0);
    SampleAccurateAutomationQueue q;
    q.clear();
    q.pushPlain(0, kParamPattern, 1.0, 128);

    for (int blk = 0; blk < 8; ++blk) {
      eUi.process(dcL.data(), dcR.data(), aL.data(), aR.data(), 128, noHost);
      eAuto.process(dcL.data(), dcR.data(), bL.data(), bR.data(), 128, noHost, blk == 0 ? &q : nullptr);
      compareBuffers(aL, bL, r.maxAbsDiff, r.bitMismatches);
      compareBuffers(aR, bR, r.maxAbsDiff, r.bitMismatches);
    }
    MorsePluginTelemetry tUi{}, tAuto{};
    eUi.readTelemetry(tUi);
    eAuto.readTelemetry(tAuto);

    r.passed = (r.bitMismatches == 0) &&
               (tUi.playingBank == 1) && (tAuto.playingBank == 1) &&
               (eUi.getParameterPlain(kParamPattern) == 1.0) &&
               (eAuto.getParameterPlain(kParamPattern) == 1.0);
    r.detail = "UI vs Auto bitMismatches=" + std::to_string(r.bitMismatches) +
               ", bank=" + std::to_string(tUi.playingBank) + "/" + std::to_string(tAuto.playingBank);
    out.push_back(r);
  }

  // =========================================================================
  // B09: Save & Restore preserves manual Bank B override (Chain=A, Pattern=1)
  //      AND engine.reset() preserves manual Bank B override
  // =========================================================================
  {
    TestResult r{};
    r.id = "B09";
    r.name = "Save/Restore and engine.reset() preserve manual Bank B with Chain=A";
    MorsePluginEngine eng;
    configureDistinctABPatterns(eng);
    eng.setParameterPlainFromUi(kParamChain, 0.0);
    eng.setParameterPlainFromUi(kParamQuantize, 0.0);
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 128);

    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    eng.setParameterPlainFromUi(kParamPattern, 1.0);
    for (int b = 0; b < 4; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }

    // Test engine.reset() (called by VST3 setProcessing(false))
    eng.reset();
    for (int b = 0; b < 4; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }
    MorsePluginTelemetry telReset{};
    eng.readTelemetry(telReset);
    const float rmsAfterReset = measureRms(outL);

    // Save & restore into fresh engine
    const auto bin = eng.getStateBinary();
    MorsePluginEngine restored;
    restored.prepare(kSr, 128);
    const auto st = restored.setStateBinary(bin.data(), bin.size(), true);
    for (int b = 0; b < 4; ++b) {
      restored.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }
    MorsePluginTelemetry telRestored{};
    restored.readTelemetry(telRestored);
    const float rmsRestored = measureRms(outL);

    r.passed = (st == StateLoadStatus::Ok) &&
               (telReset.playingBank == 1 && rmsAfterReset < 0.05f) &&
               (telRestored.playingBank == 1 && rmsRestored < 0.05f) &&
               (restored.getParameterPlain(kParamPattern) == 1.0);
    std::ostringstream oss;
    oss << "afterReset(bank=" << telReset.playingBank << ",rms=" << rmsAfterReset
        << "), restored(bank=" << telRestored.playingBank << ",rms=" << rmsRestored << ")";
    r.detail = oss.str();
    out.push_back(r);
  }

  // =========================================================================
  // B10: Preset switch followed immediately by Bank A->B switch
  // =========================================================================
  {
    TestResult r{};
    r.id = "B10";
    r.name = "Factory preset load followed by UI Bank B switch activates Bank B audio";
    MorsePluginEngine eng;
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 128);
    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);

    // Load preset 0 (Chain A), then override banks to distinct patterns and switch to B
    eng.loadFactoryPreset(0, true);
    configureDistinctABPatterns(eng);
    eng.setParameterPlainFromUi(kParamQuantize, 0.0);
    eng.setParameterPlainFromUi(kParamPattern, 1.0);

    for (int b = 0; b < 6; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }
    MorsePluginTelemetry tel{};
    eng.readTelemetry(tel);
    const float rms = measureRms(outL);

    r.passed = (tel.playingBank == 1 && tel.pendingBank == -1 && rms < 0.05f);
    r.detail = "post-preset playingBank=" + std::to_string(tel.playingBank) + ", rms=" + std::to_string(rms);
    out.push_back(r);
  }

  // =========================================================================
  // B11: Active Chain modes (AB, AABB, AAAB, ABBA) cycle bank sequence &
  //      manual bank switch aligns chainPosition cleanly
  // =========================================================================
  {
    TestResult r{};
    r.id = "B11";
    r.name = "Active Chain modes (AB, AABB, AAAB, ABBA) alternate audio banks & align on manual switch";
    bool ok = true;
    const int32_t expectedSeqs[4][4] = {
      { 0, 1, 0, 1 }, // AB
      { 0, 0, 1, 1 }, // AABB
      { 0, 0, 0, 1 }, // AAAB
      { 0, 1, 1, 0 }, // ABBA
    };
    for (int m = 0; m < 4; ++m) {
      MorsePluginEngine eng;
      configureDistinctABPatterns(eng);
      eng.setParameterPlainFromUi(kParamChain, static_cast<double>(2 + m));
      eng.setParameterPlainFromUi(kParamSync, 0.0);
      eng.prepare(kSr, 128);

      // 4 steps @ 1/16, 120 BPM, 48kHz = 24000 samples/cycle.
      // Check mid-cycle RMS on cycles 0, 1, 2, 3
      for (int cyc = 0; cyc < 4; ++cyc) {
        // Process 24000 samples in chunks of 120 samples (exact 200 blocks/cycle)
        std::vector<float> bIn(120, 1.0f), bOutL(120), bOutR(120);
        float midRms = 0.0f;
        int32_t midBank = -1;
        for (int blk = 0; blk < 200; ++blk) {
          eng.process(bIn.data(), bIn.data(), bOutL.data(), bOutR.data(), 120, noHost);
          if (blk == 100) {
            midRms = measureRms(bOutL);
            MorsePluginTelemetry t{};
            eng.readTelemetry(t);
            midBank = t.playingBank;
          }
        }
        const int32_t expBank = expectedSeqs[m][cyc];
        if (midBank != expBank) ok = false;
        if (expBank == 0 && midRms < 0.85f) ok = false;
        if (expBank == 1 && midRms > 0.05f) ok = false;
      }

      // Manual immediate jump to Bank B in active chain aligns chainPosition to a Bank B slot
      eng.setParameterPlainFromUi(kParamQuantize, 0.0);
      eng.setParameterPlainFromUi(kParamPattern, 1.0);
      for (int b = 0; b < 6; ++b) {
        eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
      }
      MorsePluginTelemetry tManual{};
      eng.readTelemetry(tManual);
      if (tManual.playingBank != 1 || measureRms(outL) > 0.05f) ok = false;
    }

    r.passed = ok;
    r.detail = ok ? "All 4 active chain modes (AB/AABB/AAAB/ABBA) verified on audio & manual jump" : "Chain mismatch";
    out.push_back(r);
  }

  // =========================================================================
  // B12: Switching Chain A -> B updates Pattern parameter & audio coherently
  // =========================================================================
  {
    TestResult r{};
    r.id = "B12";
    r.name = "Explicit Chain A->B transition updates Pattern, telemetry, and audio coherently";
    MorsePluginEngine eng;
    configureDistinctABPatterns(eng);
    eng.setParameterPlainFromUi(kParamChain, 0.0);
    eng.setParameterPlainFromUi(kParamPattern, 0.0);
    eng.setParameterPlainFromUi(kParamQuantize, 0.0);
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(kSr, 128);

    eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    const float rmsA = measureRms(outL);

    eng.setParameterPlainFromUi(kParamChain, 1.0); // Chain B
    for (int b = 0; b < 6; ++b) {
      eng.process(dcL.data(), dcR.data(), outL.data(), outR.data(), 128, noHost);
    }
    MorsePluginTelemetry tel{};
    eng.readTelemetry(tel);
    const float rmsB = measureRms(outL);

    r.passed = (rmsA > 0.85f) && (rmsB < 0.05f) &&
               (tel.playingBank == 1) &&
               (eng.getParameterPlain(kParamPattern) == 1.0) &&
               (eng.getParameterPlain(kParamChain) == 1.0);
    std::ostringstream oss;
    oss << "rmsA=" << rmsA << ", rmsB=" << rmsB
        << ", bank=" << tel.playingBank
        << ", patternParam=" << eng.getParameterPlain(kParamPattern);
    r.detail = oss.str();
    out.push_back(r);
  }
}

} // namespace morse_plugin_tests
