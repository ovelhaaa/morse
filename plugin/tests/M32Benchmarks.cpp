/**
 * MORSE M3.2 — Real-Time Audio + MIDI Performance Benchmark Harness (Scenarios A..J)
 *
 * Measures real local CPU timing across:
 *   - Sample rates: 44.1 kHz, 48 kHz, 96 kHz
 *   - Block sizes: 32, 64, 128, 256, 512 frames
 *   - Scenarios A..J:
 *       A: Idle / Bypassed (MIDI enabled, no traffic)
 *       B: Active DSP (MIDI disabled)
 *       C: Active DSP (MIDI enabled, no traffic — zero-overhead check)
 *       D: Continuous Expression Pedal CC11 (1 CC per block)
 *       E: Dense Expression + Multi-CC Burst (16 CCs per block)
 *       F: Footswitch Toggle + Duplicate 127x3 Burst
 *       G: Program Change Preset Switch + Performance Lock
 *       H: 32-step Independent Stereo + Continuous MIDI
 *       I: Zero-frame VST3 Parameter Flush + MIDI CC
 *       J: Multi-Instance (4 concurrent engines + MIDI traffic)
 *
 * Writes JSON results to experiments/geastack-ui/artifacts/m32_benchmarks.json.
 */

#include "MorsePluginEngine.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <memory>
#include <string>
#include <vector>

namespace {

using namespace morse_plugin;
using Clock = std::chrono::steady_clock;

struct BenchResult {
  std::string scenario;
  double sampleRate = 48000.0;
  int blockSize = 128;
  int blocks = 0;
  double avgUs = 0.0;
  double p95Us = 0.0;
  double p99Us = 0.0;
  double maxUs = 0.0;
  double budgetUs = 0.0;
  double cpuPct = 0.0;
};

static BenchResult runScenario(
    const char* name,
    int scenarioIdx,
    double sampleRate,
    int blockSize,
    int numBlocks) {
  MorsePluginEngine eng;
  eng.prepare(sampleRate, blockSize);

  std::vector<std::unique_ptr<MorsePluginEngine>> multi;
  if (scenarioIdx == 9) {
    for (int i = 0; i < 4; ++i) {
      auto ptr = std::make_unique<MorsePluginEngine>();
      ptr->prepare(sampleRate, blockSize);
      multi.push_back(std::move(ptr));
    }
  }

  if (scenarioIdx == 0) {
    eng.setParameterPlainFromUi(kParamBypass, 1.0);
  } else if (scenarioIdx == 1) {
    auto p = eng.midiProfile();
    p.midiEnabled = 0;
    eng.setMidiProfileFromUi(p);
  } else if (scenarioIdx == 6) {
    eng.setPerformanceLockMaskFromUi(kPerfLockBpm | kPerfLockOutput | kPerfLockMix);
  } else if (scenarioIdx == 7) {
    eng.setParameterPlainFromUi(kParamSteps, 32.0);
    eng.setParameterPlainFromUi(kParamStereoMode, 3.0);
  }

  std::vector<float> inL(static_cast<size_t>(blockSize), 0.35f);
  std::vector<float> inR(static_cast<size_t>(blockSize), -0.35f);
  std::vector<float> outL(static_cast<size_t>(blockSize), 0.0f);
  std::vector<float> outR(static_cast<size_t>(blockSize), 0.0f);

  MorseHostContext ctx{};
  ctx.valid = true;
  ctx.isPlaying = true;
  ctx.hasTempo = true;
  ctx.tempoBpm = 122.0;

  SampleAccurateAutomationQueue q;

  // Warmup
  for (int w = 0; w < 20; ++w) {
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, nullptr);
  }

  std::vector<double> timesUs;
  timesUs.reserve(static_cast<size_t>(numBlocks));

  for (int b = 0; b < numBlocks; ++b) {
    const auto t0 = Clock::now();
    q.clear();

    if (scenarioIdx == 3) {
      eng.processRawMidiCcOnAudioThread(1, 11, static_cast<uint8_t>((b * 5) & 127), 0, blockSize, q);
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, &q);
    } else if (scenarioIdx == 4) {
      for (int k = 0; k < 16; ++k) {
        eng.processRawMidiCcOnAudioThread(
            1, (k % 2 == 0) ? 11 : 20, static_cast<uint8_t>((b * 7 + k * 9) & 127),
            (k * blockSize) / 16, blockSize, q);
      }
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, &q);
    } else if (scenarioIdx == 5) {
      eng.processRawMidiCcOnAudioThread(1, 80, 127, 0, blockSize, q);
      eng.processRawMidiCcOnAudioThread(1, 80, 127, 1, blockSize, q);
      eng.processRawMidiCcOnAudioThread(1, 80, 127, 2, blockSize, q);
      eng.processRawMidiCcOnAudioThread(1, 80, 0, 3, blockSize, q);
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, &q);
    } else if (scenarioIdx == 6) {
      if (b % 16 == 0) eng.processProgramChangeOnAudioThread(1, (b / 16) % 16, 0, blockSize, q);
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, &q);
    } else if (scenarioIdx == 7) {
      eng.processRawMidiCcOnAudioThread(1, 11, static_cast<uint8_t>((b * 3) & 127), 0, blockSize, q);
      eng.processRawMidiCcOnAudioThread(1, 21, static_cast<uint8_t>((b * 7) & 127), blockSize / 2, blockSize, q);
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, &q);
    } else if (scenarioIdx == 8) {
      eng.processRawMidiCcOnAudioThread(1, 11, static_cast<uint8_t>((b * 5) & 127), 0, blockSize, q);
      eng.processParameterFlush(&q);
    } else if (scenarioIdx == 9) {
      for (size_t i = 0; i < multi.size(); ++i) {
        q.clear();
        multi[i]->processRawMidiCcOnAudioThread(
            1, 11, static_cast<uint8_t>((b * 5 + static_cast<int>(i) * 19) & 127), 0, blockSize, q);
        multi[i]->process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, &q);
      }
    } else {
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, nullptr);
    }

    const auto t1 = Clock::now();
    const double us = std::chrono::duration<double, std::micro>(t1 - t0).count();
    timesUs.push_back(us);
  }

  std::sort(timesUs.begin(), timesUs.end());
  double sum = 0.0;
  for (double v : timesUs) sum += v;

  BenchResult r;
  r.scenario = name;
  r.sampleRate = sampleRate;
  r.blockSize = blockSize;
  r.blocks = numBlocks;
  r.avgUs = sum / static_cast<double>(numBlocks);
  r.p95Us = timesUs[static_cast<size_t>(numBlocks * 0.95)];
  r.p99Us = timesUs[static_cast<size_t>(numBlocks * 0.99)];
  r.maxUs = timesUs.back();
  r.budgetUs = (static_cast<double>(blockSize) / sampleRate) * 1e6;
  r.cpuPct = (r.avgUs / r.budgetUs) * 100.0;
  return r;
}

} // namespace

int main(int argc, char** argv) {
  const std::string outPath = (argc > 1 && argv[1] && argv[1][0] != '\0')
      ? std::string(argv[1])
      : std::string("experiments/geastack-ui/artifacts/m32_benchmarks.json");
  std::printf("[M3.2 BENCHMARKS] Running Scenarios A..J across 44.1/48/96 kHz & 32..512 frames...\n");

  const char* scenarioNames[10] = {
      "A_Idle_Bypass_MidiEnabled",
      "B_ActiveDSP_MidiDisabled",
      "C_ActiveDSP_MidiEnabled_Idle",
      "D_Continuous_Expression_CC11",
      "E_Dense_16CC_Burst",
      "F_Footswitch_Dup127x3",
      "G_ProgramChange_PerfLock",
      "H_32Step_Stereo_MIDI",
      "I_ParamFlush_MIDI",
      "J_MultiInstance_4x_MIDI",
  };

  std::vector<BenchResult> results;

  for (int s = 0; s < 10; ++s) {
    auto r = runScenario(scenarioNames[s], s, 48000.0, 128, 1000);
    std::printf("  %-30s | 48kHz/%3d | avg=%6.2f us | p95=%6.2f us | p99=%6.2f us | cpu=%5.2f%%\n",
                r.scenario.c_str(), r.blockSize, r.avgUs, r.p95Us, r.p99Us, r.cpuPct);
    results.push_back(r);
  }

  const double srs[3] = {44100.0, 48000.0, 96000.0};
  const int blks[5] = {32, 64, 128, 256, 512};
  for (double sr : srs) {
    for (int bs : blks) {
      auto r = runScenario("D_Matrix_ExprCC11", 3, sr, bs, 600);
      results.push_back(r);
    }
  }

  const std::filesystem::path outFsPath(outPath);
  if (outFsPath.has_parent_path()) {
    std::filesystem::create_directories(outFsPath.parent_path());
  }
  std::ofstream out(outPath);
  out << "{\n  \"version\": \"0.3.2.1\",\n  \"results\": [\n";
  for (size_t i = 0; i < results.size(); ++i) {
    const auto& r = results[i];
    out << std::fixed << std::setprecision(3)
        << "    {\"scenario\": \"" << r.scenario
        << "\", \"sampleRate\": " << r.sampleRate
        << ", \"blockSize\": " << r.blockSize
        << ", \"blocks\": " << r.blocks
        << ", \"avgUs\": " << r.avgUs
        << ", \"p95Us\": " << r.p95Us
        << ", \"p99Us\": " << r.p99Us
        << ", \"maxUs\": " << r.maxUs
        << ", \"budgetUs\": " << r.budgetUs
        << ", \"cpuPct\": " << r.cpuPct << "}";
    if (i + 1 < results.size()) out << ",";
    out << "\n";
  }
  out << "  ]\n}\n";
  out.close();

  std::printf("[M3.2 BENCHMARKS] Saved %zu benchmark rows to %s\n",
              results.size(), outPath.c_str());
  return 0;
}
