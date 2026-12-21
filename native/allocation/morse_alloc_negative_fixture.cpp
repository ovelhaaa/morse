#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>

/**
 * M2.0.3 — Isolated Negative Test Fixture for Allocation Regression Detection.
 *
 * Completely independent from production MORSE DSP. Uses the exact same linker
 * `--wrap=malloc/calloc/realloc/free` + `operator new/delete` hook mechanism
 * as `morse_native_alloc_trace` and executes a controlled, intentional heap
 * allocation/deallocation inside a tracked RT phase to PROVE the detector
 * actually catches regressions and exits non-zero.
 */

namespace {

constexpr uint32_t kSmallCapacity = 8;

std::atomic<bool> g_tracking{false};
std::atomic<uint64_t> g_allocs{0};
std::atomic<uint64_t> g_deallocs{0};
std::atomic<uint64_t> g_bytes{0};
std::atomic<uint32_t> g_events{0};
thread_local bool g_in_hook = false;

void on_event(bool is_alloc, size_t bytes) {
  if (!g_tracking.load(std::memory_order_relaxed) || g_in_hook) return;
  g_in_hook = true;
  if (is_alloc) {
    g_allocs.fetch_add(1, std::memory_order_relaxed);
    g_bytes.fetch_add(bytes, std::memory_order_relaxed);
  } else {
    g_deallocs.fetch_add(1, std::memory_order_relaxed);
  }
  g_events.fetch_add(1, std::memory_order_relaxed);
  g_in_hook = false;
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
  on_event(true, size);
  return p;
}
void* __wrap_calloc(size_t nmemb, size_t size) {
  void* p = __real_calloc(nmemb, size);
  on_event(true, nmemb * size);
  return p;
}
void* __wrap_realloc(void* ptr, size_t size) {
  void* p = __real_realloc(ptr, size);
  on_event(true, size);
  return p;
}
void __wrap_free(void* ptr) {
  if (ptr) on_event(false, 0);
  __real_free(ptr);
}
}  // extern "C"

void* operator new(size_t size) {
  void* p = __real_malloc(size == 0 ? 1 : size);
  if (!p) throw std::bad_alloc();
  on_event(true, size);
  return p;
}
void operator delete(void* ptr) noexcept {
  if (ptr) on_event(false, 0);
  __real_free(ptr);
}
void operator delete(void* ptr, size_t) noexcept { ::operator delete(ptr); }
#endif

int main(int argc, char** argv) {
  bool fail_on_alloc = false;
  bool fail_on_dealloc = false;
  bool fail_on_overflow = false;
  bool mode_dealloc_only = false;
  bool mode_overflow = false;

  for (int i = 1; i < argc; i++) {
    if (std::strcmp(argv[i], "--fail-on-rt-allocation") == 0) fail_on_alloc = true;
    else if (std::strcmp(argv[i], "--fail-on-rt-deallocation") == 0) fail_on_dealloc = true;
    else if (std::strcmp(argv[i], "--fail-on-trace-overflow") == 0) fail_on_overflow = true;
    else if (std::strcmp(argv[i], "--dealloc-only") == 0) mode_dealloc_only = true;
    else if (std::strcmp(argv[i], "--simulate-overflow") == 0) mode_overflow = true;
  }

  // Pre-allocate before RT phase if testing deallocation-only detection
  void* prealloc = std::malloc(128);
  volatile uint8_t sink = 0;

  g_tracking.store(true, std::memory_order_seq_cst);
  if (mode_overflow) {
    for (int i = 0; i < 12; i++) {
      void* p = std::malloc(64);
      if (p) {
        static_cast<volatile uint8_t*>(p)[0] = static_cast<uint8_t>(i);
        sink ^= static_cast<volatile uint8_t*>(p)[0];
        std::free(p);
      }
    }
  } else if (mode_dealloc_only) {
    std::free(prealloc);
    prealloc = nullptr;
  } else {
    // Intentional known RT allocation (256 B) + deallocation
    uint8_t* leak_probe = new uint8_t[256];
    leak_probe[0] = 42;
    sink ^= leak_probe[0];
    delete[] leak_probe;
  }
  g_tracking.store(false, std::memory_order_seq_cst);

  if (prealloc) std::free(prealloc);
  (void)sink;

  const uint64_t allocs = g_allocs.load(std::memory_order_relaxed);
  const uint64_t deallocs = g_deallocs.load(std::memory_order_relaxed);
  const uint64_t bytes = g_bytes.load(std::memory_order_relaxed);
  const uint32_t events = g_events.load(std::memory_order_relaxed);
  const bool overflow = events > kSmallCapacity;

  int exit_code = 0;
  if (fail_on_alloc && allocs > 0) exit_code = 2;
  else if (fail_on_dealloc && deallocs > 0) exit_code = 3;
  else if (fail_on_overflow && overflow) exit_code = 4;

  std::printf(
    "{\"fixture\":\"morse_alloc_negative_fixture\",\"allocs\":%llu,\"deallocs\":%llu,"
    "\"bytes\":%llu,\"events\":%u,\"overflow\":%s,\"exitCode\":%d}\n",
    static_cast<unsigned long long>(allocs),
    static_cast<unsigned long long>(deallocs),
    static_cast<unsigned long long>(bytes),
    events,
    overflow ? "true" : "false",
    exit_code
  );
  return exit_code;
}
