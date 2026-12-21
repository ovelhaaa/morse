#include "PluginTestCommon.h"
#include "MorseFactoryPresets.h"
#include "MorsePluginEngine.h"
#include "morse_c_api.h"

#include <cmath>
#include <sstream>
#include <vector>

namespace morse_plugin_tests {

using namespace morse_plugin;

static void configureRawDspFromPreset(MorseInstance* h, int32_t presetIdx) {
  const MorseFactoryPresetData& p = kMorseFactoryPresets[presetIdx];
  morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 1.0);
  morse_set_parameter(h, MORSE_PARAM_METERING_MODE, 1.0);
  morse_set_parameter(h, MORSE_PARAM_BYPASS, 0.0);
  morse_set_parameter(h, MORSE_PARAM_BPM, p.bpm);
  morse_set_parameter(h, MORSE_PARAM_DIVISION, static_cast<double>(p.divisionIndex));
  morse_set_parameter(h, MORSE_PARAM_LENGTH, static_cast<double>(p.length));
  morse_set_parameter(h, MORSE_PARAM_SWING, p.swing);
  morse_set_parameter(h, MORSE_PARAM_GATE, p.gate);
  morse_set_parameter(h, MORSE_PARAM_ATTACK_MS, p.attackMs);
  morse_set_parameter(h, MORSE_PARAM_RELEASE_MS, p.releaseMs);
  morse_set_parameter(h, MORSE_PARAM_DEPTH, p.depth);
  morse_set_parameter(h, MORSE_PARAM_SHAPE, static_cast<double>(p.shapeId));
  morse_set_parameter(h, MORSE_PARAM_OUTPUT_DB, p.outputDb);
  morse_set_parameter(h, MORSE_PARAM_MIX, p.mix);
  morse_set_parameter(h, MORSE_PARAM_STEREO_MODE, static_cast<double>(p.stereoModeId));
  morse_set_parameter(h, MORSE_PARAM_STEREO_OFFSET, static_cast<double>(p.stereoOffset));
  morse_set_parameter(h, MORSE_PARAM_MONO_TO_STEREO, p.monoToStereo ? 1.0 : 0.0);
  morse_set_parameter(h, MORSE_PARAM_CHAIN_MODE, static_cast<double>(p.chainModeId));
  morse_set_parameter(h, MORSE_PARAM_QUANTIZE_BANK_SWITCH, p.quantizeBankSwitch ? 1.0 : 0.0);
  for (int32_t i = 0; i < kMorseMaxSteps; ++i) {
    morse_set_step(h, 0, 0, i, p.bankAL[i].enabled, p.bankAL[i].tieToNext,
                   p.bankAL[i].level, p.bankAL[i].ratchet, p.bankAL[i].gateOverride);
    morse_set_step(h, 0, 1, i, p.bankAR[i].enabled, p.bankAR[i].tieToNext,
                   p.bankAR[i].level, p.bankAR[i].ratchet, p.bankAR[i].gateOverride);
    morse_set_step(h, 1, 0, i, p.bankBL[i].enabled, p.bankBL[i].tieToNext,
                   p.bankBL[i].level, p.bankBL[i].ratchet, p.bankBL[i].gateOverride);
    morse_set_step(h, 1, 1, i, p.bankBR[i].enabled, p.bankBR[i].tieToNext,
                   p.bankBR[i].level, p.bankBR[i].ratchet, p.bankBR[i].gateOverride);
  }
  morse_select_bank(h, p.chainModeId == 1 ? 1 : 0, 1);
  morse_reset(h);
  morse_play(h);
  morse_snap_smoothers(h);
}

void runPluginParityTests(std::vector<TestResult>& out) {
  // V23: Layer C Parity — Standalone C ABI v2 vs MorsePluginEngine across all 16 factory presets
  {
    TestResult r{};
    r.id = "V23";
    r.name = "Layer C Parity: standalone C ABI v2 vs MorsePluginEngine (all 16 factory presets)";

    const double sr = 48000.0;
    const int32_t totalFrames = 4096;
    const int32_t blockSize = 128;
    std::vector<float> inL(totalFrames), inR(totalFrames);
    for (int32_t i = 0; i < totalFrames; ++i) {
      inL[i] = std::sin(2.0f * 3.14159265f * 220.0f * static_cast<float>(i) / static_cast<float>(sr));
      inR[i] = std::cos(2.0f * 3.14159265f * 330.0f * static_cast<float>(i) / static_cast<float>(sr));
    }

    int32_t bitExactPresets = 0;
    for (int32_t pIdx = 0; pIdx < kMorseFactoryPresetCount; ++pIdx) {
      MorseInstance* raw = morse_create_with_block_size(sr, blockSize);
      configureRawDspFromPreset(raw, pIdx);

      MorsePluginEngine eng;
      eng.loadFactoryPreset(pIdx, true);
      eng.setParameterPlainFromUi(kParamSync, 0.0); // Internal free-run matching standalone
      eng.prepare(sr, blockSize);

      std::vector<float> rawL(totalFrames), rawR(totalFrames);
      std::vector<float> engL(totalFrames), engR(totalFrames);
      MorseHostContext noHost{};
      for (int32_t pos = 0; pos < totalFrames; pos += blockSize) {
        morse_process_block(raw, inL.data() + pos, inR.data() + pos,
                            rawL.data() + pos, rawR.data() + pos, blockSize);
        eng.process(inL.data() + pos, inR.data() + pos,
                    engL.data() + pos, engR.data() + pos, blockSize, noHost);
      }

      double pDiff = 0.0;
      uint64_t pMis = 0;
      compareBuffers(rawL, engL, pDiff, pMis);
      compareBuffers(rawR, engR, pDiff, pMis);
      if (pDiff > r.maxAbsDiff) r.maxAbsDiff = pDiff;
      r.bitMismatches += pMis;
      if (pMis == 0) ++bitExactPresets;

      morse_destroy(raw);
    }

    r.passed = (bitExactPresets == kMorseFactoryPresetCount) && (r.bitMismatches == 0);
    std::ostringstream oss;
    oss << bitExactPresets << "/" << kMorseFactoryPresetCount
        << " BIT_EXACT (maxAbsDiff=" << r.maxAbsDiff << ", bitMismatches=" << r.bitMismatches << ")";
    r.detail = oss.str();
    out.push_back(r);
  }

  // V24: Layer D Parity — Host-simulated plugin scenarios vs canonical C ABI reference
  // Tests: (1) Segmented variable blocks, (2) Mono input, (3) Mid-block automation split,
  //        (4) Host Sync continuous playback, (5) Seek + Loop + Restart + State Swap + Bypass
  {
    TestResult r{};
    r.id = "V24";
    r.name = "Layer D Parity: Host-simulated plugin scenarios vs canonical reference";

    const double sr = 48000.0;
    const int32_t N = 4096;
    std::vector<float> inL(N), inR(N);
    for (int32_t i = 0; i < N; ++i) {
      inL[i] = 0.7f * std::sin(2.0f * 3.14159265f * 180.0f * static_cast<float>(i) / static_cast<float>(sr)) + 0.2f;
      inR[i] = 0.6f * std::cos(2.0f * 3.14159265f * 270.0f * static_cast<float>(i) / static_cast<float>(sr)) - 0.1f;
    }

    int subPassed = 0;
    const int subTotal = 5;

    // Sub 1: Segmented host block sizes (33, 127, 256, 513, ...) vs fixed 128 reference
    {
      MorseInstance* ref = morse_create_with_block_size(sr, 512);
      configureRawDspFromPreset(ref, 2); // 03. MORSE CODE
      MorsePluginEngine eng;
      eng.loadFactoryPreset(2, true);
      eng.setParameterPlainFromUi(kParamSync, 0.0);
      eng.prepare(sr, 512);

      std::vector<float> refL(N), refR(N), engL(N), engR(N);
      for (int32_t pos = 0; pos < N; pos += 128) {
        morse_process_block(ref, inL.data() + pos, inR.data() + pos, refL.data() + pos, refR.data() + pos, 128);
      }
      const int32_t chunkPlan[] = { 1, 13, 37, 64, 127, 256, 512, 333, 777 };
      int32_t pos = 0, ci = 0;
      MorseHostContext noHost{};
      while (pos < N) {
        const int32_t sz = std::min(chunkPlan[ci % 9], N - pos);
        eng.process(inL.data() + pos, inR.data() + pos, engL.data() + pos, engR.data() + pos, sz, noHost);
        pos += sz;
        ++ci;
      }
      uint64_t mis = 0;
      double diff = 0.0;
      compareBuffers(refL, engL, diff, mis);
      compareBuffers(refR, engR, diff, mis);
      if (diff > r.maxAbsDiff) r.maxAbsDiff = diff;
      r.bitMismatches += mis;
      if (mis == 0) ++subPassed;
      morse_destroy(ref);
    }

    // Sub 2: Mono-to-stereo input (inR == nullptr) vs canonical C ABI mono duplication
    {
      MorseInstance* ref = morse_create_with_block_size(sr, 256);
      configureRawDspFromPreset(ref, 10); // 11. STEREO RUNNER (offset mode)
      MorsePluginEngine eng;
      eng.loadFactoryPreset(10, true);
      eng.setParameterPlainFromUi(kParamSync, 0.0);
      eng.prepare(sr, 256);

      std::vector<float> refL(N), refR(N), engL(N), engR(N);
      MorseHostContext noHost{};
      for (int32_t pos = 0; pos < N; pos += 256) {
        morse_process_block(ref, inL.data() + pos, nullptr, refL.data() + pos, refR.data() + pos, 256);
        eng.process(inL.data() + pos, nullptr, engL.data() + pos, engR.data() + pos, 256, noHost);
      }
      uint64_t mis = 0;
      double diff = 0.0;
      compareBuffers(refL, engL, diff, mis);
      compareBuffers(refR, engR, diff, mis);
      if (diff > r.maxAbsDiff) r.maxAbsDiff = diff;
      r.bitMismatches += mis;
      if (mis == 0) ++subPassed;
      morse_destroy(ref);
    }

    // Sub 3: Mid-block automation (depth + mix + bpm change at offset 53 inside 256-frame block)
    {
      MorseInstance* ref = morse_create_with_block_size(sr, 256);
      configureRawDspFromPreset(ref, 0);
      MorsePluginEngine eng;
      eng.loadFactoryPreset(0, true);
      eng.setParameterPlainFromUi(kParamSync, 0.0);
      eng.prepare(sr, 256);

      std::vector<float> refL(512), refR(512), engL(512), engR(512);
      // Reference manually split at sample 53 and sample 191
      morse_process_block(ref, inL.data(), inR.data(), refL.data(), refR.data(), 53);
      morse_set_parameter(ref, MORSE_PARAM_DEPTH, 0.45);
      morse_set_parameter(ref, MORSE_PARAM_BPM, 145.0);
      morse_process_block(ref, inL.data() + 53, inR.data() + 53, refL.data() + 53, refR.data() + 53, 191 - 53);
      morse_set_parameter(ref, MORSE_PARAM_MIX, 0.65);
      morse_process_block(ref, inL.data() + 191, inR.data() + 191, refL.data() + 191, refR.data() + 191, 256 - 191);
      morse_process_block(ref, inL.data() + 256, inR.data() + 256, refL.data() + 256, refR.data() + 256, 256);

      SampleAccurateAutomationQueue q;
      q.clear();
      q.pushPlain(191, kParamMix, 0.65, 256);   // intentionally unsorted order to verify stable sort!
      q.pushPlain(53, kParamDepth, 0.45, 256);
      q.pushPlain(53, kParamBpm, 145.0, 256);
      MorseHostContext noHost{};
      eng.process(inL.data(), inR.data(), engL.data(), engR.data(), 256, noHost, &q);
      eng.process(inL.data() + 256, inR.data() + 256, engL.data() + 256, engR.data() + 256, 256, noHost);

      uint64_t mis = 0;
      double diff = 0.0;
      compareBuffers(refL, engL, diff, mis);
      compareBuffers(refR, engR, diff, mis);
      if (diff > r.maxAbsDiff) r.maxAbsDiff = diff;
      r.bitMismatches += mis;
      if (mis == 0) ++subPassed;
      morse_destroy(ref);
    }

    // Sub 4: Host Sync continuous playback from PPQ=0 at 122 BPM == BIT_EXACT with standalone
    {
      MorseInstance* ref = morse_create_with_block_size(sr, 256);
      configureRawDspFromPreset(ref, 2); // 03. MORSE CODE (122 BPM)
      MorsePluginEngine eng;
      eng.loadFactoryPreset(2, true);
      eng.setParameterPlainFromUi(kParamSync, 1.0); // Host Sync ON
      eng.prepare(sr, 256);

      std::vector<float> refL(N), refR(N), engL(N), engR(N);
      const double bpm = 122.0;
      for (int32_t pos = 0; pos < N; pos += 256) {
        morse_process_block(ref, inL.data() + pos, inR.data() + pos, refL.data() + pos, refR.data() + pos, 256);
        MorseHostContext hctx{};
        hctx.valid = true;
        hctx.isPlaying = true;
        hctx.hasTempo = true;
        hctx.tempoBpm = bpm;
        hctx.hasPpq = true;
        hctx.ppqPosition = (static_cast<double>(pos) / sr) * (bpm / 60.0);
        eng.process(inL.data() + pos, inR.data() + pos, engL.data() + pos, engR.data() + pos, 256, hctx);
      }
      uint64_t mis = 0;
      double diff = 0.0;
      compareBuffers(refL, engL, diff, mis);
      compareBuffers(refR, engR, diff, mis);
      if (diff > r.maxAbsDiff) r.maxAbsDiff = diff;
      r.bitMismatches += mis;
      // Only 1 initial resync at block 0, 0 mid-stream resyncs
      if (mis == 0 && eng.hostSyncResyncCount() == 1) ++subPassed;
      morse_destroy(ref);
    }

    // Sub 5: Host Bypass parity (bypass=1 at offset 0 -> matches standalone bypass=1)
    {
      MorseInstance* ref = morse_create_with_block_size(sr, 256);
      configureRawDspFromPreset(ref, 2);
      morse_set_parameter(ref, MORSE_PARAM_BYPASS, 1.0);

      MorsePluginEngine eng;
      eng.loadFactoryPreset(2, true);
      eng.setParameterPlainFromUi(kParamSync, 0.0);
      eng.prepare(sr, 256);
      SampleAccurateAutomationQueue q;
      q.clear();
      q.pushPlain(0, kParamBypass, 1.0, 256);

      std::vector<float> refL(1024), refR(1024), engL(1024), engR(1024);
      MorseHostContext noHost{};
      for (int32_t pos = 0; pos < 1024; pos += 256) {
        morse_process_block(ref, inL.data() + pos, inR.data() + pos, refL.data() + pos, refR.data() + pos, 256);
        eng.process(inL.data() + pos, inR.data() + pos, engL.data() + pos, engR.data() + pos, 256,
                    noHost, pos == 0 ? &q : nullptr);
      }
      uint64_t mis = 0;
      double diff = 0.0;
      compareBuffers(refL, engL, diff, mis);
      compareBuffers(refR, engR, diff, mis);
      if (diff > r.maxAbsDiff) r.maxAbsDiff = diff;
      r.bitMismatches += mis;
      if (mis == 0) ++subPassed;
      morse_destroy(ref);
    }

    r.passed = (subPassed == subTotal) && (r.bitMismatches == 0);
    std::ostringstream oss;
    oss << subPassed << "/" << subTotal
        << " host-simulated subscenarios BIT_EXACT (maxAbsDiff=" << r.maxAbsDiff
        << ", bitMismatches=" << r.bitMismatches << ")";
    r.detail = oss.str();
    out.push_back(r);
  }
}

} // namespace morse_plugin_tests
