#ifndef MORSE_ATOMIC_SNAPSHOT_H
#define MORSE_ATOMIC_SNAPSHOT_H

#include "MorseFactoryPresets.h"
#include "MorseParameterIds.h"

#include <atomic>
#include <cstdint>
#include <cstring>

namespace morse_plugin {

/**
 * Complete POD snapshot of plugin state transferred lock-free from the
 * UI/host thread to the audio thread via a 3-slot triple buffer.
 * Zero mutexes, zero heap allocations, wait-free audio consumption.
 */
struct MorseControlSnapshot {
  uint64_t generation = 0;
  double plainParams[kNumPluginParameters] = {};
  uint8_t monoToStereo = 0;
  uint8_t hasPatternUpdate = 0;
  uint8_t snapSmoothersOnApply = 0;
  uint8_t resetClockOnApply = 0;
  MorseStepData bankAL[kMorseMaxSteps] = {};
  MorseStepData bankAR[kMorseMaxSteps] = {};
  MorseStepData bankBL[kMorseMaxSteps] = {};
  MorseStepData bankBR[kMorseMaxSteps] = {};
};

/**
 * Wait-free single-producer / single-consumer triple buffer.
 * Producer (UI / setState thread) writes to its private back buffer and
 * atomically exchanges it with the shared mailbox slot.
 * Consumer (audio thread) atomically checks the dirty bit and swaps its
 * private read buffer with the mailbox in O(1) with zero locks and zero allocs.
 */
template <typename T>
class TripleBuffer {
public:
  TripleBuffer() {
    // Bit 0..1 = shared index (initially 1), Bit 2 = dirty flag (0)
    shared_.store(1u, std::memory_order_relaxed);
  }

  // Producer API (non-RT thread, serialized among producers)
  T& writeBuffer() noexcept { return slots_[writeIdx_]; }

  void publish() noexcept {
    // Release ensures all writes into slots_[writeIdx_] are visible before swap
    const uint32_t nextShared = (writeIdx_ & 0x3u) | 0x4u;
    const uint32_t prev = shared_.exchange(nextShared, std::memory_order_acq_rel);
    writeIdx_ = prev & 0x3u;
  }

  // Consumer API (hard real-time audio thread)
  bool consume() noexcept {
    const uint32_t cur = shared_.load(std::memory_order_acquire);
    if ((cur & 0x4u) == 0u) {
      return false;
    }
    const uint32_t prev = shared_.exchange(readIdx_ & 0x3u, std::memory_order_acq_rel);
    readIdx_ = prev & 0x3u;
    return true;
  }

  const T& readBuffer() const noexcept { return slots_[readIdx_]; }

private:
  T slots_[3]{};
  uint32_t writeIdx_ = 0;
  uint32_t readIdx_ = 2;
  std::atomic<uint32_t> shared_{1u};
};

/**
 * Lock-free audio->UI telemetry snapshot published via a sequence lock (seqlock)
 * so the audio thread NEVER blocks or allocates while publishing metering/playhead state.
 */
struct MorsePluginTelemetry {
  int32_t stepIndex = 0;
  double stepPhase = 0.0;
  double cycleProgress = 0.0;
  int32_t playingBank = 0;
  int32_t pendingBank = -1;
  int32_t chainPosition = 0;
  int32_t cycleCount = 0;
  int32_t transportState = 0;
  double inPeakL = 0.0;
  double inPeakR = 0.0;
  double outPeakL = 0.0;
  double outPeakR = 0.0;
  double envL = 0.0;
  double envR = 0.0;
  uint8_t hostSyncActive = 0;
  uint8_t hostPlaying = 0;
};

/**
 * Strictly C++20 data-race-free audio->UI telemetry mailbox backed by a
 * wait-free TripleBuffer (zero locks, zero allocs, zero atomic_thread_fence,
 * clean under ThreadSanitizer).
 */
class AtomicTelemetryMailbox {
public:
  // Audio thread writer (wait-free, zero alloc, zero lock)
  void publish(const MorsePluginTelemetry& src) noexcept {
    buffer_.writeBuffer() = src;
    buffer_.publish();
    hasPublished_.store(true, std::memory_order_release);
  }

  // UI thread reader (wait-free, strictly data-race-free)
  bool read(MorsePluginTelemetry& out) noexcept {
    if (!hasPublished_.load(std::memory_order_acquire)) {
      return false;
    }
    buffer_.consume();
    out = buffer_.readBuffer();
    return true;
  }

private:
  TripleBuffer<MorsePluginTelemetry> buffer_{};
  std::atomic<bool> hasPublished_{false};
};

} // namespace morse_plugin

#endif /* MORSE_ATOMIC_SNAPSHOT_H */
