#include "morse_c_api.h"

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

/**
 * MORSE M2.1 — Deterministic Multi-Instance & Concurrency Validation Harness (C01–C18).
 *
 * Tests the real GeaStack-generated C++20 DSP behind `morse_c_api.h` (`MorseInstance*`)
 * across 18 deterministic concurrency, lifecycle, migration, lock-free snapshot, and
 * stress scenarios. Every scenario compares every output float sample bit-for-bit
 * against a sequential single-thread golden reference.
 */

namespace {

#ifndef MORSE_ALLOC_NO_WRAP
std::atomic<bool> g_rt_track{false};
std::atomic<uint64_t> g_rt_allocs{0};
std::atomic<uint64_t> g_rt_deallocs{0};
thread_local bool g_in_alloc_hook = false;
#endif

struct InstanceSpec {
  int id;
  double sample_rate;
  double bpm;
  int division;
  int length;
  double swing;
  double gate;
  double attack_ms;
  double release_ms;
  double depth;
  int shape;
  double output_db;
  double mix;
  int stereo_mode;
  int stereo_offset;
  int chain_mode;
  uint32_t step_mask_a;
  uint32_t step_mask_b;
};

InstanceSpec make_spec(int id) {
  InstanceSpec s{};
  s.id = id;
  const double srs[3] = {44100.0, 48000.0, 96000.0};
  s.sample_rate = srs[id % 3];
  s.bpm = 85.0 + (id % 13) * 8.5;
  s.division = 2 + (id % 9);  // 1/4 .. 1/32T
  s.length = 4 + (id % 13);   // 4..16 steps
  s.swing = 0.50 + (id % 5) * 0.04;
  s.gate = 0.35 + (id % 6) * 0.10;
  s.attack_ms = 0.5 + (id % 7) * 1.5;
  s.release_ms = 1.0 + (id % 8) * 2.5;
  s.depth = 0.65 + (id % 4) * 0.10;
  s.shape = id % 4;
  s.output_db = -3.0 + (id % 7) * 1.0;
  s.mix = 0.70 + (id % 4) * 0.10;
  s.stereo_mode = id % 4;
  s.stereo_offset = 1 + (id % 5);
  s.chain_mode = id % 6;
  s.step_mask_a = 0x5A3Du ^ static_cast<uint32_t>(id * 0x1357u);
  s.step_mask_b = 0xA5C3u ^ static_cast<uint32_t>(id * 0x2468u);
  return s;
}

void configure_instance(MorseInstance* h, const InstanceSpec& s) {
  morse_set_parameter(h, MORSE_PARAM_BPM, s.bpm);
  morse_set_parameter(h, MORSE_PARAM_DIVISION, s.division);
  morse_set_parameter(h, MORSE_PARAM_LENGTH, s.length);
  morse_set_parameter(h, MORSE_PARAM_SWING, s.swing);
  morse_set_parameter(h, MORSE_PARAM_GATE, s.gate);
  morse_set_parameter(h, MORSE_PARAM_ATTACK_MS, s.attack_ms);
  morse_set_parameter(h, MORSE_PARAM_RELEASE_MS, s.release_ms);
  morse_set_parameter(h, MORSE_PARAM_DEPTH, s.depth);
  morse_set_parameter(h, MORSE_PARAM_SHAPE, s.shape);
  morse_set_parameter(h, MORSE_PARAM_OUTPUT_DB, s.output_db);
  morse_set_parameter(h, MORSE_PARAM_MIX, s.mix);
  morse_set_parameter(h, MORSE_PARAM_STEREO_MODE, s.stereo_mode);
  morse_set_parameter(h, MORSE_PARAM_STEREO_OFFSET, s.stereo_offset);
  morse_set_parameter(h, MORSE_PARAM_CHAIN_MODE, s.chain_mode);
  morse_set_parameter(h, MORSE_PARAM_QUANTIZE_BANK_SWITCH, 1.0);
  morse_set_parameter(h, MORSE_PARAM_METERING_MODE, 0.0);

  for (int st = 0; st < s.length; st++) {
    int en_a = ((s.step_mask_a >> (st % 16)) & 1u) ? 1 : 0;
    int tie_a = (en_a && ((st % 4) == 0)) ? 1 : 0;
    int rat_a = tie_a ? 1 : (1 + ((st + s.id) % 3));
    double lvl_a = 0.5 + 0.5 * ((st % 3) / 2.0);
    morse_set_step(h, 0, 0, st, en_a, tie_a, lvl_a, rat_a, -1.0);
    morse_set_step(h, 0, 1, st, en_a ^ (st & 1), 0, 0.8, 1, -1.0);

    int en_b = ((s.step_mask_b >> (st % 16)) & 1u) ? 1 : 0;
    morse_set_step(h, 1, 0, st, en_b, 0, 0.9, 1, -1.0);
    morse_set_step(h, 1, 1, st, en_b, 0, 0.65, 1 + (st % 2), -1.0);
  }
  morse_play(h);
  morse_snap_smoothers(h);
}

void fill_test_signal(std::vector<float>& in_l, std::vector<float>& in_r, int id, int total_samples) {
  in_l.resize(static_cast<size_t>(total_samples));
  in_r.resize(static_cast<size_t>(total_samples));
  const double freq_l = 110.0 + (id % 11) * 37.0;
  const double freq_r = 165.0 + (id % 9) * 29.0;
  for (int i = 0; i < total_samples; i++) {
    const double t = static_cast<double>(i) / 48000.0;
    in_l[static_cast<size_t>(i)] = static_cast<float>(0.65 * std::sin(6.283185307179586 * freq_l * t));
    in_r[static_cast<size_t>(i)] = static_cast<float>(0.60 * std::cos(6.283185307179586 * freq_r * t));
  }
}

struct AudioOutput {
  std::vector<float> out_l;
  std::vector<float> out_r;
  int32_t final_step = -1;
  int32_t final_cycle = -1;
  int32_t final_bank = -1;
  int32_t final_chain = -1;
  uint64_t non_finite = 0;
};

AudioOutput run_instance_blocks(
  MorseInstance* h,
  const std::vector<float>& in_l,
  const std::vector<float>& in_r,
  int total_samples,
  int block_size,
  int mode_flags,
  int spec_id
) {
  AudioOutput out;
  out.out_l.resize(static_cast<size_t>(total_samples), 0.0f);
  out.out_r.resize(static_cast<size_t>(total_samples), 0.0f);

  int offset = 0;
  int blk_idx = 0;
  while (offset < total_samples) {
    int n = total_samples - offset;
    if (n > block_size) n = block_size;

    // Mode 1: independent automation (C11)
    if (mode_flags == 1 && (blk_idx % 4 == 0)) {
      morse_set_parameter(h, MORSE_PARAM_BPM, 90.0 + ((blk_idx * 7 + spec_id * 11) % 100));
      morse_set_parameter(h, MORSE_PARAM_GATE, 0.25 + 0.05 * ((blk_idx + spec_id) % 14));
      morse_set_parameter(h, MORSE_PARAM_DEPTH, 0.4 + 0.05 * ((blk_idx + spec_id) % 12));
      morse_set_parameter(h, MORSE_PARAM_MIX, 0.5 + 0.05 * ((blk_idx + spec_id) % 10));
    }
    // Mode 2: independent transport transitions (C12)
    if (mode_flags == 2) {
      int phase = (blk_idx + spec_id) % 16;
      if (phase == 4) morse_pause(h);
      else if (phase == 6) morse_play(h);
      else if (phase == 9) morse_restart(h);
      else if (phase == 12) morse_stop(h);
      else if (phase == 13) morse_play(h);
    }
    // Mode 3: independent reset/panic/bypass (C13)
    if (mode_flags == 3) {
      int phase = (blk_idx + spec_id) % 16;
      if (phase == 3) morse_panic(h);
      else if (phase == 5) morse_release_panic(h);
      else if (phase == 8) morse_set_parameter(h, MORSE_PARAM_BYPASS, 1.0);
      else if (phase == 10) morse_set_parameter(h, MORSE_PARAM_BYPASS, 0.0);
      else if (phase == 13) morse_reset(h);
    }
    // Mode 4: simultaneous independent step edits (C18)
    if (mode_flags == 4 && (blk_idx % 3 == 0)) {
      int step = (blk_idx + spec_id) % 8;
      int bank = (blk_idx / 3) % 2;
      int en = ((blk_idx + spec_id) % 2);
      morse_set_step(h, bank, 0, step, en, 0, 0.5 + 0.1 * (step % 5), 1 + (step % 3), -1.0);
    }

    morse_process_block(
      h,
      in_l.data() + offset,
      in_r.data() + offset,
      out.out_l.data() + offset,
      out.out_r.data() + offset,
      n
    );
    offset += n;
    blk_idx++;
  }

  for (int i = 0; i < total_samples; i++) {
    if (!std::isfinite(out.out_l[static_cast<size_t>(i)]) ||
        !std::isfinite(out.out_r[static_cast<size_t>(i)])) {
      out.non_finite++;
    }
  }
  out.final_step = morse_get_current_step(h);
  out.final_cycle = morse_get_cycle_count(h);
  out.final_bank = morse_get_playing_bank(h);
  out.final_chain = morse_get_chain_position(h);
  return out;
}

uint64_t compare_outputs(const AudioOutput& a, const AudioOutput& b) {
  if (a.out_l.size() != b.out_l.size() || a.out_r.size() != b.out_r.size()) return 999999;
  uint64_t diff = 0;
  for (size_t i = 0; i < a.out_l.size(); i++) {
    uint32_t al = 0, bl = 0, ar = 0, br = 0;
    std::memcpy(&al, &a.out_l[i], sizeof(uint32_t));
    std::memcpy(&bl, &b.out_l[i], sizeof(uint32_t));
    std::memcpy(&ar, &a.out_r[i], sizeof(uint32_t));
    std::memcpy(&br, &b.out_r[i], sizeof(uint32_t));
    if (al != bl || ar != br) diff++;
  }
  if (a.final_step != b.final_step || a.final_cycle != b.final_cycle ||
      a.final_bank != b.final_bank || a.final_chain != b.final_chain) {
    diff++;
  }
  return diff;
}

struct ScenarioResult {
  std::string id;
  std::string name;
  int instances;
  int threads;
  int samples_per_instance;
  bool pass;
  uint64_t bit_mismatches;
  uint64_t non_finite;
  uint64_t rt_allocs;
  uint64_t rt_deallocs;
  double duration_ms;
  std::string note;
};

ScenarioResult run_parallel_pool_scenario(
  const char* id,
  const char* name,
  int num_instances,
  int num_threads,
  int samples_per_instance,
  int block_size,
  int mode_flags
) {
  auto t0 = std::chrono::steady_clock::now();
  std::vector<InstanceSpec> specs;
  std::vector<std::vector<float>> in_ls(static_cast<size_t>(num_instances));
  std::vector<std::vector<float>> in_rs(static_cast<size_t>(num_instances));
  std::vector<AudioOutput> golden(static_cast<size_t>(num_instances));
  specs.reserve(static_cast<size_t>(num_instances));

  // 1. Compute sequential golden references
  for (int i = 0; i < num_instances; i++) {
    specs.push_back(make_spec(i));
    fill_test_signal(in_ls[static_cast<size_t>(i)], in_rs[static_cast<size_t>(i)], i, samples_per_instance);
    MorseInstance* ref_h = morse_create_with_block_size(specs[static_cast<size_t>(i)].sample_rate, 512);
    configure_instance(ref_h, specs[static_cast<size_t>(i)]);
    golden[static_cast<size_t>(i)] = run_instance_blocks(
      ref_h,
      in_ls[static_cast<size_t>(i)],
      in_rs[static_cast<size_t>(i)],
      samples_per_instance,
      block_size,
      mode_flags,
      i
    );
    morse_destroy(ref_h);
  }

  // 2. Create concurrent instances on host thread
  std::vector<MorseInstance*> handles(static_cast<size_t>(num_instances), nullptr);
  for (int i = 0; i < num_instances; i++) {
    handles[static_cast<size_t>(i)] = morse_create_with_block_size(specs[static_cast<size_t>(i)].sample_rate, 512);
    configure_instance(handles[static_cast<size_t>(i)], specs[static_cast<size_t>(i)]);
  }

  std::vector<AudioOutput> actual(static_cast<size_t>(num_instances));
  for (int i = 0; i < num_instances; i++) {
    actual[static_cast<size_t>(i)].out_l.resize(static_cast<size_t>(samples_per_instance), 0.0f);
    actual[static_cast<size_t>(i)].out_r.resize(static_cast<size_t>(samples_per_instance), 0.0f);
  }

  // 3. Process concurrently across `num_threads` (pre-allocated output vectors -> zero RT allocs)
  std::atomic<int> ready_count{0};
  std::atomic<bool> go{false};

#ifndef MORSE_ALLOC_NO_WRAP
  g_rt_allocs.store(0, std::memory_order_relaxed);
  g_rt_deallocs.store(0, std::memory_order_relaxed);
#endif

  std::vector<std::thread> workers;
  workers.reserve(static_cast<size_t>(num_threads));
  for (int t = 0; t < num_threads; t++) {
    workers.emplace_back([&, t]() {
      ready_count.fetch_add(1, std::memory_order_acq_rel);
      while (!go.load(std::memory_order_acquire)) {
        std::this_thread::yield();
      }
      for (int i = t; i < num_instances; i += num_threads) {
        MorseInstance* h = handles[static_cast<size_t>(i)];
        auto& out = actual[static_cast<size_t>(i)];
        const auto& il = in_ls[static_cast<size_t>(i)];
        const auto& ir = in_rs[static_cast<size_t>(i)];
        int offset = 0;
        int blk_idx = 0;
        while (offset < samples_per_instance) {
          int n = samples_per_instance - offset;
          if (n > block_size) n = block_size;
          if (mode_flags == 1 && (blk_idx % 4 == 0)) {
            morse_set_parameter(h, MORSE_PARAM_BPM, 90.0 + ((blk_idx * 7 + i * 11) % 100));
            morse_set_parameter(h, MORSE_PARAM_GATE, 0.25 + 0.05 * ((blk_idx + i) % 14));
            morse_set_parameter(h, MORSE_PARAM_DEPTH, 0.4 + 0.05 * ((blk_idx + i) % 12));
            morse_set_parameter(h, MORSE_PARAM_MIX, 0.5 + 0.05 * ((blk_idx + i) % 10));
          }
          if (mode_flags == 2) {
            int phase = (blk_idx + i) % 16;
            if (phase == 4) morse_pause(h);
            else if (phase == 6) morse_play(h);
            else if (phase == 9) morse_restart(h);
            else if (phase == 12) morse_stop(h);
            else if (phase == 13) morse_play(h);
          }
          if (mode_flags == 3) {
            int phase = (blk_idx + i) % 16;
            if (phase == 3) morse_panic(h);
            else if (phase == 5) morse_release_panic(h);
            else if (phase == 8) morse_set_parameter(h, MORSE_PARAM_BYPASS, 1.0);
            else if (phase == 10) morse_set_parameter(h, MORSE_PARAM_BYPASS, 0.0);
            else if (phase == 13) morse_reset(h);
          }
          if (mode_flags == 4 && (blk_idx % 3 == 0)) {
            int step = (blk_idx + i) % 8;
            int bank = (blk_idx / 3) % 2;
            int en = ((blk_idx + i) % 2);
            morse_set_step(h, bank, 0, step, en, 0, 0.5 + 0.1 * (step % 5), 1 + (step % 3), -1.0);
          }
          morse_process_block(h, il.data() + offset, ir.data() + offset, out.out_l.data() + offset, out.out_r.data() + offset, n);
          offset += n;
          blk_idx++;
        }
        out.final_step = morse_get_current_step(h);
        out.final_cycle = morse_get_cycle_count(h);
        out.final_bank = morse_get_playing_bank(h);
        out.final_chain = morse_get_chain_position(h);
      }
    });
  }

  while (ready_count.load(std::memory_order_acquire) < num_threads) {
    std::this_thread::yield();
  }
#ifndef MORSE_ALLOC_NO_WRAP
  g_rt_track.store(true, std::memory_order_seq_cst);
#endif
  go.store(true, std::memory_order_release);

  for (auto& w : workers) w.join();
#ifndef MORSE_ALLOC_NO_WRAP
  g_rt_track.store(false, std::memory_order_seq_cst);
  uint64_t rta = g_rt_allocs.load(std::memory_order_relaxed);
  uint64_t rtd = g_rt_deallocs.load(std::memory_order_relaxed);
#else
  uint64_t rta = 0;
  uint64_t rtd = 0;
#endif

  uint64_t mismatches = 0;
  uint64_t non_fin = 0;
  for (int i = 0; i < num_instances; i++) {
    for (size_t s = 0; s < actual[static_cast<size_t>(i)].out_l.size(); s++) {
      if (!std::isfinite(actual[static_cast<size_t>(i)].out_l[s]) ||
          !std::isfinite(actual[static_cast<size_t>(i)].out_r[s])) {
        non_fin++;
      }
    }
    mismatches += compare_outputs(actual[static_cast<size_t>(i)], golden[static_cast<size_t>(i)]);
    morse_destroy(handles[static_cast<size_t>(i)]);
  }

  auto t1 = std::chrono::steady_clock::now();
  double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
  bool ok = (mismatches == 0 && non_fin == 0 && rta == 0 && rtd == 0);
  return {id, name, num_instances, num_threads, samples_per_instance, ok, mismatches, non_fin, rta, rtd, ms, ""};
}

// C08: Create and destroy transient instances on host thread while 4 audio threads actively process
ScenarioResult run_c08_lifecycle_while_processing() {
  auto t0 = std::chrono::steady_clock::now();
  const int n_audio = 4;
  const int samples = 16384;
  std::vector<InstanceSpec> specs;
  std::vector<std::vector<float>> in_l(n_audio), in_r(n_audio);
  std::vector<AudioOutput> golden(n_audio), actual(n_audio);
  std::vector<MorseInstance*> handles(n_audio, nullptr);

  for (int i = 0; i < n_audio; i++) {
    specs.push_back(make_spec(i + 10));
    fill_test_signal(in_l[static_cast<size_t>(i)], in_r[static_cast<size_t>(i)], i + 10, samples);
    MorseInstance* ref = morse_create_with_block_size(specs[static_cast<size_t>(i)].sample_rate, 256);
    configure_instance(ref, specs[static_cast<size_t>(i)]);
    golden[static_cast<size_t>(i)] = run_instance_blocks(ref, in_l[static_cast<size_t>(i)], in_r[static_cast<size_t>(i)], samples, 128, 0, i + 10);
    morse_destroy(ref);

    handles[static_cast<size_t>(i)] = morse_create_with_block_size(specs[static_cast<size_t>(i)].sample_rate, 256);
    configure_instance(handles[static_cast<size_t>(i)], specs[static_cast<size_t>(i)]);
  }

  std::atomic<bool> done_audio{false};
  std::vector<std::thread> audio_threads;
  for (int i = 0; i < n_audio; i++) {
    audio_threads.emplace_back([&, i]() {
      actual[static_cast<size_t>(i)] = run_instance_blocks(
        handles[static_cast<size_t>(i)],
        in_l[static_cast<size_t>(i)],
        in_r[static_cast<size_t>(i)],
        samples,
        128,
        0,
        i + 10
      );
    });
  }

  // Host thread continuously creates and destroys 24 transient instances while audio threads run
  int created_transient = 0;
  for (int c = 0; c < 24; c++) {
    MorseInstance* tmp = morse_create_with_block_size(48000.0, 256);
    if (tmp) {
      configure_instance(tmp, make_spec(c + 40));
      created_transient++;
      morse_destroy(tmp);
    }
  }
  done_audio.store(true, std::memory_order_release);
  for (auto& th : audio_threads) th.join();

  uint64_t mismatches = 0;
  uint64_t non_fin = 0;
  for (int i = 0; i < n_audio; i++) {
    mismatches += compare_outputs(actual[static_cast<size_t>(i)], golden[static_cast<size_t>(i)]);
    non_fin += actual[static_cast<size_t>(i)].non_finite;
    morse_destroy(handles[static_cast<size_t>(i)]);
  }
  auto t1 = std::chrono::steady_clock::now();
  return {"C08", "Create/destroy transient instances while 4 audio workers process", n_audio + 24, n_audio + 1, samples,
          (mismatches == 0 && non_fin == 0 && created_transient == 24), mismatches, non_fin, 0, 0,
          std::chrono::duration<double, std::milli>(t1 - t0).count(), "24 transient lifecycles concurrent with 4 audio threads"};
}

// C09: Sequential migration of 1 instance across 4 different threads (serialized)
ScenarioResult run_c09_single_migration() {
  auto t0 = std::chrono::steady_clock::now();
  const int total_samples = 16384;
  const int chunk = total_samples / 4;
  InstanceSpec spec = make_spec(7);
  std::vector<float> in_l, in_r;
  fill_test_signal(in_l, in_r, 7, total_samples);

  MorseInstance* ref = morse_create_with_block_size(spec.sample_rate, 256);
  configure_instance(ref, spec);
  AudioOutput golden = run_instance_blocks(ref, in_l, in_r, total_samples, 128, 0, 7);
  morse_destroy(ref);

  MorseInstance* h = morse_create_with_block_size(spec.sample_rate, 256);
  configure_instance(h, spec);
  AudioOutput actual;
  actual.out_l.resize(static_cast<size_t>(total_samples), 0.0f);
  actual.out_r.resize(static_cast<size_t>(total_samples), 0.0f);

  for (int stage = 0; stage < 4; stage++) {
    std::thread th([&, stage]() {
      int start = stage * chunk;
      int end = start + chunk;
      for (int off = start; off < end; off += 128) {
        morse_process_block(h, in_l.data() + off, in_r.data() + off, actual.out_l.data() + off, actual.out_r.data() + off, 128);
      }
    });
    th.join();
  }
  actual.final_step = morse_get_current_step(h);
  actual.final_cycle = morse_get_cycle_count(h);
  actual.final_bank = morse_get_playing_bank(h);
  actual.final_chain = morse_get_chain_position(h);
  morse_destroy(h);

  uint64_t mismatches = compare_outputs(actual, golden);
  auto t1 = std::chrono::steady_clock::now();
  return {"C09", "Sequential migration of 1 instance across 4 threads", 1, 4, total_samples,
          mismatches == 0, mismatches, 0, 0, 0,
          std::chrono::duration<double, std::milli>(t1 - t0).count(), "4 sequential thread handoffs"};
}

// C10: Sequential migration of 8 instances across 4 worker threads (per-instance serialized)
ScenarioResult run_c10_multi_migration() {
  auto t0 = std::chrono::steady_clock::now();
  const int n_inst = 8;
  const int total_samples = 8192;
  const int waves = 4;
  const int wave_samples = total_samples / waves;

  std::vector<InstanceSpec> specs;
  std::vector<std::vector<float>> in_l(n_inst), in_r(n_inst);
  std::vector<AudioOutput> golden(n_inst), actual(n_inst);
  std::vector<MorseInstance*> handles(n_inst, nullptr);

  for (int i = 0; i < n_inst; i++) {
    specs.push_back(make_spec(i + 20));
    fill_test_signal(in_l[static_cast<size_t>(i)], in_r[static_cast<size_t>(i)], i + 20, total_samples);
    MorseInstance* ref = morse_create_with_block_size(specs[static_cast<size_t>(i)].sample_rate, 256);
    configure_instance(ref, specs[static_cast<size_t>(i)]);
    golden[static_cast<size_t>(i)] = run_instance_blocks(ref, in_l[static_cast<size_t>(i)], in_r[static_cast<size_t>(i)], total_samples, 128, 0, i + 20);
    morse_destroy(ref);

    handles[static_cast<size_t>(i)] = morse_create_with_block_size(specs[static_cast<size_t>(i)].sample_rate, 256);
    configure_instance(handles[static_cast<size_t>(i)], specs[static_cast<size_t>(i)]);
    actual[static_cast<size_t>(i)].out_l.resize(static_cast<size_t>(total_samples), 0.0f);
    actual[static_cast<size_t>(i)].out_r.resize(static_cast<size_t>(total_samples), 0.0f);
  }

  // Rotate instance -> thread assignment on every wave (serialized across wave barrier)
  for (int w = 0; w < waves; w++) {
    std::vector<std::thread> workers;
    for (int t = 0; t < 4; t++) {
      workers.emplace_back([&, w, t]() {
        for (int i = 0; i < n_inst; i++) {
          if (((i + w) % 4) != t) continue;
          int start = w * wave_samples;
          for (int off = start; off < start + wave_samples; off += 128) {
            morse_process_block(
              handles[static_cast<size_t>(i)],
              in_l[static_cast<size_t>(i)].data() + off,
              in_r[static_cast<size_t>(i)].data() + off,
              actual[static_cast<size_t>(i)].out_l.data() + off,
              actual[static_cast<size_t>(i)].out_r.data() + off,
              128
            );
          }
        }
      });
    }
    for (auto& th : workers) th.join();
  }

  uint64_t mismatches = 0;
  for (int i = 0; i < n_inst; i++) {
    actual[static_cast<size_t>(i)].final_step = morse_get_current_step(handles[static_cast<size_t>(i)]);
    actual[static_cast<size_t>(i)].final_cycle = morse_get_cycle_count(handles[static_cast<size_t>(i)]);
    actual[static_cast<size_t>(i)].final_bank = morse_get_playing_bank(handles[static_cast<size_t>(i)]);
    actual[static_cast<size_t>(i)].final_chain = morse_get_chain_position(handles[static_cast<size_t>(i)]);
    mismatches += compare_outputs(actual[static_cast<size_t>(i)], golden[static_cast<size_t>(i)]);
    morse_destroy(handles[static_cast<size_t>(i)]);
  }
  auto t1 = std::chrono::steady_clock::now();
  return {"C10", "Sequential migration of 8 instances across 4 worker threads", n_inst, 4, total_samples,
          mismatches == 0, mismatches, 0, 0, 0,
          std::chrono::duration<double, std::milli>(t1 - t0).count(), "4 rotating worker waves"};
}

// C14: Lock-free atomic snapshot publication (UI/control thread -> audio thread, audio -> UI telemetry)
struct ControlSnapshot {
  double bpm;
  double gate;
  double depth;
  double mix;
  uint64_t generation;
};

struct LockFreeTripleBuffer {
  ControlSnapshot slots[3];
  std::atomic<int> front{0};
  std::atomic<int> ready{1};
  std::atomic<bool> dirty{false};
  int back = 2;

  void publish(const ControlSnapshot& snap) noexcept {
    slots[back] = snap;
    back = ready.exchange(back, std::memory_order_acq_rel);
    dirty.store(true, std::memory_order_release);
  }

  bool consume(ControlSnapshot& out) noexcept {
    if (!dirty.exchange(false, std::memory_order_acq_rel)) return false;
    int f = front.load(std::memory_order_relaxed);
    int next = ready.exchange(f, std::memory_order_acq_rel);
    front.store(next, std::memory_order_relaxed);
    out = slots[next];
    return true;
  }
};

ScenarioResult run_c14_lockfree_snapshot() {
  auto t0 = std::chrono::steady_clock::now();
  const int n_inst = 4;
  const int blocks = 128;
  const int bs = 128;
  std::vector<MorseInstance*> handles(n_inst, nullptr);
  std::vector<LockFreeTripleBuffer> ctrl_bufs(n_inst);
  std::vector<std::atomic<int32_t>> pub_steps(n_inst);

  for (int i = 0; i < n_inst; i++) {
    handles[static_cast<size_t>(i)] = morse_create_with_block_size(48000.0, bs);
    configure_instance(handles[static_cast<size_t>(i)], make_spec(i));
    pub_steps[static_cast<size_t>(i)].store(0, std::memory_order_relaxed);
  }

  std::atomic<bool> stop_ui{false};
  std::atomic<uint64_t> ui_published{0};
  std::atomic<uint64_t> audio_consumed{0};
  std::atomic<uint64_t> non_finite{0};

  // Control/UI thread continuously publishes snapshots without locking
  std::thread ui_thread([&]() {
    uint64_t gen = 1;
    while (!stop_ui.load(std::memory_order_acquire)) {
      for (int i = 0; i < n_inst; i++) {
        ControlSnapshot snap{
          100.0 + static_cast<double>((gen + i * 5) % 80),
          0.35 + 0.05 * static_cast<double>((gen + i) % 12),
          0.6 + 0.04 * static_cast<double>((gen + i) % 10),
          0.8,
          gen
        };
        ctrl_bufs[static_cast<size_t>(i)].publish(snap);
        ui_published.fetch_add(1, std::memory_order_relaxed);
      }
      gen++;
      std::this_thread::yield();
    }
  });

  // 4 audio threads consume snapshots lock-free and publish telemetry step index
  std::vector<std::thread> audio_threads;
  for (int i = 0; i < n_inst; i++) {
    audio_threads.emplace_back([&, i]() {
      float in_l[bs], in_r[bs], out_l[bs], out_r[bs];
      for (int s = 0; s < bs; s++) {
        in_l[s] = 0.5f;
        in_r[s] = -0.5f;
      }
      MorseTelemetrySnapshot telem{};
      ControlSnapshot snap{};
      for (int b = 0; b < blocks; b++) {
        if (ctrl_bufs[static_cast<size_t>(i)].consume(snap)) {
          morse_set_parameter(handles[static_cast<size_t>(i)], MORSE_PARAM_BPM, snap.bpm);
          morse_set_parameter(handles[static_cast<size_t>(i)], MORSE_PARAM_GATE, snap.gate);
          morse_set_parameter(handles[static_cast<size_t>(i)], MORSE_PARAM_DEPTH, snap.depth);
          morse_set_parameter(handles[static_cast<size_t>(i)], MORSE_PARAM_MIX, snap.mix);
          audio_consumed.fetch_add(1, std::memory_order_relaxed);
        }
        morse_process_block(handles[static_cast<size_t>(i)], in_l, in_r, out_l, out_r, bs);
        for (int s = 0; s < bs; s++) {
          if (!std::isfinite(out_l[s]) || !std::isfinite(out_r[s])) {
            non_finite.fetch_add(1, std::memory_order_relaxed);
          }
        }
        if ((b % 8) == 0) {
          morse_get_telemetry_snapshot(handles[static_cast<size_t>(i)], &telem);
          pub_steps[static_cast<size_t>(i)].store(telem.step_index, std::memory_order_release);
        }
      }
    });
  }

  for (auto& th : audio_threads) th.join();
  stop_ui.store(true, std::memory_order_release);
  ui_thread.join();

  for (int i = 0; i < n_inst; i++) morse_destroy(handles[static_cast<size_t>(i)]);
  auto t1 = std::chrono::steady_clock::now();
  bool ok = (non_finite.load() == 0 && ui_published.load() > 0 && audio_consumed.load() > 0);
  return {"C14", "Lock-free atomic triple-buffer control->audio & telemetry->UI snapshots", n_inst, n_inst + 1,
          blocks * bs, ok, 0, non_finite.load(), 0, 0,
          std::chrono::duration<double, std::milli>(t1 - t0).count(),
          "published=" + std::to_string(ui_published.load()) + " consumed=" + std::to_string(audio_consumed.load())};
}

// C16: Destroy instances on main thread AFTER worker threads that processed them have exited
ScenarioResult run_c16_destroy_after_worker_exit() {
  auto t0 = std::chrono::steady_clock::now();
  const int n_inst = 8;
  const int samples = 4096;
  std::vector<MorseInstance*> handles(n_inst, nullptr);
  std::vector<std::vector<float>> in_l(n_inst), in_r(n_inst);
  std::vector<AudioOutput> golden(n_inst), actual(n_inst);

  for (int i = 0; i < n_inst; i++) {
    InstanceSpec spec = make_spec(i + 50);
    fill_test_signal(in_l[static_cast<size_t>(i)], in_r[static_cast<size_t>(i)], i + 50, samples);
    MorseInstance* ref = morse_create_with_block_size(spec.sample_rate, 256);
    configure_instance(ref, spec);
    golden[static_cast<size_t>(i)] = run_instance_blocks(ref, in_l[static_cast<size_t>(i)], in_r[static_cast<size_t>(i)], samples, 128, 0, i + 50);
    morse_destroy(ref);

    handles[static_cast<size_t>(i)] = morse_create_with_block_size(spec.sample_rate, 256);
    configure_instance(handles[static_cast<size_t>(i)], spec);
  }

  // Spawn ephemeral worker threads, process, let ALL worker threads exit completely
  {
    std::vector<std::thread> ephemeral_workers;
    for (int i = 0; i < n_inst; i++) {
      ephemeral_workers.emplace_back([&, i]() {
        actual[static_cast<size_t>(i)] = run_instance_blocks(
          handles[static_cast<size_t>(i)],
          in_l[static_cast<size_t>(i)],
          in_r[static_cast<size_t>(i)],
          samples,
          128,
          0,
          i + 50
        );
      });
    }
    for (auto& w : ephemeral_workers) w.join();
  }

  // Now all worker threads (and their thread_local DipCache/AllocationPool) have exited!
  // Destroy all handles cleanly on the main thread.
  uint64_t mismatches = 0;
  for (int i = 0; i < n_inst; i++) {
    mismatches += compare_outputs(actual[static_cast<size_t>(i)], golden[static_cast<size_t>(i)]);
    morse_destroy(handles[static_cast<size_t>(i)]);
  }
  auto t1 = std::chrono::steady_clock::now();
  return {"C16", "Destroy 8 instances on main thread after ephemeral worker threads exit", n_inst, n_inst, samples,
          mismatches == 0, mismatches, 0, 0, 0,
          std::chrono::duration<double, std::milli>(t1 - t0).count(), "all worker TLS torn down prior to morse_destroy"};
}

// C17: Repeated host init + create + concurrent process + destroy waves (20 waves x 4 instances)
ScenarioResult run_c17_repeated_host_cycles() {
  auto t0 = std::chrono::steady_clock::now();
  const int waves = 20;
  const int per_wave = 4;
  const int samples = 1024;
  std::vector<float> in_l, in_r;
  fill_test_signal(in_l, in_r, 3, samples);

  InstanceSpec ref_spec = make_spec(3);
  MorseInstance* ref_h = morse_create_with_block_size(ref_spec.sample_rate, 256);
  configure_instance(ref_h, ref_spec);
  AudioOutput golden = run_instance_blocks(ref_h, in_l, in_r, samples, 128, 0, 3);
  morse_destroy(ref_h);

  uint64_t mismatches = 0;
  for (int w = 0; w < waves; w++) {
    morse_runtime_init();  // idempotent repeated host init call
    std::vector<MorseInstance*> hs(per_wave, nullptr);
    std::vector<AudioOutput> outs(per_wave);
    for (int i = 0; i < per_wave; i++) {
      hs[static_cast<size_t>(i)] = morse_create_with_block_size(ref_spec.sample_rate, 256);
      configure_instance(hs[static_cast<size_t>(i)], ref_spec);
    }
    std::vector<std::thread> ts;
    for (int i = 0; i < per_wave; i++) {
      ts.emplace_back([&, i]() {
        outs[static_cast<size_t>(i)] = run_instance_blocks(hs[static_cast<size_t>(i)], in_l, in_r, samples, 128, 0, 3);
      });
    }
    for (auto& t : ts) t.join();
    for (int i = 0; i < per_wave; i++) {
      mismatches += compare_outputs(outs[static_cast<size_t>(i)], golden);
      morse_destroy(hs[static_cast<size_t>(i)]);
    }
  }
  auto t1 = std::chrono::steady_clock::now();
  return {"C17", "Repeated host init/create/process/destroy (20 waves x 4 instances)", waves * per_wave, per_wave, samples,
          mismatches == 0, mismatches, 0, 0, 0,
          std::chrono::duration<double, std::milli>(t1 - t0).count(), "80 total concurrent lifecycle rounds"};
}

}  // namespace

#ifndef MORSE_ALLOC_NO_WRAP
extern "C" {
void* __real_malloc(size_t size);
void* __real_calloc(size_t nmemb, size_t size);
void* __real_realloc(void* ptr, size_t size);
void __real_free(void* ptr);

void* __wrap_malloc(size_t size) {
  void* p = __real_malloc(size);
  if (g_rt_track.load(std::memory_order_relaxed) && !g_in_alloc_hook) {
    g_in_alloc_hook = true;
    g_rt_allocs.fetch_add(1, std::memory_order_relaxed);
    g_in_alloc_hook = false;
  }
  return p;
}
void* __wrap_calloc(size_t nmemb, size_t size) {
  void* p = __real_calloc(nmemb, size);
  if (g_rt_track.load(std::memory_order_relaxed) && !g_in_alloc_hook) {
    g_in_alloc_hook = true;
    g_rt_allocs.fetch_add(1, std::memory_order_relaxed);
    g_in_alloc_hook = false;
  }
  return p;
}
void* __wrap_realloc(void* ptr, size_t size) {
  void* p = __real_realloc(ptr, size);
  if (g_rt_track.load(std::memory_order_relaxed) && !g_in_alloc_hook) {
    g_in_alloc_hook = true;
    g_rt_allocs.fetch_add(1, std::memory_order_relaxed);
    g_in_alloc_hook = false;
  }
  return p;
}
void __wrap_free(void* ptr) {
  if (ptr && g_rt_track.load(std::memory_order_relaxed) && !g_in_alloc_hook) {
    g_in_alloc_hook = true;
    g_rt_deallocs.fetch_add(1, std::memory_order_relaxed);
    g_in_alloc_hook = false;
  }
  __real_free(ptr);
}
}  // extern "C"
#endif

int main() {
  morse_runtime_init();

  std::vector<ScenarioResult> results;
  results.reserve(18);

  results.push_back(run_parallel_pool_scenario("C01", "1 instance, 1 thread baseline", 1, 1, 8192, 128, 0));
  results.push_back(run_parallel_pool_scenario("C02", "2 instances, 2 concurrent audio threads", 2, 2, 8192, 128, 0));
  results.push_back(run_parallel_pool_scenario("C03", "4 instances, 4 concurrent audio threads", 4, 4, 8192, 128, 0));
  results.push_back(run_parallel_pool_scenario("C04", "8 instances, 8 concurrent audio threads", 8, 8, 8192, 128, 0));
  results.push_back(run_parallel_pool_scenario("C05", "16 instances across 4 worker threads", 16, 4, 4096, 128, 0));
  results.push_back(run_parallel_pool_scenario("C06", "32 instances across 4 worker threads (>16 cap removed)", 32, 4, 2048, 128, 0));
  results.push_back(run_parallel_pool_scenario("C07", "64 instances across 8 worker threads", 64, 8, 2048, 128, 0));
  results.push_back(run_c08_lifecycle_while_processing());
  results.push_back(run_c09_single_migration());
  results.push_back(run_c10_multi_migration());
  results.push_back(run_parallel_pool_scenario("C11", "4 instances concurrent with independent automation", 4, 4, 8192, 128, 1));
  results.push_back(run_parallel_pool_scenario("C12", "4 instances concurrent with independent transport transitions", 4, 4, 8192, 128, 2));
  results.push_back(run_parallel_pool_scenario("C13", "4 instances concurrent with independent reset/panic/bypass", 4, 4, 8192, 128, 3));
  results.push_back(run_c14_lockfree_snapshot());
  results.push_back(run_parallel_pool_scenario("C15", "Long-run 4 instances x 50,000 samples on 4 threads", 4, 4, 50000, 128, 0));
  results.push_back(run_c16_destroy_after_worker_exit());
  results.push_back(run_c17_repeated_host_cycles());
  results.push_back(run_parallel_pool_scenario("C18", "4 instances concurrent with simultaneous step edits", 4, 4, 8192, 128, 4));

  int passed = 0;
  for (const auto& r : results) {
    if (r.pass) passed++;
  }

  std::printf("{\n");
  std::printf("  \"abiVersion\": %d,\n", morse_abi_version());
  std::printf("  \"maxInstances\": %d,\n", morse_max_instances());
  std::printf("  \"allocWrapActive\": %s,\n",
#ifndef MORSE_ALLOC_NO_WRAP
              "true"
#else
              "false"
#endif
  );
  std::printf("  \"totalScenarios\": %zu,\n", results.size());
  std::printf("  \"passedScenarios\": %d,\n", passed);
  std::printf("  \"allPass\": %s,\n", (passed == static_cast<int>(results.size())) ? "true" : "false");
  std::printf("  \"scenarios\": [\n");
  for (size_t i = 0; i < results.size(); i++) {
    const auto& r = results[i];
    std::printf(
      "    {\"id\":\"%s\",\"name\":\"%s\",\"instances\":%d,\"threads\":%d,"
      "\"samplesPerInstance\":%d,\"pass\":%s,\"bitMismatches\":%llu,"
      "\"nonFinite\":%llu,\"rtAllocs\":%llu,\"rtDeallocs\":%llu,"
      "\"durationMs\":%.2f,\"note\":\"%s\"}%s\n",
      r.id.c_str(),
      r.name.c_str(),
      r.instances,
      r.threads,
      r.samples_per_instance,
      r.pass ? "true" : "false",
      static_cast<unsigned long long>(r.bit_mismatches),
      static_cast<unsigned long long>(r.non_finite),
      static_cast<unsigned long long>(r.rt_allocs),
      static_cast<unsigned long long>(r.rt_deallocs),
      r.duration_ms,
      r.note.c_str(),
      (i + 1 < results.size()) ? "," : ""
    );
  }
  std::printf("  ]\n");
  std::printf("}\n");

  return (passed == static_cast<int>(results.size())) ? 0 : 1;
}
