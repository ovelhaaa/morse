#ifndef MORSE_AUTOMATION_H
#define MORSE_AUTOMATION_H

#include "MorseParameterIds.h"

#include <algorithm>
#include <cstdint>

namespace morse_plugin {

struct MorseParamEvent {
  int32_t sampleOffset = 0;
  uint32_t paramId = 0;
  double value = 0.0;
  uint8_t isPlain = 0;  /* 0 = normalized [0..1], 1 = plain physical value */
  uint8_t fromMidi = 0; /* 1 = originated from MIDI router (eligible for host outputParameterChanges) */
  uint32_t sequence = 0;
};

/**
 * Fixed-capacity, zero-allocation, O(1)-amortized sample-accurate parameter
 * automation queue for a single audio process block (M2.6 optimized).
 *
 * Guarantees under both normal and extreme dense automation (0..4096+ events/block):
 *  1. ZERO heap allocations (fixed inline arrays; ~10 KB per queue instance).
 *  2. O(1) same-(sampleOffset, paramId) coalescing via generation-stamped open-addressing
 *     hash table (512 buckets) + last-pushed per-parameter fast path.
 *  3. O(19) deterministic overflow policy via per-parameter intrusive doubly-linked
 *     slot lists + O(1) min/max slot tracking (at most 3 node hops to select any
 *     intermediate victim, eliminating all O(N * 256) full-queue scans).
 *  4. Critical discrete/structural events (Bypass, FactoryPreset, Sync, Division,
 *     Steps, Swing, Chain, Pattern, Quantize) strictly take priority over
 *     intermediate continuous ramp points when capacity (256) is reached.
 *  5. Deterministic per-parameter final-value latch (`latestByParam_[19]`):
 *     even under extreme overflow, EVERY parameter pushed during the block is
 *     guaranteed to reach its exact final (highest sampleOffset, latest sequence)
 *     value before the end of the block.
 *  6. O(N) fast-path check + in-place O(N log N) std::sort (zero allocs) on
 *     unique `(sampleOffset, sequence)` keys.
 */
class SampleAccurateAutomationQueue {
public:
  static constexpr int32_t kMaxBlockEvents = 256;

  SampleAccurateAutomationQueue() noexcept {
    clear();
  }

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
    tombstoneCount_ = 0;
    finalized_ = false;

    // O(1) hash table clear via epoch bump (only memset once per 65,535 blocks)
    if (++hashEpoch_ == 0u) {
      hashEpoch_ = 1u;
      for (int32_t i = 0; i < kHashSize; ++i) {
        hashGen_[i] = 0u;
      }
    }

    for (int32_t i = 0; i < kNumPluginParameters; ++i) {
      hasLatestByParam_[i] = 0;
      hasFallbackFinal_[i] = 0;
      latestByParam_[i] = MorseParamEvent{};
      paramCount_[i] = 0;
      paramHead_[i] = -1;
      paramTail_[i] = -1;
      paramMinSlot_[i] = -1;
      paramMaxSlot_[i] = -1;
      paramLastSlot_[i] = -1;
    }
  }

  bool pushNormalized(
      int32_t sampleOffset,
      uint32_t paramId,
      double normalized,
      int32_t blockFrames,
      bool fromMidi = false) noexcept {
    return pushInternal(sampleOffset, paramId, normalized, 0, fromMidi ? 1u : 0u, blockFrames);
  }

  bool pushPlain(
      int32_t sampleOffset,
      uint32_t paramId,
      double plain,
      int32_t blockFrames,
      bool fromMidi = false) noexcept {
    return pushInternal(sampleOffset, paramId, plain, 1, fromMidi ? 1u : 0u, blockFrames);
  }

  /**
   * Ensures every parameter's exact final event is represented (either inside
   * `events_[]` or in the fallback latch) and sorts `events_[]` deterministically
   * by `(sampleOffset, sequence)` in-place with zero heap allocations.
   */
  void sortBySampleOffset() noexcept {
    ensureFinalValuesRepresented();

    if (count_ > 1) {
      // O(N) fast check for already-ordered host parameter queues
      bool sorted = true;
      for (int32_t i = 1; i < count_; ++i) {
        if (comesBefore(events_[i], events_[i - 1])) {
          sorted = false;
          break;
        }
      }
      if (!sorted) {
        if (count_ <= 32) {
          for (int32_t i = 1; i < count_; ++i) {
            const MorseParamEvent key = events_[i];
            int32_t j = i - 1;
            while (j >= 0 && comesBefore(key, events_[j])) {
              events_[j + 1] = events_[j];
              --j;
            }
            events_[j + 1] = key;
          }
        } else {
          // std::sort is in-place O(N log N) with zero heap allocations;
          // unique (sampleOffset, sequence) keys make it strictly stable & deterministic.
          std::sort(events_, events_ + count_, comesBefore);
        }
      }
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
  static constexpr int32_t kHashSize = 512;
  static constexpr uint32_t kHashMask = static_cast<uint32_t>(kHashSize - 1);
  static constexpr int16_t kTombstone = -2;

  static inline bool comesBefore(const MorseParamEvent& a, const MorseParamEvent& b) noexcept {
    return (a.sampleOffset < b.sampleOffset) ||
           (a.sampleOffset == b.sampleOffset && a.sequence < b.sequence);
  }

  static inline bool isLaterOrEqual(const MorseParamEvent& a, const MorseParamEvent& b) noexcept {
    return (a.sampleOffset > b.sampleOffset) ||
           (a.sampleOffset == b.sampleOffset && a.sequence >= b.sequence);
  }

  static inline uint32_t hashKey(int32_t pIdx, int32_t offset) noexcept {
    const uint32_t u = (static_cast<uint32_t>(pIdx) * 2654435761u) ^
                       (static_cast<uint32_t>(offset) * 40503u);
    return (u ^ (u >> 9)) & kHashMask;
  }

  inline int16_t hashFind(int32_t pIdx, uint32_t paramId, int32_t offset) const noexcept {
    uint32_t bucket = hashKey(pIdx, offset);
    for (int32_t step = 0; step < kHashSize; ++step) {
      if (hashGen_[bucket] != hashEpoch_) {
        return -1; // Empty slot terminates probe
      }
      const int16_t slot = hashSlot_[bucket];
      if (slot >= 0) {
        const MorseParamEvent& ev = events_[slot];
        if (ev.paramId == paramId && ev.sampleOffset == offset) {
          return slot;
        }
      }
      bucket = (bucket + 1u) & kHashMask;
    }
    return -1;
  }

  inline void hashInsert(int32_t pIdx, int32_t offset, int16_t slot) noexcept {
    uint32_t bucket = hashKey(pIdx, offset);
    for (int32_t step = 0; step < kHashSize; ++step) {
      if (hashGen_[bucket] != hashEpoch_ || hashSlot_[bucket] == kTombstone) {
        if (hashGen_[bucket] == hashEpoch_ && hashSlot_[bucket] == kTombstone) {
          --tombstoneCount_;
        }
        hashGen_[bucket] = hashEpoch_;
        hashSlot_[bucket] = slot;
        slotHashBucket_[slot] = static_cast<uint16_t>(bucket);
        return;
      }
      bucket = (bucket + 1u) & kHashMask;
    }
  }

  inline void hashEraseSlot(int16_t slot) noexcept {
    const uint16_t bucket = slotHashBucket_[slot];
    if (hashGen_[bucket] == hashEpoch_ && hashSlot_[bucket] == slot) {
      hashSlot_[bucket] = kTombstone;
      ++tombstoneCount_;
    }
  }

  void rehashIfNeeded() noexcept {
    if (tombstoneCount_ < 128) return;
    tombstoneCount_ = 0;
    if (++hashEpoch_ == 0u) {
      hashEpoch_ = 1u;
      for (int32_t i = 0; i < kHashSize; ++i) {
        hashGen_[i] = 0u;
      }
    }
    for (int32_t i = 0; i < count_; ++i) {
      const int32_t pIdx = paramIdToIndex(events_[i].paramId);
      if (pIdx >= 0) {
        hashInsert(pIdx, events_[i].sampleOffset, static_cast<int16_t>(i));
      }
    }
  }

  inline void linkSlot(int32_t pIdx, int16_t slot) noexcept {
    prevOfParam_[slot] = paramTail_[pIdx];
    nextOfParam_[slot] = -1;
    if (paramTail_[pIdx] >= 0) {
      nextOfParam_[paramTail_[pIdx]] = slot;
    } else {
      paramHead_[pIdx] = slot;
    }
    paramTail_[pIdx] = slot;
    paramCount_[pIdx] += 1;
    paramLastSlot_[pIdx] = slot;

    const MorseParamEvent& ev = events_[slot];
    if (paramMinSlot_[pIdx] < 0 || ev.sampleOffset < events_[paramMinSlot_[pIdx]].sampleOffset) {
      paramMinSlot_[pIdx] = slot;
    }
    if (paramMaxSlot_[pIdx] < 0 || isLaterOrEqual(ev, events_[paramMaxSlot_[pIdx]])) {
      paramMaxSlot_[pIdx] = slot;
    }
  }

  inline void unlinkSlot(int32_t pIdx, int16_t slot) noexcept {
    const int16_t prev = prevOfParam_[slot];
    const int16_t next = nextOfParam_[slot];
    if (prev >= 0) nextOfParam_[prev] = next;
    else paramHead_[pIdx] = next;
    if (next >= 0) prevOfParam_[next] = prev;
    else paramTail_[pIdx] = prev;
    prevOfParam_[slot] = -1;
    nextOfParam_[slot] = -1;

    if (paramCount_[pIdx] > 0) paramCount_[pIdx] -= 1;
    if (paramLastSlot_[pIdx] == slot) paramLastSlot_[pIdx] = paramTail_[pIdx];

    if (paramCount_[pIdx] == 0) {
      paramMinSlot_[pIdx] = -1;
      paramMaxSlot_[pIdx] = -1;
    } else {
      // Only reached in rare Priority 4/5 edge cases where a min/max slot itself is evicted
      if (paramMinSlot_[pIdx] == slot) {
        int16_t cur = paramHead_[pIdx];
        int16_t best = cur;
        while (cur >= 0) {
          if (events_[cur].sampleOffset < events_[best].sampleOffset) best = cur;
          cur = nextOfParam_[cur];
        }
        paramMinSlot_[pIdx] = best;
      }
      if (paramMaxSlot_[pIdx] == slot) {
        int16_t cur = paramHead_[pIdx];
        int16_t best = cur;
        while (cur >= 0) {
          if (isLaterOrEqual(events_[cur], events_[best])) best = cur;
          cur = nextOfParam_[cur];
        }
        paramMaxSlot_[pIdx] = best;
      }
    }
  }

  // O(1) victim finder (Pigeonhole Principle: inspecting at most 3 nodes from
  // paramHead_[pIdx] is mathematically guaranteed to find a slot that is neither
  // paramMinSlot_ nor paramMaxSlot_ whenever paramCount_ >= 3, and at most 2
  // nodes when preserving only paramMaxSlot_ with paramCount_ >= 2).
  inline int16_t pickSlotForParam(int32_t pIdx, bool preserveMin, bool preserveMax) const noexcept {
    const int16_t minS = preserveMin ? paramMinSlot_[pIdx] : -1;
    const int16_t maxS = preserveMax ? paramMaxSlot_[pIdx] : -1;
    int16_t cur = paramHead_[pIdx];
    for (int32_t hops = 0; cur >= 0 && hops < 4; ++hops) {
      if (cur != minS && cur != maxS) {
        return cur;
      }
      cur = nextOfParam_[cur];
    }
    return -1;
  }

  bool pushInternal(
      int32_t sampleOffset,
      uint32_t paramId,
      double value,
      uint8_t isPlain,
      uint8_t fromMidi,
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
    incoming.fromMidi = fromMidi;
    incoming.sequence = nextSeq_++;
    totalPushedCount_ += 1;
    finalized_ = false;

    // Always update per-parameter final value latch (guarantees exact final state)
    if (!hasLatestByParam_[pIdx] || isLaterOrEqual(incoming, latestByParam_[pIdx])) {
      latestByParam_[pIdx] = incoming;
      hasLatestByParam_[pIdx] = 1;
    }

    // 1. O(1) same-(sampleOffset, paramId) coalescing
    int16_t existing = -1;
    const int16_t lastSlot = paramLastSlot_[pIdx];
    if (lastSlot >= 0 && events_[lastSlot].sampleOffset == clampedOffset) {
      existing = lastSlot;
    } else if (paramCount_[pIdx] > 0) {
      const int16_t maxS = paramMaxSlot_[pIdx];
      const int16_t minS = paramMinSlot_[pIdx];
      // Mathematical bound: if offset is strictly outside [minOffset..maxOffset] for this
      // parameter, it cannot exist in the queue — skip hash probe completely!
      if ((maxS < 0 || clampedOffset <= events_[maxS].sampleOffset) &&
          (minS < 0 || clampedOffset >= events_[minS].sampleOffset)) {
        existing = hashFind(pIdx, paramId, clampedOffset);
      }
    }

    if (existing >= 0) {
      events_[existing] = incoming;
      paramLastSlot_[pIdx] = existing;
      if (paramMaxSlot_[pIdx] < 0 || isLaterOrEqual(incoming, events_[paramMaxSlot_[pIdx]])) {
        paramMaxSlot_[pIdx] = existing;
      }
      coalescedCount_ += 1;
      return true;
    }

    // 2. Fast path: queue has spare capacity -> strict O(1)
    if (count_ < kMaxBlockEvents) {
      const int16_t slot = static_cast<int16_t>(count_++);
      events_[slot] = incoming;
      linkSlot(pIdx, slot);
      hashInsert(pIdx, clampedOffset, slot);
      return true;
    }

    // 3. O(19) deterministic overflow policy (zero allocations, zero 256-slot scans)
    overflowCount_ += 1;

    const bool incomingCritical = isCriticalParam(paramId);
    int16_t victim = -1;
    int32_t victimParam = -1;

    if (incomingCritical) {
      // Priority 1: evict an intermediate point from the chattiest non-critical param (>2 slots)
      uint16_t bestCnt = 2;
      int32_t bestP = -1;
      for (int32_t p = 0; p < kNumPluginParameters; ++p) {
        if (paramCount_[p] > bestCnt && !isCriticalParam(paramIndexToId(p))) {
          bestCnt = paramCount_[p];
          bestP = p;
        }
      }
      if (bestP >= 0) {
        victim = pickSlotForParam(bestP, true, true);
        victimParam = bestP;
      }

      // Priority 2: evict any non-latest point from a non-critical param (>1 slot)
      if (victim < 0) {
        for (int32_t p = 0; p < kNumPluginParameters; ++p) {
          if (paramCount_[p] > 1 && !isCriticalParam(paramIndexToId(p))) {
            victim = pickSlotForParam(p, false, true);
            if (victim >= 0) {
              victimParam = p;
              break;
            }
          }
        }
      }

      // Priority 3: evict an earlier intermediate event of the same critical param
      if (victim < 0 && paramCount_[pIdx] > 1) {
        victim = pickSlotForParam(pIdx, false, true);
        if (victim >= 0) victimParam = pIdx;
      }

      // Priority 4: evict any non-critical event (its final value remains in latestByParam_)
      if (victim < 0) {
        for (int32_t p = 0; p < kNumPluginParameters; ++p) {
          if (paramCount_[p] > 0 && !isCriticalParam(paramIndexToId(p))) {
            victim = paramHead_[p];
            victimParam = p;
            break;
          }
        }
      }

      // Priority 5: replace the latest slot of the same critical param if incoming is newer
      if (victim < 0 && paramMaxSlot_[pIdx] >= 0 &&
          isLaterOrEqual(incoming, events_[paramMaxSlot_[pIdx]])) {
        victim = paramMaxSlot_[pIdx];
        victimParam = pIdx;
      }
    } else {
      // Non-critical continuous parameter:
      if (paramCount_[pIdx] >= 2) {
        const int16_t curMax = paramMaxSlot_[pIdx];
        if (curMax >= 0 && isLaterOrEqual(incoming, events_[curMax])) {
          if (paramCount_[pIdx] >= 3) {
            // Keep start + previous latest + incoming; evict one intermediate point in O(1)
            victim = pickSlotForParam(pIdx, true, true);
            victimParam = pIdx;
          }
          if (victim < 0) {
            // Exactly 2 slots (start + latest): replace latest in-place -> keeps start + newest!
            victim = curMax;
            victimParam = pIdx;
          }
        } else {
          // Incoming is an older/intermediate point in an already full queue -> keep latest latched
          return false;
        }
      } else {
        // This parameter has 0 or 1 events in queue: borrow an intermediate slot from the
        // chattiest non-critical parameter with >2 points so all 19 params stay represented
        uint16_t bestCnt = 2;
        int32_t bestP = -1;
        for (int32_t p = 0; p < kNumPluginParameters; ++p) {
          if (paramCount_[p] > bestCnt && !isCriticalParam(paramIndexToId(p))) {
            bestCnt = paramCount_[p];
            bestP = p;
          }
        }
        if (bestP >= 0) {
          victim = pickSlotForParam(bestP, true, true);
          victimParam = bestP;
        }
        if (victim < 0) {
          for (int32_t p = 0; p < kNumPluginParameters; ++p) {
            if (paramCount_[p] > 1 && !isCriticalParam(paramIndexToId(p))) {
              victim = pickSlotForParam(p, false, true);
              if (victim >= 0) {
                victimParam = p;
                break;
              }
            }
          }
        }
      }
    }

    if (victim >= 0 && victimParam >= 0) {
      // Fast path: replacing own max slot when paramCount_[pIdx] == 2 (no list relink needed!)
      if (victimParam == pIdx && victim == paramMaxSlot_[pIdx] && paramMinSlot_[pIdx] != victim) {
        hashEraseSlot(victim);
        events_[victim] = incoming;
        paramLastSlot_[pIdx] = victim;
        rehashIfNeeded();
        hashInsert(pIdx, clampedOffset, victim);
        return true;
      }

      hashEraseSlot(victim);
      unlinkSlot(victimParam, victim);
      events_[victim] = incoming;
      linkSlot(pIdx, victim);
      rehashIfNeeded();
      hashInsert(pIdx, clampedOffset, victim);
      return true;
    }
    return false;
  }

  // O(19) exact final-value guarantee check (zero 256-slot scans!)
  void ensureFinalValuesRepresented() noexcept {
    for (int32_t p = 0; p < kNumPluginParameters; ++p) {
      hasFallbackFinal_[p] = 0;
      if (!hasLatestByParam_[p]) continue;

      const MorseParamEvent& latest = latestByParam_[p];
      const int16_t maxSlot = paramMaxSlot_[p];
      if (maxSlot >= 0 && events_[maxSlot].sequence == latest.sequence) {
        continue; // Exact latest event is already in queue
      }

      if (count_ < kMaxBlockEvents) {
        const int16_t slot = static_cast<int16_t>(count_++);
        events_[slot] = latest;
        linkSlot(p, slot);
      } else if (maxSlot >= 0) {
        events_[maxSlot] = latest;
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
  int32_t tombstoneCount_ = 0;
  bool finalized_ = false;

  // Per-parameter O(1) tracking & intrusive doubly-linked lists
  MorseParamEvent latestByParam_[kNumPluginParameters]{};
  uint8_t hasLatestByParam_[kNumPluginParameters]{};
  uint8_t hasFallbackFinal_[kNumPluginParameters]{};
  uint16_t paramCount_[kNumPluginParameters]{};
  int16_t paramHead_[kNumPluginParameters]{};
  int16_t paramTail_[kNumPluginParameters]{};
  int16_t paramMinSlot_[kNumPluginParameters]{};
  int16_t paramMaxSlot_[kNumPluginParameters]{};
  int16_t paramLastSlot_[kNumPluginParameters]{};

  int16_t prevOfParam_[kMaxBlockEvents]{};
  int16_t nextOfParam_[kMaxBlockEvents]{};
  uint16_t slotHashBucket_[kMaxBlockEvents]{};

  // Generation-stamped O(1) coalescing hash table (512 buckets)
  uint16_t hashEpoch_ = 1u;
  uint16_t hashGen_[kHashSize]{};
  int16_t hashSlot_[kHashSize]{};
};

} // namespace morse_plugin

#endif /* MORSE_AUTOMATION_H */
