// AUTO-GENERATED FILE — DO NOT EDIT MANUALLY.
// Source of Truth: shared/midi/morse_midi_schema.json
// Regenerate via:  npm run midi:contract:generate
#ifndef MORSE_MIDI_CONTRACT_GENERATED_H
#define MORSE_MIDI_CONTRACT_GENERATED_H

#include <cstdint>

namespace morse_plugin {

static constexpr int32_t kMidiContractVersion = 2;
static constexpr int32_t kMaxMidiSlots = 24;
static constexpr int32_t kMaxMidiMonitorEntries = 8;
static constexpr int32_t kMaxUserPresetSlots = 12;
static constexpr int32_t kMidiCcMaxAssignable = 119;
static constexpr int32_t kMidiCcReservedMin = 120;
static constexpr int32_t kMidiCcReservedMax = 127;
static constexpr uint8_t kMidiCcUnassigned = 255u;
static constexpr uint8_t kMidiChannelOmni = 0u;
static constexpr uint32_t kParamMidiSlotBase = 1000u;
static constexpr double kMidiOutputMinDb = -24.0;
static constexpr double kMidiOutputMaxDb = 12.0;
static constexpr double kMidiOutputSafeMinDb = -18.0;
static constexpr double kMidiOutputSafeMaxDb = 0.0;
static constexpr double kMidiOutputSafeMinNorm = (-18.0 - (-24.0)) / 36.0;
static constexpr double kMidiOutputSafeMaxNorm = (0.0 - (-24.0)) / 36.0;

// Canonical Performance Lock Bitmask (preserves selected params across preset/PC loads)
static constexpr uint32_t kPerfLockNone = 0u;
static constexpr uint32_t kPerfLockBpm = 1u << 0;
static constexpr uint32_t kPerfLockSync = 1u << 1;
static constexpr uint32_t kPerfLockDivision = 1u << 2;
static constexpr uint32_t kPerfLockDepth = 1u << 3;
static constexpr uint32_t kPerfLockMix = 1u << 4;
static constexpr uint32_t kPerfLockOutput = 1u << 5;
static constexpr uint32_t kPerfLockBypass = 1u << 6;
static constexpr uint32_t kPerfLockMidiProfile = 1u << 7;
static constexpr uint32_t kPerfLockAllMask = 0xFFu;

enum class MidiTargetKind : uint8_t {
  Parameter = 0,
  Action = 1,
  None = 2,
};

enum class MidiSlotMode : uint8_t {
  Direct = 0,
  Absolute = 1,
  Momentary = 2,
  Toggle = 3,
  Trigger = 4,
};
static constexpr int32_t kNumMidiSlotModes = 5;

enum class MidiCurve : uint8_t {
  Linear = 0,
  EaseIn = 1,
  EaseOut = 2,
  SCurve = 3,
};
static constexpr int32_t kNumMidiCurves = 4;

enum class MidiActionId : uint32_t {
  None = 0,
  TapTempo = 1,
  PrevPreset = 2,
  NextPreset = 3,
  RestartPattern = 4,
  TogglePerformanceMode = 5,
  SelectBankA = 6,
  SelectBankB = 7,
  ToggleBankAB = 8,
  ToggleBypass = 9,
  SetBypassOn = 10,
  SetBypassOff = 11,
  ToggleSync = 12,
  ToggleQuantize = 13,
};
static constexpr uint32_t kMaxMidiActionId = 13u;

enum class MidiEventSource : uint8_t {
  None = 0,
  MidiController = 1,
  HostParamChange = 2,
  HostAutomation = 3,
  SimulatedTest = 4,
  ProgramChange = 5,
};

enum class MidiLearnStatus : uint8_t {
  Idle = 0,
  Armed = 1,
  Learned = 2,
  RejectedReservedCc = 3,
  UnsupportedByHost = 4,
  Cancelled = 5,
};

enum class BuiltinMidiProfileId : uint8_t {
  Empty = 0,
  MorsePerformanceDefault = 1,
  TwoFootswitches = 2,
  FourFootswitches = 3,
  ExpressionPedal = 4,
  KeyboardController = 5,
  Custom = 6,
};
static constexpr int32_t kBuiltinMidiProfileCount = 6;

struct MorseMidiCanonicalSlotSpec {
  uint8_t channel;
  uint8_t cc;
  uint8_t targetKind;
  uint32_t targetId;
  uint8_t mode;
  uint8_t curve;
  uint8_t invert;
  uint8_t pickup;
  float minNorm;
  float maxNorm;
};

inline const char* builtinMidiProfileName(BuiltinMidiProfileId id) noexcept {
  switch (id) {
    case BuiltinMidiProfileId::Empty: return "Empty";
    case BuiltinMidiProfileId::MorsePerformanceDefault: return "MORSE Performance Default";
    case BuiltinMidiProfileId::TwoFootswitches: return "Two Footswitches";
    case BuiltinMidiProfileId::FourFootswitches: return "Four Footswitches";
    case BuiltinMidiProfileId::ExpressionPedal: return "Expression Pedal";
    case BuiltinMidiProfileId::KeyboardController: return "Keyboard Controller";
    default: return "Custom Profile";
  }
}

static constexpr MorseMidiCanonicalSlotSpec kBuiltinProfileSlots_MorsePerformanceDefault[20] = {
  { 0u, 11u, 0u, 108u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 20u, 0u, 111u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 21u, 0u, 105u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 22u, 0u, 106u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 23u, 0u, 107u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 24u, 0u, 110u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 25u, 0u, 104u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 26u, 0u, 103u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 27u, 0u, 109u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 28u, 0u, 112u, 0u, 0u, 0u, 0u, 0.1666667f, 0.6666667f },
  { 0u, 29u, 0u, 114u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 80u, 0u, 100u, 3u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 81u, 0u, 115u, 3u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 82u, 0u, 116u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 83u, 0u, 117u, 3u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 85u, 1u, 1u, 4u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 86u, 1u, 2u, 4u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 87u, 1u, 3u, 4u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 88u, 1u, 4u, 4u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 89u, 1u, 5u, 4u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
};

static constexpr MorseMidiCanonicalSlotSpec kBuiltinProfileSlots_TwoFootswitches[2] = {
  { 0u, 80u, 0u, 100u, 3u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 81u, 0u, 115u, 3u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
};

static constexpr MorseMidiCanonicalSlotSpec kBuiltinProfileSlots_FourFootswitches[4] = {
  { 0u, 80u, 0u, 100u, 3u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 81u, 0u, 115u, 3u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 85u, 1u, 1u, 4u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 87u, 1u, 3u, 4u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
};

static constexpr MorseMidiCanonicalSlotSpec kBuiltinProfileSlots_ExpressionPedal[4] = {
  { 0u, 11u, 0u, 108u, 0u, 3u, 0u, 1u, 0.0000000f, 1.0000000f },
  { 0u, 1u, 0u, 111u, 0u, 0u, 0u, 1u, 0.0000000f, 1.0000000f },
  { 0u, 7u, 0u, 112u, 0u, 2u, 0u, 1u, 0.1666667f, 0.6666667f },
  { 0u, 80u, 0u, 100u, 3u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
};

static constexpr MorseMidiCanonicalSlotSpec kBuiltinProfileSlots_KeyboardController[7] = {
  { 0u, 1u, 0u, 108u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 74u, 0u, 105u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 71u, 0u, 110u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 73u, 0u, 106u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 72u, 0u, 107u, 0u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 64u, 0u, 100u, 2u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
  { 0u, 81u, 0u, 115u, 3u, 0u, 0u, 0u, 0.0000000f, 1.0000000f },
};

inline const MorseMidiCanonicalSlotSpec* getBuiltinMidiProfileSlots(BuiltinMidiProfileId id, int32_t& outCount) noexcept {
  switch (id) {
    case BuiltinMidiProfileId::Empty: outCount = 0; return nullptr;
    case BuiltinMidiProfileId::MorsePerformanceDefault: outCount = 20; return kBuiltinProfileSlots_MorsePerformanceDefault;
    case BuiltinMidiProfileId::TwoFootswitches: outCount = 2; return kBuiltinProfileSlots_TwoFootswitches;
    case BuiltinMidiProfileId::FourFootswitches: outCount = 4; return kBuiltinProfileSlots_FourFootswitches;
    case BuiltinMidiProfileId::ExpressionPedal: outCount = 4; return kBuiltinProfileSlots_ExpressionPedal;
    case BuiltinMidiProfileId::KeyboardController: outCount = 7; return kBuiltinProfileSlots_KeyboardController;
    default: outCount = 0; return nullptr;
  }
}

} // namespace morse_plugin

#endif /* MORSE_MIDI_CONTRACT_GENERATED_H */
