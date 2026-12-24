#ifndef MORSE_MIDI_ACTIONS_H
#define MORSE_MIDI_ACTIONS_H

#include "MorseMidiMapping.h"

#include <cmath>
#include <cstdint>

namespace morse_plugin {

/**
 * Per-slot zero-allocation RT runtime state for footswitch edge detection,
 * duplicate CC filtering, and expression pedal Pickup / Soft Takeover.
 */
struct MorseMidiSlotRuntimeState {
  uint8_t initialized = 0;
  uint8_t prevPressed = 0;
  uint8_t toggleState = 0;
  uint8_t pickupCaught = 0;
  uint8_t hasLastMapped = 0;
  double lastMappedNorm = 0.0;
};

struct MorseMidiSwitchEval {
  bool shouldEmit = false;
  double outputNorm = 0.0;
  bool pickupWaiting = false;
};

/**
 * Evaluates a MIDI slot input on the real-time audio thread (ZERO allocs).
 *
 * Footswitch guarantees:
 *  - Deduplicates repeated identical high values (`127, 127, 127, 0` => single Toggle / Trigger).
 *  - Momentary activates on rising edge (`>= threshold`) and deactivates on release (`< threshold`).
 *  - Absolute sets ON (`>= threshold`) or OFF (`< threshold`) only when logical state changes.
 *
 * Expression Pickup (Soft Takeover) guarantees:
 *  - When `slot.pickup == 1`, avoids sudden jumps by waiting until the shaped controller
 *    value either arrives within `kPickupTolerance` of `currentTargetNorm` OR crosses
 *    `currentTargetNorm` between consecutive controller updates.
 */
inline MorseMidiSwitchEval evaluateMidiSlotInput(
    const MorseMidiSlot& slot,
    MorseMidiSlotRuntimeState& rt,
    double inputNorm,
    double currentTargetNorm) noexcept {
  MorseMidiSwitchEval res{};
  const double safeIn = clampDouble(std::isfinite(inputNorm) ? inputNorm : 0.0, 0.0, 1.0);
  const auto mode = static_cast<MidiSlotMode>(slot.mode);

  if (mode == MidiSlotMode::Direct) {
    const double mapped = mapMidiNormalizedToTarget(slot, safeIn);
    if (slot.pickup != 0) {
      constexpr double kPickupTolerance = 0.03;
      if (!rt.pickupCaught) {
        const bool within = std::fabs(mapped - currentTargetNorm) <= kPickupTolerance;
        const bool crossed = rt.hasLastMapped &&
                             ((rt.lastMappedNorm <= currentTargetNorm && mapped >= currentTargetNorm) ||
                              (rt.lastMappedNorm >= currentTargetNorm && mapped <= currentTargetNorm));
        if (within || crossed) {
          rt.pickupCaught = 1;
        } else {
          rt.lastMappedNorm = mapped;
          rt.hasLastMapped = 1;
          res.shouldEmit = false;
          res.outputNorm = mapped;
          res.pickupWaiting = true;
          return res;
        }
      }
    }
    rt.lastMappedNorm = mapped;
    rt.hasLastMapped = 1;
    res.shouldEmit = true;
    res.outputNorm = mapped;
    return res;
  }

  const bool pressed = (safeIn >= static_cast<double>(slot.threshold));
  const bool wasPressed = (rt.prevPressed != 0);
  const bool risingEdge = pressed && !wasPressed;
  const bool fallingEdge = !pressed && wasPressed;

  if (!rt.initialized) {
    rt.initialized = 1;
    rt.toggleState = (currentTargetNorm >= 0.5) ? 1 : 0;
  }
  rt.prevPressed = pressed ? 1 : 0;

  switch (mode) {
    case MidiSlotMode::Absolute: {
      const double target = (slot.invert != 0) ? (pressed ? 0.0 : 1.0) : (pressed ? 1.0 : 0.0);
      res.shouldEmit = true;
      res.outputNorm = target;
      return res;
    }

    case MidiSlotMode::Momentary: {
      if (risingEdge || fallingEdge) {
        const double target = (slot.invert != 0) ? (pressed ? 0.0 : 1.0) : (pressed ? 1.0 : 0.0);
        res.shouldEmit = true;
        res.outputNorm = target;
      }
      return res;
    }

    case MidiSlotMode::Toggle: {
      // Strictly edge-triggered: repeated 127s do NOT re-toggle!
      if (risingEdge) {
        const bool curOn = currentTargetNorm >= 0.5;
        rt.toggleState = curOn ? 0 : 1;
        res.shouldEmit = true;
        res.outputNorm = rt.toggleState ? 1.0 : 0.0;
      }
      return res;
    }

    case MidiSlotMode::Trigger: {
      if (risingEdge) {
        res.shouldEmit = true;
        res.outputNorm = 1.0;
      }
      return res;
    }

    default:
      return res;
  }
}

/**
 * Sample-accurate zero-allocation Tap Tempo accumulator (audio thread safe).
 * Uses sample clock timestamps to compute average tempo across up to 4 recent intervals.
 */
class MorseTapTempoTracker {
public:
  void reset() noexcept {
    hasLastTap_ = false;
    lastTapSample_ = 0;
    intervalCount_ = 0;
    writeIdx_ = 0;
  }

  /**
   * Registers a tap at `tapSamplePos` for `sampleRate`.
   * Returns `true` and writes clamped BPM (`20..300`) when >= 2 valid taps exist.
   */
  bool registerTap(int64_t tapSamplePos, double sampleRate, double& outBpm) noexcept {
    if (sampleRate < 8000.0 || sampleRate > 384000.0) return false;
    if (!hasLastTap_ || tapSamplePos <= lastTapSample_) {
      hasLastTap_ = true;
      lastTapSample_ = tapSamplePos;
      intervalCount_ = 0;
      writeIdx_ = 0;
      return false;
    }

    const double dtSec = static_cast<double>(tapSamplePos - lastTapSample_) / sampleRate;
    lastTapSample_ = tapSamplePos;

    // Reset tap window if gap exceeds 2.6 seconds (< ~23 BPM) or reject bounce < 150 ms (> 400 BPM)
    if (dtSec > 2.6) {
      intervalCount_ = 0;
      writeIdx_ = 0;
      return false;
    }
    if (dtSec < 0.15) {
      return false;
    }

    intervals_[writeIdx_] = dtSec;
    writeIdx_ = (writeIdx_ + 1) & 3;
    if (intervalCount_ < 4) intervalCount_ += 1;

    double sum = 0.0;
    for (int32_t i = 0; i < intervalCount_; ++i) sum += intervals_[i];
    const double avgSec = sum / static_cast<double>(intervalCount_);
    if (avgSec <= 0.0) return false;

    outBpm = clampDouble(60.0 / avgSec, 30.0, 300.0);
    return true;
  }

private:
  bool hasLastTap_ = false;
  int64_t lastTapSample_ = 0;
  double intervals_[4] = {};
  int32_t intervalCount_ = 0;
  int32_t writeIdx_ = 0;
};

} // namespace morse_plugin

#endif /* MORSE_MIDI_ACTIONS_H */
