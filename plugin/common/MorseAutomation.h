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
 * for a single audio process block (M2.5 hardened).
 *
 * Guarantees under dense automation (256, 512, 1024, 4096+ events/block):
 *  1. ZERO heap allocations (fixed inline arrays).
 *  2. Immediate same-(sampleOffset, paramId) coalescing so redundant points on
 *     the same frame never waste queue capacity.
 *  3. Critical discrete/structural events (Bypass, FactoryPreset, Sync,
 *     Division, Steps, Swing, Chain, Pattern, Quantize) have priority over
 *     intermediate continuous ramp points when the fixed queue reaches capacity.
 *  4. Deterministic per-parameter final-value latch (`latestByParam_[19]`):
 *     even under extreme overflow, EVERY parameter pushed during the block is
 *     guaranteed to reach its exact final (highest sampleOffset, latest sequence)
 *     value before the end of the block.
 *  5. Diagnostic counters (`totalPushedCount`, `coalescedCount`, `overflowCount`)
 *     for deterministic audit & testing.
 */
class SampleAccurateAutomationQueue {
public:
  static constexpr int32_t kMaxBlockEvents = 256;

  static constexpr bool isCriticalParam(uint32_t paramId) noexcept {
    switch (paramId) {
      case kParamBypass:
      case kParamSync:
      case kParamDivision:
      case kParamSteps:
      case kParamSwing:
      case kParamPattern:
      case kParamChain:
      case kParamQuantize:
      case kParamFactoryPreset:
        return true;
      default:
        return false;
    }
  }

  void clear() noexcept {
    count_ = 0;
    nextSeq_ = 0;
    totalPushedCount_ = 0;
    coalescedCount_ = 0;
    overflowCount_ = 0;
    finalized_ = false;
    for (int32_t i = 0; i < kNumPluginParameters; ++i) {
      hasLatestByParam_[i] = 0;
      hasFallbackFinal_[i] = 0;
      latestByParam_[i] = MorseParamEvent{};
    }
  }

  bool pushNormalized(int32_t sampleOffset, uint32_t paramId, double normalized, int32_t blockFrames) noexcept {
    return pushInternal(sampleOffset, paramId, normalized, 0, blockFrames);
  }

  bool pushPlain(int32_t sampleOffset, uint32_t paramId, double plain, int32_t blockFrames) noexcept {
    return pushInternal(sampleOffset, paramId, plain, 1, blockFrames);
  }

  /**
   * Ensures every parameter's exact final event is represented (either inside
   * `events_[]` or in the fallback latch) and stably sorts `events_[]` by
   * `(sampleOffset, sequence)` in-place with zero allocations.
   */
  void sortBySampleOffset() noexcept {
    ensureFinalValuesRepresented();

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
    finalized_ = true;
  }

  int32_t count() const noexcept { return count_; }
  uint32_t totalPushedCount() const noexcept { return totalPushedCount_; }
  uint32_t coalescedCount() const noexcept { return coalescedCount_; }
  uint32_t overflowCount() const noexcept { return overflowCount_; }
  const MorseParamEvent& at(int32_t idx) const noexcept { return events_[idx]; }

  bool hasFallbackFinal(int32_t paramIdx) const noexcept {
    return (paramIdx >= 0 && paramIdx < kNumPluginParameters) && (hasFallbackFinal_[paramIdx] != 0);
  }

  const MorseParamEvent& fallbackFinal(int32_t paramIdx) const noexcept {
    return latestByParam_[paramIdx];
  }

  bool hasLatestForParam(int32_t paramIdx) const noexcept {
    return (paramIdx >= 0 && paramIdx < kNumPluginParameters) && (hasLatestByParam_[paramIdx] != 0);
  }

  const MorseParamEvent& latestForParam(int32_t paramIdx) const noexcept {
    return latestByParam_[paramIdx];
  }

private:
  static bool isLaterOrEqual(const MorseParamEvent& a, const MorseParamEvent& b) noexcept {
    return (a.sampleOffset > b.sampleOffset) ||
           (a.sampleOffset == b.sampleOffset && a.sequence >= b.sequence);
  }

  bool pushInternal(
      int32_t sampleOffset,
      uint32_t paramId,
      double value,
      uint8_t isPlain,
      int32_t blockFrames) noexcept {
    const int32_t pIdx = paramIdToIndex(paramId);
    if (pIdx < 0) return false;

    int32_t clampedOffset = sampleOffset;
    if (clampedOffset < 0) clampedOffset = 0;
    if (blockFrames > 0 && clampedOffset >= blockFrames) {
      clampedOffset = blockFrames - 1;
    } else if (blockFrames <= 0) {
      clampedOffset = 0;
    }

    MorseParamEvent incoming{};
    incoming.sampleOffset = clampedOffset;
    incoming.paramId = paramId;
    incoming.value = value;
    incoming.isPlain = isPlain;
    incoming.sequence = nextSeq_++;
    totalPushedCount_ += 1;
    finalized_ = false;

    // Always update per-parameter final value latch (guarantees exact final state)
    if (!hasLatestByParam_[pIdx] || isLaterOrEqual(incoming, latestByParam_[pIdx])) {
      latestByParam_[pIdx] = incoming;
      hasLatestByParam_[pIdx] = 1;
    }

    // 1. Coalesce exact same (sampleOffset, paramId) in-place (zero slot waste)
    for (int32_t i = count_ - 1; i >= 0; --i) {
      if (events_[i].paramId == paramId && events_[i].sampleOffset == clampedOffset) {
        events_[i] = incoming;
        coalescedCount_ += 1;
        return true;
      }
    }

    // 2. Fast path: queue has spare capacity
    if (count_ < kMaxBlockEvents) {
      events_[count_++] = incoming;
      return true;
    }

    // 3. Deterministic overflow policy (zero allocations)
    overflowCount_ += 1;

    uint16_t perParamCount[kNumPluginParameters]{};
    int32_t minOffsetIdx[kNumPluginParameters];
    int32_t maxOffsetIdx[kNumPluginParameters];
    for (int32_t i = 0; i < kNumPluginParameters; ++i) {
      minOffsetIdx[i] = -1;
      maxOffsetIdx[i] = -1;
    }

    for (int32_t i = 0; i < count_; ++i) {
      const int32_t idx = paramIdToIndex(events_[i].paramId);
      if (idx < 0) continue;
      perParamCount[idx] += 1;
      if (minOffsetIdx[idx] < 0 ||
          events_[i].sampleOffset < events_[minOffsetIdx[idx]].sampleOffset) {
        minOffsetIdx[idx] = i;
      }
      if (maxOffsetIdx[idx] < 0 || isLaterOrEqual(events_[i], events_[maxOffsetIdx[idx]])) {
        maxOffsetIdx[idx] = i;
      }
    }

    const bool incomingCritical = isCriticalParam(paramId);
    int32_t victim = -1;

    if (incomingCritical) {
      // Priority 1: evict an intermediate non-critical continuous ramp point
      for (int32_t i = count_ - 1; i >= 0; --i) {
        if (isCriticalParam(events_[i].paramId)) continue;
        const int32_t idx = paramIdToIndex(events_[i].paramId);
        if (idx >= 0 && perParamCount[idx] > 2 &&
            i != minOffsetIdx[idx] && i != maxOffsetIdx[idx]) {
          victim = i;
          break;
        }
      }
      // Priority 2: evict any non-latest non-critical event with >1 entries
      if (victim < 0) {
        for (int32_t i = count_ - 1; i >= 0; --i) {
          if (isCriticalParam(events_[i].paramId)) continue;
          const int32_t idx = paramIdToIndex(events_[i].paramId);
          if (idx >= 0 && perParamCount[idx] > 1 && i != maxOffsetIdx[idx]) {
            victim = i;
            break;
          }
        }
      }
      // Priority 3: evict an earlier intermediate event of the same critical param
      if (victim < 0 && perParamCount[pIdx] > 1) {
        for (int32_t i = count_ - 1; i >= 0; --i) {
          if (events_[i].paramId == paramId && i != maxOffsetIdx[pIdx]) {
            victim = i;
            break;
          }
        }
      }
      // Priority 4: evict any non-critical event (its final value stays latched in latestByParam_)
      if (victim < 0) {
        for (int32_t i = count_ - 1; i >= 0; --i) {
          if (!isCriticalParam(events_[i].paramId)) {
            victim = i;
            break;
          }
        }
      }
      // Priority 5: replace the latest slot of the same critical param if incoming is newer
      if (victim < 0 && maxOffsetIdx[pIdx] >= 0 &&
          isLaterOrEqual(incoming, events_[maxOffsetIdx[pIdx]])) {
        victim = maxOffsetIdx[pIdx];
      }
    } else {
      // Non-critical continuous parameter:
      // 1) If this parameter already has >= 2 events, thin its own ramp (preserving start + latest!)
      if (perParamCount[pIdx] >= 2) {
        if (maxOffsetIdx[pIdx] >= 0 && isLaterOrEqual(incoming, events_[maxOffsetIdx[pIdx]])) {
          // Replace the previous latest point so the ramp keeps its start + newest endpoint
          if (perParamCount[pIdx] >= 3) {
            for (int32_t i = count_ - 1; i >= 0; --i) {
              if (events_[i].paramId == paramId &&
                  i != minOffsetIdx[pIdx] && i != maxOffsetIdx[pIdx]) {
                victim = i;
                break;
              }
            }
          }
          if (victim < 0) {
            victim = maxOffsetIdx[pIdx];
          }
        } else {
          // Incoming is an older/intermediate point in an already full queue -> keep latest latched
          return false;
        }
      } else {
        // 2) This parameter has 0 or 1 events in the queue: borrow an intermediate slot from
        //    the chattiest non-critical parameter with > 2 points so all 19 params stay represented
        uint16_t bestCount = 2;
        for (int32_t i = count_ - 1; i >= 0; --i) {
          if (isCriticalParam(events_[i].paramId)) continue;
          const int32_t idx = paramIdToIndex(events_[i].paramId);
          if (idx >= 0 && perParamCount[idx] > bestCount &&
              i != minOffsetIdx[idx] && i != maxOffsetIdx[idx]) {
            bestCount = perParamCount[idx];
            victim = i;
          }
        }
        if (victim < 0) {
          for (int32_t i = count_ - 1; i >= 0; --i) {
            if (isCriticalParam(events_[i].paramId)) continue;
            const int32_t idx = paramIdToIndex(events_[i].paramId);
            if (idx >= 0 && perParamCount[idx] > 1 && i != maxOffsetIdx[idx]) {
              victim = i;
              break;
            }
          }
        }
      }
    }

    if (victim >= 0) {
      events_[victim] = incoming;
      return true;
    }
    return false;
  }

  void ensureFinalValuesRepresented() noexcept {
    for (int32_t p = 0; p < kNumPluginParameters; ++p) {
      hasFallbackFinal_[p] = 0;
      if (!hasLatestByParam_[p]) continue;

      const MorseParamEvent& latest = latestByParam_[p];
      bool foundExact = false;
      int32_t latestInQueueIdx = -1;
      for (int32_t i = 0; i < count_; ++i) {
        if (events_[i].paramId == latest.paramId) {
          if (events_[i].sequence == latest.sequence) {
            foundExact = true;
            break;
          }
          if (latestInQueueIdx < 0 || isLaterOrEqual(events_[i], events_[latestInQueueIdx])) {
            latestInQueueIdx = i;
          }
        }
      }
      if (foundExact) continue;

      if (count_ < kMaxBlockEvents) {
        events_[count_++] = latest;
      } else if (latestInQueueIdx >= 0) {
        events_[latestInQueueIdx] = latest;
      } else {
        // Extreme case: all 256 slots hold distinct critical events; apply via fallback latch
        hasFallbackFinal_[p] = 1;
      }
    }
  }

  MorseParamEvent events_[kMaxBlockEvents]{};
  int32_t count_ = 0;
  uint32_t nextSeq_ = 0;
  uint32_t totalPushedCount_ = 0;
  uint32_t coalescedCount_ = 0;
  uint32_t overflowCount_ = 0;
  bool finalized_ = false;

  MorseParamEvent latestByParam_[kNumPluginParameters]{};
  uint8_t hasLatestByParam_[kNumPluginParameters]{};
  uint8_t hasFallbackFinal_[kNumPluginParameters]{};
};

} // namespace morse_plugin

#endif /* MORSE_AUTOMATION_H */
