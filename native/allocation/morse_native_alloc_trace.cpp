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
 * E08 — Detailed Allocation & Deallocation Tracer with Call Stacks & Cross-Thread Warmup Audit.
 *
 * Uses strictly pre-allocated static ring buffers and re-entrancy guards so the hook
 * itself NEVER performs heap allocations. Records:
 *   - event kind (malloc / calloc / realloc / new / free / delete)
 *   - phase name, block index, approx sample index, step, cycle, bank
 *   - bytes, thread index (0=main, 1=worker)
 *   - raw return addresses via backtrace() (symbolized afterwards by Node via addr2line/nm)
 *
 * Modes:
 *   --strict  : fast count-only mode (no backtrace capture)
 *   (default) : full diagnostic trace with call stacks, state transitions, and cross-thread test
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
std::atomic<bool> g_tracking{false};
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

  bool is_alloc = (kind != EV_FREE && kind != EV_DELETE);
  if (is_alloc) {
    g_phase_allocs.fetch_add(1, std::memory_order_relaxed);
    g_phase_bytes.fetch_add(bytes, std::memory_order_relaxed);
  } else {
    g_phase_deallocs.fetch_add(1, std::memory_order_relaxed);
  }

  uint32_t idx = g_event_count.fetch_add(1, std::memory_order_relaxed);
  if (idx < kMaxEvents) {
    AllocEvent& ev = g_events[idx];
    ev.kind = static_cast<uint8_t>(kind);
    ev.thread_idx = g_thread_idx;
    ev.bank = g_ctx.bank;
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
  const char* category;  // COLD, WARM, TRANSITION, LONG_RUN, CROSS_THREAD
  const char* name;
  uint64_t allocs;
  uint64_t deallocs;
  uint64_t bytes;
};

constexpr size_t kMaxPhases = 64;
PhaseSummary g_phases[kMaxPhases];
size_t g_phase_count = 0;

template <typename Fn>
void run_phase(const char* category, const char* name, Fn&& fn) {
  g_ctx.phase = name;
  g_ctx.block_idx = -1;
  g_ctx.approx_sample = 0;
  g_ctx.step = -1;
  g_ctx.cycle = -1;
  g_ctx.bank = 0;
  g_phase_allocs.store(0, std::memory_order_relaxed);
  g_phase_deallocs.store(0, std::memory_order_relaxed);
  g_phase_bytes.store(0, std::memory_order_relaxed);

  g_tracking.store(true, std::memory_order_seq_cst);
  fn();
  g_tracking.store(false, std::memory_order_seq_cst);

  if (g_phase_count < kMaxPhases) {
    g_phases[g_phase_count++] = PhaseSummary{
      category,
      name,
      g_phase_allocs.load(std::memory_order_relaxed),
      g_phase_deallocs.load(std::memory_order_relaxed),
      g_phase_bytes.load(std::memory_order_relaxed),
    };
  }
}

void update_ctx_from_handle(MorseDspHandle* h, int32_t blk, uint64_t sample) {
  // Pause tracking while querying DSP state so state getters don't pollute trace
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
  for (int i = 1; i < argc; i++) {
    if (std::strcmp(argv[i], "--strict") == 0) strict_mode = true;
  }
  g_capture_stacks.store(!strict_mode, std::memory_order_relaxed);
  g_thread_idx = 0;

  // Warm up glibc backtrace() lazy libgcc_s loading BEFORE tracking starts!
  if (!strict_mode) {
    void* dummy[4];
    (void)backtrace(dummy, 4);
  }

  // Init runtime & instance (untracked setup)
  morse_runtime_init();
  MorseDspHandle* h = morse_create(48000.0);
  if (!h) return 1;

  morse_set_parameter(h, MORSE_PARAM_BPM, 128.0);
  morse_set_parameter(h, MORSE_PARAM_DIVISION, 4);  // 1/16 (90,000 frames/cycle at len=16)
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

  float* il = morse_get_in_l_buffer(h);
  float* ir = morse_get_in_r_buffer(h);
  for (int i = 0; i < 128; i++) {
    il[i] = 0.5f;
    ir[i] = -0.5f;
  }

  // 1. COLD: First block 128
  run_phase("COLD", "cold_first_block_128", [&]() {
    update_ctx_from_handle(h, 0, 0);
    morse_process_internal_buffers(h, 128);
  });

  // 2. COLD -> CYCLE BOUNDARY: 1000 blocks (crosses block 703 = 90,000 samples first cycle wrap!)
  run_phase("COLD", "cold_1000_blocks_crossing_cycle_boundary", [&]() {
    for (int b = 1; b <= 1000; b++) {
      update_ctx_from_handle(h, b, static_cast<uint64_t>(b) * 128ULL);
      morse_process_internal_buffers(h, 128);
    }
  });

  // 3. WARM: Second 1000 blocks
  run_phase("WARM", "warm_1000_blocks_steady", [&]() {
    for (int b = 0; b < 1000; b++) {
      update_ctx_from_handle(h, b, static_cast<uint64_t>(b) * 128ULL);
      morse_process_internal_buffers(h, 128);
    }
  });

  // 4. TRANSITION: First change of each ChainMode + crossing 100+ cycle boundaries at len=2 (fast cycles)
  run_phase("TRANSITION", "transition_all_chain_modes_and_100_boundaries", [&]() {
    morse_set_parameter(h, MORSE_PARAM_LENGTH, 2);  // 11,250 frames/cycle at 128 BPM
    for (int cm = 0; cm < 6; cm++) {
      morse_set_parameter(h, MORSE_PARAM_CHAIN_MODE, cm);
      // 20 cycles per chain mode (~120 boundaries total!)
      for (int b = 0; b < 1760; b++) {
        if ((b & 63) == 0) update_ctx_from_handle(h, cm * 2000 + b, static_cast<uint64_t>(b) * 128ULL);
        morse_process_internal_buffers(h, 128);
      }
    }
    morse_set_parameter(h, MORSE_PARAM_LENGTH, 16);
  });

  // 5. TRANSITION: First use of every EnvelopeShape (linear, smooth, exp, optical)
  run_phase("TRANSITION", "transition_all_envelope_shapes", [&]() {
    for (int sh = 0; sh < 4; sh++) {
      morse_set_parameter(h, MORSE_PARAM_SHAPE, sh);
      for (int b = 0; b < 20; b++) {
        update_ctx_from_handle(h, sh * 20 + b, static_cast<uint64_t>(b) * 128ULL);
        morse_process_internal_buffers(h, 128);
      }
    }
  });

  // 6. TRANSITION: First use of every StereoMode (linked, offset, inverse, independent)
  run_phase("TRANSITION", "transition_all_stereo_modes", [&]() {
    for (int sm = 0; sm < 4; sm++) {
      morse_set_parameter(h, MORSE_PARAM_STEREO_MODE, sm);
      morse_set_parameter(h, MORSE_PARAM_STEREO_OFFSET, 3);
      for (int b = 0; b < 20; b++) {
        update_ctx_from_handle(h, sm * 20 + b, static_cast<uint64_t>(b) * 128ULL);
        morse_process_internal_buffers(h, 128);
      }
    }
  });

  // 7. TRANSITION: Reset & Restart
  run_phase("TRANSITION", "transition_reset_and_restart", [&]() {
    for (int i = 0; i < 20; i++) {
      g_ctx.block_idx = i;
      morse_restart(h);
      morse_reset(h);
    }
  });

  // 8. TRANSITION: Telemetry fill (100 calls)
  run_phase("TRANSITION", "transition_telemetry_fill_100", [&]() {
    for (int i = 0; i < 100; i++) {
      g_ctx.block_idx = i;
      morse_fill_telemetry(h);
    }
  });

  // 9. LONG_RUN: 5000 blocks (~13.3 seconds, crossing >7 full cycles)
  run_phase("LONG_RUN", "long_run_5000_blocks", [&]() {
    for (int b = 0; b < 5000; b++) {
      if ((b & 255) == 0) update_ctx_from_handle(h, b, static_cast<uint64_t>(b) * 128ULL);
      morse_process_internal_buffers(h, 128);
    }
  });

  // 10. CROSS_THREAD (sequential handoff: initialized & warmed on Thread 0, processed sequentially on Thread 1)
  // Tests whether thread_local pools/caches warmed on Thread 0 protect Thread 1!
  // Tracking is enabled strictly INSIDE the worker thread so std::thread's own main-thread
  // control-block allocation is excluded and only audio-thread DSP allocations are measured.
  {
    g_ctx.phase = "cross_thread_sequential_audio_thread";
    g_phase_allocs.store(0, std::memory_order_relaxed);
    g_phase_deallocs.store(0, std::memory_order_relaxed);
    g_phase_bytes.store(0, std::memory_order_relaxed);
    std::thread worker([&]() {
      g_thread_idx = 1;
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
        g_phase_allocs.load(std::memory_order_relaxed),
        g_phase_deallocs.load(std::memory_order_relaxed),
        g_phase_bytes.load(std::memory_order_relaxed)
      };
    }
  }

  // 11. CROSS_THREAD WARM (second 1000 blocks on a new audio thread after 10-block warm-up)
  {
    g_ctx.phase = "cross_thread_worker_warm_check";
    g_phase_allocs.store(0, std::memory_order_relaxed);
    g_phase_deallocs.store(0, std::memory_order_relaxed);
    g_phase_bytes.store(0, std::memory_order_relaxed);
    std::thread worker([&]() {
      g_thread_idx = 1;
      for (int b = 0; b < 10; b++) morse_process_internal_buffers(h, 128);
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
        g_phase_allocs.load(std::memory_order_relaxed),
        g_phase_deallocs.load(std::memory_order_relaxed),
        g_phase_bytes.load(std::memory_order_relaxed)
      };
    }
  }

  morse_destroy(h);

  // Emit structured JSON
  const uint32_t total_ev = g_event_count.load(std::memory_order_relaxed);
  const uint32_t stored_ev = total_ev < kMaxEvents ? total_ev : static_cast<uint32_t>(kMaxEvents);

  std::printf("{\n");
  std::printf("  \"strictMode\": %s,\n", strict_mode ? "true" : "false");
  std::printf("  \"totalEventsRecorded\": %u,\n", total_ev);
  std::printf("  \"eventsStored\": %u,\n", stored_ev);
  std::printf("  \"phases\": [\n");
  for (size_t i = 0; i < g_phase_count; i++) {
    const auto& p = g_phases[i];
    std::printf(
      "    {\"category\":\"%s\",\"name\":\"%s\",\"allocs\":%llu,\"deallocs\":%llu,\"bytes\":%llu}%s\n",
      p.category,
      p.name,
      static_cast<unsigned long long>(p.allocs),
      static_cast<unsigned long long>(p.deallocs),
      static_cast<unsigned long long>(p.bytes),
      (i + 1 < g_phase_count) ? "," : ""
    );
  }
  std::printf("  ],\n");
  std::printf("  \"events\": [\n");
  bool first = true;
  for (uint32_t i = 0; i < stored_ev; i++) {
    const auto& ev = g_events[i];
    // Print all allocations and up to first 64 deallocations to keep JSON clean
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
        // Escape any quotes/backslashes in symbol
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

  return 0;
}
