#ifndef MORSE_MIDI_MAPPING_H
#define MORSE_MIDI_MAPPING_H

#include "../MorseParameterDefinitions.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace morse_plugin {

// Hidden VST3 auxiliary MIDI slot parameter range (never collides with canonical 100..118)
static constexpr uint32_t kParamMidiSlotBase = 1000u;
static constexpr int32_t kMaxMidiSlots = 24;

static constexpr uint8_t kMidiChannelOmni = 0; // 0 = Any (1..16), 1..16 = specific MIDI channel
static constexpr uint8_t kMidiReservedCcMin = 120;
static constexpr uint8_t kMidiReservedCcMax = 127;
static constexpr uint8_t kMidiCcUnassigned = 255;

// Performance Lock bitmask (applied during preset loads & Program Change;
// bypassed during full DAW project/state restore so saved sessions restore 100% faithfully).
static constexpr uint32_t kPerfLockNone        = 0u;
static constexpr uint32_t kPerfLockBpm         = 1u << 0;
static constexpr uint32_t kPerfLockSync        = 1u << 1;
static constexpr uint32_t kPerfLockDivision    = 1u << 2;
static constexpr uint32_t kPerfLockDepth       = 1u << 3;
static constexpr uint32_t kPerfLockMix         = 1u << 4;
static constexpr uint32_t kPerfLockOutput      = 1u << 5;
static constexpr uint32_t kPerfLockBypass      = 1u << 6;
static constexpr uint32_t kPerfLockMidiProfile = 1u << 7;
static constexpr uint32_t kPerfLockAllMask     = 0xFFu;

inline bool isParamLockedByPerfMask(uint32_t paramId, uint32_t lockMask) noexcept {
  switch (paramId) {
    case kParamBpm:      return (lockMask & kPerfLockBpm) != 0u;
    case kParamSync:     return (lockMask & kPerfLockSync) != 0u;
    case kParamDivision: return (lockMask & kPerfLockDivision) != 0u;
    case kParamDepth:    return (lockMask & kPerfLockDepth) != 0u;
    case kParamMix:      return (lockMask & kPerfLockMix) != 0u;
    case kParamOutput:   return (lockMask & kPerfLockOutput) != 0u;
    case kParamBypass:   return (lockMask & kPerfLockBypass) != 0u;
    default:             return false;
  }
}

enum class MidiTargetKind : uint8_t {
  Parameter = 0,
  Action = 1
};

enum class MidiSlotMode : uint8_t {
  Direct = 0,     // Continuous parameter mapping (knobs / expression)
  Absolute = 1,   // Switch: >= threshold => ON (1), < threshold => OFF (0)
  Momentary = 2,  // Switch: held while >= threshold, released when < threshold
  Toggle = 3,     // Switch: toggles ON/OFF on rising edge (deduplicates repeated 127s)
  Trigger = 4     // Action trigger: fires once on rising edge (deduplicates repeated 127s)
};

enum class MidiCurve : uint8_t {
  Linear = 0,
  EaseIn = 1,
  EaseOut = 2,
  SCurve = 3
};

enum class MidiActionId : uint32_t {
  None = 0,
  TapTempo = 1,
  PrevPreset = 2,
  NextPreset = 3,
  RestartPattern = 4,
  TogglePerformanceMode = 5,
  SelectBankA = 6,
  SelectBankB = 7,
  ToggleBankAB = 8
};

struct MorseMidiSlot {
  uint8_t enabled = 0;
  uint8_t channel = kMidiChannelOmni; // 0 = Omni, 1..16 = channel
  uint8_t cc = kMidiCcUnassigned;     // 0..119 (120..127 reserved & rejected)
  uint8_t targetKind = static_cast<uint8_t>(MidiTargetKind::Parameter);
  uint32_t targetId = kParamDepth;
  uint8_t mode = static_cast<uint8_t>(MidiSlotMode::Direct);
  uint8_t curve = static_cast<uint8_t>(MidiCurve::Linear);
  uint8_t invert = 0;
  uint8_t pickup = 0;                 // Soft Takeover / Pickup mode
  float minNorm = 0.0f;
  float maxNorm = 1.0f;
  float threshold = 0.5f;             // Normalized switch threshold (~CC 64)
};

inline bool isMidiSlotParamId(uint32_t paramId) noexcept {
  return paramId >= kParamMidiSlotBase &&
         paramId < (kParamMidiSlotBase + static_cast<uint32_t>(kMaxMidiSlots));
}

inline int32_t midiSlotParamIdToIndex(uint32_t paramId) noexcept {
  if (!isMidiSlotParamId(paramId)) return -1;
  return static_cast<int32_t>(paramId - kParamMidiSlotBase);
}

inline uint32_t midiSlotIndexToParamId(int32_t slotIndex) noexcept {
  return kParamMidiSlotBase + static_cast<uint32_t>(slotIndex);
}

inline bool isReservedMidiCc(int32_t cc) noexcept {
  return cc >= static_cast<int32_t>(kMidiReservedCcMin) &&
         cc <= static_cast<int32_t>(kMidiReservedCcMax);
}

inline bool isAssignableMidiCc(int32_t cc) noexcept {
  return cc >= 0 && cc < static_cast<int32_t>(kMidiReservedCcMin);
}

inline bool isValidMidiTarget(uint8_t targetKind, uint32_t targetId) noexcept {
  if (targetKind == static_cast<uint8_t>(MidiTargetKind::Parameter)) {
    return paramIdToIndex(targetId) >= 0;
  }
  if (targetKind == static_cast<uint8_t>(MidiTargetKind::Action)) {
    return targetId >= static_cast<uint32_t>(MidiActionId::TapTempo) &&
           targetId <= static_cast<uint32_t>(MidiActionId::ToggleBankAB);
  }
  return false;
}

inline double conservativeOutputMinNorm() noexcept {
  return plainToNormalized(kParamOutput, -18.0);
}

inline double conservativeOutputMaxNorm() noexcept {
  return plainToNormalized(kParamOutput, 0.0);
}

inline void sanitizeMidiSlot(MorseMidiSlot& slot) noexcept {
  slot.enabled = slot.enabled ? 1 : 0;
  if (slot.channel > 16) slot.channel = kMidiChannelOmni;
  if (!isAssignableMidiCc(static_cast<int32_t>(slot.cc))) {
    slot.cc = kMidiCcUnassigned;
    slot.enabled = 0;
  }
  if (slot.targetKind > static_cast<uint8_t>(MidiTargetKind::Action)) {
    slot.targetKind = static_cast<uint8_t>(MidiTargetKind::Parameter);
    slot.enabled = 0;
  }
  if (!isValidMidiTarget(slot.targetKind, slot.targetId)) {
    slot.targetKind = static_cast<uint8_t>(MidiTargetKind::Parameter);
    slot.targetId = kParamDepth;
    slot.enabled = 0;
  }
  if (slot.mode > static_cast<uint8_t>(MidiSlotMode::Trigger)) {
    slot.mode = static_cast<uint8_t>(MidiSlotMode::Direct);
  }
  if (slot.curve > static_cast<uint8_t>(MidiCurve::SCurve)) {
    slot.curve = static_cast<uint8_t>(MidiCurve::Linear);
  }
  slot.invert = slot.invert ? 1 : 0;
  slot.pickup = slot.pickup ? 1 : 0;

  if (!std::isfinite(slot.minNorm)) slot.minNorm = 0.0f;
  if (!std::isfinite(slot.maxNorm)) slot.maxNorm = 1.0f;
  slot.minNorm = std::max(0.0f, std::min(1.0f, slot.minNorm));
  slot.maxNorm = std::max(0.0f, std::min(1.0f, slot.maxNorm));
  if (slot.minNorm > slot.maxNorm) {
    const float tmp = slot.minNorm;
    slot.minNorm = slot.maxNorm;
    slot.maxNorm = tmp;
  }

  if (!std::isfinite(slot.threshold)) slot.threshold = 0.5f;
  slot.threshold = std::max(0.05f, std::min(0.95f, slot.threshold));
}

inline double applyMidiCurve(double t, MidiCurve curve) noexcept {
  const double x = clampDouble(t, 0.0, 1.0);
  switch (curve) {
    case MidiCurve::Linear:  return x;
    case MidiCurve::EaseIn:  return x * x;
    case MidiCurve::EaseOut: {
      const double inv = 1.0 - x;
      return 1.0 - inv * inv;
    }
    case MidiCurve::SCurve:  return x * x * (3.0 - 2.0 * x);
    default:                 return x;
  }
}

/**
 * Pure, finite-safe MIDI normalized input (0..1) -> parameter normalized output (0..1)
 * applying Invert, Curve, and [minNorm, maxNorm] range scaling.
 */
inline double mapMidiNormalizedToTarget(const MorseMidiSlot& slot, double inputNorm) noexcept {
  if (!std::isfinite(inputNorm)) return static_cast<double>(slot.minNorm);
  double x = clampDouble(inputNorm, 0.0, 1.0);
  if (slot.invert != 0) {
    x = 1.0 - x;
  }
  const double shaped = applyMidiCurve(x, static_cast<MidiCurve>(slot.curve));
  const double lo = clampDouble(static_cast<double>(slot.minNorm), 0.0, 1.0);
  const double hi = clampDouble(static_cast<double>(slot.maxNorm), lo, 1.0);
  return clampDouble(lo + shaped * (hi - lo), 0.0, 1.0);
}

inline bool midiSlotMatchesChannelAndCc(
    const MorseMidiSlot& slot,
    uint8_t channel1Based,
    uint8_t cc,
    uint8_t globalChannelFilter) noexcept {
  if (!slot.enabled) return false;
  if (slot.cc != cc) return false;
  if (globalChannelFilter != kMidiChannelOmni && channel1Based != globalChannelFilter) {
    return false;
  }
  if (slot.channel != kMidiChannelOmni && channel1Based != slot.channel) {
    return false;
  }
  return true;
}

inline const char* midiActionName(MidiActionId action) noexcept {
  switch (action) {
    case MidiActionId::TapTempo:              return "Tap Tempo";
    case MidiActionId::PrevPreset:            return "Prev Preset";
    case MidiActionId::NextPreset:            return "Next Preset";
    case MidiActionId::RestartPattern:        return "Restart Pattern";
    case MidiActionId::TogglePerformanceMode: return "Performance Mode";
    case MidiActionId::SelectBankA:           return "Select Bank A";
    case MidiActionId::SelectBankB:           return "Select Bank B";
    case MidiActionId::ToggleBankAB:          return "Toggle Bank A/B";
    default:                                  return "None";
  }
}

inline const char* midiModeName(MidiSlotMode mode) noexcept {
  switch (mode) {
    case MidiSlotMode::Direct:    return "Direct";
    case MidiSlotMode::Absolute:  return "Absolute";
    case MidiSlotMode::Momentary: return "Momentary";
    case MidiSlotMode::Toggle:    return "Toggle";
    case MidiSlotMode::Trigger:   return "Trigger";
    default:                      return "Direct";
  }
}

inline const char* midiCurveName(MidiCurve curve) noexcept {
  switch (curve) {
    case MidiCurve::Linear:  return "Linear";
    case MidiCurve::EaseIn:  return "Ease-In";
    case MidiCurve::EaseOut: return "Ease-Out";
    case MidiCurve::SCurve:  return "S-Curve";
    default:                 return "Linear";
  }
}

inline const char* midiTargetDisplayName(uint8_t targetKind, uint32_t targetId) noexcept {
  if (targetKind == static_cast<uint8_t>(MidiTargetKind::Parameter)) {
    const int32_t idx = paramIdToIndex(targetId);
    if (idx >= 0) return kParameterSpecs[idx].shortName;
    return "Param";
  }
  return midiActionName(static_cast<MidiActionId>(targetId));
}

} // namespace morse_plugin

#endif /* MORSE_MIDI_MAPPING_H */
