#ifndef MORSE_HOST_SYNC_H
#define MORSE_HOST_SYNC_H

#include "MorseParameterDefinitions.h"

#include <cmath>
#include <cstdint>

namespace morse_plugin {

/**
 * Host transport & timing context passed per audio block (host-agnostic mirror
 * of VST3 Steinberg::Vst::ProcessContext).
 */
struct MorseHostContext {
  bool valid = false;
  bool isPlaying = false;
  bool hasTempo = false;
  double tempoBpm = 120.0;
  bool hasPpq = false;
  double ppqPosition = 0.0;
  bool hasLoop = false;
  bool loopActive = false;
  double loopStartPpq = 0.0;
  double loopEndPpq = 0.0;
  bool hasProjectTimeSamples = false;
  int64_t projectTimeSamples = 0;
};

struct MorseMusicalPosition {
  int32_t stepIndex = 0;
  double stepSampleCursor = 0.0;
  int32_t cycleCount = 0;
  int32_t playingBank = 0;
  int32_t chainPosition = 0;
  double effectivePpq = 0.0;
};

struct MorseHostSyncDecision {
  bool shouldPlay = true;
  bool shouldStop = false;
  bool applyTempo = false;
  double effectiveBpm = 120.0;
  bool needsHardResync = false;
  bool continuityMaintained = false;
  bool negativePpqDetected = false;
  bool loopWrapDetected = false;
  MorseMusicalPosition position{};
};

inline int32_t chainLengthForMode(int32_t chainMode) {
  switch (chainMode) {
    case 2: return 2; // AB
    case 3: return 4; // AABB
    case 4: return 4; // AAAB
    case 5: return 4; // ABBA
    default: return 1; // A or B
  }
}

inline int32_t chainBankAt(int32_t chainMode, int32_t chainPos, int32_t fallbackBank) {
  switch (chainMode) {
    case 0: return 0; // A
    case 1: return 1; // B
    case 2: {
      static constexpr int32_t kSeq[2] = { 0, 1 };
      return kSeq[chainPos & 1];
    }
    case 3: {
      static constexpr int32_t kSeq[4] = { 0, 0, 1, 1 };
      return kSeq[chainPos & 3];
    }
    case 4: {
      static constexpr int32_t kSeq[4] = { 0, 0, 0, 1 };
      return kSeq[chainPos & 3];
    }
    case 5: {
      static constexpr int32_t kSeq[4] = { 0, 1, 1, 0 };
      return kSeq[chainPos & 3];
    }
    default:
      return fallbackBank ? 1 : 0;
  }
}

/**
 * Computes exact musical step, sample cursor, cycle count, chain position, and
 * active bank from a host PPQ position, honoring:
 *  - All 14 rhythmic divisions (straight, triplet, dotted)
 *  - Exact alternating swing durations (even = 2*nom*swing, odd = 2*nom*(1-swing))
 *  - Odd step lengths (final unpaired step has nominal duration)
 *  - All 6 chain modes (A, B, AB, AABB, AAAB, ABBA)
 *  - Negative PPQ pre-roll (safe modulo alignment to bar 1 without negative indices)
 */
inline MorseMusicalPosition computeMusicalPositionFromPpq(
    double ppq,
    double bpm,
    int32_t divisionIndex,
    int32_t length,
    double swing,
    int32_t chainMode,
    int32_t selectedBank,
    double sampleRate) {
  MorseMusicalPosition out{};

  const double safeBpm = clampDouble(bpm, 30.0, 300.0);
  const int32_t safeDiv =
      divisionIndex < 0 ? 4 : (divisionIndex >= kDivisionCount ? 4 : divisionIndex);
  const int32_t safeLen = length < 1 ? 1 : (length > kMorseMaxSteps ? kMorseMaxSteps : length);
  const double safeSwing = clampDouble(swing, 0.5, 0.75);
  const double safeSr = clampDouble(sampleRate, 8000.0, 384000.0);
  const double safePpq = std::isfinite(ppq) ? ppq : 0.0;

  const double nominalStepPpq = kDivisionMultipliers[safeDiv];
  const double cyclePpq = nominalStepPpq * static_cast<double>(safeLen);
  if (cyclePpq <= 0.0) return out;

  double posInCyclePpq = 0.0;
  int32_t cycleCount = 0;

  if (safePpq < 0.0) {
    // Pre-roll: align smoothly modulo cyclePpq so PPQ=0.0 lands cleanly on step 0, cycle 0
    double rem = std::fmod(safePpq, cyclePpq);
    if (rem < 0.0) rem += cyclePpq;
    if (rem >= cyclePpq) rem = 0.0;
    posInCyclePpq = rem;
    cycleCount = 0;
  } else {
    const double rawCycles = std::floor(safePpq / cyclePpq);
    cycleCount = rawCycles > 2147483000.0 ? 2147483000 : static_cast<int32_t>(rawCycles);
    posInCyclePpq = safePpq - rawCycles * cyclePpq;
    if (posInCyclePpq < 0.0) posInCyclePpq = 0.0;
    if (posInCyclePpq >= cyclePpq) {
      posInCyclePpq = 0.0;
      cycleCount += 1;
    }
  }

  const bool isOddLen = (safeLen & 1) == 1;
  const int32_t lastIdx = safeLen - 1;
  const double evenPpq = 2.0 * nominalStepPpq * safeSwing;
  const double oddPpq = 2.0 * nominalStepPpq * (1.0 - safeSwing);

  double accPpq = 0.0;
  int32_t foundStep = lastIdx;
  double stepDurPpq = nominalStepPpq;

  for (int32_t i = 0; i < safeLen; ++i) {
    double dur = nominalStepPpq;
    if (isOddLen && i == lastIdx) {
      dur = nominalStepPpq;
    } else if ((i & 1) == 0) {
      dur = evenPpq;
    } else {
      dur = oddPpq;
    }
    if (posInCyclePpq < accPpq + dur || i == lastIdx) {
      foundStep = i;
      stepDurPpq = dur;
      break;
    }
    accPpq += dur;
  }

  const double offsetInStepPpq = clampDouble(posInCyclePpq - accPpq, 0.0, stepDurPpq);
  const double secondsPerBeat = 60.0 / safeBpm;
  double cursorSamples = offsetInStepPpq * secondsPerBeat * safeSr;
  const double maxStepSamples = stepDurPpq * secondsPerBeat * safeSr;
  if (maxStepSamples > 0.0 && cursorSamples >= maxStepSamples) {
    cursorSamples = std::max(0.0, maxStepSamples - 1e-9);
  }

  const int32_t chainLen = chainLengthForMode(chainMode);
  const int32_t chainPos = chainLen > 1 ? (cycleCount % chainLen) : 0;
  const int32_t playingBank =
      chainMode >= 2 ? chainBankAt(chainMode, chainPos, selectedBank)
                     : (chainMode == 1 ? 1 : (chainMode == 0 ? (selectedBank ? 1 : 0) : 0));

  out.stepIndex = foundStep;
  out.stepSampleCursor = cursorSamples;
  out.cycleCount = cycleCount;
  out.playingBank = playingBank;
  out.chainPosition = chainPos;
  out.effectivePpq = safePpq;
  return out;
}

/**
 * Computes the effective host timeline BPM used to integrate sub-block segment
 * PPQ positions across automation splits inside a single audio block (M2.5 P0-3).
 */
inline double resolveHostTimelineBpm(const MorseHostContext& ctx, double internalBpm) noexcept {
  if (ctx.valid && ctx.hasTempo && std::isfinite(ctx.tempoBpm) && ctx.tempoBpm >= 1.0) {
    return clampDouble(ctx.tempoBpm, 30.0, 300.0);
  }
  return clampDouble(internalBpm, 30.0, 300.0);
}

/**
 * Stateful per-instance Host Sync tracker (zero allocations, RT-safe).
 *
 * M2.5 P0-3: Designed to be evaluated per automation sub-segment (`segFrames`
 * with exact `segmentStartPpq = blockStartPpq + integrated_beats`):
 *  - When timing geometry (`Division`, `Steps`, `Swing`, `Chain`, `Sync` mode,
 *    or transport start/seek/loop wrap) changes at ANY sample offset within a
 *    block, triggers a deterministic hard resync to `segmentStartPpq`, making
 *    a 128-frame block with mid-block automation mathematically invariant with
 *    two 64-frame blocks.
 *  - When non-timing parameters (`Gate`, `Depth`, `Mix`, `Attack`, `Release`,
 *    `Shape`, `Output`, `StereoMode`, `StereoOffset`, `Bypass`, `Pattern`)
 *    change mid-block, `timingConfigChanged` remains false and `expectedNextPpq_`
 *    matches `segmentStartPpq` exactly -> ZERO spurious resyncs and unbroken
 *    sample-accurate continuity.
 */
class HostSyncTracker {
public:
  static constexpr double kContinuityTolerancePpq = 1e-4;

  void reset() noexcept {
    wasHostSync_ = false;
    wasPlaying_ = false;
    hasExpectedPpq_ = false;
    expectedNextPpq_ = 0.0;
    lastBpm_ = 120.0;
    lastDivision_ = -1;
    lastLength_ = -1;
    lastSwing_ = -1.0;
    lastChainMode_ = -1;
    resyncCount_ = 0;
  }

  uint64_t resyncCount() const noexcept { return resyncCount_; }

  MorseHostSyncDecision evaluate(
      bool hostSyncEnabled,
      const MorseHostContext& ctx,
      double internalBpm,
      int32_t divisionIndex,
      int32_t length,
      double swing,
      int32_t chainMode,
      int32_t selectedBank,
      double sampleRate,
      int32_t segmentFrames) noexcept {
    MorseHostSyncDecision d{};

    // Internal free-running mode (or host does not provide transport context)
    if (!hostSyncEnabled || !ctx.valid) {
      wasHostSync_ = false;
      hasExpectedPpq_ = false;
      d.shouldPlay = true;
      d.shouldStop = false;
      d.applyTempo = true;
      d.effectiveBpm = clampDouble(internalBpm, 30.0, 300.0);
      return d;
    }

    const double bpm = resolveHostTimelineBpm(ctx, internalBpm);
    d.applyTempo = true;
    d.effectiveBpm = bpm;

    // Host Sync + Host Stopped => smooth passthrough (stop sequencer cleanly)
    if (!ctx.isPlaying) {
      d.shouldPlay = false;
      d.shouldStop = true;
      wasHostSync_ = true;
      wasPlaying_ = false;
      hasExpectedPpq_ = false;
      return d;
    }

    d.shouldPlay = true;
    d.shouldStop = false;

    const bool timingConfigChanged =
        (!wasHostSync_) || (!wasPlaying_) || (lastDivision_ != divisionIndex) ||
        (lastLength_ != length) || (std::fabs(lastSwing_ - swing) > 1e-9) ||
        (lastChainMode_ != chainMode);

    if (ctx.hasPpq && std::isfinite(ctx.ppqPosition)) {
      const double ppq = ctx.ppqPosition;
      d.negativePpqDetected = (ppq < 0.0);

      bool isContinuous = false;
      if (hasExpectedPpq_ && !timingConfigChanged) {
        const double err = std::fabs(ppq - expectedNextPpq_);
        if (err <= kContinuityTolerancePpq) {
          isContinuous = true;
        }
      }

      if (hasExpectedPpq_ && ctx.hasLoop && ctx.loopActive && ppq + kContinuityTolerancePpq < expectedNextPpq_) {
        d.loopWrapDetected = true;
        isContinuous = false;
      }

      if (!isContinuous) {
        d.needsHardResync = true;
        d.position = computeMusicalPositionFromPpq(
            ppq, bpm, divisionIndex, length, swing, chainMode, selectedBank, sampleRate);
        resyncCount_ += 1;
      } else {
        d.continuityMaintained = true;
      }

      // Predict next segment/block PPQ at current BPM
      const double safeSegFrames = segmentFrames > 0 ? static_cast<double>(segmentFrames) : 0.0;
      const double beatsPerSegment =
          (safeSegFrames / clampDouble(sampleRate, 8000.0, 384000.0)) * (bpm / 60.0);
      expectedNextPpq_ = ppq + beatsPerSegment;
      hasExpectedPpq_ = true;
    } else {
      hasExpectedPpq_ = false;
    }

    wasHostSync_ = true;
    wasPlaying_ = true;
    lastBpm_ = bpm;
    lastDivision_ = divisionIndex;
    lastLength_ = length;
    lastSwing_ = swing;
    lastChainMode_ = chainMode;
    return d;
  }

private:
  bool wasHostSync_ = false;
  bool wasPlaying_ = false;
  bool hasExpectedPpq_ = false;
  double expectedNextPpq_ = 0.0;
  double lastBpm_ = 120.0;
  int32_t lastDivision_ = -1;
  int32_t lastLength_ = -1;
  double lastSwing_ = -1.0;
  int32_t lastChainMode_ = -1;
  uint64_t resyncCount_ = 0;
};

} // namespace morse_plugin

#endif /* MORSE_HOST_SYNC_H */
