#include "morse_c_api.h"
#include "morse_manual_ref.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

using Clock = std::chrono::steady_clock;

struct BenchStats {
  std::string id;
  std::string label;
  double sample_rate;
  int block_size;
  int warmup_blocks;
  int measured_blocks;
  double block_budget_us;
  double median_us;
  double p95_us;
  double p99_us;
  double p999_us;
  double min_us;
  double max_us;
  double mean_us;
  double ns_per_stereo_frame;
  double cpu_budget_pct_median;
  double cpu_budget_pct_p99;
  double realtime_factor_median;
  int deadline_exceedances;
  double checksum;
};

double percentile(std::vector<double>& sorted, double p) {
  if (sorted.empty()) return 0.0;
  double pos = (p / 100.0) * static_cast<double>(sorted.size() - 1);
  size_t lo = static_cast<size_t>(std::floor(pos));
  size_t hi = static_cast<size_t>(std::ceil(pos));
  if (lo == hi) return sorted[lo];
  double frac = pos - static_cast<double>(lo);
  return sorted[lo] * (1.0 - frac) + sorted[hi] * frac;
}

template <typename Fn>
BenchStats run_bench(
  const char* id,
  const char* label,
  double sr,
  int block_size,
  int warmup_blocks,
  int measured_blocks,
  Fn&& fn
) {
  double checksum = 0.0;
  for (int i = 0; i < warmup_blocks; i++) {
    checksum += fn(i);
  }

  std::vector<double> samples_us;
  samples_us.reserve(static_cast<size_t>(measured_blocks));
  double sum_us = 0.0;

  for (int i = 0; i < measured_blocks; i++) {
    auto t0 = Clock::now();
    checksum += fn(i + warmup_blocks);
    auto t1 = Clock::now();
    double us = std::chrono::duration<double, std::micro>(t1 - t0).count();
    samples_us.push_back(us);
    sum_us += us;
  }

  std::sort(samples_us.begin(), samples_us.end());
  const double med = percentile(samples_us, 50.0);
  const double p95 = percentile(samples_us, 95.0);
  const double p99 = percentile(samples_us, 99.0);
  const double p999 = percentile(samples_us, 99.9);
  const double mn = samples_us.front();
  const double mx = samples_us.back();
  const double mean = sum_us / static_cast<double>(measured_blocks);
  const double budget_us = (static_cast<double>(block_size) / sr) * 1e6;
  const double ns_per_frame = (med * 1000.0) / static_cast<double>(block_size);
  int exceedances = 0;
  for (double u : samples_us) {
    if (u > budget_us) exceedances++;
  }

  return BenchStats{
    id,
    label,
    sr,
    block_size,
    warmup_blocks,
    measured_blocks,
    budget_us,
    med,
    p95,
    p99,
    p999,
    mn,
    mx,
    mean,
    ns_per_frame,
    (med / budget_us) * 100.0,
    (p99 / budget_us) * 100.0,
    med > 0.0 ? (budget_us / med) : 0.0,
    exceedances,
    checksum
  };
}

void configure_common_16step_pattern(MorseDspHandle* h, bool with_ties, bool with_ratchets, bool indep_r) {
  morse_clear_bank_channel(h, 0, 0);
  morse_clear_bank_channel(h, 0, 1);
  morse_clear_bank_channel(h, 1, 0);
  morse_clear_bank_channel(h, 1, 1);
  for (int i = 0; i < 16; i++) {
    int en = (i % 4 != 3) ? 1 : 0;
    int tie = (with_ties && (i == 0 || i == 4 || i == 8)) ? 1 : 0;
    int rat = (with_ratchets && !tie && (i == 6 || i == 14)) ? 4 : 1;
    double lvl = 0.65 + 0.02 * i;
    morse_set_step(h, 0, 0, i, en, tie, lvl, rat, -1.0);
    morse_set_step(h, 1, 0, i, (i % 2 == 0) ? 1 : 0, 0, 0.85, (with_ratchets && i == 10) ? 3 : 1, -1.0);
    if (indep_r) {
      int en_r = (i % 3 != 1) ? 1 : 0;
      int tie_r = (with_ties && (i == 2 || i == 9)) ? 1 : 0;
      int rat_r = (with_ratchets && !tie_r && (i == 5 || i == 13)) ? 3 : 1;
      morse_set_step(h, 0, 1, i, en_r, tie_r, 0.7 + 0.015 * i, rat_r, -1.0);
      morse_set_step(h, 1, 1, i, (i % 2 == 1) ? 1 : 0, 0, 0.9, 1, -1.0);
    }
  }
}

void fill_sine(std::vector<float>& l, std::vector<float>& r, double sr) {
  for (size_t i = 0; i < l.size(); i++) {
    double t = static_cast<double>(i) / sr;
    l[i] = static_cast<float>(0.6 * std::sin(2.0 * 3.14159265358979323846 * 440.0 * t));
    r[i] = static_cast<float>(0.6 * std::cos(2.0 * 3.14159265358979323846 * 330.0 * t));
  }
}

}  // namespace

int main(int argc, char** argv) {
  bool quick = false;
  for (int i = 1; i < argc; i++) {
    if (std::strcmp(argv[i], "--quick") == 0) quick = true;
  }

  morse_runtime_init();

  const int warmup = quick ? 100 : 500;
  const int iters = quick ? 1000 : 4000;

  std::vector<BenchStats> results;

  // --- Parity Pre-verification between GeaStack and Manual C++20 Reference ---
  double manual_ref_max_abs_err = 0.0;
  {
    MorseDspHandle* g = morse_create(48000.0);
    morse_set_parameter(g, MORSE_PARAM_BPM, 128.0);
    morse_set_parameter(g, MORSE_PARAM_DIVISION, 4);  // 1/16
    morse_set_parameter(g, MORSE_PARAM_LENGTH, 16);
    morse_set_parameter(g, MORSE_PARAM_SWING, 0.5);
    morse_set_parameter(g, MORSE_PARAM_GATE, 0.72);
    morse_set_parameter(g, MORSE_PARAM_ATTACK_MS, 2.0);
    morse_set_parameter(g, MORSE_PARAM_RELEASE_MS, 4.0);
    morse_set_parameter(g, MORSE_PARAM_DEPTH, 1.0);
    morse_set_parameter(g, MORSE_PARAM_SHAPE, 1);  // smooth
    morse_set_parameter(g, MORSE_PARAM_MIX, 1.0);
    morse_set_parameter(g, MORSE_PARAM_OUTPUT_DB, 0.0);
    morse_set_parameter(g, MORSE_PARAM_STEREO_MODE, 0);  // linked
    morse_set_parameter(g, MORSE_PARAM_METERING_ENABLED, 0.0);

    morse_ref::ManualMorseLinkedRef ref(48000.0);
    ref.set_params(128.0, 0.25, 16, 0.5, 0.72, 2.0, 4.0, 1.0, 1.0, 0.0, false);

    for (int i = 0; i < 16; i++) {
      bool en = (i % 4 != 3);
      bool tie = (i == 0 || i == 4 || i == 8);
      float lvl = static_cast<float>(0.65 + 0.02 * i);
      morse_set_step(g, 0, 0, i, en ? 1 : 0, tie ? 1 : 0, lvl, 1, -1.0);
      ref.set_step(i, en, tie, lvl, 1, -1.0f);
    }
    morse_play(g);
    morse_snap_smoothers(g);

    std::vector<float> in_l(128), in_r(128), g_ol(128), g_or(128), r_ol(128), r_or(128);
    fill_sine(in_l, in_r, 48000.0);
    // 1500 blocks * 128 = 192,000 frames (>2.13 full cycles at 128 BPM / 1/16 / 16 steps = 90,000 frames/cycle)
    for (int blk = 0; blk < 1500; blk++) {
      morse_process_block(g, in_l.data(), in_r.data(), g_ol.data(), g_or.data(), 128);
      ref.process_block(in_l.data(), in_r.data(), r_ol.data(), r_or.data(), 128);
      for (int i = 0; i < 128; i++) {
        double el = std::fabs(static_cast<double>(g_ol[i]) - static_cast<double>(r_ol[i]));
        double er = std::fabs(static_cast<double>(g_or[i]) - static_cast<double>(r_or[i]));
        if (el > manual_ref_max_abs_err) manual_ref_max_abs_err = el;
        if (er > manual_ref_max_abs_err) manual_ref_max_abs_err = er;
      }
    }
    morse_destroy(g);
  }

  // --- B01: Linked 16-step Smooth + Ties (Metering ON, internal buffers) ---
  {
    MorseDspHandle* h = morse_create(48000.0);
    morse_set_parameter(h, MORSE_PARAM_BPM, 128.0);
    morse_set_parameter(h, MORSE_PARAM_DIVISION, 4);
    morse_set_parameter(h, MORSE_PARAM_LENGTH, 16);
    morse_set_parameter(h, MORSE_PARAM_GATE, 0.72);
    morse_set_parameter(h, MORSE_PARAM_ATTACK_MS, 2.0);
    morse_set_parameter(h, MORSE_PARAM_RELEASE_MS, 4.0);
    morse_set_parameter(h, MORSE_PARAM_DEPTH, 1.0);
    morse_set_parameter(h, MORSE_PARAM_SHAPE, 1);
    morse_set_parameter(h, MORSE_PARAM_MIX, 1.0);
    morse_set_parameter(h, MORSE_PARAM_STEREO_MODE, 0);
    morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 1.0);
    configure_common_16step_pattern(h, true, false, false);
    morse_play(h);
    morse_snap_smoothers(h);

    std::vector<float> in_l(128), in_r(128);
    fill_sine(in_l, in_r, 48000.0);
    std::memcpy(morse_get_in_l_buffer(h), in_l.data(), 128 * sizeof(float));
    std::memcpy(morse_get_in_r_buffer(h), in_r.data(), 128 * sizeof(float));
    float* out_l = morse_get_out_l_buffer(h);

    results.push_back(run_bench("B01", "GeaStack Linked 16-step Smooth+Ties (metering ON, internal)", 48000.0, 128, warmup, iters, [&](int) {
      morse_process_internal_buffers(h, 128);
      return static_cast<double>(out_l[127]);
    }));

    // E06 granular metering modes (Peak+RMS without scope, Peak-only) & Telemetry pull
    morse_set_parameter(h, MORSE_PARAM_METERING_MODE, 2.0);
    results.push_back(run_bench("B01_RMS", "GeaStack Linked 16-step (E06 metering=Peak+RMS, no scope)", 48000.0, 128, warmup, iters, [&](int) {
      morse_process_internal_buffers(h, 128);
      return static_cast<double>(out_l[127]);
    }));

    morse_set_parameter(h, MORSE_PARAM_METERING_MODE, 1.0);
    results.push_back(run_bench("B01_PEAK", "GeaStack Linked 16-step (E06 metering=PeakOnly)", 48000.0, 128, warmup, iters, [&](int) {
      morse_process_internal_buffers(h, 128);
      return static_cast<double>(out_l[127]);
    }));

    // B02: Same with Metering OFF
    morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 0.0);
    results.push_back(run_bench("B02", "GeaStack Linked 16-step Smooth+Ties (metering OFF, internal)", 48000.0, 128, warmup, iters, [&](int) {
      morse_process_internal_buffers(h, 128);
      return static_cast<double>(out_l[127]);
    }));

    // E06: Pure telemetry pull cost (morse_fill_telemetry)
    morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 1.0);
    morse_process_internal_buffers(h, 128);
    results.push_back(run_bench("B01_TELEM", "GeaStack Telemetry Pull (morse_fill_telemetry + 128-pt scope copy)", 48000.0, 128, warmup, iters, [&](int) {
      morse_fill_telemetry(h);
      return morse_get_telemetry_env_l(h);
    }));
    morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 0.0);

    // B03: Same via external C API buffer copy (metering OFF)
    std::vector<float> ext_ol(128), ext_or(128);
    results.push_back(run_bench("B03", "GeaStack Linked 16-step Smooth+Ties (metering OFF, external memcpy)", 48000.0, 128, warmup, iters, [&](int) {
      morse_process_block(h, in_l.data(), in_r.data(), ext_ol.data(), ext_or.data(), 128);
      return static_cast<double>(ext_ol[127]);
    }));

    morse_destroy(h);
  }

  // --- B04: Heavy Ratchet x4 + Swing + Optical shape ---
  {
    MorseDspHandle* h = morse_create(48000.0);
    morse_set_parameter(h, MORSE_PARAM_BPM, 137.9);
    morse_set_parameter(h, MORSE_PARAM_DIVISION, 9);  // 1/16T
    morse_set_parameter(h, MORSE_PARAM_LENGTH, 16);
    morse_set_parameter(h, MORSE_PARAM_SWING, 0.62);
    morse_set_parameter(h, MORSE_PARAM_GATE, 0.68);
    morse_set_parameter(h, MORSE_PARAM_SHAPE, 3);  // optical
    morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 0.0);
    configure_common_16step_pattern(h, true, true, false);
    morse_play(h);
    morse_snap_smoothers(h);

    std::vector<float> in_l(128), in_r(128);
    fill_sine(in_l, in_r, 48000.0);
    std::memcpy(morse_get_in_l_buffer(h), in_l.data(), 128 * sizeof(float));
    std::memcpy(morse_get_in_r_buffer(h), in_r.data(), 128 * sizeof(float));
    float* out_l = morse_get_out_l_buffer(h);

    results.push_back(run_bench("B04", "GeaStack Heavy Ratchet+Swing+Optical (metering OFF)", 48000.0, 128, warmup, iters, [&](int) {
      morse_process_internal_buffers(h, 128);
      return static_cast<double>(out_l[127]);
    }));
    morse_destroy(h);
  }

  // --- B05: Independent L/R Stereo + Chain ABBA + Ratchets + Ties ---
  {
    MorseDspHandle* h = morse_create(48000.0);
    morse_set_parameter(h, MORSE_PARAM_BPM, 128.0);
    morse_set_parameter(h, MORSE_PARAM_DIVISION, 4);
    morse_set_parameter(h, MORSE_PARAM_LENGTH, 16);
    morse_set_parameter(h, MORSE_PARAM_STEREO_MODE, 3);  // independent
    morse_set_parameter(h, MORSE_PARAM_CHAIN_MODE, 5);   // ABBA
    morse_set_parameter(h, MORSE_PARAM_SHAPE, 2);        // exponential
    morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 0.0);
    configure_common_16step_pattern(h, true, true, true);
    morse_play(h);
    morse_snap_smoothers(h);

    std::vector<float> in_l(128), in_r(128);
    fill_sine(in_l, in_r, 48000.0);
    std::memcpy(morse_get_in_l_buffer(h), in_l.data(), 128 * sizeof(float));
    std::memcpy(morse_get_in_r_buffer(h), in_r.data(), 128 * sizeof(float));
    float* out_l = morse_get_out_l_buffer(h);

    results.push_back(run_bench("B05", "GeaStack Stereo Independent + Chain ABBA + Exp (metering OFF)", 48000.0, 128, warmup, iters, [&](int) {
      morse_process_internal_buffers(h, 128);
      return static_cast<double>(out_l[127]);
    }));
    morse_destroy(h);
  }

  // --- B06: Live Parameter Modulation every block ---
  {
    MorseDspHandle* h = morse_create(48000.0);
    morse_set_parameter(h, MORSE_PARAM_BPM, 120.0);
    morse_set_parameter(h, MORSE_PARAM_DIVISION, 4);
    morse_set_parameter(h, MORSE_PARAM_LENGTH, 16);
    morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 0.0);
    configure_common_16step_pattern(h, true, true, false);
    morse_play(h);
    morse_snap_smoothers(h);

    std::vector<float> in_l(128), in_r(128);
    fill_sine(in_l, in_r, 48000.0);
    std::memcpy(morse_get_in_l_buffer(h), in_l.data(), 128 * sizeof(float));
    std::memcpy(morse_get_in_r_buffer(h), in_r.data(), 128 * sizeof(float));
    float* out_l = morse_get_out_l_buffer(h);

    results.push_back(run_bench("B06", "GeaStack Live Param Modulation per block (metering OFF)", 48000.0, 128, warmup, iters, [&](int k) {
      morse_set_parameter(h, MORSE_PARAM_GATE, 0.3 + 0.6 * ((k % 64) / 64.0));
      morse_set_parameter(h, MORSE_PARAM_DEPTH, 0.5 + 0.5 * ((k % 32) / 32.0));
      morse_process_internal_buffers(h, 128);
      return static_cast<double>(out_l[127]);
    }));
    morse_destroy(h);
  }

  // --- B07: Bypass active (passthrough) ---
  {
    MorseDspHandle* h = morse_create(48000.0);
    morse_set_parameter(h, MORSE_PARAM_BYPASS, 1.0);
    morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 0.0);
    morse_play(h);
    morse_snap_smoothers(h);

    std::vector<float> in_l(128), in_r(128);
    fill_sine(in_l, in_r, 48000.0);
    std::memcpy(morse_get_in_l_buffer(h), in_l.data(), 128 * sizeof(float));
    std::memcpy(morse_get_in_r_buffer(h), in_r.data(), 128 * sizeof(float));
    float* out_l = morse_get_out_l_buffer(h);

    results.push_back(run_bench("B07", "GeaStack Bypassed Passthrough (metering OFF)", 48000.0, 128, warmup, iters, [&](int) {
      morse_process_internal_buffers(h, 128);
      return static_cast<double>(out_l[127]);
    }));
    morse_destroy(h);
  }

  // --- B08 & B09: Manual C++20 Reference (fair same-config Linked 16-step Smooth+Ties, Metering ON & OFF) ---
  {
    morse_ref::ManualMorseLinkedRef ref(48000.0);
    ref.set_params(128.0, 0.25, 16, 0.5, 0.72, 2.0, 4.0, 1.0, 1.0, 0.0, true);
    for (int i = 0; i < 16; i++) {
      ref.set_step(i, (i % 4 != 3), (i == 0 || i == 4 || i == 8), static_cast<float>(0.65 + 0.02 * i), 1, -1.0f);
    }
    std::vector<float> in_l(128), in_r(128), out_l(128), out_r(128);
    fill_sine(in_l, in_r, 48000.0);

    results.push_back(run_bench("B08", "Manual C++20 Ref Linked 16-step Smooth+Ties (metering ON)", 48000.0, 128, warmup, iters, [&](int) {
      ref.process_block(in_l.data(), in_r.data(), out_l.data(), out_r.data(), 128);
      return static_cast<double>(out_l[127]);
    }));

    ref.set_params(128.0, 0.25, 16, 0.5, 0.72, 2.0, 4.0, 1.0, 1.0, 0.0, false);
    results.push_back(run_bench("B09", "Manual C++20 Ref Linked 16-step Smooth+Ties (metering OFF)", 48000.0, 128, warmup, iters, [&](int) {
      ref.process_block(in_l.data(), in_r.data(), out_l.data(), out_r.data(), 128);
      return static_cast<double>(out_l[127]);
    }));
  }

  // --- Sample-rate x Block-size matrix (44.1k, 48k, 96k x 32, 64, 128, 256, 512) ---
  std::vector<BenchStats> matrix;
  const double srs[3] = {44100.0, 48000.0, 96000.0};
  const int bss[5] = {32, 64, 128, 256, 512};
  const int mat_warmup = quick ? 50 : 200;
  const int mat_iters = quick ? 400 : 1200;

  for (double sr : srs) {
    MorseDspHandle* h = morse_create(sr);
    morse_set_parameter(h, MORSE_PARAM_BPM, 128.0);
    morse_set_parameter(h, MORSE_PARAM_DIVISION, 4);
    morse_set_parameter(h, MORSE_PARAM_LENGTH, 16);
    morse_set_parameter(h, MORSE_PARAM_GATE, 0.72);
    morse_set_parameter(h, MORSE_PARAM_SHAPE, 1);
    morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 0.0);
    configure_common_16step_pattern(h, true, false, false);
    morse_play(h);
    morse_snap_smoothers(h);

    std::vector<float> in_l(512), in_r(512);
    fill_sine(in_l, in_r, sr);
    std::memcpy(morse_get_in_l_buffer(h), in_l.data(), 512 * sizeof(float));
    std::memcpy(morse_get_in_r_buffer(h), in_r.data(), 512 * sizeof(float));
    float* out_l = morse_get_out_l_buffer(h);

    for (int bs : bss) {
      char id[32], lbl[96];
      std::snprintf(id, sizeof(id), "M_%d_%d", static_cast<int>(sr), bs);
      std::snprintf(lbl, sizeof(lbl), "GeaStack Linked %d Hz / %d frames (metering OFF)", static_cast<int>(sr), bs);
      matrix.push_back(run_bench(id, lbl, sr, bs, mat_warmup, mat_iters, [&](int) {
        morse_process_internal_buffers(h, bs);
        return static_cast<double>(out_l[bs - 1]);
      }));
    }
    morse_destroy(h);
  }

  auto print_arr = [](const std::vector<BenchStats>& arr) {
    for (size_t i = 0; i < arr.size(); i++) {
      const auto& b = arr[i];
      std::printf(
        "    {\"id\":\"%s\",\"label\":\"%s\",\"sampleRate\":%.0f,\"blockSize\":%d,"
        "\"warmupBlocks\":%d,\"measuredBlocks\":%d,\"blockBudgetUs\":%.4f,"
        "\"medianUs\":%.4f,\"p95Us\":%.4f,\"p99Us\":%.4f,\"p999Us\":%.4f,\"minUs\":%.4f,\"maxUs\":%.4f,\"meanUs\":%.4f,"
        "\"nsPerStereoFrame\":%.3f,\"cpuBudgetPctMedian\":%.4f,\"cpuBudgetPctP99\":%.4f,"
        "\"realtimeFactorMedian\":%.2f,\"deadlineExceedances\":%d,\"checksum\":%.6f}%s\n",
        b.id.c_str(),
        b.label.c_str(),
        b.sample_rate,
        b.block_size,
        b.warmup_blocks,
        b.measured_blocks,
        b.block_budget_us,
        b.median_us,
        b.p95_us,
        b.p99_us,
        b.p999_us,
        b.min_us,
        b.max_us,
        b.mean_us,
        b.ns_per_stereo_frame,
        b.cpu_budget_pct_median,
        b.cpu_budget_pct_p99,
        b.realtime_factor_median,
        b.deadline_exceedances,
        b.checksum,
        (i + 1 < arr.size()) ? "," : ""
      );
    }
  };

  std::printf("{\n");
  std::printf("  \"quickMode\": %s,\n", quick ? "true" : "false");
  std::printf("  \"manualRefParityMaxAbsErr\": %.9e,\n", manual_ref_max_abs_err);
  std::printf("  \"benchmarks\": [\n");
  print_arr(results);
  std::printf("  ],\n");
  std::printf("  \"matrix\": [\n");
  print_arr(matrix);
  std::printf("  ]\n");
  std::printf("}\n");

  return 0;
}
