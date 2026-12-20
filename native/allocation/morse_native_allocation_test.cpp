#include "morse_c_api.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <new>
#include <string>
#include <vector>

namespace {

struct AllocStats {
  uint64_t alloc_count = 0;
  uint64_t dealloc_count = 0;
  uint64_t total_bytes = 0;
  uint64_t max_single_bytes = 0;
  uint64_t operator_new_count = 0;
  uint64_t operator_delete_count = 0;
};

std::atomic<bool> g_tracking{false};
thread_local bool g_in_hook = false;

std::atomic<uint64_t> g_alloc_count{0};
std::atomic<uint64_t> g_dealloc_count{0};
std::atomic<uint64_t> g_total_bytes{0};
std::atomic<uint64_t> g_max_single_bytes{0};
std::atomic<uint64_t> g_op_new_count{0};
std::atomic<uint64_t> g_op_del_count{0};

void record_alloc(size_t bytes) {
  if (!g_tracking.load(std::memory_order_relaxed) || g_in_hook) return;
  g_alloc_count.fetch_add(1, std::memory_order_relaxed);
  g_total_bytes.fetch_add(static_cast<uint64_t>(bytes), std::memory_order_relaxed);
  uint64_t cur = g_max_single_bytes.load(std::memory_order_relaxed);
  while (bytes > cur && !g_max_single_bytes.compare_exchange_weak(cur, static_cast<uint64_t>(bytes))) {}
}

void record_dealloc() {
  if (!g_tracking.load(std::memory_order_relaxed) || g_in_hook) return;
  g_dealloc_count.fetch_add(1, std::memory_order_relaxed);
}

void reset_counters() {
  g_alloc_count.store(0, std::memory_order_relaxed);
  g_dealloc_count.store(0, std::memory_order_relaxed);
  g_total_bytes.store(0, std::memory_order_relaxed);
  g_max_single_bytes.store(0, std::memory_order_relaxed);
  g_op_new_count.store(0, std::memory_order_relaxed);
  g_op_del_count.store(0, std::memory_order_relaxed);
}

AllocStats read_counters() {
  AllocStats s;
  s.alloc_count = g_alloc_count.load(std::memory_order_relaxed);
  s.dealloc_count = g_dealloc_count.load(std::memory_order_relaxed);
  s.total_bytes = g_total_bytes.load(std::memory_order_relaxed);
  s.max_single_bytes = g_max_single_bytes.load(std::memory_order_relaxed);
  s.operator_new_count = g_op_new_count.load(std::memory_order_relaxed);
  s.operator_delete_count = g_op_del_count.load(std::memory_order_relaxed);
  return s;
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
  record_alloc(size);
  return p;
}

void* __wrap_calloc(size_t nmemb, size_t size) {
  void* p = __real_calloc(nmemb, size);
  record_alloc(nmemb * size);
  return p;
}

void* __wrap_realloc(void* ptr, size_t size) {
  void* p = __real_realloc(ptr, size);
  record_alloc(size);
  return p;
}

void __wrap_free(void* ptr) {
  if (ptr != nullptr) {
    record_dealloc();
  }
  __real_free(ptr);
}
}  // extern "C"

void* operator new(size_t size) {
  if (g_tracking.load(std::memory_order_relaxed) && !g_in_hook) {
    g_op_new_count.fetch_add(1, std::memory_order_relaxed);
  }
  void* p = __real_malloc(size == 0 ? 1 : size);
  if (!p) throw std::bad_alloc();
  record_alloc(size);
  return p;
}

void operator delete(void* ptr) noexcept {
  if (ptr) {
    if (g_tracking.load(std::memory_order_relaxed) && !g_in_hook) {
      g_op_del_count.fetch_add(1, std::memory_order_relaxed);
    }
    record_dealloc();
  }
  __real_free(ptr);
}

void operator delete(void* ptr, size_t) noexcept {
  ::operator delete(ptr);
}

void* operator new[](size_t size) {
  return ::operator new(size);
}

void operator delete[](void* ptr) noexcept {
  ::operator delete(ptr);
}

void operator delete[](void* ptr, size_t) noexcept {
  ::operator delete(ptr);
}
#endif

namespace {

struct PhaseResult {
  std::string name;
  bool realtime_critical;
  AllocStats stats;
};

template <typename Fn>
PhaseResult measure_phase(const char* name, bool rt_critical, Fn&& fn) {
  reset_counters();
  g_tracking.store(true, std::memory_order_seq_cst);
  fn();
  g_tracking.store(false, std::memory_order_seq_cst);
  return PhaseResult{name, rt_critical, read_counters()};
}

}  // namespace

int main() {
  std::vector<PhaseResult> results;
  results.reserve(16);

  // Pre-allocate host scratch buffers BEFORE tracking
  std::vector<float> host_in_l(128, 0.5f);
  std::vector<float> host_in_r(128, -0.5f);
  std::vector<float> host_out_l(128, 0.0f);
  std::vector<float> host_out_r(128, 0.0f);

  // 1. GeaStack Runtime Initialization
  results.push_back(measure_phase("runtime_init", false, []() {
    morse_runtime_init();
  }));

  // 2. Instance Creation
  MorseDspHandle* h = nullptr;
  results.push_back(measure_phase("instance_create", false, [&]() {
    h = morse_create(48000.0);
  }));
  if (!h) {
    std::fprintf(stderr, "Failed to create MorseDspHandle\n");
    return 1;
  }

  // Configure non-trivial pattern (ties, ratchets, levels, stereo independent)
  morse_set_parameter(h, MORSE_PARAM_BPM, 128.0);
  morse_set_parameter(h, MORSE_PARAM_DIVISION, 4);  // 1/16
  morse_set_parameter(h, MORSE_PARAM_LENGTH, 16);
  morse_set_parameter(h, MORSE_PARAM_SWING, 0.56);
  morse_set_parameter(h, MORSE_PARAM_GATE, 0.72);
  morse_set_parameter(h, MORSE_PARAM_ATTACK_MS, 2.5);
  morse_set_parameter(h, MORSE_PARAM_RELEASE_MS, 4.0);
  morse_set_parameter(h, MORSE_PARAM_DEPTH, 0.9);
  morse_set_parameter(h, MORSE_PARAM_SHAPE, 1);  // smooth
  morse_set_parameter(h, MORSE_PARAM_MIX, 1.0);
  for (int i = 0; i < 16; i++) {
    morse_set_step(h, 0, 0, i, (i % 3 != 0) ? 1 : 0, (i == 1 || i == 5) ? 1 : 0, 0.7 + 0.02 * i, (i == 7) ? 3 : 1, -1.0);
    morse_set_step(h, 0, 1, i, (i % 2 == 0) ? 1 : 0, (i == 2) ? 1 : 0, 0.8, 1, -1.0);
    morse_set_step(h, 1, 0, i, (i % 2 == 1) ? 1 : 0, 0, 0.9, (i == 3) ? 2 : 1, -1.0);
    morse_set_step(h, 1, 1, i, 1, 0, 0.6, 1, -1.0);
  }
  morse_play(h);
  morse_snap_smoothers(h);

  float* in_l = morse_get_in_l_buffer(h);
  float* in_r = morse_get_in_r_buffer(h);
  for (int i = 0; i < 128; i++) {
    in_l[i] = 0.5f;
    in_r[i] = -0.5f;
  }

  // 3. First block (cold)
  results.push_back(measure_phase("first_block_128", true, [&]() {
    morse_process_internal_buffers(h, 128);
  }));

  // 4a. Steady-state 1000 blocks (metering ON, run 1 — exposes lazy runtime buffer growth if any)
  morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 1.0);
  results.push_back(measure_phase("steady_state_1000_blocks_metering_on_run1", true, [&]() {
    for (int b = 0; b < 1000; b++) {
      morse_process_internal_buffers(h, 128);
    }
  }));

  // 4b. Steady-state 1000 blocks (metering ON, run 2 — post-warmup)
  results.push_back(measure_phase("steady_state_1000_blocks_metering_on_run2", true, [&]() {
    for (int b = 0; b < 1000; b++) {
      morse_process_internal_buffers(h, 128);
    }
  }));

  // 5. Steady-state 1000 blocks (metering OFF, internal buffers)
  morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 0.0);
  results.push_back(measure_phase("steady_state_1000_blocks_metering_off", true, [&]() {
    for (int b = 0; b < 1000; b++) {
      morse_process_internal_buffers(h, 128);
    }
  }));

  // 6. Steady-state 1000 blocks via external C API buffer copy
  results.push_back(measure_phase("steady_state_1000_blocks_external_copy", true, [&]() {
    for (int b = 0; b < 1000; b++) {
      morse_process_block(h, host_in_l.data(), host_in_r.data(), host_out_l.data(), host_out_r.data(), 128);
    }
  }));

  // 7. Stereo Independent + Chain AB steady-state 1000 blocks
  morse_set_parameter(h, MORSE_PARAM_STEREO_MODE, 3);  // independent
  morse_set_parameter(h, MORSE_PARAM_CHAIN_MODE, 2);   // AB
  results.push_back(measure_phase("steady_state_1000_blocks_independent_chain_ab", true, [&]() {
    for (int b = 0; b < 1000; b++) {
      morse_process_internal_buffers(h, 128);
    }
  }));

  // 8. Parameter updates (100 updates across continuous & enum params)
  results.push_back(measure_phase("parameter_updates_100", true, [&]() {
    for (int i = 0; i < 100; i++) {
      morse_set_parameter(h, MORSE_PARAM_BPM, 90.0 + (i % 60));
      morse_set_parameter(h, MORSE_PARAM_GATE, 0.25 + (i % 70) * 0.01);
      morse_set_parameter(h, MORSE_PARAM_DEPTH, (i % 100) * 0.01);
      morse_set_parameter(h, MORSE_PARAM_SHAPE, i % 4);
      morse_set_parameter(h, MORSE_PARAM_DIVISION, i % 9);
    }
  }));

  // 9. Pattern step updates (32 step edits)
  results.push_back(measure_phase("pattern_updates_32", true, [&]() {
    for (int i = 0; i < 32; i++) {
      morse_set_step(h, i % 2, 0, i % 16, (i % 3) != 0 ? 1 : 0, (i % 5) == 0 ? 1 : 0, 0.85, (i % 4) + 1, -1.0);
    }
  }));

  // 10. Bank switch + Bypass toggle + Reset
  results.push_back(measure_phase("bank_switch_and_bypass_toggle", true, [&]() {
    for (int i = 0; i < 20; i++) {
      morse_select_bank(h, i % 2, 0);
      morse_set_parameter(h, MORSE_PARAM_BYPASS, i % 2);
    }
  }));

  results.push_back(measure_phase("reset_and_restart", true, [&]() {
    for (int i = 0; i < 20; i++) {
      morse_restart(h);
      morse_reset(h);
    }
  }));

  // 11. Telemetry fill (100 calls)
  morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 1.0);
  results.push_back(measure_phase("telemetry_fill_100", false, [&]() {
    for (int i = 0; i < 100; i++) {
      morse_fill_telemetry(h);
    }
  }));

  // 12. Instance Destroy
  results.push_back(measure_phase("instance_destroy", false, [&]() {
    morse_destroy(h);
  }));

  // Compute strict vs post-warmup zero-alloc flags honestly (never mask lazy allocations)
  bool all_realtime_critical_zero_alloc = true;
  bool post_warmup_steady_state_zero_alloc = true;
  for (const auto& r : results) {
    if (r.realtime_critical && r.stats.alloc_count > 0) {
      all_realtime_critical_zero_alloc = false;
    }
    if (r.name.rfind("steady_state_", 0) == 0 &&
        r.name != "steady_state_1000_blocks_metering_on_run1" &&
        r.stats.alloc_count > 0) {
      post_warmup_steady_state_zero_alloc = false;
    }
  }

#ifdef MORSE_ALLOC_NO_WRAP
  const bool wrapped = false;
#else
  const bool wrapped = true;
#endif

  std::printf("{\n");
  std::printf("  \"linkerWrapEnabled\": %s,\n", wrapped ? "true" : "false");
  std::printf("  \"allRealtimeCriticalZeroAlloc\": %s,\n", all_realtime_critical_zero_alloc ? "true" : "false");
  std::printf("  \"postWarmupSteadyStateZeroAlloc\": %s,\n", post_warmup_steady_state_zero_alloc ? "true" : "false");
  std::printf("  \"phases\": [\n");
  for (size_t i = 0; i < results.size(); i++) {
    const auto& r = results[i];
    std::printf(
      "    {\"name\":\"%s\",\"realtimeCritical\":%s,\"allocCount\":%llu,\"deallocCount\":%llu,"
      "\"totalBytes\":%llu,\"maxSingleBytes\":%llu,\"operatorNewCount\":%llu,\"operatorDeleteCount\":%llu}%s\n",
      r.name.c_str(),
      r.realtime_critical ? "true" : "false",
      static_cast<unsigned long long>(r.stats.alloc_count),
      static_cast<unsigned long long>(r.stats.dealloc_count),
      static_cast<unsigned long long>(r.stats.total_bytes),
      static_cast<unsigned long long>(r.stats.max_single_bytes),
      static_cast<unsigned long long>(r.stats.operator_new_count),
      static_cast<unsigned long long>(r.stats.operator_delete_count),
      (i + 1 < results.size()) ? "," : ""
    );
  }
  std::printf("  ]\n");
  std::printf("}\n");

  return post_warmup_steady_state_zero_alloc ? 0 : 1;
}
