#include "MorseAutomation.h"
#include "MorseFactoryPresets.h"
#include "MorseHostSync.h"
#include "MorsePluginEngine.h"
#include "morse_c_api.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace morse_plugin;
using SteadyClock = std::chrono::steady_clock;

struct BenchStat {
  std::string id;
  std::string label;
  int32_t instances = 1;
  int32_t blockSize = 128;
  int32_t blocksPerRound = 3000;
  int32_t rounds = 5;
  std::vector<double> nsPerSampleRounds;
  double medianNsPerSample = 0.0;
  double minNsPerSample = 0.0;
  double maxNsPerSample = 0.0;
  double medianBlockUs = 0.0;
  double p95BlockUs = 0.0;
  double p99BlockUs = 0.0;
  double p999BlockUs = 0.0;
  double maxBlockUs = 0.0;
  double budgetUs = 0.0;
  double cpuPctAt48k = 0.0;
  double xRealtime = 0.0;
  uint64_t deadlinesExceeded = 0;
  double checksum = 0.0;
};

static double percentileSorted(const std::vector<double>& sorted, double q) {
  if (sorted.empty()) return 0.0;
  const double pos = q * static_cast<double>(sorted.size() - 1);
  const size_t lo = static_cast<size_t>(std::floor(pos));
  const size_t hi = std::min(sorted.size() - 1, lo + 1);
  const double frac = pos - static_cast<double>(lo);
  return sorted[lo] * (1.0 - frac) + sorted[hi] * frac;
}

static void configureRawPreset(MorseInstance* h, int32_t presetIdx) {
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
  morse_set_parameter(h, MORSE_PARAM_CHAIN_MODE, static_cast<double>(p.chainModeId));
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
  morse_reset(h);
  morse_play(h);
  morse_snap_smoothers(h);
}

static void finalizeStat(BenchStat& st, std::vector<double>& blockTimesUs, double sampleRate) {
  std::vector<double> sortedR = st.nsPerSampleRounds;
  std::sort(sortedR.begin(), sortedR.end());
  st.medianNsPerSample = sortedR[sortedR.size() / 2];
  st.minNsPerSample = sortedR.front();
  st.maxNsPerSample = sortedR.back();

  st.budgetUs = (static_cast<double>(st.blockSize) / sampleRate) * 1e6;
  st.deadlinesExceeded = 0;
  for (double us : blockTimesUs) {
    if (us > st.budgetUs) st.deadlinesExceeded += 1;
  }

  std::sort(blockTimesUs.begin(), blockTimesUs.end());
  st.medianBlockUs = percentileSorted(blockTimesUs, 0.50);
  st.p95BlockUs = percentileSorted(blockTimesUs, 0.95);
  st.p99BlockUs = percentileSorted(blockTimesUs, 0.99);
  st.p999BlockUs = percentileSorted(blockTimesUs, 0.999);
  st.maxBlockUs = blockTimesUs.empty() ? 0.0 : blockTimesUs.back();

  const double samplePeriodNs = 1e9 / sampleRate;
  st.cpuPctAt48k = (st.medianNsPerSample * static_cast<double>(st.instances) / samplePeriodNs) * 100.0;
  st.xRealtime = st.medianNsPerSample > 0.0
                     ? (samplePeriodNs / (st.medianNsPerSample * static_cast<double>(st.instances)))
                     : 0.0;
}

int main(int argc, char** argv) {
  int32_t rounds = 5;
  int32_t blocksPerRound = 3000;
  int32_t blockSize = 128;
  std::string jsonPath;
  std::string labelTag = "m25";

  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--rounds") == 0 && i + 1 < argc) rounds = std::atoi(argv[++i]);
    else if (std::strcmp(argv[i], "--blocks") == 0 && i + 1 < argc) blocksPerRound = std::atoi(argv[++i]);
    else if (std::strcmp(argv[i], "--block-size") == 0 && i + 1 < argc) blockSize = std::atoi(argv[++i]);
    else if (std::strcmp(argv[i], "--json") == 0 && i + 1 < argc) jsonPath = argv[++i];
    else if (std::strcmp(argv[i], "--tag") == 0 && i + 1 < argc) labelTag = argv[++i];
  }

  const double sr = 48000.0;
  std::vector<float> inL(blockSize), inR(blockSize), outL(blockSize), outR(blockSize);
  for (int32_t i = 0; i < blockSize; ++i) {
    inL[i] = 0.7f * std::sin(2.0f * 3.14159265f * 220.0f * static_cast<float>(i) / static_cast<float>(sr));
    inR[i] = 0.7f * std::cos(2.0f * 3.14159265f * 330.0f * static_cast<float>(i) / static_cast<float>(sr));
  }

  morse_runtime_init();
  std::vector<BenchStat> stats;

  // B: M2/M2.5 opaque handle internal buffers (zero-copy)
  {
    BenchStat st;
    st.id = "B_opaque_internal";
    st.label = "GeaStack DSP internal buffers (morse_process_internal_buffers)";
    st.instances = 1;
    st.blockSize = blockSize;
    st.blocksPerRound = blocksPerRound;
    st.rounds = rounds;

    MorseInstance* h = morse_create_with_block_size(sr, blockSize);
    configureRawPreset(h, 2);
    float* hInL = morse_get_in_l_buffer(h);
    float* hInR = morse_get_in_r_buffer(h);
    float* hOutL = morse_get_out_l_buffer(h);
    std::memcpy(hInL, inL.data(), static_cast<size_t>(blockSize) * sizeof(float));
    std::memcpy(hInR, inR.data(), static_cast<size_t>(blockSize) * sizeof(float));

    for (int w = 0; w < 200; ++w) morse_process_internal_buffers(h, blockSize);

    std::vector<double> blockTimesUs;
    blockTimesUs.reserve(static_cast<size_t>(rounds * blocksPerRound));
    double chk = 0.0;
    for (int r = 0; r < rounds; ++r) {
      const auto tRound0 = SteadyClock::now();
      for (int b = 0; b < blocksPerRound; ++b) {
        const auto tb0 = SteadyClock::now();
        morse_process_internal_buffers(h, blockSize);
        const auto tb1 = SteadyClock::now();
        blockTimesUs.push_back(std::chrono::duration<double, std::micro>(tb1 - tb0).count());
        chk += static_cast<double>(hOutL[b & (blockSize - 1)]);
      }
      const auto tRound1 = SteadyClock::now();
      const double ns = std::chrono::duration<double, std::nano>(tRound1 - tRound0).count();
      st.nsPerSampleRounds.push_back(ns / static_cast<double>(blocksPerRound * blockSize));
    }
    st.checksum = chk;
    finalizeStat(st, blockTimesUs, sr);
    stats.push_back(st);
    morse_destroy(h);
  }

  // C: C ABI external block copy (morse_process_block)
  {
    BenchStat st;
    st.id = "C_c_abi_block";
    st.label = "C ABI v2 external block (morse_process_block)";
    st.instances = 1;
    st.blockSize = blockSize;
    st.blocksPerRound = blocksPerRound;
    st.rounds = rounds;

    MorseInstance* h = morse_create_with_block_size(sr, blockSize);
    configureRawPreset(h, 2);
    for (int w = 0; w < 200; ++w) {
      morse_process_block(h, inL.data(), inR.data(), outL.data(), outR.data(), blockSize);
    }

    std::vector<double> blockTimesUs;
    blockTimesUs.reserve(static_cast<size_t>(rounds * blocksPerRound));
    double chk = 0.0;
    for (int r = 0; r < rounds; ++r) {
      const auto tRound0 = SteadyClock::now();
      for (int b = 0; b < blocksPerRound; ++b) {
        const auto tb0 = SteadyClock::now();
        morse_process_block(h, inL.data(), inR.data(), outL.data(), outR.data(), blockSize);
        const auto tb1 = SteadyClock::now();
        blockTimesUs.push_back(std::chrono::duration<double, std::micro>(tb1 - tb0).count());
        chk += static_cast<double>(outL[b & (blockSize - 1)]);
      }
      const auto tRound1 = SteadyClock::now();
      const double ns = std::chrono::duration<double, std::nano>(tRound1 - tRound0).count();
      st.nsPerSampleRounds.push_back(ns / static_cast<double>(blocksPerRound * blockSize));
    }
    st.checksum = chk;
    finalizeStat(st, blockTimesUs, sr);
    stats.push_back(st);
    morse_destroy(h);
  }

  // D: Plugin Engine + Host Sync + Sample-Accurate Automation (2 events/block + mirror persistence)
  {
    BenchStat st;
    st.id = "D_plugin_sync_auto";
    st.label = "MorsePluginEngine (Host Sync + 2 automation events/block + P0-1 mirror)";
    st.instances = 1;
    st.blockSize = blockSize;
    st.blocksPerRound = blocksPerRound;
    st.rounds = rounds;

    MorsePluginEngine eng;
    eng.loadFactoryPreset(2, true);
    eng.setParameterPlainFromUi(kParamSync, 1.0);
    eng.prepare(sr, blockSize);

    SampleAccurateAutomationQueue q;
    double ppq = 0.0;
    const double beatsPerBlock = (static_cast<double>(blockSize) / sr) * (122.0 / 60.0);
    for (int w = 0; w < 200; ++w) {
      MorseHostContext ctx{ true, true, true, 122.0, true, ppq, false, false, 0.0, 0.0, false, 0 };
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, nullptr);
      ppq += beatsPerBlock;
    }

    std::vector<double> blockTimesUs;
    blockTimesUs.reserve(static_cast<size_t>(rounds * blocksPerRound));
    double chk = 0.0;
    for (int r = 0; r < rounds; ++r) {
      const auto tRound0 = SteadyClock::now();
      for (int b = 0; b < blocksPerRound; ++b) {
        q.clear();
        q.pushPlain(32, kParamDepth, 0.8 + 0.15 * ((b & 1) ? 1.0 : -1.0), blockSize);
        q.pushPlain(96, kParamMix, 0.9, blockSize);
        MorseHostContext ctx{ true, true, true, 122.0, true, ppq, false, false, 0.0, 0.0, false, 0 };
        const auto tb0 = SteadyClock::now();
        eng.process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, &q);
        const auto tb1 = SteadyClock::now();
        blockTimesUs.push_back(std::chrono::duration<double, std::micro>(tb1 - tb0).count());
        ppq += beatsPerBlock;
        chk += static_cast<double>(outL[b & (blockSize - 1)]);
      }
      const auto tRound1 = SteadyClock::now();
      const double ns = std::chrono::duration<double, std::nano>(tRound1 - tRound0).count();
      st.nsPerSampleRounds.push_back(ns / static_cast<double>(blocksPerRound * blockSize));
    }
    st.checksum = chk;
    finalizeStat(st, blockTimesUs, sr);
    stats.push_back(st);
  }

  // F: M2.5 Dense Automation (128 events/block — 1 event per frame)
  {
    const int32_t denseBlocks = std::max<int32_t>(400, blocksPerRound / 4);
    BenchStat st;
    st.id = "F_dense_auto_128";
    st.label = "M2.5 Dense Automation (128 events/block, per-frame splits)";
    st.instances = 1;
    st.blockSize = blockSize;
    st.blocksPerRound = denseBlocks;
    st.rounds = rounds;

    MorsePluginEngine eng;
    eng.loadFactoryPreset(2, true);
    eng.setParameterPlainFromUi(kParamSync, 1.0);
    eng.prepare(sr, blockSize);

    SampleAccurateAutomationQueue q;
    double ppq = 0.0;
    const double beatsPerBlock = (static_cast<double>(blockSize) / sr) * (122.0 / 60.0);
    std::vector<double> blockTimesUs;
    blockTimesUs.reserve(static_cast<size_t>(rounds * denseBlocks));
    double chk = 0.0;

    for (int r = 0; r < rounds; ++r) {
      const auto tRound0 = SteadyClock::now();
      for (int b = 0; b < denseBlocks; ++b) {
        q.clear();
        for (int e = 0; e < blockSize; ++e) {
          q.pushPlain(e, kParamDepth, 0.25 + 0.5 * (static_cast<double>(e) / blockSize), blockSize);
        }
        MorseHostContext ctx{ true, true, true, 122.0, true, ppq, false, false, 0.0, 0.0, false, 0 };
        const auto tb0 = SteadyClock::now();
        eng.process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, &q);
        const auto tb1 = SteadyClock::now();
        blockTimesUs.push_back(std::chrono::duration<double, std::micro>(tb1 - tb0).count());
        ppq += beatsPerBlock;
        chk += static_cast<double>(outL[b & (blockSize - 1)]);
      }
      const auto tRound1 = SteadyClock::now();
      const double ns = std::chrono::duration<double, std::nano>(tRound1 - tRound0).count();
      st.nsPerSampleRounds.push_back(ns / static_cast<double>(denseBlocks * blockSize));
    }
    st.checksum = chk;
    finalizeStat(st, blockTimesUs, sr);
    stats.push_back(st);
  }

  // G: M2.5 Pattern Snapshot Publication (periodic preset/step snapshots + param edits)
  {
    const int32_t snapBlocks = std::max<int32_t>(500, blocksPerRound / 3);
    BenchStat st;
    st.id = "G_pattern_snapshot";
    st.label = "M2.5 Complete Pattern Snapshot Publication (preset+param update every 8 blocks)";
    st.instances = 1;
    st.blockSize = blockSize;
    st.blocksPerRound = snapBlocks;
    st.rounds = rounds;

    MorsePluginEngine eng;
    eng.loadFactoryPreset(2, true);
    eng.setParameterPlainFromUi(kParamSync, 1.0);
    eng.prepare(sr, blockSize);

    double ppq = 0.0;
    const double beatsPerBlock = (static_cast<double>(blockSize) / sr) * (122.0 / 60.0);
    std::vector<double> blockTimesUs;
    blockTimesUs.reserve(static_cast<size_t>(rounds * snapBlocks));
    double chk = 0.0;

    for (int r = 0; r < rounds; ++r) {
      const auto tRound0 = SteadyClock::now();
      for (int b = 0; b < snapBlocks; ++b) {
        if ((b & 7) == 0) {
          eng.loadFactoryPreset((b >> 3) % kMorseFactoryPresetCount, false);
          eng.setParameterPlainFromUi(kParamDepth, 0.85);
        }
        MorseHostContext ctx{ true, true, true, 122.0, true, ppq, false, false, 0.0, 0.0, false, 0 };
        const auto tb0 = SteadyClock::now();
        eng.process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, nullptr);
        const auto tb1 = SteadyClock::now();
        blockTimesUs.push_back(std::chrono::duration<double, std::micro>(tb1 - tb0).count());
        ppq += beatsPerBlock;
        chk += static_cast<double>(outL[b & (blockSize - 1)]);
      }
      const auto tRound1 = SteadyClock::now();
      const double ns = std::chrono::duration<double, std::nano>(tRound1 - tRound0).count();
      st.nsPerSampleRounds.push_back(ns / static_cast<double>(snapBlocks * blockSize));
    }
    st.checksum = chk;
    finalizeStat(st, blockTimesUs, sr);
    stats.push_back(st);
  }

  // E: Full Plugin Host Simulation scaling across 1, 4, 16, 64 active instances
  const int32_t instanceCounts[] = { 1, 4, 16, 64 };
  for (int32_t nInst : instanceCounts) {
    const int32_t scaledBlocks = std::max<int32_t>(200, blocksPerRound / std::min<int32_t>(nInst, 16));
    BenchStat st;
    st.id = "E_host_sim_" + std::to_string(nInst) + "inst";
    st.label = "M2.5 Full Plugin Host Simulation (" + std::to_string(nInst) + " active instances)";
    st.instances = nInst;
    st.blockSize = blockSize;
    st.blocksPerRound = scaledBlocks;
    st.rounds = rounds;

    std::vector<MorsePluginEngine*> engines;
    engines.reserve(static_cast<size_t>(nInst));
    for (int32_t k = 0; k < nInst; ++k) {
      auto* e = new MorsePluginEngine();
      e->loadFactoryPreset(k % kMorseFactoryPresetCount, true);
      e->setParameterPlainFromUi(kParamSync, 1.0);
      e->prepare(sr, blockSize);
      engines.push_back(e);
    }

    double ppq = 0.0;
    const double beatsPerBlock = (static_cast<double>(blockSize) / sr) * (122.0 / 60.0);
    for (int w = 0; w < 20; ++w) {
      MorseHostContext ctx{ true, true, true, 122.0, true, ppq, false, false, 0.0, 0.0, false, 0 };
      for (int32_t k = 0; k < nInst; ++k) {
        engines[k]->process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, nullptr);
      }
      ppq += beatsPerBlock;
    }

    std::vector<double> blockTimesUs;
    blockTimesUs.reserve(static_cast<size_t>(rounds * scaledBlocks));
    double chk = 0.0;
    SampleAccurateAutomationQueue q;
    for (int r = 0; r < rounds; ++r) {
      const auto tRound0 = SteadyClock::now();
      for (int b = 0; b < scaledBlocks; ++b) {
        MorseHostContext ctx{ true, true, true, 122.0, true, ppq, false, false, 0.0, 0.0, false, 0 };
        const auto tb0 = SteadyClock::now();
        for (int32_t k = 0; k < nInst; ++k) {
          if ((b & 7) == 0) {
            q.clear();
            q.pushPlain(64, kParamDepth, 0.85, blockSize);
            engines[k]->process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, &q);
          } else {
            engines[k]->process(inL.data(), inR.data(), outL.data(), outR.data(), blockSize, ctx, nullptr);
          }
          if ((b & 15) == 0) {
            MorsePluginTelemetry tel{};
            engines[k]->readTelemetry(tel);
            chk += tel.outPeakL;
          }
        }
        const auto tb1 = SteadyClock::now();
        blockTimesUs.push_back(std::chrono::duration<double, std::micro>(tb1 - tb0).count());
        ppq += beatsPerBlock;
        chk += static_cast<double>(outL[b & (blockSize - 1)]);
      }
      const auto tRound1 = SteadyClock::now();
      const double ns = std::chrono::duration<double, std::nano>(tRound1 - tRound0).count();
      st.nsPerSampleRounds.push_back(
          ns / static_cast<double>(static_cast<int64_t>(scaledBlocks) * blockSize * nInst));
    }
    st.checksum = chk;
    finalizeStat(st, blockTimesUs, sr);
    stats.push_back(st);

    for (auto* e : engines) delete e;
  }

  std::cout << "=== MORSE M2.5 Benchmarks (" << labelTag << ", " << rounds << " rounds, blockSize=" << blockSize << ", budget="
            << std::fixed << std::setprecision(2) << (blockSize / sr * 1e6) << " us) ===\n";
  for (const auto& st : stats) {
    std::cout << std::left << std::setw(24) << st.id
              << " inst=" << std::setw(2) << st.instances
              << " med=" << std::fixed << std::setprecision(2) << std::setw(7) << st.medianNsPerSample << " ns/f"
              << " CPU=" << std::setw(6) << st.cpuPctAt48k << "%"
              << " p95=" << std::setw(6) << st.p95BlockUs << "us"
              << " p99=" << std::setw(6) << st.p99BlockUs << "us"
              << " p99.9=" << std::setw(6) << st.p999BlockUs << "us"
              << " max=" << std::setw(7) << st.maxBlockUs << "us"
              << " ovr=" << st.deadlinesExceeded << "\n";
  }

  if (!jsonPath.empty()) {
    std::ofstream ofs(jsonPath);
    ofs << "{\n";
    ofs << "  \"suite\": \"morse_m25_benchmark\",\n";
    ofs << "  \"tag\": \"" << labelTag << "\",\n";
    ofs << "  \"sampleRate\": " << sr << ",\n";
    ofs << "  \"blockSize\": " << blockSize << ",\n";
    ofs << "  \"budgetUs\": " << std::fixed << std::setprecision(3) << (blockSize / sr * 1e6) << ",\n";
    ofs << "  \"rounds\": " << rounds << ",\n";
    ofs << "  \"results\": [\n";
    for (size_t i = 0; i < stats.size(); ++i) {
      const auto& st = stats[i];
      ofs << "    {\n";
      ofs << "      \"id\": \"" << st.id << "\",\n";
      ofs << "      \"label\": \"" << st.label << "\",\n";
      ofs << "      \"instances\": " << st.instances << ",\n";
      ofs << "      \"blockSize\": " << st.blockSize << ",\n";
      ofs << "      \"blocksPerRound\": " << st.blocksPerRound << ",\n";
      ofs << "      \"rounds\": " << st.rounds << ",\n";
      ofs << "      \"nsPerSamplePerInstRounds\": [";
      for (size_t j = 0; j < st.nsPerSampleRounds.size(); ++j) {
        ofs << std::fixed << std::setprecision(3) << st.nsPerSampleRounds[j]
            << (j + 1 < st.nsPerSampleRounds.size() ? ", " : "");
      }
      ofs << "],\n";
      ofs << "      \"medianNsPerSamplePerInst\": " << std::setprecision(3) << st.medianNsPerSample << ",\n";
      ofs << "      \"minNsPerSamplePerInst\": " << st.minNsPerSample << ",\n";
      ofs << "      \"maxNsPerSamplePerInst\": " << st.maxNsPerSample << ",\n";
      ofs << "      \"totalCpuPctAt48k\": " << st.cpuPctAt48k << ",\n";
      ofs << "      \"xRealtimeTotal\": " << st.xRealtime << ",\n";
      ofs << "      \"blockMedianUs\": " << st.medianBlockUs << ",\n";
      ofs << "      \"blockP95Us\": " << st.p95BlockUs << ",\n";
      ofs << "      \"blockP99Us\": " << st.p99BlockUs << ",\n";
      ofs << "      \"blockP999Us\": " << st.p999BlockUs << ",\n";
      ofs << "      \"blockMaxUs\": " << st.maxBlockUs << ",\n";
      ofs << "      \"deadlinesExceeded\": " << st.deadlinesExceeded << ",\n";
      ofs << "      \"checksum\": " << std::setprecision(6) << st.checksum << "\n";
      ofs << "    }" << (i + 1 < stats.size() ? "," : "") << "\n";
    }
    ofs << "  ]\n";
    ofs << "}\n";
  }

  return 0;
}
