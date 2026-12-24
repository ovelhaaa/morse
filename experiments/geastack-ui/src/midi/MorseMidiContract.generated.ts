/**
 * AUTO-GENERATED FILE — DO NOT EDIT MANUALLY.
 * Source of Truth: shared/midi/morse_midi_schema.json
 * Regenerate via:  npm run midi:contract:generate
 * 100% GeaStack-strict (flat primitive constants and functions only).
 */

export const MIDI_CONTRACT_VERSION = 2;
export const MAX_MIDI_SLOTS = 24;
export const MAX_MIDI_MONITOR_ENTRIES = 8;
export const MAX_USER_PRESET_SLOTS = 12;
export const MIDI_CC_MAX_ASSIGNABLE = 119;
export const MIDI_CC_RESERVED_MIN = 120;
export const MIDI_CC_RESERVED_MAX = 127;
export const MIDI_CC_UNASSIGNED = 255;
export const MIDI_CHANNEL_OMNI = 0;
export const MIDI_SLOT_PARAM_BASE = 1000;
export const MIDI_OUTPUT_SAFE_MIN_NORM = 0.16666666666666666;
export const MIDI_OUTPUT_SAFE_MAX_NORM = 0.6666666666666666;

// Canonical MIDI Target Kinds (identical to C++ MidiTargetKind)
export const MIDI_TARGET_PARAMETER = 0;
export const MIDI_TARGET_ACTION = 1;
export const MIDI_TARGET_NONE = 2;

// Canonical MIDI Slot Modes (identical to C++ MidiSlotMode)
export const MIDI_MODE_DIRECT = 0;
export const MIDI_MODE_ABSOLUTE = 1;
export const MIDI_MODE_MOMENTARY = 2;
export const MIDI_MODE_TOGGLE = 3;
export const MIDI_MODE_TRIGGER = 4;
export const NUM_MIDI_MODES = 5;

// Canonical MIDI Curves (identical to C++ MidiCurve)
export const MIDI_CURVE_LINEAR = 0;
export const MIDI_CURVE_EASE_IN = 1;
export const MIDI_CURVE_EASE_OUT = 2;
export const MIDI_CURVE_S_CURVE = 3;
export const NUM_MIDI_CURVES = 4;

// Canonical MIDI Discrete Actions (identical to C++ MidiActionId)
export const MIDI_ACTION_NONE = 0;
export const MIDI_ACTION_TAP_TEMPO = 1;
export const MIDI_ACTION_PREV_PRESET = 2;
export const MIDI_ACTION_NEXT_PRESET = 3;
export const MIDI_ACTION_RESTART_PATTERN = 4;
export const MIDI_ACTION_TOGGLE_PERF_MODE = 5;
export const MIDI_ACTION_SELECT_BANK_A = 6;
export const MIDI_ACTION_SELECT_BANK_B = 7;
export const MIDI_ACTION_TOGGLE_BANK_AB = 8;
export const MIDI_ACTION_TOGGLE_BYPASS = 9;
export const MIDI_ACTION_SET_BYPASS_ON = 10;
export const MIDI_ACTION_SET_BYPASS_OFF = 11;
export const MIDI_ACTION_TOGGLE_SYNC = 12;
export const MIDI_ACTION_TOGGLE_QUANTIZE = 13;
export const NUM_MIDI_ACTIONS = 14;

// Canonical Built-in MIDI Profiles (identical to C++ BuiltinMidiProfileId)
export const MIDI_PROFILE_EMPTY = 0;
export const MIDI_PROFILE_DEFAULT = 1;
export const MIDI_PROFILE_TWO_FOOT = 2;
export const MIDI_PROFILE_FOUR_FOOT = 3;
export const MIDI_PROFILE_EXPRESSION = 4;
export const MIDI_PROFILE_KEYBOARD = 5;
export const MIDI_PROFILE_CUSTOM = 6;
export const NUM_MIDI_PROFILES = 6;

// Canonical Honest MIDI Monitor Sources (identical to C++ MidiEventSource)
export const MIDI_SRC_NONE = 0;
export const MIDI_SRC_MIDI_CONTROLLER = 1;
export const MIDI_SRC_HOST_PARAM_CHANGE = 2;
export const MIDI_SRC_HOST_AUTOMATION = 3;
export const MIDI_SRC_SIMULATED_TEST = 4;
export const MIDI_SRC_PROGRAM_CHANGE = 5;

// Canonical MIDI Learn Statuses (identical to C++ MidiLearnStatus)
export const LEARN_IDLE = 0;
export const LEARN_ARMED = 1;
export const LEARN_CAPTURED = 2;
export const LEARN_REJECTED_RESERVED = 3;
export const LEARN_UNSUPPORTED_BY_HOST = 4;
export const LEARN_CANCELLED = 5;

// Canonical Performance Lock Bitmask (identical to C++ kPerfLock*)
export const PERF_LOCK_BPM = 1 << 0;
export const PERF_LOCK_SYNC = 1 << 1;
export const PERF_LOCK_DIVISION = 1 << 2;
export const PERF_LOCK_DEPTH = 1 << 3;
export const PERF_LOCK_MIX = 1 << 4;
export const PERF_LOCK_OUTPUT = 1 << 5;
export const PERF_LOCK_BYPASS = 1 << 6;
export const PERF_LOCK_MIDI_PROFILE = 1 << 7;
export const PERF_LOCK_ALL = 0xff;

export function getCanonicalMidiProfileName(profileId: number): string {
  if (profileId === MIDI_PROFILE_EMPTY) return 'EMPTY (NO MIDI)';
  if (profileId === MIDI_PROFILE_DEFAULT) return 'MORSE PERFORMANCE';
  if (profileId === MIDI_PROFILE_TWO_FOOT) return 'TWO FOOTSWITCHES';
  if (profileId === MIDI_PROFILE_FOUR_FOOT) return 'FOUR FOOTSWITCHES';
  if (profileId === MIDI_PROFILE_EXPRESSION) return 'EXPRESSION PEDAL';
  if (profileId === MIDI_PROFILE_KEYBOARD) return 'KEYBOARD CTRL';
  return 'CUSTOM PROFILE';
}

export function getCanonicalMidiProfileDesc(profileId: number): string {
  if (profileId === MIDI_PROFILE_EMPTY) return 'NO ACTIVE CC SLOTS. MANUAL ASSIGN OR LEARN.';
  if (profileId === MIDI_PROFILE_DEFAULT) return 'CC11 DEPTH, CC20-29 PARAMS, CC80-89 FOOTSWITCHES.';
  if (profileId === MIDI_PROFILE_TWO_FOOT) return 'FS1 (CC80) BYPASS TOGGLE  |  FS2 (CC81) BANK A/B.';
  if (profileId === MIDI_PROFILE_FOUR_FOOT) return 'CC80 BYPASS, CC81 BANK A/B, CC85 TAP, CC87 NEXT PST.';
  if (profileId === MIDI_PROFILE_EXPRESSION) return 'CC11 DEPTH (S-CURVE), CC1 MIX, CC7 OUTPUT, CC80 BYP.';
  if (profileId === MIDI_PROFILE_KEYBOARD) return 'CC1 DEPTH, CC74 GATE, CC71 SWING, CC73/72 ENV, CC64.';
  return 'USER CUSTOMIZED MIDI ROUTING PROFILE.';
}

export function getCanonicalMidiModeLabel(mode: number): string {
  if (mode === MIDI_MODE_DIRECT) return 'DIRECT';
  if (mode === MIDI_MODE_ABSOLUTE) return 'ABSOL';
  if (mode === MIDI_MODE_MOMENTARY) return 'MOMENT';
  if (mode === MIDI_MODE_TOGGLE) return 'TOGGLE';
  if (mode === MIDI_MODE_TRIGGER) return 'TRIG';
  return 'DIRECT';
}

export function getCanonicalMidiCurveLabel(curve: number): string {
  if (curve === MIDI_CURVE_LINEAR) return 'LINEAR';
  if (curve === MIDI_CURVE_EASE_IN) return 'EASE IN';
  if (curve === MIDI_CURVE_EASE_OUT) return 'EASE OUT';
  if (curve === MIDI_CURVE_S_CURVE) return 'S-CURVE';
  return 'LINEAR';
}

export function getCanonicalMidiSourceLabel(src: number): string {
  if (src === MIDI_SRC_NONE) return '---';
  if (src === MIDI_SRC_MIDI_CONTROLLER) return 'MIDI CC';
  if (src === MIDI_SRC_HOST_PARAM_CHANGE) return 'HOST PRM';
  if (src === MIDI_SRC_HOST_AUTOMATION) return 'HOST AUT';
  if (src === MIDI_SRC_SIMULATED_TEST) return 'SIM TEST';
  if (src === MIDI_SRC_PROGRAM_CHANGE) return 'PGM CHG';
  return '---';
}

export function getCanonicalMidiActionLabel(actionId: number): string {
  if (actionId === MIDI_ACTION_NONE) return 'UNASSIGNED';
  if (actionId === MIDI_ACTION_TAP_TEMPO) return 'TAP TEMPO';
  if (actionId === MIDI_ACTION_PREV_PRESET) return 'PREV PST';
  if (actionId === MIDI_ACTION_NEXT_PRESET) return 'NEXT PST';
  if (actionId === MIDI_ACTION_RESTART_PATTERN) return 'RESTART';
  if (actionId === MIDI_ACTION_TOGGLE_PERF_MODE) return 'PERF MODE';
  if (actionId === MIDI_ACTION_SELECT_BANK_A) return 'BANK A';
  if (actionId === MIDI_ACTION_SELECT_BANK_B) return 'BANK B';
  if (actionId === MIDI_ACTION_TOGGLE_BANK_AB) return 'TGL BANK';
  if (actionId === MIDI_ACTION_TOGGLE_BYPASS) return 'TGL BYPASS';
  if (actionId === MIDI_ACTION_SET_BYPASS_ON) return 'BYPASS ON';
  if (actionId === MIDI_ACTION_SET_BYPASS_OFF) return 'BYPASS OFF';
  if (actionId === MIDI_ACTION_TOGGLE_SYNC) return 'TGL SYNC';
  if (actionId === MIDI_ACTION_TOGGLE_QUANTIZE) return 'TGL QUANT';
  return 'UNASSIGNED';
}

export function getCanonicalPerfLockLabel(bitIdx: number): string {
  if (bitIdx === 0) return 'BPM';
  if (bitIdx === 1) return 'SYNC';
  if (bitIdx === 2) return 'DIVISION';
  if (bitIdx === 3) return 'DEPTH';
  if (bitIdx === 4) return 'MIX';
  if (bitIdx === 5) return 'OUTPUT';
  if (bitIdx === 6) return 'BYPASS';
  if (bitIdx === 7) return 'MIDI PROFILE';
  return 'MIDI PROFILE';
}

export function getCanonicalBuiltinProfileSlotCount(profileId: number): number {
  if (profileId === MIDI_PROFILE_EMPTY) return 0;
  if (profileId === MIDI_PROFILE_DEFAULT) return 20;
  if (profileId === MIDI_PROFILE_TWO_FOOT) return 2;
  if (profileId === MIDI_PROFILE_FOUR_FOOT) return 4;
  if (profileId === MIDI_PROFILE_EXPRESSION) return 4;
  if (profileId === MIDI_PROFILE_KEYBOARD) return 7;
  return 0;
}

export interface CanonicalMidiSlotSink {
  setSlot(
    idx: number,
    enabled: number,
    ch: number,
    cc: number,
    kind: number,
    targetId: number,
    mode: number,
    curve: number,
    invert: number,
    pickup: number,
    minNorm: number,
    maxNorm: number
  ): void;
}

export function populateCanonicalBuiltinProfile(profileId: number, sink: CanonicalMidiSlotSink): void {
  if (profileId === MIDI_PROFILE_DEFAULT) {
    sink.setSlot(0, 1, 0, 11, 0, 108, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(1, 1, 0, 20, 0, 111, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(2, 1, 0, 21, 0, 105, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(3, 1, 0, 22, 0, 106, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(4, 1, 0, 23, 0, 107, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(5, 1, 0, 24, 0, 110, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(6, 1, 0, 25, 0, 104, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(7, 1, 0, 26, 0, 103, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(8, 1, 0, 27, 0, 109, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(9, 1, 0, 28, 0, 112, 0, 0, 0, 0, MIDI_OUTPUT_SAFE_MIN_NORM, MIDI_OUTPUT_SAFE_MAX_NORM);
    sink.setSlot(10, 1, 0, 29, 0, 114, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(11, 1, 0, 80, 0, 100, 3, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(12, 1, 0, 81, 0, 115, 3, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(13, 1, 0, 82, 0, 116, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(14, 1, 0, 83, 0, 117, 3, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(15, 1, 0, 85, 1, 1, 4, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(16, 1, 0, 86, 1, 2, 4, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(17, 1, 0, 87, 1, 3, 4, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(18, 1, 0, 88, 1, 4, 4, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(19, 1, 0, 89, 1, 5, 4, 0, 0, 0, 0.0, 1.0);
    return;
  }
  if (profileId === MIDI_PROFILE_TWO_FOOT) {
    sink.setSlot(0, 1, 0, 80, 0, 100, 3, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(1, 1, 0, 81, 0, 115, 3, 0, 0, 0, 0.0, 1.0);
    return;
  }
  if (profileId === MIDI_PROFILE_FOUR_FOOT) {
    sink.setSlot(0, 1, 0, 80, 0, 100, 3, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(1, 1, 0, 81, 0, 115, 3, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(2, 1, 0, 85, 1, 1, 4, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(3, 1, 0, 87, 1, 3, 4, 0, 0, 0, 0.0, 1.0);
    return;
  }
  if (profileId === MIDI_PROFILE_EXPRESSION) {
    sink.setSlot(0, 1, 0, 11, 0, 108, 0, 3, 0, 1, 0.0, 1.0);
    sink.setSlot(1, 1, 0, 1, 0, 111, 0, 0, 0, 1, 0.0, 1.0);
    sink.setSlot(2, 1, 0, 7, 0, 112, 0, 2, 0, 1, MIDI_OUTPUT_SAFE_MIN_NORM, MIDI_OUTPUT_SAFE_MAX_NORM);
    sink.setSlot(3, 1, 0, 80, 0, 100, 3, 0, 0, 0, 0.0, 1.0);
    return;
  }
  if (profileId === MIDI_PROFILE_KEYBOARD) {
    sink.setSlot(0, 1, 0, 1, 0, 108, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(1, 1, 0, 74, 0, 105, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(2, 1, 0, 71, 0, 110, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(3, 1, 0, 73, 0, 106, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(4, 1, 0, 72, 0, 107, 0, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(5, 1, 0, 64, 0, 100, 2, 0, 0, 0, 0.0, 1.0);
    sink.setSlot(6, 1, 0, 81, 0, 115, 3, 0, 0, 0, 0.0, 1.0);
    return;
  }
}
