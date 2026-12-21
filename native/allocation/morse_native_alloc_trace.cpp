#include "morse_c_api.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cxxabi.h>
#include <dlfcn.h>
#include <execinfo.h>
#include <new>
#include <pthread.h>
#include <thread>

/**
 * M2.0.3 — Real-Time Allocation & Deallocation Tracer with Explicit Regression Policies.
 *
 * Uses strictly pre-allocated static ring buffers and re-entrancy guards so the hook
 * itself NEVER performs heap allocations.
 *
 * Tracking mode flags:
 *   --strict                  : fast count-only mode (disables backtrace() capture)
 *
 * Pass/Fail policy flags (independent from --strict):
 *   --fail-on-rt-allocation   : exit code 2 if any RT phase performs an allocation
 *   --fail-on-rt-deallocation : exit code 3 if any RT phase performs a deallocation
 *   --fail-on-trace-overflow  : exit code 4 if recorded events exceed ring capacity
 *
 * Lifecycle separation:
 *   Non-RT phases (INIT, CONFIG, DESTROY) are tracked and reported separately from
 *   RT phases (PROCESS_COLD, PROCESS_WARM, AUTOMATION, RESET, TELEMETRY, CROSS_THREAD).
 */

namespace {

constexpr size_t kMaxEvents = 2048;
constexpr int kMaxFrames = 14;

enum EventKind : uint8_t {
  EV_MALLOC = 0,
  EV_CALLOC = 1,
  EV_REALLOC = 2,
  EV_NEW = 3,
  EV_FREE = 4,
  EV_DELETE = 5,
};

struct AllocEvent {
  uint8_t kind;
  uint8_t thread_idx;
  uint8_t nframes;
  uint8_t bank;
  uint8_t is_rt_phase;
  int32_t block_idx;
  int32_t step;
  int32_t cycle;
  uint64_t approx_sample;
  uint64_t bytes;
  const char* phase;
  void* frames[kMaxFrames];
};

AllocEvent g_events[kMaxEvents];
std::atomic<uint32_t> g_event_count{0};
std::atomic<uint32_t> g_rt_event_count{0};
std::atomic<bool> g_tracking{false};
std::atomic<bool> g_tracking_is_rt{false};
std::atomic<bool> g_capture_stacks{true};
thread_local bool g_in_hook = false;
thread_local uint8_t g_thread_idx = 0;

struct Context {
  const char* phase = "init";
  int32_t block_idx = -1;
  uint64_t approx_sample = 0;
  int32_t step = -1;
  int32_t cycle = -1;
  uint8_t bank = 0;
};

Context g_ctx;

std::atomic<uint64_t> g_phase_allocs{0};
std::atomic<uint64_t> g_phase_deallocs{0};
std::atomic<uint64_t> g_phase_bytes{0};

void record_event(EventKind kind, size_t bytes) {
  if (!g_tracking.load(std::memory_order_relaxed) || g_in_hook) return;
  g_in_hook = true;

  const bool is_alloc = (kind != EV_FREE && kind != EV_DELETE);
  const bool is_rt = g_tracking_is_rt.load(std::memory_order_relaxed);
  if (is_alloc) {
    g_phase_allocs.fetch_add(1, std::memory_order_relaxed);
    g_phase_bytes.fetch_add(bytes, std::memory_order_relaxed);
  } else {
    g_phase_deallocs.fetch_add(1, std::memory_order_relaxed);
  }

  // Only store detailed ring-buffer events for RT phases so INIT/CONFIG/DESTROY
  // never crowd out RT trace capacity.
  if (is_rt) {
    g_rt_event_count.fetch_add(1, std::memory_order_relaxed);
    uint32_t idx = g_event_count.fetch_add(1, std::memory_order_relaxed);
    if (idx < kMaxEvents) {
      AllocEvent& ev = g_events[idx];
      ev.kind = static_cast<uint8_t>(kind);
      ev.thread_idx = g_thread_idx;
      ev.bank = g_ctx.bank;
      ev.is_rt_phase = 1;
      ev.block_idx = g_ctx.block_idx;
      ev.step = g_ctx.step;
      ev.cycle = g_ctx.cycle;
      ev.approx_sample = g_ctx.approx_sample;
      ev.bytes = bytes;
      ev.phase = g_ctx.phase;
      if (g_capture_stacks.load(std::memory_order_relaxed) && is_alloc) {
        int n = backtrace(ev.frames, kMaxFrames);
        ev.nframes = static_cast<uint8_t>(n > 0 ? n : 0);
      } else {
        ev.nframes = 0;
      }
    }
  }
  g_in_hook = false;
}

const char* kind_name(uint8_t k) {
  switch (k) {
    case EV_MALLOC: return "malloc";
    case EV_CALLOC: return "calloc";
    case EV_REALLOC: return "realloc";
    case EV_NEW: return "operator_new";
    case EV_FREE: return "free";
    case EV_DELETE: return "operator_delete";
    default: return "unknown";
  }
}

struct PhaseSummary {
  const char* category;
  const char* name;
  bool is_rt;
  uint64_t allocs;
  uint64_t deallocs;
  uint64_t bytes;
};

constexpr size_t kMaxPhases = 64;
PhaseSummary g_phases[kMaxPhases];
size_t g_phase_count = 0;

template <typename Fn>
void run_phase(const char* category, const char* name, bool is_rt, Fn&& fn) {
  g_ctx.phase = name;
  g_ctx.block_idx = -1;
  g_ctx.approx_sample = 0;
  g_ctx.step = -1;
  g_ctx.cycle = -1;
  g_ctx.bank = 0;
  g_phase_allocs.store(0, std::memory_order_relaxed);
  g_phase_deallocs.store(0, std::memory_order_relaxed);
  g_phase_bytes.store(0, std::memory_order_relaxed);

  g_tracking_is_rt.store(is_rt, std::memory_order_seq_cst);
  g_tracking.store(true, std::memory_order_seq_cst);
  fn();
  g_tracking.store(false, std::memory_order_seq_cst);

  if (g_phase_count < kMaxPhases) {
    g_phases[g_phase_count++] = PhaseSummary{
      category,
      name,
      is_rt,
      g_phase_allocs.load(std::memory_order_relaxed),
      g_phase_deallocs.load(std::memory_order_relaxed),
      g_phase_bytes.load(std::memory_order_relaxed),
    };
  }
}

void update_ctx_from_handle(MorseDspHandle* h, int32_t blk, uint64_t sample) {
  bool prev = g_tracking.exchange(false, std::memory_order_seq_cst);
  g_ctx.block_idx = blk;
  g_ctx.approx_sample = sample;
  g_ctx.step = morse_get_current_step(h);
  g_ctx.cycle = morse_get_cycle_count(h);
  g_ctx.bank = static_cast<uint8_t>(morse_get_playing_bank(h));
  g_tracking.store(prev, std::memory_order_seq_cst);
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
  record_event(EV_MALLOC, size);
  return p;
}
void* __wrap_calloc(size_t nmemb, size_t size) {
  void* p = __real_calloc(nmemb, size);
  record_event(EV_CALLOC, nmemb * size);
  return p;
}
void* __wrap_realloc(void* ptr, size_t size) {
  void* p = __real_realloc(ptr, size);
  record_event(EV_REALLOC, size);
  return p;
}
void __wrap_free(void* ptr) {
  if (ptr) record_event(EV_FREE, 0);
  __real_free(ptr);
}
}  // extern "C"

void* operator new(size_t size) {
  void* p = __real_malloc(size == 0 ? 1 : size);
  if (!p) throw std::bad_alloc();
  record_event(EV_NEW, size);
  return p;
}
void operator delete(void* ptr) noexcept {
  if (ptr) record_event(EV_DELETE, 0);
  __real_free(ptr);
}
void operator delete(void* ptr, size_t) noexcept { ::operator delete(ptr); }
void* operator new[](size_t size) { return ::operator new(size); }
void operator delete[](void* ptr) noexcept { ::operator delete(ptr); }
void operator delete[](void* ptr, size_t) noexcept { ::operator delete(ptr); }
#endif

int main(int argc, char** argv) {
  bool strict_mode = false;
  bool fail_on_rt_alloc = false;
  bool fail_on_rt_dealloc = false;
  bool fail_on_overflow = false;

  for (int i = 1; i < argc; i++) {
    if (std::strcmp(argv[i], "--strict") == 0) strict_mode = true;
    else if (std::strcmp(argv[i], "--fail-on-rt-allocation") == 0) fail_on_rt_alloc = true;
    else if (std::strcmp(argv[i], "--fail-on-rt-deallocation") == 0) fail_on_rt_dealloc = true;
    else if (std::strcmp(argv[i], "--fail-on-trace-overflow") == 0) fail_on_overflow = true;
  }

  g_capture_stacks.store(!strict_mode, std::memory_order_relaxed);
  g_thread_idx = 0;

  // Warm up glibc backtrace() lazy libgcc_s loading BEFORE tracking starts.
  if (!strict_mode) {
    void* dummy[4];
    (void)backtrace(dummy, 4);
  }

  // Non-RT Lifecycle Phase A: Runtime Init & Instance Creation
  MorseDspHandle* h = nullptr;
  run_phase("INIT", "lifecycle_runtime_init_and_create", false, [&]() {
    morse_runtime_init();
    h = morse_create(48000.0);
  });
  if (!h) return 1;

  // Non-RT Lifecycle Phase B: Initial Configuration
  run_phase("CONFIG", "lifecycle_initial_configuration", false, [&]() {
    morse_set_parameter(h, MORSE_PARAM_BPM, 128.0);
    morse_set_parameter(h, MORSE_PARAM_DIVISION, 4);
    morse_set_parameter(h, MORSE_PARAM_LENGTH, 16);
    morse_set_parameter(h, MORSE_PARAM_SWING, 0.56);
    morse_set_parameter(h, MORSE_PARAM_GATE, 0.72);
    morse_set_parameter(h, MORSE_PARAM_ATTACK_MS, 2.5);
    morse_set_parameter(h, MORSE_PARAM_RELEASE_MS, 4.0);
    morse_set_parameter(h, MORSE_PARAM_DEPTH, 0.9);
    morse_set_parameter(h, MORSE_PARAM_SHAPE, 1);
    morse_set_parameter(h, MORSE_PARAM_MIX, 1.0);
    for (int i = 0; i < 16; i++) {
      morse_set_step(h, 0, 0, i, (i % 3 != 0) ? 1 : 0, (i == 1 || i == 5) ? 1 : 0, 0.7 + 0.02 * i, (i == 7) ? 3 : 1, -1.0);
      morse_set_step(h, 0, 1, i, (i % 2 == 0) ? 1 : 0, (i == 2) ? 1 : 0, 0.8, 1, -1.0);
      morse_set_step(h, 1, 0, i, (i % 2 == 1) ? 1 : 0, 0, 0.9, (i == 3) ? 2 : 1, -1.0);
      morse_set_step(h, 1, 1, i, 1, 0, 0.6, 1, -1.0);
    }
    morse_play(h);
    morse_snap_smoothers(h);
  });

  float* il = morse_get_in_l_buffer(h);
  float* ir = morse_get_in_r_buffer(h);
  for (int i = 0; i < 128; i++) {
    il[i] = 0.5f;
    ir[i] = -0.5f;
  }

  // RT Phase 1: COLD first block
  run_phase("COLD", "cold_first_block_128", true, [&]() {
    update_ctx_from_handle(h, 0, 0);
    morse_process_internal_buffers(h, 128);
  });

  // RT Phase 2: COLD crossing cycle boundary
  run_phase("COLD", "cold_1000_blocks_crossing_cycle_boundary", true, [&]() {
    for (int b = 1; b <= 1000; b++) {
      update_ctx_from_handle(h, b, static_cast<uint64_t>(b) * 128ULL);
      morse_process_internal_buffers(h, 128);
    }
  });

  // RT Phase 3: WARM steady-state
  run_phase("WARM", "warm_1000_blocks_steady", true, [&]() {
    for (int b = 0; b < 1000; b++) {
      update_ctx_from_handle(h, b, static_cast<uint64_t>(b) * 128ULL);
      morse_process_internal_buffers(h, 128);
    }
  });

  // RT Phase 4: AUTOMATION / chain modes & 100+ boundaries
  run_phase("AUTOMATION", "transition_all_chain_modes_and_100_boundaries", true, [&]() {
    morse_set_parameter(h, MORSE_PARAM_LENGTH, 2);
    for (int cm = 0; cm < 6; cm++) {
      morse_set_parameter(h, MORSE_PARAM_CHAIN_MODE, cm);
      for (int b = 0; b < 1760; b++) {
        if ((b & 63) == 0) update_ctx_from_handle(h, cm * 2000 + b, static_cast<uint64_t>(b) * 128ULL);
        morse_process_internal_buffers(h, 128);
      }
    }
    morse_set_parameter(h, MORSE_PARAM_LENGTH, 16);
  });

  // RT Phase 5: AUTOMATION envelope shapes
  run_phase("AUTOMATION", "transition_all_envelope_shapes", true, [&]() {
    for (int sh = 0; sh < 4; sh++) {
      morse_set_parameter(h, MORSE_PARAM_SHAPE, sh);
      for (int b = 0; b < 20; b++) {
        update_ctx_from_handle(h, sh * 20 + b, static_cast<uint64_t>(b) * 128ULL);
        morse_process_internal_buffers(h, 128);
      }
    }
  });

  // RT Phase 6: AUTOMATION stereo modes
  run_phase("AUTOMATION", "transition_all_stereo_modes", true, [&]() {
    for (int sm = 0; sm < 4; sm++) {
      morse_set_parameter(h, MORSE_PARAM_STEREO_MODE, sm);
      morse_set_parameter(h, MORSE_PARAM_STEREO_OFFSET, 3);
      for (int b = 0; b < 20; b++) {
        update_ctx_from_handle(h, sm * 20 + b, static_cast<uint64_t>(b) * 128ULL);
        morse_process_internal_buffers(h, 128);
      }
    }
  });

  // RT Phase 7: RESET & RESTART
  run_phase("RESET", "transition_reset_and_restart", true, [&]() {
    for (int i = 0; i < 20; i++) {
      g_ctx.block_idx = i;
      morse_restart(h);
      morse_reset(h);
    }
  });

  // RT Phase 8: TELEMETRY pull
  run_phase("TELEMETRY", "transition_telemetry_fill_100", true, [&]() {
    for (int i = 0; i < 100; i++) {
      g_ctx.block_idx = i;
      morse_fill_telemetry(h);
    }
  });

  // RT Phase 9: LONG_RUN 5000 blocks
  run_phase("LONG_RUN", "long_run_5000_blocks", true, [&]() {
    for (int b = 0; b < 5000; b++) {
      if ((b & 255) == 0) update_ctx_from_handle(h, b, static_cast<uint64_t>(b) * 128ULL);
      morse_process_internal_buffers(h, 128);
    }
  });

  // RT Phase 10: CROSS_THREAD sequential handoff
  {
    g_ctx.phase = "cross_thread_sequential_audio_thread";
    g_phase_allocs.store(0, std::memory_order_relaxed);
    g_phase_deallocs.store(0, std::memory_order_relaxed);
    g_phase_bytes.store(0, std::memory_order_relaxed);
    std::thread worker([&]() {
      g_thread_idx = 1;
      g_tracking_is_rt.store(true, std::memory_order_seq_cst);
      g_tracking.store(true, std::memory_order_seq_cst);
      for (int b = 0; b < 1000; b++) {
        if ((b & 63) == 0) update_ctx_from_handle(h, b, static_cast<uint64_t>(b) * 128ULL);
        morse_process_internal_buffers(h, 128);
      }
      g_tracking.store(false, std::memory_order_seq_cst);
    });
    worker.join();
    if (g_phase_count < kMaxPhases) {
      g_phases[g_phase_count++] = PhaseSummary{
        "CROSS_THREAD",
        "cross_thread_sequential_audio_thread",
        true,
        g_phase_allocs.load(std::memory_order_relaxed),
        g_phase_deallocs.load(std::memory_order_relaxed),
        g_phase_bytes.load(std::memory_order_relaxed)
      };
    }
  }

  // RT Phase 11: CROSS_THREAD worker warm check
  {
    g_ctx.phase = "cross_thread_worker_warm_check";
    g_phase_allocs.store(0, std::memory_order_relaxed);
    g_phase_deallocs.store(0, std::memory_order_relaxed);
    g_phase_bytes.store(0, std::memory_order_relaxed);
    std::thread worker([&]() {
      g_thread_idx = 1;
      for (int b = 0; b < 10; b++) morse_process_internal_buffers(h, 128);
      g_tracking_is_rt.store(true, std::memory_order_seq_cst);
      g_tracking.store(true, std::memory_order_seq_cst);
      for (int b = 0; b < 1000; b++) {
        morse_process_internal_buffers(h, 128);
      }
      g_tracking.store(false, std::memory_order_seq_cst);
    });
    worker.join();
    if (g_phase_count < kMaxPhases) {
      g_phases[g_phase_count++] = PhaseSummary{
        "CROSS_THREAD",
        "cross_thread_worker_warm_check",
        true,
        g_phase_allocs.load(std::memory_order_relaxed),
        g_phase_deallocs.load(std::memory_order_relaxed),
        g_phase_bytes.load(std::memory_order_relaxed)
      };
    }
  }

  // Non-RT Lifecycle Phase C: Destruction
  run_phase("DESTROY", "lifecycle_destroy", false, [&]() {
    morse_destroy(h);
  });

  // Aggregate RT totals
  uint64_t rt_allocs = 0;
  uint64_t rt_deallocs = 0;
  uint64_t rt_bytes = 0;
  for (size_t i = 0; i < g_phase_count; i++) {
    if (g_phases[i].is_rt) {
      rt_allocs += g_phases[i].allocs;
      rt_deallocs += g_phases[i].deallocs;
      rt_bytes += g_phases[i].bytes;
    }
  }

  const uint32_t total_ev = g_event_count.load(std::memory_order_relaxed);
  const uint32_t stored_ev = total_ev < kMaxEvents ? total_ev : static_cast<uint32_t>(kMaxEvents);
  const bool trace_overflow = total_ev > kMaxEvents;

  int exit_code = 0;
  if (fail_on_rt_alloc && rt_allocs > 0) exit_code = 2;
  else if (fail_on_rt_dealloc && rt_deallocs > 0) exit_code = 3;
  else if (fail_on_overflow && trace_overflow) exit_code = 4;

  std::printf("{\n");
  std::printf("  \"strictMode\": %s,\n", strict_mode ? "true" : "false");
  std::printf("  \"policies\": {\n");
  std::printf("    \"failOnRtAllocation\": %s,\n", fail_on_rt_alloc ? "true" : "false");
  std::printf("    \"failOnRtDeallocation\": %s,\n", fail_on_rt_dealloc ? "true" : "false");
  std::printf("    \"failOnTraceOverflow\": %s\n", fail_on_overflow ? "true" : "false");
  std::printf("  },\n");
  std::printf("  \"rtSummary\": {\n");
  std::printf("    \"allocs\": %llu,\n", static_cast<unsigned long long>(rt_allocs));
  std::printf("    \"deallocs\": %llu,\n", static_cast<unsigned long long>(rt_deallocs));
  std::printf("    \"bytes\": %llu,\n", static_cast<unsigned long long>(rt_bytes));
  std::printf("    \"traceOverflow\": %s,\n", trace_overflow ? "true" : "false");
  std::printf("    \"passed\": %s,\n", exit_code == 0 ? "true" : "false");
  std::printf("    \"exitCode\": %d\n", exit_code);
  std::printf("  },\n");
  std::printf("  \"totalEventsRecorded\": %u,\n", total_ev);
  std::printf("  \"eventsStored\": %u,\n", stored_ev);
  std::printf("  \"traceCapacity\": %u,\n", static_cast<unsigned>(kMaxEvents));
  std::printf("  \"phases\": [\n");
  bool first_rt = true;
  for (size_t i = 0; i < g_phase_count; i++) {
    const auto& p = g_phases[i];
    if (!p.is_rt) continue;
    if (!first_rt) std::printf(",\n");
    first_rt = false;
    std::printf(
      "    {\"category\":\"%s\",\"name\":\"%s\",\"allocs\":%llu,\"deallocs\":%llu,\"bytes\":%llu}",
      p.category,
      p.name,
      static_cast<unsigned long long>(p.allocs),
      static_cast<unsigned long long>(p.deallocs),
      static_cast<unsigned long long>(p.bytes)
    );
  }
  std::printf("\n  ],\n");
  std::printf("  \"lifecyclePhases\": [\n");
  bool first_lc = true;
  for (size_t i = 0; i < g_phase_count; i++) {
    const auto& p = g_phases[i];
    if (p.is_rt) continue;
    if (!first_lc) std::printf(",\n");
    first_lc = false;
    std::printf(
      "    {\"category\":\"%s\",\"name\":\"%s\",\"allocs\":%llu,\"deallocs\":%llu,\"bytes\":%llu}",
      p.category,
      p.name,
      static_cast<unsigned long long>(p.allocs),
      static_cast<unsigned long long>(p.deallocs),
      static_cast<unsigned long long>(p.bytes)
    );
  }
  std::printf("\n  ],\n");
  std::printf("  \"events\": [\n");
  bool first = true;
  for (uint32_t i = 0; i < stored_ev; i++) {
    const auto& ev = g_events[i];
    if ((ev.kind == EV_FREE || ev.kind == EV_DELETE) && i > 64) continue;
    if (!first) std::printf(",\n");
    first = false;
    std::printf(
      "    {\"kind\":\"%s\",\"phase\":\"%s\",\"thread\":%u,\"blockIdx\":%d,\"approxSample\":%llu,"
      "\"step\":%d,\"cycle\":%d,\"bank\":%u,\"bytes\":%llu,\"frames\":[",
      kind_name(ev.kind),
      ev.phase,
      static_cast<unsigned>(ev.thread_idx),
      ev.block_idx,
      static_cast<unsigned long long>(ev.approx_sample),
      ev.step,
      ev.cycle,
      static_cast<unsigned>(ev.bank),
      static_cast<unsigned long long>(ev.bytes)
    );
    for (uint8_t f = 0; f < ev.nframes; f++) {
      Dl_info info{};
      if (dladdr(ev.frames[f], &info) && info.dli_sname) {
        int status = 0;
        char* dem = abi::__cxa_demangle(info.dli_sname, nullptr, nullptr, &status);
        const char* sym = (status == 0 && dem) ? dem : info.dli_sname;
        uintptr_t rel = reinterpret_cast<uintptr_t>(ev.frames[f]) -
                        reinterpret_cast<uintptr_t>(info.dli_fbase);
        std::printf("\"");
        for (const char* p = sym; *p; ++p) {
          if (*p == '"' || *p == '\\') std::printf("\\");
          std::printf("%c", *p);
        }
        std::printf(" (+0x%lx)\"%s", static_cast<unsigned long>(rel), (f + 1 < ev.nframes) ? "," : "");
        if (dem) std::free(dem);
      } else if (info.dli_fbase) {
        uintptr_t rel = reinterpret_cast<uintptr_t>(ev.frames[f]) -
                        reinterpret_cast<uintptr_t>(info.dli_fbase);
        std::printf("\"<local>+0x%lx\"%s", static_cast<unsigned long>(rel), (f + 1 < ev.nframes) ? "," : "");
      } else {
        std::printf("\"%p\"%s", ev.frames[f], (f + 1 < ev.nframes) ? "," : "");
      }
    }
    std::printf("]}");
  }
  std::printf("\n  ]\n");
  std::printf("}\n");

  return exit_code;
}
