#ifndef MORSE_AUTOMATION_H
#define MORSE_AUTOMATION_H

#include "MorseParameterIds.h"

#include <cstdint>

namespace morse_plugin {

struct MorseParamEvent {
  int32_t sampleOffset = 0;
  uint32_t paramId = 0;
  double value = 0.0;
  uint8_t isPlain = 0; /* 0 = normalized [0..1], 1 = plain physical value */
  uint32_t sequence = 0;
};

/**
 * Fixed-capacity, zero-allocation sample-accurate parameter automation queue
 * for a single audio process block. Supports sub-block splitting at exact sample
 * offsets, simultaneous events on the same frame, and repeated updates on the
 * same parameter within one block.
 */
class SampleAccurateAutomationQueue {
public:
  static constexpr int32_t kMaxBlockEvents = 256;

  void clear() noexcept {
    count_ = 0;
    nextSeq_ = 0;
    overflowCount_ = 0;
  }

  bool pushNormalized(int32_t sampleOffset, uint32_t paramId, double normalized, int32_t blockFrames) noexcept {
    return pushInternal(sampleOffset, paramId, normalized, 0, blockFrames);
  }

  bool pushPlain(int32_t sampleOffset, uint32_t paramId, double plain, int32_t blockFrames) noexcept {
    return pushInternal(sampleOffset, paramId, plain, 1, blockFrames);
  }

  void sortBySampleOffset() noexcept {
    // Stable in-place insertion sort: O(N) on already-ordered host queues, zero allocs
    for (int32_t i = 1; i < count_; ++i) {
      const MorseParamEvent key = events_[i];
      int32_t j = i - 1;
      while (j >= 0 &&
             (events_[j].sampleOffset > key.sampleOffset ||
              (events_[j].sampleOffset == key.sampleOffset && events_[j].sequence > key.sequence))) {
        events_[j + 1] = events_[j];
        --j;
      }
      events_[j + 1] = key;
    }
  }

  int32_t count() const noexcept { return count_; }
  uint32_t overflowCount() const noexcept { return overflowCount_; }
  const MorseParamEvent& at(int32_t idx) const noexcept { return events_[idx]; }

private:
  bool pushInternal(
      int32_t sampleOffset,
      uint32_t paramId,
      double value,
      uint8_t isPlain,
      int32_t blockFrames) noexcept {
    if (paramIdToIndex(paramId) < 0) return false;
    if (count_ >= kMaxBlockEvents) {
      overflowCount_ += 1;
      return false;
    }
    int32_t clampedOffset = sampleOffset;
    if (clampedOffset < 0) clampedOffset = 0;
    if (blockFrames > 0 && clampedOffset >= blockFrames) {
      clampedOffset = blockFrames - 1;
    }
    MorseParamEvent& ev = events_[count_++];
    ev.sampleOffset = clampedOffset;
    ev.paramId = paramId;
    ev.value = value;
    ev.isPlain = isPlain;
    ev.sequence = nextSeq_++;
    return true;
  }

  MorseParamEvent events_[kMaxBlockEvents]{};
  int32_t count_ = 0;
  uint32_t nextSeq_ = 0;
  uint32_t overflowCount_ = 0;
};

} // namespace morse_plugin

#endif /* MORSE_AUTOMATION_H */
