#include "morse_c_api.h"

#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <string>
#include <vector>

/**
 * E07 — Multi-Instance Memory Characterization & Logical Isolation Tool.
 *
 * Strictly distinguishes:
 *   - Cumulative requested allocation bytes
 *   - Cumulative freed bytes (exact via lock-free pointer->size open-addressing table)
 *   - Live heap bytes (current active allocations)
 *   - Peak live heap bytes
 *   - Retained memory after destroy
 *   - Incremental bytes per additional instance
 *   - Process VmRSS (from /proc/self/status on Linux)
 */

namespace {

constexpr size_t kTableCap = 131072;  // Power of two, fixed static storage (zero heap alloc!)

struct PtrEntry {
  uintptr_t ptr;
  size_t size;
};

PtrEntry g_ptr_table[kTableCap];

std::atomic<bool> g_tracking{false};
thread_local bool g_in_hook = false;

std::atomic<uint64_t> g_alloc_count{0};
std::atomic<uint64_t> g_dealloc_count{0};
std::atomic<uint64_t> g_cum_alloc_bytes{0};
std::atomic<uint64_t> g_cum_free_bytes{0};
std::atomic<int64_t> g_live_bytes{0};
std::atomic<int64_t> g_peak_live_bytes{0};
std::atomic<uint64_t> g_max_single_bytes{0};

std::atomic<uint64_t> g_delta_alloc_count{0};
std::atomic<uint64_t> g_delta_dealloc_count{0};
std::atomic<uint64_t> g_delta_alloc_bytes{0};
std::atomic<uint64_t> g_delta_free_bytes{0};
std::atomic<uint64_t> g_delta_max_single{0};

inline size_t hash_ptr(uintptr_t p) {
  p ^= p >> 33;
  p *= 0xff51afd7ed558ccdULL;
  p ^= p >> 33;
  return static_cast<size_t>(p) & (kTableCap - 1);
}

void table_insert(void* p, size_t sz) {
  if (!p) return;
  uintptr_t key = reinterpret_cast<uintptr_t>(p);
  size_t idx = hash_ptr(key);
  for (size_t step = 0; step < kTableCap; step++) {
    size_t i = (idx + step) & (kTableCap - 1);
    if (g_ptr_table[i].ptr == 0 || g_ptr_table[i].ptr == 1 || g_ptr_table[i].ptr == key) {
      g_ptr_table[i].ptr = key;
      g_ptr_table[i].size = sz;
      return;
    }
  }
}

size_t table_remove(void* p) {
  if (!p) return 0;
  uintptr_t key = reinterpret_cast<uintptr_t>(p);
  size_t idx = hash_ptr(key);
  for (size_t step = 0; step < kTableCap; step++) {
    size_t i = (idx + step) & (kTableCap - 1);
    if (g_ptr_table[i].ptr == 0) return 0;
    if (g_ptr_table[i].ptr == key) {
      size_t sz = g_ptr_table[i].size;
      g_ptr_table[i].ptr = 1;  // tombstone
      g_ptr_table[i].size = 0;
      return sz;
    }
  }
  return 0;
}

void on_alloc(void* p, size_t bytes) {
  if (!g_tracking.load(std::memory_order_relaxed) || g_in_hook) return;
  g_in_hook = true;
  table_insert(p, bytes);
  g_alloc_count.fetch_add(1, std::memory_order_relaxed);
  g_cum_alloc_bytes.fetch_add(bytes, std::memory_order_relaxed);
  int64_t live = g_live_bytes.fetch_add(static_cast<int64_t>(bytes), std::memory_order_relaxed) +
                 static_cast<int64_t>(bytes);
  int64_t peak = g_peak_live_bytes.load(std::memory_order_relaxed);
  while (live > peak && !g_peak_live_bytes.compare_exchange_weak(peak, live)) {}
  uint64_t mx = g_max_single_bytes.load(std::memory_order_relaxed);
  while (bytes > mx && !g_max_single_bytes.compare_exchange_weak(mx, bytes)) {}

  g_delta_alloc_count.fetch_add(1, std::memory_order_relaxed);
  g_delta_alloc_bytes.fetch_add(bytes, std::memory_order_relaxed);
  uint64_t dmx = g_delta_max_single.load(std::memory_order_relaxed);
  while (bytes > dmx && !g_delta_max_single.compare_exchange_weak(dmx, bytes)) {}
  g_in_hook = false;
}

void on_free(void* p) {
  if (!p || !g_tracking.load(std::memory_order_relaxed) || g_in_hook) return;
  g_in_hook = true;
  size_t sz = table_remove(p);
  g_dealloc_count.fetch_add(1, std::memory_order_relaxed);
  g_cum_free_bytes.fetch_add(sz, std::memory_order_relaxed);
  g_live_bytes.fetch_sub(static_cast<int64_t>(sz), std::memory_order_relaxed);
  g_delta_dealloc_count.fetch_add(1, std::memory_order_relaxed);
  g_delta_free_bytes.fetch_add(sz, std::memory_order_relaxed);
  g_in_hook = false;
}

void reset_delta() {
  g_delta_alloc_count.store(0, std::memory_order_relaxed);
  g_delta_dealloc_count.store(0, std::memory_order_relaxed);
  g_delta_alloc_bytes.store(0, std::memory_order_relaxed);
  g_delta_free_bytes.store(0, std::memory_order_relaxed);
  g_delta_max_single.store(0, std::memory_order_relaxed);
}

int64_t read_rss_kb() {
  bool prev = g_tracking.exchange(false, std::memory_order_seq_cst);
  int64_t rss_kb = -1;
  FILE* f = std::fopen("/proc/self/status", "r");
  if (f) {
    char line[256];
    while (std::fgets(line, sizeof(line), f)) {
      if (std::strncmp(line, "VmRSS:", 6) == 0) {
        long val = 0;
        if (std::sscanf(line + 6, "%ld", &val) == 1) {
          rss_kb = static_cast<int64_t>(val);
        }
        break;
      }
    }
    std::fclose(f);
  }
  g_tracking.store(prev, std::memory_order_seq_cst);
  return rss_kb;
}

struct StageSnapshot {
  std::string stage;
  uint64_t delta_allocs;
  uint64_t delta_deallocs;
  uint64_t delta_alloc_bytes;
  uint64_t delta_free_bytes;
  uint64_t delta_max_single;
  uint64_t total_allocs;
  uint64_t total_deallocs;
  uint64_t cum_alloc_bytes;
  uint64_t cum_free_bytes;
  int64_t live_bytes;
  int64_t peak_live_bytes;
  int64_t rss_kb;
};

StageSnapshot take_snapshot(const char* name) {
  StageSnapshot s;
  s.stage = name;
  s.delta_allocs = g_delta_alloc_count.load(std::memory_order_relaxed);
  s.delta_deallocs = g_delta_dealloc_count.load(std::memory_order_relaxed);
  s.delta_alloc_bytes = g_delta_alloc_bytes.load(std::memory_order_relaxed);
  s.delta_free_bytes = g_delta_free_bytes.load(std::memory_order_relaxed);
  s.delta_max_single = g_delta_max_single.load(std::memory_order_relaxed);
  s.total_allocs = g_alloc_count.load(std::memory_order_relaxed);
  s.total_deallocs = g_dealloc_count.load(std::memory_order_relaxed);
  s.cum_alloc_bytes = g_cum_alloc_bytes.load(std::memory_order_relaxed);
  s.cum_free_bytes = g_cum_free_bytes.load(std::memory_order_relaxed);
  s.live_bytes = g_live_bytes.load(std::memory_order_relaxed);
  s.peak_live_bytes = g_peak_live_bytes.load(std::memory_order_relaxed);
  s.rss_kb = read_rss_kb();
  reset_delta();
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
  on_alloc(p, size);
  return p;
}
void* __wrap_calloc(size_t nmemb, size_t size) {
  void* p = __real_calloc(nmemb, size);
  on_alloc(p, nmemb * size);
  return p;
}
void* __wrap_realloc(void* ptr, size_t size) {
  if (ptr) on_free(ptr);
  void* p = __real_realloc(ptr, size);
  on_alloc(p, size);
  return p;
}
void __wrap_free(void* ptr) {
  on_free(ptr);
  __real_free(ptr);
}
}  // extern "C"

void* operator new(size_t size) {
  void* p = __real_malloc(size == 0 ? 1 : size);
  if (!p) throw std::bad_alloc();
  on_alloc(p, size);
  return p;
}
void operator delete(void* ptr) noexcept {
  on_free(ptr);
  __real_free(ptr);
}
void operator delete(void* ptr, size_t) noexcept { ::operator delete(ptr); }
void* operator new[](size_t size) { return ::operator new(size); }
void operator delete[](void* ptr) noexcept { ::operator delete(ptr); }
void operator delete[](void* ptr, size_t) noexcept { ::operator delete(ptr); }
#endif

int main() {
  std::vector<StageSnapshot> stages;
  stages.reserve(32);

  const int reported_max_inst = morse_max_instances();
  const int test_inst_count = (reported_max_inst > 0) ? reported_max_inst : 64;
  const int max_block = morse_max_block_frames();
  std::vector<MorseDspHandle*> handles(static_cast<size_t>(test_inst_count), nullptr);
  std::vector<uint64_t> per_inst_allocs(static_cast<size_t>(test_inst_count), 0);
  std::vector<uint64_t> per_inst_bytes(static_cast<size_t>(test_inst_count), 0);
  std::vector<int64_t> per_inst_live_delta(static_cast<size_t>(test_inst_count), 0);

  // Stage A: Before initialization
  stages.push_back(take_snapshot("A_before_init"));

  // Enable tracking
  g_tracking.store(true, std::memory_order_seq_cst);

  // Stage B: Runtime init
  morse_runtime_init();
  stages.push_back(take_snapshot("B_after_runtime_init"));

  // Stages C..I: Create instances 1..64 (or fixed limit) while tracking incremental cost of each
  for (int i = 0; i < test_inst_count; i++) {
    int64_t live_before = g_live_bytes.load(std::memory_order_relaxed);
    reset_delta();
    handles[static_cast<size_t>(i)] = morse_create_with_block_size(48000.0, 512);
    int64_t live_after = g_live_bytes.load(std::memory_order_relaxed);
    per_inst_allocs[static_cast<size_t>(i)] = g_delta_alloc_count.load(std::memory_order_relaxed);
    per_inst_bytes[static_cast<size_t>(i)] = g_delta_alloc_bytes.load(std::memory_order_relaxed);
    per_inst_live_delta[static_cast<size_t>(i)] = live_after - live_before;

    if (i == 0) stages.push_back(take_snapshot("C_after_1_instance"));
    else if (i == 1) stages.push_back(take_snapshot("D_after_2_instances"));
    else if (i == 3) stages.push_back(take_snapshot("E_after_4_instances"));
    else if (i == 7) stages.push_back(take_snapshot("F_after_8_instances"));
    else if (i == 15) stages.push_back(take_snapshot("G_after_16_instances"));
    else if (i == 31) stages.push_back(take_snapshot("G2_after_32_instances"));
    else if (i == test_inst_count - 1) stages.push_back(take_snapshot("G3_after_64_instances"));
  }

  // Verify unbounded opaque handle creation (>16 succeeds)
  bool pool_limit_enforced = true;
  if (reported_max_inst > 0) {
    reset_delta();
    MorseDspHandle* overflow_handle = morse_create(48000.0);
    pool_limit_enforced = (overflow_handle == nullptr);
    reset_delta();
  } else {
    for (int i = 0; i < test_inst_count; i++) {
      if (handles[static_cast<size_t>(i)] == nullptr) pool_limit_enforced = false;
    }
  }

  // Stage H: Process 10 blocks of 128 frames across all live instances with distinct configs
  for (int i = 0; i < test_inst_count; i++) {
    MorseDspHandle* h = handles[static_cast<size_t>(i)];
    morse_set_parameter(h, MORSE_PARAM_BPM, 90.0 + (i % 16) * 7.5);
    morse_set_parameter(h, MORSE_PARAM_LENGTH, 4 + (i % 13));
    morse_set_parameter(h, MORSE_PARAM_GATE, 0.4 + (i % 5) * 0.1);
    morse_set_step(h, 0, 0, 0, 1, 0, 1.0, 1, -1.0);
    morse_set_step(h, 0, 0, 1, (i % 2), 0, 0.7, 1, -1.0);
    morse_play(h);
    morse_snap_smoothers(h);
    float* il = morse_get_in_l_buffer(h);
    float* ir = morse_get_in_r_buffer(h);
    for (int s = 0; s < 128; s++) {
      il[s] = 0.5f;
      ir[s] = -0.5f;
    }
  }
  for (int b = 0; b < 10; b++) {
    for (int i = 0; i < test_inst_count; i++) {
      morse_process_internal_buffers(handles[static_cast<size_t>(i)], 128);
    }
  }
  stages.push_back(take_snapshot("H_after_processing_all"));

  // Stage I: Destroy half
  for (int i = 0; i < test_inst_count / 2; i++) {
    morse_destroy(handles[static_cast<size_t>(i)]);
    handles[static_cast<size_t>(i)] = nullptr;
  }
  stages.push_back(take_snapshot("I_after_destroy_half"));

  // Stage J: Destroy remaining half
  for (int i = test_inst_count / 2; i < test_inst_count; i++) {
    morse_destroy(handles[static_cast<size_t>(i)]);
    handles[static_cast<size_t>(i)] = nullptr;
  }
  stages.push_back(take_snapshot("J_after_destroy_all"));

  // Stage K: Recreate all instances
  for (int i = 0; i < test_inst_count; i++) {
    handles[static_cast<size_t>(i)] = morse_create_with_block_size(48000.0, 512);
  }
  stages.push_back(take_snapshot("K_after_recreate_all"));

  for (int i = 0; i < test_inst_count; i++) {
    morse_destroy(handles[static_cast<size_t>(i)]);
    handles[static_cast<size_t>(i)] = nullptr;
  }
  stages.push_back(take_snapshot("L_after_destroy_recreated"));

  // 100 create/process/destroy cycles to verify absence of unbounded memory growth
  int64_t live_before_100 = g_live_bytes.load(std::memory_order_relaxed);
  int64_t live_after_10 = 0;
  int64_t live_after_50 = 0;
  int64_t live_after_100 = 0;
  reset_delta();
  for (int c = 0; c < 100; c++) {
    MorseDspHandle* h = morse_create(48000.0);
    morse_set_step(h, 0, 0, 0, 1, 0, 1.0, 1, -1.0);
    morse_play(h);
    morse_snap_smoothers(h);
    float* il = morse_get_in_l_buffer(h);
    float* ir = morse_get_in_r_buffer(h);
    for (int s = 0; s < 128; s++) {
      il[s] = 1.0f;
      ir[s] = 1.0f;
    }
    morse_process_internal_buffers(h, 128);
    morse_destroy(h);
    if (c == 9) live_after_10 = g_live_bytes.load(std::memory_order_relaxed);
    if (c == 49) live_after_50 = g_live_bytes.load(std::memory_order_relaxed);
    if (c == 99) live_after_100 = g_live_bytes.load(std::memory_order_relaxed);
  }
  stages.push_back(take_snapshot("M_after_100_create_destroy_cycles"));

  // Logical Isolation Test (distinct BPM, pattern, transport, reset, bypass, interleaved processing)
  g_tracking.store(false, std::memory_order_seq_cst);
  bool isolation_pass = true;
  {
    MorseDspHandle* a = morse_create(48000.0);
    MorseDspHandle* b = morse_create(48000.0);
    morse_set_parameter(a, MORSE_PARAM_BPM, 120.0);
    morse_set_parameter(a, MORSE_PARAM_LENGTH, 4);
    morse_set_parameter(a, MORSE_PARAM_GATE, 1.0);
    morse_set_parameter(a, MORSE_PARAM_DEPTH, 1.0);
    morse_set_parameter(a, MORSE_PARAM_MIX, 1.0);
    morse_set_step(a, 0, 0, 0, 1, 0, 1.0, 1, -1.0);  // step 0 ON, 1..3 OFF

    morse_set_parameter(b, MORSE_PARAM_BPM, 180.0);
    morse_set_parameter(b, MORSE_PARAM_LENGTH, 4);
    morse_set_parameter(b, MORSE_PARAM_GATE, 1.0);
    morse_set_parameter(b, MORSE_PARAM_DEPTH, 1.0);
    morse_set_parameter(b, MORSE_PARAM_MIX, 1.0);
    morse_set_step(b, 0, 0, 1, 1, 0, 0.5, 1, -1.0);  // step 0 OFF, step 1 = 0.5

    morse_play(a);
    morse_play(b);
    morse_snap_smoothers(a);
    morse_snap_smoothers(b);

    float in_dc[128];
    float out_a_l[128], out_a_r[128], out_b_l[128], out_b_r[128];
    for (int i = 0; i < 128; i++) in_dc[i] = 1.0f;

    // Interleaved order: A then B, then B then A, then bypass B & reset A
    for (int blk = 0; blk < 40; blk++) {
      if (blk % 2 == 0) {
        morse_process_block(a, in_dc, in_dc, out_a_l, out_a_r, 128);
        morse_process_block(b, in_dc, in_dc, out_b_l, out_b_r, 128);
      } else {
        morse_process_block(b, in_dc, in_dc, out_b_l, out_b_r, 128);
        morse_process_block(a, in_dc, in_dc, out_a_l, out_a_r, 128);
      }
    }
    // At 40*128 = 5120 samples: A (6000 smp/step) is still in step 0 (out ~ 1.0),
    // B (4000 smp/step) is in step 1 (out ~ 0.5).
    if (morse_get_current_step(a) != 0 || morse_get_current_step(b) != 1) isolation_pass = false;
    if (std::fabs(out_a_l[127] - 1.0f) > 0.05f || std::fabs(out_b_l[127] - 0.5f) > 0.05f) {
      isolation_pass = false;
    }

    // Resetting B and bypassing A must not affect the other's step/transport
    morse_reset(b);
    morse_set_parameter(a, MORSE_PARAM_BYPASS, 1.0);
    morse_snap_smoothers(a);
    if (morse_get_current_step(b) != 0 || morse_get_current_step(a) != 0) isolation_pass = false;
    morse_pause(b);
    if (morse_get_transport_state(a) != 1 || morse_get_transport_state(b) != 2) isolation_pass = false;

    morse_destroy(a);
    morse_destroy(b);
  }

  // E07: Configurable internal buffer block-size comparison (128, 256, 512, 1024, 4096 frames)
  struct BlockSizeRow {
    int frames;
    int theoretical_io_bytes;
    uint64_t allocs;
    uint64_t alloc_bytes;
    int64_t live_delta_bytes;
    int64_t live_retained_after_destroy;
  };
  const int test_sizes[5] = {128, 256, 512, 1024, 4096};
  std::vector<BlockSizeRow> block_size_rows;
  block_size_rows.reserve(5);
  g_tracking.store(true, std::memory_order_seq_cst);
  for (int sz : test_sizes) {
    int64_t live_before = g_live_bytes.load(std::memory_order_relaxed);
    reset_delta();
    MorseDspHandle* h = morse_create_with_block_size(48000.0, sz);
    int64_t live_after_create = g_live_bytes.load(std::memory_order_relaxed);
    uint64_t allocs = g_delta_alloc_count.load(std::memory_order_relaxed);
    uint64_t alloc_bytes = g_delta_alloc_bytes.load(std::memory_order_relaxed);
    morse_destroy(h);
    int64_t live_after_destroy = g_live_bytes.load(std::memory_order_relaxed);
    block_size_rows.push_back(BlockSizeRow{
      sz,
      4 * sz * 4,
      allocs,
      alloc_bytes,
      live_after_create - live_before,
      live_after_destroy - live_before
    });
  }
  g_tracking.store(false, std::memory_order_seq_cst);

  // Output structured JSON
  std::printf("{\n");
  std::printf("  \"maxInstances\": %d,\n", reported_max_inst);
  std::printf("  \"testedInstances\": %d,\n", test_inst_count);
  std::printf("  \"maxBlockFrames\": %d,\n", max_block);
  std::printf("  \"theoreticalIoBufferBytesPerInstance\": %d,\n", 4 * max_block * 4);
  std::printf("  \"poolLimitEnforced\": %s,\n", pool_limit_enforced ? "true" : "false");
  std::printf("  \"logicalIsolationPass\": %s,\n", isolation_pass ? "true" : "false");
  std::printf("  \"createDestroy100Cycles\": {\n");
  std::printf("    \"liveBytesBefore\": %lld,\n", static_cast<long long>(live_before_100));
  std::printf("    \"liveBytesAfter10\": %lld,\n", static_cast<long long>(live_after_10));
  std::printf("    \"liveBytesAfter50\": %lld,\n", static_cast<long long>(live_after_50));
  std::printf("    \"liveBytesAfter100\": %lld,\n", static_cast<long long>(live_after_100));
  std::printf("    \"unboundedGrowthDetected\": %s\n", (live_after_100 > live_after_10 + 4096) ? "true" : "false");
  std::printf("  },\n");
  std::printf("  \"blockSizeComparison\": [\n");
  for (size_t i = 0; i < block_size_rows.size(); i++) {
    const auto& r = block_size_rows[i];
    std::printf(
      "    {\"blockFrames\":%d,\"theoreticalIoBytes\":%d,\"allocs\":%llu,\"allocBytes\":%llu,\"liveDeltaBytes\":%lld,\"retainedAfterDestroyBytes\":%lld}%s\n",
      r.frames,
      r.theoretical_io_bytes,
      static_cast<unsigned long long>(r.allocs),
      static_cast<unsigned long long>(r.alloc_bytes),
      static_cast<long long>(r.live_delta_bytes),
      static_cast<long long>(r.live_retained_after_destroy),
      (i + 1 < block_size_rows.size()) ? "," : ""
    );
  }
  std::printf("  ],\n");
  std::printf("  \"perInstanceCreation\": [\n");
  for (int i = 0; i < test_inst_count; i++) {
    std::printf(
      "    {\"instance\":%d,\"allocs\":%llu,\"allocBytes\":%llu,\"liveDeltaBytes\":%lld}%s\n",
      i + 1,
      static_cast<unsigned long long>(per_inst_allocs[static_cast<size_t>(i)]),
      static_cast<unsigned long long>(per_inst_bytes[static_cast<size_t>(i)]),
      static_cast<long long>(per_inst_live_delta[static_cast<size_t>(i)]),
      (i + 1 < test_inst_count) ? "," : ""
    );
  }
  std::printf("  ],\n");
  std::printf("  \"stages\": [\n");
  for (size_t i = 0; i < stages.size(); i++) {
    const auto& s = stages[i];
    std::printf(
      "    {\"stage\":\"%s\",\"deltaAllocs\":%llu,\"deltaDeallocs\":%llu,"
      "\"deltaAllocBytes\":%llu,\"deltaFreeBytes\":%llu,\"deltaMaxSingle\":%llu,"
      "\"totalAllocs\":%llu,\"totalDeallocs\":%llu,\"cumAllocBytes\":%llu,\"cumFreeBytes\":%llu,"
      "\"liveBytes\":%lld,\"peakLiveBytes\":%lld,\"rssKb\":%lld}%s\n",
      s.stage.c_str(),
      static_cast<unsigned long long>(s.delta_allocs),
      static_cast<unsigned long long>(s.delta_deallocs),
      static_cast<unsigned long long>(s.delta_alloc_bytes),
      static_cast<unsigned long long>(s.delta_free_bytes),
      static_cast<unsigned long long>(s.delta_max_single),
      static_cast<unsigned long long>(s.total_allocs),
      static_cast<unsigned long long>(s.total_deallocs),
      static_cast<unsigned long long>(s.cum_alloc_bytes),
      static_cast<unsigned long long>(s.cum_free_bytes),
      static_cast<long long>(s.live_bytes),
      static_cast<long long>(s.peak_live_bytes),
      static_cast<long long>(s.rss_kb),
      (i + 1 < stages.size()) ? "," : ""
    );
  }
  std::printf("  ]\n");
  std::printf("}\n");

  return (pool_limit_enforced && isolation_pass) ? 0 : 1;
}
