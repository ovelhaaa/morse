/**
 * MORSE M3.2.1 — Canonical MIDI, Performance Lock & User Presets UI Model
 * (100% GeaStack-strict: flat typed arrays, zero closures, zero dynamic maps)
 *
 * Single Source of Truth:
 *   All enum IDs, slot limits, Performance Lock bits, and built-in MIDI profiles
 *   are imported directly from `./MorseMidiContract.generated` (generated from
 *   `shared/midi/morse_midi_schema.json` alongside C++ `MorseMidiContract.generated.h`).
 */

import { clamp01, clampRange } from '../geapanel/Geometry';
import {
  LEARN_ARMED,
  LEARN_CANCELLED,
  LEARN_CAPTURED,
  LEARN_IDLE,
  LEARN_REJECTED_RESERVED,
  LEARN_UNSUPPORTED_BY_HOST,
  MAX_MIDI_MONITOR_ENTRIES,
  MAX_MIDI_SLOTS,
  MAX_USER_PRESET_SLOTS,
  MIDI_ACTION_NEXT_PRESET,
  MIDI_ACTION_NONE,
  MIDI_ACTION_PREV_PRESET,
  MIDI_ACTION_RESTART_PATTERN,
  MIDI_ACTION_SELECT_BANK_A,
  MIDI_ACTION_SELECT_BANK_B,
  MIDI_ACTION_SET_BYPASS_OFF,
  MIDI_ACTION_SET_BYPASS_ON,
  MIDI_ACTION_TAP_TEMPO,
  MIDI_ACTION_TOGGLE_BANK_AB,
  MIDI_ACTION_TOGGLE_BYPASS,
  MIDI_ACTION_TOGGLE_PERF_MODE,
  MIDI_ACTION_TOGGLE_QUANTIZE,
  MIDI_ACTION_TOGGLE_SYNC,
  MIDI_CC_MAX_ASSIGNABLE,
  MIDI_CC_RESERVED_MAX,
  MIDI_CC_RESERVED_MIN,
  MIDI_CC_UNASSIGNED,
  MIDI_CHANNEL_OMNI,
  MIDI_CONTRACT_VERSION,
  MIDI_CURVE_EASE_IN,
  MIDI_CURVE_EASE_OUT,
  MIDI_CURVE_LINEAR,
  MIDI_CURVE_S_CURVE,
  MIDI_MODE_ABSOLUTE,
  MIDI_MODE_DIRECT,
  MIDI_MODE_MOMENTARY,
  MIDI_MODE_TOGGLE,
  MIDI_MODE_TRIGGER,
  MIDI_OUTPUT_SAFE_MAX_NORM,
  MIDI_OUTPUT_SAFE_MIN_NORM,
  MIDI_PROFILE_CUSTOM,
  MIDI_PROFILE_DEFAULT,
  MIDI_PROFILE_EMPTY,
  MIDI_PROFILE_EXPRESSION,
  MIDI_PROFILE_FOUR_FOOT,
  MIDI_PROFILE_KEYBOARD,
  MIDI_PROFILE_TWO_FOOT,
  MIDI_SLOT_PARAM_BASE,
  MIDI_SRC_HOST_AUTOMATION,
  MIDI_SRC_HOST_PARAM_CHANGE,
  MIDI_SRC_MIDI_CONTROLLER,
  MIDI_SRC_NONE,
  MIDI_SRC_PROGRAM_CHANGE,
  MIDI_SRC_SIMULATED_TEST,
  MIDI_TARGET_ACTION,
  MIDI_TARGET_NONE,
  MIDI_TARGET_PARAMETER,
  NUM_MIDI_ACTIONS,
  NUM_MIDI_CURVES,
  NUM_MIDI_MODES,
  NUM_MIDI_PROFILES,
  PERF_LOCK_ALL,
  PERF_LOCK_BPM,
  PERF_LOCK_BYPASS,
  PERF_LOCK_DEPTH,
  PERF_LOCK_DIVISION,
  PERF_LOCK_MIDI_PROFILE,
  PERF_LOCK_MIX,
  PERF_LOCK_OUTPUT,
  PERF_LOCK_SYNC,
  getCanonicalMidiActionLabel,
  getCanonicalMidiCurveLabel,
  getCanonicalMidiModeLabel,
  getCanonicalMidiProfileDesc,
  getCanonicalMidiProfileName,
  getCanonicalMidiSourceLabel,
  getCanonicalPerfLockLabel,
  populateCanonicalBuiltinProfile,
} from './MorseMidiContract.generated';

export {
  LEARN_ARMED,
  LEARN_CANCELLED,
  LEARN_CAPTURED,
  LEARN_IDLE,
  LEARN_REJECTED_RESERVED,
  LEARN_UNSUPPORTED_BY_HOST,
  MAX_MIDI_MONITOR_ENTRIES,
  MAX_MIDI_SLOTS,
  MAX_USER_PRESET_SLOTS,
  MIDI_ACTION_NEXT_PRESET,
  MIDI_ACTION_NONE,
  MIDI_ACTION_PREV_PRESET,
  MIDI_ACTION_RESTART_PATTERN,
  MIDI_ACTION_SELECT_BANK_A,
  MIDI_ACTION_SELECT_BANK_B,
  MIDI_ACTION_SET_BYPASS_OFF,
  MIDI_ACTION_SET_BYPASS_ON,
  MIDI_ACTION_TAP_TEMPO,
  MIDI_ACTION_TOGGLE_BANK_AB,
  MIDI_ACTION_TOGGLE_BYPASS,
  MIDI_ACTION_TOGGLE_PERF_MODE,
  MIDI_ACTION_TOGGLE_QUANTIZE,
  MIDI_ACTION_TOGGLE_SYNC,
  MIDI_CC_MAX_ASSIGNABLE,
  MIDI_CC_RESERVED_MAX,
  MIDI_CC_RESERVED_MIN,
  MIDI_CC_UNASSIGNED,
  MIDI_CHANNEL_OMNI,
  MIDI_CONTRACT_VERSION,
  MIDI_CURVE_EASE_IN,
  MIDI_CURVE_EASE_OUT,
  MIDI_CURVE_LINEAR,
  MIDI_CURVE_S_CURVE,
  MIDI_MODE_ABSOLUTE,
  MIDI_MODE_DIRECT,
  MIDI_MODE_MOMENTARY,
  MIDI_MODE_TOGGLE,
  MIDI_MODE_TRIGGER,
  MIDI_OUTPUT_SAFE_MAX_NORM,
  MIDI_OUTPUT_SAFE_MIN_NORM,
  MIDI_PROFILE_CUSTOM,
  MIDI_PROFILE_DEFAULT,
  MIDI_PROFILE_EMPTY,
  MIDI_PROFILE_EXPRESSION,
  MIDI_PROFILE_FOUR_FOOT,
  MIDI_PROFILE_KEYBOARD,
  MIDI_PROFILE_TWO_FOOT,
  MIDI_SLOT_PARAM_BASE,
  MIDI_SRC_HOST_AUTOMATION,
  MIDI_SRC_HOST_PARAM_CHANGE,
  MIDI_SRC_MIDI_CONTROLLER,
  MIDI_SRC_NONE,
  MIDI_SRC_PROGRAM_CHANGE,
  MIDI_SRC_SIMULATED_TEST,
  MIDI_TARGET_ACTION,
  MIDI_TARGET_NONE,
  MIDI_TARGET_PARAMETER,
  NUM_MIDI_ACTIONS,
  NUM_MIDI_CURVES,
  NUM_MIDI_MODES,
  NUM_MIDI_PROFILES,
  PERF_LOCK_ALL,
  PERF_LOCK_BPM,
  PERF_LOCK_BYPASS,
  PERF_LOCK_DEPTH,
  PERF_LOCK_DIVISION,
  PERF_LOCK_MIDI_PROFILE,
  PERF_LOCK_MIX,
  PERF_LOCK_OUTPUT,
  PERF_LOCK_SYNC,
};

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

export function isReservedMidiCc(cc: number): boolean {
  return cc >= MIDI_CC_RESERVED_MIN && cc <= MIDI_CC_RESERVED_MAX;
}

export function isValidAssignableCc(cc: number): boolean {
  return cc >= 0 && cc <= MIDI_CC_MAX_ASSIGNABLE;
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
  return getCanonicalMidiProfileName(profileId);
}

export function getMidiProfileDesc(profileId: number): string {
  return getCanonicalMidiProfileDesc(profileId);
}

export function getMidiModeLabel(mode: number): string {
  return getCanonicalMidiModeLabel(mode);
}

export function getMidiCurveLabel(curve: number): string {
  return getCanonicalMidiCurveLabel(curve);
}

export function getMidiSourceLabel(src: number): string {
  return getCanonicalMidiSourceLabel(src);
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
    return getCanonicalMidiActionLabel(targetId);
  }
  return 'UNASSIGNED';
}

export function getPerfLockLabel(bitIdx: number): string {
  return getCanonicalPerfLockLabel(bitIdx);
}

export class MorseMidiUiModel {
  public midiEnabled: number = 1;
  public programChangeEnabled: number = 1;
  public channelFilter: number = MIDI_CHANNEL_OMNI; // 0 = Omni, 1..16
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
  public learnMode: number = MIDI_MODE_DIRECT;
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
  private stagingNameBuf: string = '';

  constructor() {
    this.loadBuiltinProfile(MIDI_PROFILE_DEFAULT);
    this.seedInitialUserPresets();
  }

  private seedInitialUserPresets(): void {
    // Initial preview presets (overwritten silently by host disk sync in native VST3)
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

  public clearUserPresetsFromHost(): void {
    this.userPresetCount = 0;
    this.userPresetSelected = -1;
    this.userPresetConfirmDeleteIdx = -1;
    this.stagingNameBuf = '';
    for (let i = 0; i < MAX_USER_PRESET_SLOTS; i++) {
      this.userPresetNames[i] = '';
      this.userPresetFav[i] = 0;
      this.userPresetSteps[i] = 16;
      this.userPresetBpm[i] = 120.0;
      this.userPresetDiv[i] = 4;
      this.userPresetBaseFactory[i] = 2;
    }
  }

  public beginUserPresetNameFromHost(): void {
    this.stagingNameBuf = '';
  }

  public pushUserPresetNameCharFromHost(charCode: number): void {
    const code = charCode | 0;
    if (code >= 32 && code <= 126 && this.stagingNameBuf.length < 40) {
      this.stagingNameBuf = `${this.stagingNameBuf}${String.fromCharCode(code)}`;
    }
  }

  public commitUserPresetSlotFromHost(
    idx: number,
    fav: number,
    steps: number,
    bpm: number,
    div: number,
    baseFactory: number
  ): void {
    const i = idx | 0;
    if (i < 0 || i >= MAX_USER_PRESET_SLOTS) return;
    this.userPresetNames[i] = this.stagingNameBuf.length > 0 ? this.stagingNameBuf : `USER PRESET ${i + 1}`;
    this.userPresetFav[i] = fav !== 0 ? 1 : 0;
    this.userPresetSteps[i] = clampRange(steps | 0, 1, 32);
    this.userPresetBpm[i] = clampRange(bpm, 30.0, 300.0);
    this.userPresetDiv[i] = clampRange(div | 0, 0, 13);
    this.userPresetBaseFactory[i] = clampRange(baseFactory | 0, 0, 15);
    if (i + 1 > this.userPresetCount) {
      this.userPresetCount = i + 1;
    }
    this.stagingNameBuf = '';
  }

  public getUserPresetNameLen(idx: number): number {
    const i = idx | 0;
    if (i < 0 || i >= this.userPresetCount) return 0;
    return this.userPresetNames[i].length;
  }

  public getUserPresetNameChar(idx: number, pos: number): number {
    const i = idx | 0;
    const p = pos | 0;
    if (i < 0 || i >= this.userPresetCount) return 0;
    const name = this.userPresetNames[i];
    if (p < 0 || p >= name.length) return 0;
    return name.charCodeAt(p);
  }

  public clearAllSlots(): void {
    for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
      this.slotEnabled[i] = 0;
      this.slotChannel[i] = MIDI_CHANNEL_OMNI;
      this.slotCc[i] = 0;
      this.slotTargetKind[i] = MIDI_TARGET_NONE;
      this.slotTargetId[i] = 0;
      this.slotMode[i] = MIDI_MODE_DIRECT;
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
    this.slotCc[idx] = isValidAssignableCc(cc | 0) ? (cc | 0) : 0;
    this.slotTargetKind[idx] = clampRange(kind | 0, 0, MIDI_TARGET_NONE);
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
    this.channelFilter = MIDI_CHANNEL_OMNI;
    this.activeProfileId = clampRange(profileId | 0, 0, MIDI_PROFILE_CUSTOM);
    this.selectedSlotIndex = 0;
    populateCanonicalBuiltinProfile(this.activeProfileId, this);
  }

  public getActiveSlotCount(): number {
    let n = 0;
    for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
      if (this.slotEnabled[i] !== 0) n += 1;
    }
    return n;
  }

  public findCcForParam(paramId: number): number {
    return this.findCcForTarget(MIDI_TARGET_PARAMETER, paramId);
  }

  public findCcForTarget(kind: number, targetId: number): number {
    if (this.midiEnabled === 0) return -1;
    for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
      if (
        this.slotEnabled[i] !== 0 &&
        this.slotTargetKind[i] === kind &&
        this.slotTargetId[i] === targetId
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
    const ccSafe = clampRange(cc | 0, 0, MIDI_CC_MAX_ASSIGNABLE);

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
    this.activeProfileId = MIDI_PROFILE_CUSTOM;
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
