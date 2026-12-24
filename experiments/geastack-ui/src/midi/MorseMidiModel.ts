/**
 * MORSE M3.2 — Canonical MIDI, Performance Lock & User Presets UI Model
 * (100% GeaStack-strict: flat typed arrays, zero closures, zero dynamic maps)
 *
 * Mirrors the exact C++20 structures in:
 *   - plugin/common/midi/MorseMidiMapping.h
 *   - plugin/common/midi/MorseMidiProfile.h
 *   - plugin/common/midi/MorseMidiTelemetry.h
 *   - plugin/common/midi/MorseMidiLearn.h
 */

import { clamp01, clampRange } from '../geapanel/Geometry';

export const MAX_MIDI_SLOTS = 24;
export const MAX_MIDI_MONITOR_ENTRIES = 8;
export const NUM_MIDI_PROFILES = 6;
export const MAX_USER_PRESET_SLOTS = 12;

// MIDI Target Kind (matches plugin/common/midi/MorseMidiMapping.h)
export const MIDI_TARGET_NONE = 0;
export const MIDI_TARGET_PARAMETER = 1;
export const MIDI_TARGET_ACTION = 2;

// MIDI Slot Mode (matches MorseMidiMapping.h)
export const MIDI_MODE_CONTINUOUS = 0;
export const MIDI_MODE_DIRECT = 1;
export const MIDI_MODE_ABSOLUTE = 2;
export const MIDI_MODE_MOMENTARY = 3;
export const MIDI_MODE_TOGGLE = 4;
export const MIDI_MODE_TRIGGER = 5;
export const NUM_MIDI_MODES = 6;

// MIDI Expression Curves (matches MorseMidiMapping.h)
export const MIDI_CURVE_LINEAR = 0;
export const MIDI_CURVE_EASE_IN = 1;
export const MIDI_CURVE_EASE_OUT = 2;
export const MIDI_CURVE_S_CURVE = 3;
export const NUM_MIDI_CURVES = 4;

// MIDI Discrete Actions (matches MorseMidiMapping.h)
export const MIDI_ACTION_NONE = 0;
export const MIDI_ACTION_TOGGLE_BYPASS = 1;
export const MIDI_ACTION_SET_BYPASS_ON = 2;
export const MIDI_ACTION_SET_BYPASS_OFF = 3;
export const MIDI_ACTION_SELECT_BANK_A = 4;
export const MIDI_ACTION_SELECT_BANK_B = 5;
export const MIDI_ACTION_TOGGLE_BANK_AB = 6;
export const MIDI_ACTION_NEXT_PRESET = 7;
export const MIDI_ACTION_PREV_PRESET = 8;
export const MIDI_ACTION_TAP_TEMPO = 9;
export const MIDI_ACTION_RESTART_PATTERN = 10;
export const MIDI_ACTION_TOGGLE_SYNC = 11;
export const MIDI_ACTION_TOGGLE_QUANTIZE = 12;
export const NUM_MIDI_ACTIONS = 13;

// MIDI Built-in Profiles (matches MorseMidiProfile.h)
export const MIDI_PROFILE_EMPTY = 0;
export const MIDI_PROFILE_DEFAULT = 1;
export const MIDI_PROFILE_TWO_FOOT = 2;
export const MIDI_PROFILE_FOUR_FOOT = 3;
export const MIDI_PROFILE_EXPRESSION = 4;
export const MIDI_PROFILE_KEYBOARD = 5;

// Honest MIDI Monitor Event Sources (matches MorseMidiTelemetry.h)
export const MIDI_SRC_NONE = 0;
export const MIDI_SRC_MIDI_CONTROLLER = 1;
export const MIDI_SRC_HOST_PARAM_CHANGE = 2;
export const MIDI_SRC_HOST_AUTOMATION = 3;
export const MIDI_SRC_SIMULATED_TEST = 4;
export const MIDI_SRC_PROGRAM_CHANGE = 5;

// MIDI Learn States (matches MorseMidiLearn.h)
export const LEARN_IDLE = 0;
export const LEARN_ARMED = 1;
export const LEARN_CAPTURED = 2;
export const LEARN_REJECTED_RESERVED = 3;

// Performance Lock Bitmask (matches MorseMidiMapping.h)
export const PERF_LOCK_BPM = 1 << 0;
export const PERF_LOCK_SYNC = 1 << 1;
export const PERF_LOCK_DIVISION = 1 << 2;
export const PERF_LOCK_DEPTH = 1 << 3;
export const PERF_LOCK_MIX = 1 << 4;
export const PERF_LOCK_OUTPUT = 1 << 5;
export const PERF_LOCK_BYPASS = 1 << 6;
export const PERF_LOCK_MIDI_PROFILE = 1 << 7;
export const PERF_LOCK_ALL = 0xff;

// UI Flags Bitmask (persisted in v2 state)
export const UI_FLAG_PERFORMANCE_MODE = 1 << 0;
export const UI_FLAG_LOCK_GRID = 1 << 1;

// MIDI Settings Overlay Tabs
export const MIDI_TAB_ASSIGN = 0;
export const MIDI_TAB_EXPR = 1;
export const MIDI_TAB_FOOT = 2;
export const MIDI_TAB_PGM = 3;
export const MIDI_TAB_MONITOR = 4;
export const MIDI_TAB_PROFILES = 5;
export const NUM_MIDI_TABS = 6;

// Canonical Param IDs for MIDI mapping
const P_BYPASS = 100;
const P_SYNC = 101;
const P_BPM = 102;
const P_DIVISION = 103;
const P_STEPS = 104;
const P_GATE = 105;
const P_ATTACK = 106;
const P_RELEASE = 107;
const P_DEPTH = 108;
const P_SHAPE = 109;
const P_SWING = 110;
const P_MIX = 111;
const P_OUTPUT = 112;
const P_STEREO_MODE = 113;
const P_STEREO_OFFSET = 114;
const P_PATTERN = 115;
const P_CHAIN = 116;
const P_QUANTIZE = 117;

// Conservative Output MIDI default (-18..0 dB in -24..+12 dB normalized domain)
export const MIDI_OUTPUT_SAFE_MIN_NORM = 6.0 / 36.0;
export const MIDI_OUTPUT_SAFE_MAX_NORM = 24.0 / 36.0;

export function isReservedMidiCc(cc: number): boolean {
  return cc >= 120 && cc <= 127;
}

export function isValidAssignableCc(cc: number): boolean {
  return cc >= 0 && cc <= 119;
}

export function applyMidiCurveTs(x: number, curve: number): number {
  const t = clamp01(x);
  if (curve === MIDI_CURVE_EASE_IN) return t * t;
  if (curve === MIDI_CURVE_EASE_OUT) {
    const inv = 1.0 - t;
    return 1.0 - inv * inv;
  }
  if (curve === MIDI_CURVE_S_CURVE) return t * t * (3.0 - 2.0 * t);
  return t;
}

export function mapMidiNormalizedTs(
  rawNorm: number,
  curve: number,
  invert: number,
  minNorm: number,
  maxNorm: number
): number {
  let t = clamp01(rawNorm);
  if (invert !== 0) t = 1.0 - t;
  t = applyMidiCurveTs(t, curve);
  const lo = clamp01(minNorm);
  const hi = clamp01(maxNorm);
  return clamp01(lo + t * (hi - lo));
}

export function getMidiProfileName(profileId: number): string {
  if (profileId === MIDI_PROFILE_EMPTY) return 'EMPTY (NO MIDI)';
  if (profileId === MIDI_PROFILE_DEFAULT) return 'MORSE PERFORMANCE';
  if (profileId === MIDI_PROFILE_TWO_FOOT) return 'TWO FOOTSWITCHES';
  if (profileId === MIDI_PROFILE_FOUR_FOOT) return 'FOUR FOOTSWITCHES';
  if (profileId === MIDI_PROFILE_EXPRESSION) return 'EXPRESSION PEDAL';
  if (profileId === MIDI_PROFILE_KEYBOARD) return 'KEYBOARD CTRL';
  return 'CUSTOM PROFILE';
}

export function getMidiProfileDesc(profileId: number): string {
  if (profileId === MIDI_PROFILE_EMPTY) return 'NO ACTIVE CC SLOTS. MANUAL ASSIGN OR LEARN.';
  if (profileId === MIDI_PROFILE_DEFAULT) return 'CC11 DEPTH, CC20-29 PARAMS, CC80-89 FOOTSWITCHES.';
  if (profileId === MIDI_PROFILE_TWO_FOOT) return 'FS1 (CC80) BYPASS TOGGLE  |  FS2 (CC81) BANK A/B.';
  if (profileId === MIDI_PROFILE_FOUR_FOOT) return 'CC80 BYPASS, CC81 A/B, CC82/83 PRESET, CC88 TAP.';
  if (profileId === MIDI_PROFILE_EXPRESSION) return 'CC11 DEPTH (S-CURVE) + CC20 MIX + PICKUP READY.';
  if (profileId === MIDI_PROFILE_KEYBOARD) return 'MOD CC1 DEPTH, CC74 GATE, CC71 MIX, CC73/72 ENV.';
  return 'USER CUSTOMIZED MIDI ROUTING PROFILE.';
}

export function getMidiModeLabel(mode: number): string {
  if (mode === MIDI_MODE_CONTINUOUS) return 'CONT';
  if (mode === MIDI_MODE_DIRECT) return 'DIRECT';
  if (mode === MIDI_MODE_ABSOLUTE) return 'ABSOL';
  if (mode === MIDI_MODE_MOMENTARY) return 'MOMENT';
  if (mode === MIDI_MODE_TOGGLE) return 'TOGGLE';
  if (mode === MIDI_MODE_TRIGGER) return 'TRIG';
  return 'CONT';
}

export function getMidiCurveLabel(curve: number): string {
  if (curve === MIDI_CURVE_LINEAR) return 'LINEAR';
  if (curve === MIDI_CURVE_EASE_IN) return 'EASE IN';
  if (curve === MIDI_CURVE_EASE_OUT) return 'EASE OUT';
  if (curve === MIDI_CURVE_S_CURVE) return 'S-CURVE';
  return 'LINEAR';
}

export function getMidiSourceLabel(src: number): string {
  if (src === MIDI_SRC_MIDI_CONTROLLER) return 'MIDI CC';
  if (src === MIDI_SRC_HOST_PARAM_CHANGE) return 'HOST PRM';
  if (src === MIDI_SRC_HOST_AUTOMATION) return 'HOST AUT';
  if (src === MIDI_SRC_SIMULATED_TEST) return 'SIM TEST';
  if (src === MIDI_SRC_PROGRAM_CHANGE) return 'PGM CHG';
  return '---';
}

export function getMidiTargetLabel(kind: number, targetId: number): string {
  if (kind === MIDI_TARGET_PARAMETER) {
    if (targetId === P_BYPASS) return 'BYPASS';
    if (targetId === P_SYNC) return 'SYNC';
    if (targetId === P_BPM) return 'BPM';
    if (targetId === P_DIVISION) return 'DIVISION';
    if (targetId === P_STEPS) return 'STEPS';
    if (targetId === P_GATE) return 'GATE';
    if (targetId === P_ATTACK) return 'ATTACK';
    if (targetId === P_RELEASE) return 'RELEASE';
    if (targetId === P_DEPTH) return 'DEPTH';
    if (targetId === P_SHAPE) return 'SHAPE';
    if (targetId === P_SWING) return 'SWING';
    if (targetId === P_MIX) return 'MIX';
    if (targetId === P_OUTPUT) return 'OUTPUT';
    if (targetId === P_STEREO_MODE) return 'STEREO';
    if (targetId === P_STEREO_OFFSET) return 'OFFSET';
    if (targetId === P_PATTERN) return 'BANK A/B';
    if (targetId === P_CHAIN) return 'CHAIN';
    if (targetId === P_QUANTIZE) return 'QUANTIZE';
    if (targetId === 118) return 'PRESET';
    return `PRM ${targetId}`;
  }
  if (kind === MIDI_TARGET_ACTION) {
    if (targetId === MIDI_ACTION_TOGGLE_BYPASS) return 'TGL BYPASS';
    if (targetId === MIDI_ACTION_SET_BYPASS_ON) return 'BYPASS ON';
    if (targetId === MIDI_ACTION_SET_BYPASS_OFF) return 'BYPASS OFF';
    if (targetId === MIDI_ACTION_SELECT_BANK_A) return 'BANK A';
    if (targetId === MIDI_ACTION_SELECT_BANK_B) return 'BANK B';
    if (targetId === MIDI_ACTION_TOGGLE_BANK_AB) return 'TGL BANK';
    if (targetId === MIDI_ACTION_NEXT_PRESET) return 'NEXT PST';
    if (targetId === MIDI_ACTION_PREV_PRESET) return 'PREV PST';
    if (targetId === MIDI_ACTION_TAP_TEMPO) return 'TAP TEMPO';
    if (targetId === MIDI_ACTION_RESTART_PATTERN) return 'RESTART';
    if (targetId === MIDI_ACTION_TOGGLE_SYNC) return 'TGL SYNC';
    if (targetId === MIDI_ACTION_TOGGLE_QUANTIZE) return 'TGL QUANT';
  }
  return 'UNASSIGNED';
}

export function getPerfLockLabel(bitIdx: number): string {
  if (bitIdx === 0) return 'BPM';
  if (bitIdx === 1) return 'SYNC';
  if (bitIdx === 2) return 'DIVISION';
  if (bitIdx === 3) return 'DEPTH';
  if (bitIdx === 4) return 'MIX';
  if (bitIdx === 5) return 'OUTPUT';
  if (bitIdx === 6) return 'BYPASS';
  return 'MIDI PROFILE';
}

export class MorseMidiUiModel {
  public midiEnabled: number = 1;
  public programChangeEnabled: number = 1;
  public channelFilter: number = 0; // 0 = Omni, 1..16
  public activeProfileId: number = MIDI_PROFILE_DEFAULT;
  public perfLockMask: number = 0;

  // Performance Mode UI state (strictly view-only, 0 DSP side-effects!)
  public performanceMode: number = 0;
  public lockGrid: number = 1; // default ON when entering Performance Mode

  // Modal UI navigation
  public activeMidiTab: number = MIDI_TAB_ASSIGN;
  public selectedSlotIndex: number = 0;

  // 24 flat MIDI slots
  public slotEnabled: Uint8Array = new Uint8Array(MAX_MIDI_SLOTS);
  public slotChannel: Uint8Array = new Uint8Array(MAX_MIDI_SLOTS);
  public slotCc: Uint8Array = new Uint8Array(MAX_MIDI_SLOTS);
  public slotTargetKind: Uint8Array = new Uint8Array(MAX_MIDI_SLOTS);
  public slotTargetId: Int32Array = new Int32Array(MAX_MIDI_SLOTS);
  public slotMode: Uint8Array = new Uint8Array(MAX_MIDI_SLOTS);
  public slotCurve: Uint8Array = new Uint8Array(MAX_MIDI_SLOTS);
  public slotInvert: Uint8Array = new Uint8Array(MAX_MIDI_SLOTS);
  public slotPickup: Uint8Array = new Uint8Array(MAX_MIDI_SLOTS);
  public slotMinNorm: Float64Array = new Float64Array(MAX_MIDI_SLOTS);
  public slotMaxNorm: Float64Array = new Float64Array(MAX_MIDI_SLOTS);

  // MIDI Learn state mirror
  public learnStatus: number = LEARN_IDLE;
  public learnTargetKind: number = MIDI_TARGET_NONE;
  public learnTargetId: number = 0;
  public learnMode: number = MIDI_MODE_CONTINUOUS;
  public learnCapturedChannel: number = 0;
  public learnCapturedCc: number = 0;
  public hostLiveLearnSeen: number = 0;

  // Honest MIDI Monitor ring buffer (8 most recent entries, index 0 = newest)
  public monCount: number = 0;
  public monTotalMidiEvents: number = 0;
  public monTotalHostParamEvents: number = 0;
  public monActivityFlash: number = 0;
  public monSource: Uint8Array = new Uint8Array(MAX_MIDI_MONITOR_ENTRIES);
  public monChannel: Int32Array = new Int32Array(MAX_MIDI_MONITOR_ENTRIES);
  public monCc: Int32Array = new Int32Array(MAX_MIDI_MONITOR_ENTRIES);
  public monValue: Int32Array = new Int32Array(MAX_MIDI_MONITOR_ENTRIES);
  public monTargetKind: Uint8Array = new Uint8Array(MAX_MIDI_MONITOR_ENTRIES);
  public monTargetId: Int32Array = new Int32Array(MAX_MIDI_MONITOR_ENTRIES);
  public monNorm: Float64Array = new Float64Array(MAX_MIDI_MONITOR_ENTRIES);
  public monPickupWait: Uint8Array = new Uint8Array(MAX_MIDI_MONITOR_ENTRIES);

  // User Preset List UI Mirror (up to 12 local/synced slots)
  public userPresetCount: number = 0;
  public userPresetSelected: number = -1;
  public userPresetFavoritesOnly: number = 0;
  public userPresetConfirmDeleteIdx: number = -1;
  public userPresetNames: string[] = [
    '', '', '', '', '', '', '', '', '', '', '', '',
  ];
  public userPresetFav: Uint8Array = new Uint8Array(MAX_USER_PRESET_SLOTS);
  public userPresetSteps: Int32Array = new Int32Array(MAX_USER_PRESET_SLOTS);
  public userPresetBpm: Float64Array = new Float64Array(MAX_USER_PRESET_SLOTS);
  public userPresetDiv: Int32Array = new Int32Array(MAX_USER_PRESET_SLOTS);
  public userPresetBaseFactory: Int32Array = new Int32Array(MAX_USER_PRESET_SLOTS);

  constructor() {
    this.loadBuiltinProfile(MIDI_PROFILE_DEFAULT);
    this.seedInitialUserPresets();
  }

  private seedInitialUserPresets(): void {
    // 2 example user slots ready for demonstration / UI inspection; users can add/rename/dup/delete
    this.userPresetCount = 2;
    this.userPresetNames[0] = 'STAGE CHOP A/B';
    this.userPresetFav[0] = 1;
    this.userPresetSteps[0] = 16;
    this.userPresetBpm[0] = 122.0;
    this.userPresetDiv[0] = 4;
    this.userPresetBaseFactory[0] = 2;

    this.userPresetNames[1] = 'AMBIENT SWELL';
    this.userPresetFav[1] = 0;
    this.userPresetSteps[1] = 16;
    this.userPresetBpm[1] = 96.0;
    this.userPresetDiv[1] = 3;
    this.userPresetBaseFactory[1] = 8;
  }

  public clearAllSlots(): void {
    for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
      this.slotEnabled[i] = 0;
      this.slotChannel[i] = 0;
      this.slotCc[i] = 0;
      this.slotTargetKind[i] = MIDI_TARGET_NONE;
      this.slotTargetId[i] = 0;
      this.slotMode[i] = MIDI_MODE_CONTINUOUS;
      this.slotCurve[i] = MIDI_CURVE_LINEAR;
      this.slotInvert[i] = 0;
      this.slotPickup[i] = 0;
      this.slotMinNorm[i] = 0.0;
      this.slotMaxNorm[i] = 1.0;
    }
  }

  public setSlot(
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
  ): void {
    if (idx < 0 || idx >= MAX_MIDI_SLOTS) return;
    if (enabled !== 0 && !isValidAssignableCc(cc)) return;
    this.slotEnabled[idx] = enabled !== 0 ? 1 : 0;
    this.slotChannel[idx] = clampRange(ch | 0, 0, 16);
    this.slotCc[idx] = clampRange(cc | 0, 0, 119);
    this.slotTargetKind[idx] = kind | 0;
    this.slotTargetId[idx] = targetId | 0;
    this.slotMode[idx] = clampRange(mode | 0, 0, NUM_MIDI_MODES - 1);
    this.slotCurve[idx] = clampRange(curve | 0, 0, NUM_MIDI_CURVES - 1);
    this.slotInvert[idx] = invert !== 0 ? 1 : 0;
    this.slotPickup[idx] = pickup !== 0 ? 1 : 0;
    this.slotMinNorm[idx] = clamp01(minNorm);
    this.slotMaxNorm[idx] = clamp01(maxNorm);
  }

  public loadBuiltinProfile(profileId: number): void {
    this.clearAllSlots();
    this.midiEnabled = 1;
    this.programChangeEnabled = 1;
    this.channelFilter = 0;
    this.activeProfileId = clampRange(profileId | 0, 0, NUM_MIDI_PROFILES - 1);
    this.selectedSlotIndex = 0;

    if (profileId === MIDI_PROFILE_EMPTY) {
      return;
    }

    if (profileId === MIDI_PROFILE_DEFAULT) {
      this.setSlot(0, 1, 0, 11, MIDI_TARGET_PARAMETER, P_DEPTH, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(1, 1, 0, 20, MIDI_TARGET_PARAMETER, P_MIX, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(2, 1, 0, 21, MIDI_TARGET_PARAMETER, P_GATE, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(3, 1, 0, 22, MIDI_TARGET_PARAMETER, P_SWING, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(4, 1, 0, 23, MIDI_TARGET_PARAMETER, P_ATTACK, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(5, 1, 0, 24, MIDI_TARGET_PARAMETER, P_RELEASE, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(6, 1, 0, 25, MIDI_TARGET_PARAMETER, P_OUTPUT, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 1, MIDI_OUTPUT_SAFE_MIN_NORM, MIDI_OUTPUT_SAFE_MAX_NORM);
      this.setSlot(7, 1, 0, 26, MIDI_TARGET_PARAMETER, P_DIVISION, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(8, 1, 0, 27, MIDI_TARGET_PARAMETER, P_SHAPE, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(9, 1, 0, 28, MIDI_TARGET_PARAMETER, P_STEREO_MODE, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(10, 1, 0, 29, MIDI_TARGET_PARAMETER, P_STEREO_OFFSET, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(11, 1, 0, 80, MIDI_TARGET_ACTION, MIDI_ACTION_TOGGLE_BYPASS, MIDI_MODE_TOGGLE, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(12, 1, 0, 81, MIDI_TARGET_ACTION, MIDI_ACTION_TOGGLE_BANK_AB, MIDI_MODE_TOGGLE, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(13, 1, 0, 82, MIDI_TARGET_ACTION, MIDI_ACTION_PREV_PRESET, MIDI_MODE_TRIGGER, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(14, 1, 0, 83, MIDI_TARGET_ACTION, MIDI_ACTION_NEXT_PRESET, MIDI_MODE_TRIGGER, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(15, 1, 0, 85, MIDI_TARGET_ACTION, MIDI_ACTION_SELECT_BANK_A, MIDI_MODE_TRIGGER, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(16, 1, 0, 86, MIDI_TARGET_ACTION, MIDI_ACTION_SELECT_BANK_B, MIDI_MODE_TRIGGER, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(17, 1, 0, 87, MIDI_TARGET_ACTION, MIDI_ACTION_TOGGLE_QUANTIZE, MIDI_MODE_TOGGLE, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(18, 1, 0, 88, MIDI_TARGET_ACTION, MIDI_ACTION_TAP_TEMPO, MIDI_MODE_TRIGGER, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(19, 1, 0, 89, MIDI_TARGET_ACTION, MIDI_ACTION_RESTART_PATTERN, MIDI_MODE_TRIGGER, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      return;
    }

    if (profileId === MIDI_PROFILE_TWO_FOOT) {
      this.setSlot(0, 1, 0, 80, MIDI_TARGET_ACTION, MIDI_ACTION_TOGGLE_BYPASS, MIDI_MODE_TOGGLE, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(1, 1, 0, 81, MIDI_TARGET_ACTION, MIDI_ACTION_TOGGLE_BANK_AB, MIDI_MODE_TOGGLE, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      return;
    }

    if (profileId === MIDI_PROFILE_FOUR_FOOT) {
      this.setSlot(0, 1, 0, 80, MIDI_TARGET_ACTION, MIDI_ACTION_TOGGLE_BYPASS, MIDI_MODE_TOGGLE, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(1, 1, 0, 81, MIDI_TARGET_ACTION, MIDI_ACTION_TOGGLE_BANK_AB, MIDI_MODE_TOGGLE, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(2, 1, 0, 82, MIDI_TARGET_ACTION, MIDI_ACTION_PREV_PRESET, MIDI_MODE_TRIGGER, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(3, 1, 0, 83, MIDI_TARGET_ACTION, MIDI_ACTION_NEXT_PRESET, MIDI_MODE_TRIGGER, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      this.setSlot(4, 1, 0, 88, MIDI_TARGET_ACTION, MIDI_ACTION_TAP_TEMPO, MIDI_MODE_TRIGGER, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
      return;
    }

    if (profileId === MIDI_PROFILE_EXPRESSION) {
      this.setSlot(0, 1, 0, 11, MIDI_TARGET_PARAMETER, P_DEPTH, MIDI_MODE_CONTINUOUS, MIDI_CURVE_S_CURVE, 0, 1, 0.0, 1.0);
      this.setSlot(1, 1, 0, 20, MIDI_TARGET_PARAMETER, P_MIX, MIDI_MODE_CONTINUOUS, MIDI_CURVE_EASE_OUT, 0, 1, 0.0, 1.0);
      this.setSlot(2, 1, 0, 21, MIDI_TARGET_PARAMETER, P_GATE, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.15, 0.95);
      return;
    }

    // MIDI_PROFILE_KEYBOARD
    this.setSlot(0, 1, 0, 1, MIDI_TARGET_PARAMETER, P_DEPTH, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
    this.setSlot(1, 1, 0, 74, MIDI_TARGET_PARAMETER, P_GATE, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
    this.setSlot(2, 1, 0, 71, MIDI_TARGET_PARAMETER, P_MIX, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
    this.setSlot(3, 1, 0, 73, MIDI_TARGET_PARAMETER, P_ATTACK, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
    this.setSlot(4, 1, 0, 72, MIDI_TARGET_PARAMETER, P_RELEASE, MIDI_MODE_CONTINUOUS, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
    this.setSlot(5, 1, 0, 64, MIDI_TARGET_ACTION, MIDI_ACTION_TOGGLE_BYPASS, MIDI_MODE_MOMENTARY, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
  }

  public getActiveSlotCount(): number {
    let n = 0;
    for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
      if (this.slotEnabled[i] !== 0) n += 1;
    }
    return n;
  }

  public findCcForParam(paramId: number): number {
    if (this.midiEnabled === 0) return -1;
    for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
      if (
        this.slotEnabled[i] !== 0 &&
        this.slotTargetKind[i] === MIDI_TARGET_PARAMETER &&
        this.slotTargetId[i] === paramId
      ) {
        return this.slotCc[i];
      }
    }
    return -1;
  }

  public countPerformanceLocks(): number {
    let n = 0;
    for (let b = 0; b < 8; b++) {
      if ((this.perfLockMask & (1 << b)) !== 0) n += 1;
    }
    return n;
  }

  public pushMonitorEntry(
    source: number,
    channel: number,
    cc: number,
    val: number,
    targetKind: number,
    targetId: number,
    norm: number,
    pickupWait: number
  ): void {
    // Shift down so index 0 is always newest
    for (let i = MAX_MIDI_MONITOR_ENTRIES - 1; i >= 1; i--) {
      this.monSource[i] = this.monSource[i - 1];
      this.monChannel[i] = this.monChannel[i - 1];
      this.monCc[i] = this.monCc[i - 1];
      this.monValue[i] = this.monValue[i - 1];
      this.monTargetKind[i] = this.monTargetKind[i - 1];
      this.monTargetId[i] = this.monTargetId[i - 1];
      this.monNorm[i] = this.monNorm[i - 1];
      this.monPickupWait[i] = this.monPickupWait[i - 1];
    }
    this.monSource[0] = source | 0;
    this.monChannel[0] = channel | 0;
    this.monCc[0] = cc | 0;
    this.monValue[0] = val | 0;
    this.monTargetKind[0] = targetKind | 0;
    this.monTargetId[0] = targetId | 0;
    this.monNorm[0] = clamp01(norm);
    this.monPickupWait[0] = pickupWait !== 0 ? 1 : 0;
    if (this.monCount < MAX_MIDI_MONITOR_ENTRIES) {
      this.monCount += 1;
    }
    if (
      source === MIDI_SRC_MIDI_CONTROLLER ||
      source === MIDI_SRC_PROGRAM_CHANGE ||
      source === MIDI_SRC_SIMULATED_TEST
    ) {
      this.monTotalMidiEvents += 1;
      this.monActivityFlash = 1;
    } else if (source === MIDI_SRC_HOST_PARAM_CHANGE || source === MIDI_SRC_HOST_AUTOMATION) {
      this.monTotalHostParamEvents += 1;
    }
  }

  public clearMonitor(): void {
    this.monCount = 0;
    this.monActivityFlash = 0;
  }

  public armLearn(kind: number, targetId: number, mode: number): void {
    this.learnStatus = LEARN_ARMED;
    this.learnTargetKind = kind | 0;
    this.learnTargetId = targetId | 0;
    this.learnMode = clampRange(mode | 0, 0, NUM_MIDI_MODES - 1);
  }

  public cancelLearn(): void {
    this.learnStatus = LEARN_IDLE;
    this.learnTargetKind = MIDI_TARGET_NONE;
    this.learnTargetId = 0;
  }

  public applyLearnCapture(channel: number, cc: number): boolean {
    if (this.learnStatus !== LEARN_ARMED) return false;
    if (isReservedMidiCc(cc) || !isValidAssignableCc(cc)) {
      this.learnStatus = LEARN_REJECTED_RESERVED;
      this.learnCapturedChannel = channel | 0;
      this.learnCapturedCc = cc | 0;
      return false;
    }

    const chSafe = clampRange(channel | 0, 0, 16);
    const ccSafe = clampRange(cc | 0, 0, 119);

    // Replace existing slot with same target, or conflict on same CC, or first empty slot
    let slotIdx = -1;
    for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
      if (
        this.slotEnabled[i] !== 0 &&
        this.slotTargetKind[i] === this.learnTargetKind &&
        this.slotTargetId[i] === this.learnTargetId
      ) {
        slotIdx = i;
        break;
      }
    }
    if (slotIdx < 0) {
      for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
        if (this.slotEnabled[i] !== 0 && this.slotCc[i] === ccSafe) {
          slotIdx = i;
          break;
        }
      }
    }
    if (slotIdx < 0) {
      for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
        if (this.slotEnabled[i] === 0) {
          slotIdx = i;
          break;
        }
      }
    }
    if (slotIdx < 0) slotIdx = this.selectedSlotIndex;

    // Remove duplicate CC binding on other slots
    for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
      if (i !== slotIdx && this.slotEnabled[i] !== 0 && this.slotCc[i] === ccSafe && this.slotChannel[i] === chSafe) {
        this.slotEnabled[i] = 0;
      }
    }

    const isOut = this.learnTargetKind === MIDI_TARGET_PARAMETER && this.learnTargetId === P_OUTPUT;
    this.setSlot(
      slotIdx,
      1,
      chSafe,
      ccSafe,
      this.learnTargetKind,
      this.learnTargetId,
      this.learnMode,
      MIDI_CURVE_LINEAR,
      0,
      isOut ? 1 : 0,
      isOut ? MIDI_OUTPUT_SAFE_MIN_NORM : 0.0,
      isOut ? MIDI_OUTPUT_SAFE_MAX_NORM : 1.0
    );
    this.selectedSlotIndex = slotIdx;
    this.learnStatus = LEARN_CAPTURED;
    this.learnCapturedChannel = chSafe;
    this.learnCapturedCc = ccSafe;
    return true;
  }

  public saveNewUserPreset(name: string, steps: number, bpm: number, div: number, baseFactory: number): number {
    if (this.userPresetCount >= MAX_USER_PRESET_SLOTS) return -1;
    const idx = this.userPresetCount;
    this.userPresetNames[idx] = name;
    this.userPresetFav[idx] = 0;
    this.userPresetSteps[idx] = steps | 0;
    this.userPresetBpm[idx] = bpm;
    this.userPresetDiv[idx] = div | 0;
    this.userPresetBaseFactory[idx] = baseFactory | 0;
    this.userPresetCount += 1;
    this.userPresetSelected = idx;
    this.userPresetConfirmDeleteIdx = -1;
    return idx;
  }

  public duplicateUserPreset(idx: number): number {
    if (idx < 0 || idx >= this.userPresetCount || this.userPresetCount >= MAX_USER_PRESET_SLOTS) {
      return -1;
    }
    const baseName = this.userPresetNames[idx];
    const copyName = baseName.length > 18 ? `${baseName.slice(0, 18)} 2` : `${baseName} COPY`;
    return this.saveNewUserPreset(
      copyName,
      this.userPresetSteps[idx],
      this.userPresetBpm[idx],
      this.userPresetDiv[idx],
      this.userPresetBaseFactory[idx]
    );
  }

  public deleteUserPreset(idx: number): boolean {
    if (idx < 0 || idx >= this.userPresetCount) return false;
    for (let i = idx; i < this.userPresetCount - 1; i++) {
      this.userPresetNames[i] = this.userPresetNames[i + 1];
      this.userPresetFav[i] = this.userPresetFav[i + 1];
      this.userPresetSteps[i] = this.userPresetSteps[i + 1];
      this.userPresetBpm[i] = this.userPresetBpm[i + 1];
      this.userPresetDiv[i] = this.userPresetDiv[i + 1];
      this.userPresetBaseFactory[i] = this.userPresetBaseFactory[i + 1];
    }
    this.userPresetCount -= 1;
    this.userPresetNames[this.userPresetCount] = '';
    this.userPresetFav[this.userPresetCount] = 0;
    if (this.userPresetSelected >= this.userPresetCount) {
      this.userPresetSelected = this.userPresetCount - 1;
    }
    this.userPresetConfirmDeleteIdx = -1;
    return true;
  }
}
