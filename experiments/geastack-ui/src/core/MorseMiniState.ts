/**
 * MORSE Native Plugin UI Canonical State (M2.7)
 *
 * Strictly mirrors all 19 canonical VST3 parameters + 4 full 32-step banks
 * (A.L, A.R, B.L, B.R) + real DSP playhead/envelope/effectiveBpm telemetry.
 *
 * Key M2.7 invariants:
 *  - Parameter IDs match plugin/common/MorseParameterIds.h identically.
 *  - Swing is normalized [0..1] <-> DSP plain [0.50..0.75] <-> visual 0..100%.
 *  - Bank selection (kParamPattern) is strictly independent of kParamChain.
 *  - All 14 canonical rhythmic divisions & 1..32 step lengths are supported.
 *  - Host -> GUI setters NEVER push events to UiEventQueue (zero feedback loops).
 *  - DirtyRegionTracker records minimal dirty sub-rects for partial invalidation.
 */

import { DirtyRegionTracker, clamp01, clampRange } from '../geapanel/Geometry';
import { UiEventQueue } from '../geapanel/UiEvents';
import {
  EDITOR_BASE_HEIGHT,
  EDITOR_BASE_WIDTH,
  GRID_H,
  GRID_W,
  GRID_X,
  GRID_Y,
  HIT_NONE,
  KNOB_PANEL_H,
  KNOB_PANEL_W,
  KNOB_PANEL_X,
  KNOB_PANEL_Y,
  LAYOUT_HEADER_H,
  SEQ_PANEL_H,
  SEQ_PANEL_W,
  SEQ_PANEL_X,
  SEQ_PANEL_Y,
  TIMING_PANEL_H,
  TIMING_PANEL_W,
  TIMING_PANEL_X,
  TIMING_PANEL_Y,
} from '../layout/MorseLayout';

// Canonical VST3 Parameter IDs (exact match to plugin/common/MorseParameterIds.h)
export const VST3_PARAM_BYPASS = 100;
export const VST3_PARAM_SYNC = 101;
export const VST3_PARAM_BPM = 102;
export const VST3_PARAM_DIVISION = 103;
export const VST3_PARAM_STEPS = 104;
export const VST3_PARAM_GATE = 105;
export const VST3_PARAM_ATTACK_MS = 106;
export const VST3_PARAM_RELEASE_MS = 107;
export const VST3_PARAM_DEPTH = 108;
export const VST3_PARAM_SHAPE = 109;
export const VST3_PARAM_SWING = 110;
export const VST3_PARAM_MIX = 111;
export const VST3_PARAM_OUTPUT_DB = 112;
export const VST3_PARAM_STEREO_MODE = 113;
export const VST3_PARAM_STEREO_OFFSET = 114;
export const VST3_PARAM_PATTERN = 115;
export const VST3_PARAM_CHAIN = 116;
export const VST3_PARAM_QUANTIZE = 117;
export const VST3_PARAM_FACTORY_PRESET = 118;

// Knob slot indices
export const PARAM_DEPTH = 0;
export const PARAM_GATE = 1;
export const PARAM_MIX = 2;
export const PARAM_SWING = 3;

export const MAX_TOTAL_STEPS = 32;
export const VISIBLE_STEPS = 16;
export const NUM_FACTORY_PRESETS = 16;
export const NUM_DIVISIONS = 14;
export const NUM_CHAIN_MODES = 6;
export const NUM_SHAPES = 4;
export const NUM_STEREO_MODES = 4;

export const ACCENT_LEVEL_THRESHOLD = 0.94;
export const STACCATO_GATE_OVERRIDE = 0.25;
export const STACCATO_THRESHOLD = 0.40;

export function getDivisionLabel(divIdx: number): string {
  if (divIdx === 0) return '1/1';
  if (divIdx === 1) return '1/2';
  if (divIdx === 2) return '1/4';
  if (divIdx === 3) return '1/8';
  if (divIdx === 4) return '1/16';
  if (divIdx === 5) return '1/32';
  if (divIdx === 6) return '1/64';
  if (divIdx === 7) return '1/4T';
  if (divIdx === 8) return '1/8T';
  if (divIdx === 9) return '1/16T';
  if (divIdx === 10) return '1/32T';
  if (divIdx === 11) return '1/4D';
  if (divIdx === 12) return '1/8D';
  if (divIdx === 13) return '1/16D';
  return '1/16';
}

export function getChainModeLabel(chainMode: number): string {
  if (chainMode === 0) return 'A';
  if (chainMode === 1) return 'B';
  if (chainMode === 2) return 'AB';
  if (chainMode === 3) return 'AABB';
  if (chainMode === 4) return 'AAAB';
  if (chainMode === 5) return 'ABBA';
  return 'A';
}

export function getShapeLabel(shapeId: number): string {
  if (shapeId === 0) return 'LINEAR';
  if (shapeId === 1) return 'SMOOTH';
  if (shapeId === 2) return 'EXP';
  if (shapeId === 3) return 'OPTICAL';
  return 'SMOOTH';
}

export function getStereoModeLabel(modeId: number): string {
  if (modeId === 0) return 'LINKED';
  if (modeId === 1) return 'OFFSET';
  if (modeId === 2) return 'INVERSE';
  if (modeId === 3) return 'INDEP L/R';
  return 'LINKED';
}

export function getFactoryPresetName(idx: number): string {
  if (idx === 0) return '01. CLASSIC CHOP';
  if (idx === 1) return '02. EIGHTH PULSE';
  if (idx === 2) return '03. MORSE CODE';
  if (idx === 3) return '04. BROKEN FUNK';
  if (idx === 4) return '05. SPACE ROCK';
  if (idx === 5) return '06. MOTORIK';
  if (idx === 6) return '07. TRIPLET RIDE';
  if (idx === 7) return '08. TAPE STUTTER';
  if (idx === 8) return '09. SOFT OPTICAL';
  if (idx === 9) return '10. SHOEGAZE';
  if (idx === 10) return '11. STEREO RUNNER';
  if (idx === 11) return '12. PING PONG';
  if (idx === 12) return '13. EUCLID FIVE';
  if (idx === 13) return '14. ODD SEVEN';
  if (idx === 14) return '15. TECHNO GATE';
  if (idx === 15) return '16. FRACTURED GLASS';
  return '03. MORSE CODE';
}

// Canonical Swing mapping: normalized [0..1] <-> DSP plain [0.50..0.75] <-> visual 0..100%
export function swingPlainToNormalized(plain: number): number {
  return clamp01((plain - 0.5) / 0.25);
}

export function swingNormalizedToPlain(norm: number): number {
  return 0.5 + clamp01(norm) * 0.25;
}

export class MorseMiniState {
  // Core 4 rotary knobs stored as normalized [0..1] (exact VST3 normalized domain)
  public depth: number = 1.0;        // 0..1 -> 0..100%
  public gate: number = 0.7171717;   // normalized for 0.72 plain (0.01..1.00)
  public mix: number = 1.0;          // 0..1 -> 0..100%
  public swing: number = 0.0;        // 0..1 -> 0.50..0.75 DSP -> 0..100% visual

  // Musical & global parameters
  public internalBpm: number = 122.0;
  public effectiveBpm: number = 122.0;
  public syncEnabled: number = 1;
  public divisionIndex: number = 4;  // 1/16 (canonical index 4 in kDivisionNames)
  public activeLength: number = 16;  // 1..32
  public shapeId: number = 1;        // SMOOTH
  public stereoMode: number = 0;     // LINKED
  public selectedBank: number = 0;   // 0=A, 1=B (kParamPattern)
  public chainMode: number = 0;      // 0..5 (kParamChain)
  public quantize: number = 1;       // 0/1 (kParamQuantize)
  public bypass: number = 0;         // 0/1 (kParamBypass)
  public presetIndex: number = 2;    // 0..15 (03. MORSE CODE default)

  // Editor-only view navigation state
  public gridPage: number = 0;       // 0 = steps 1..16, 1 = steps 17..32
  public editingChannel: number = 0; // 0 = L (or shared), 1 = R (when stereoMode == 3)

  // Live DSP telemetry (read-only mirror from Processor)
  public playheadStep: number = 0;
  public stepPhase: number = 0.0;
  public cycleProgress: number = 0.0;
  public playingBank: number = 0;
  public pendingBank: number = -1;
  public hostSyncActive: number = 0;
  public isPlaying: number = 0;
  public envL: number = 0.0;
  public envR: number = 0.0;

  // Complete 4-bank x 32-step storage: index = (bank * 2 + channel) * 32 + step
  public stepEnabled: Uint8Array = new Uint8Array(MAX_TOTAL_STEPS * 4);
  public stepTie: Uint8Array = new Uint8Array(MAX_TOTAL_STEPS * 4);
  public stepRatchet: Uint8Array = new Uint8Array(MAX_TOTAL_STEPS * 4);
  public stepLevel: Float64Array = new Float64Array(MAX_TOTAL_STEPS * 4);
  public stepGateOverride: Float64Array = new Float64Array(MAX_TOTAL_STEPS * 4);

  // Interaction state (strictly local to this view instance)
  public activeDragKnob: number = -1;   // 0..3 for knobs, 100 for BPM drag
  public dragStartY: number = 0;
  public dragLastY: number = 0;
  public dragStartValue: number = 0;
  public dragCurrentValue: number = 0;
  public dragFineActive: number = 0;
  public hoverTarget: number = HIT_NONE;
  public pressedTarget: number = HIT_NONE;

  // Consumable outgoing UI events + dirty-region tracker
  public readonly events: UiEventQueue = new UiEventQueue();
  public readonly dirtyRegion: DirtyRegionTracker = new DirtyRegionTracker();

  // Compatibility counters
  public dirty: number = 1;
  public revision: number = 1;

  constructor() {
    this.loadDefaultPatterns();
  }

  public get bpm(): number {
    return this.hostSyncActive !== 0 ? this.effectiveBpm : this.internalBpm;
  }

  public set bpm(v: number) {
    const safe = clampRange(v, 30.0, 300.0);
    this.internalBpm = safe;
    if (this.hostSyncActive === 0) {
      this.effectiveBpm = safe;
    }
  }

  public channelBaseOffset(bank: number, channel: number): number {
    const b = bank !== 0 ? 1 : 0;
    const c = channel !== 0 ? 1 : 0;
    return (b * 2 + c) * MAX_TOTAL_STEPS;
  }

  private slotOffset(bank: number, channel: number, stepIdx: number): number {
    return this.channelBaseOffset(bank, channel) + stepIdx;
  }

  public loadDefaultPatterns(): void {
    const modeA = [2, 1, 0, 1, 1, 1, 2, 1, 1, 0, 2, 1, 1, 0, 1, 0];
    const tieA  = [1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0];
    const stacA = [0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0];

    const modeB = [2, 0, 1, 1, 2, 0, 1, 0, 2, 1, 0, 1, 1, 1, 0, 2];
    const tieB  = [0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0];
    const stacB = [1, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1];

    for (let i = 0; i < MAX_TOTAL_STEPS; i++) {
      const mA = i < 16 ? modeA[i] : 0;
      const tA = i < 16 ? tieA[i] : 0;
      const sA = i < 16 ? stacA[i] : 0;
      const enA = mA > 0 ? 1 : 0;
      const lvlA = mA === 2 ? 1.0 : 0.85;
      const gateA = sA !== 0 ? STACCATO_GATE_OVERRIDE : -1.0;

      const mB = i < 16 ? modeB[i] : 0;
      const tB = i < 16 ? tieB[i] : 0;
      const sB = i < 16 ? stacB[i] : 0;
      const enB = mB > 0 ? 1 : 0;
      const lvlB = mB === 2 ? 1.0 : 0.85;
      const gateB = sB !== 0 ? STACCATO_GATE_OVERRIDE : -1.0;

      this.syncStepRaw(0, 0, i, enA, tA, 1, lvlA, gateA);
      this.syncStepRaw(0, 1, i, enA, tA, 1, lvlA, gateA);
      this.syncStepRaw(1, 0, i, enB, tB, 1, lvlB, gateB);
      this.syncStepRaw(1, 1, i, enB, tB, 1, lvlB, gateB);
    }
    this.activeLength = 16;
    this.markFullDirty();
  }

  public markFullDirty(): void {
    this.dirty = 1;
    this.revision += 1;
    this.dirtyRegion.markFull(EDITOR_BASE_WIDTH, EDITOR_BASE_HEIGHT);
  }

  public markHeaderDirty(): void {
    this.dirty = 1;
    this.revision += 1;
    this.dirtyRegion.markRect(0, 0, EDITOR_BASE_WIDTH, LAYOUT_HEADER_H + 2);
  }

  public markTimingDirty(): void {
    this.dirty = 1;
    this.revision += 1;
    this.dirtyRegion.markRect(TIMING_PANEL_X, TIMING_PANEL_Y, TIMING_PANEL_W, TIMING_PANEL_H);
  }

  public markKnobsDirty(): void {
    this.dirty = 1;
    this.revision += 1;
    this.dirtyRegion.markRect(KNOB_PANEL_X, KNOB_PANEL_Y, KNOB_PANEL_W, KNOB_PANEL_H);
  }

  public markSequencerDirty(): void {
    this.dirty = 1;
    this.revision += 1;
    this.dirtyRegion.markRect(SEQ_PANEL_X, SEQ_PANEL_Y, SEQ_PANEL_W, SEQ_PANEL_H);
  }

  public markPlayheadDirty(): void {
    this.dirty = 1;
    this.revision += 1;
    this.dirtyRegion.markRect(GRID_X - 10, GRID_Y - 10, GRID_W + 20, GRID_H + 26);
  }

  public markDirty(): void {
    this.markFullDirty();
  }

  public getActiveLength(): number {
    return this.activeLength;
  }

  public setActiveLengthFromHost(len: number): void {
    const clamped = clampRange(Math.round(len), 1, MAX_TOTAL_STEPS);
    if (this.activeLength === clamped) return;
    this.activeLength = clamped;
    if (this.activeLength <= VISIBLE_STEPS && this.gridPage !== 0) {
      this.gridPage = 0;
    }
    this.markTimingDirty();
    this.markSequencerDirty();
  }

  public getVisibleStepOffset(): number {
    return this.gridPage === 1 ? VISIBLE_STEPS : 0;
  }

  public getCurrentChannel(): number {
    return this.stereoMode === 3 ? this.editingChannel : 0;
  }

  public syncStepRaw(
    bank: number,
    channel: number,
    stepIdx: number,
    enabled: number,
    tieToNext: number,
    ratchet: number,
    level: number,
    gateOverride: number
  ): void {
    if (stepIdx < 0 || stepIdx >= MAX_TOTAL_STEPS) return;
    const off = this.slotOffset(bank, channel, stepIdx);
    const en = enabled !== 0 ? 1 : 0;
    const rat = ratchet < 1 ? 1 : ratchet > 4 ? 4 : (ratchet | 0);
    const tie = en !== 0 && rat === 1 && tieToNext !== 0 ? 1 : 0;
    const lvl = clamp01(level);
    let gate = gateOverride < 0 ? -1.0 : clampRange(gateOverride, 0.01, 1.0);
    if (tie !== 0 && gate >= 0.0 && gate <= STACCATO_THRESHOLD) {
      gate = -1.0;
    }
    if (
      this.stepEnabled[off] === en &&
      this.stepTie[off] === tie &&
      this.stepRatchet[off] === rat &&
      Math.abs(this.stepLevel[off] - lvl) < 1e-6 &&
      Math.abs(this.stepGateOverride[off] - gate) < 1e-6
    ) {
      return;
    }
    this.stepEnabled[off] = en;
    this.stepTie[off] = tie;
    this.stepRatchet[off] = rat;
    this.stepLevel[off] = lvl;
    this.stepGateOverride[off] = gate;
    this.markSequencerDirty();
  }

  public getStepEnabledRaw(bank: number, channel: number, stepIdx: number): number {
    if (stepIdx < 0 || stepIdx >= MAX_TOTAL_STEPS) return 0;
    return this.stepEnabled[this.slotOffset(bank, channel, stepIdx)];
  }

  public getStepTieRaw(bank: number, channel: number, stepIdx: number): number {
    if (stepIdx < 0 || stepIdx >= MAX_TOTAL_STEPS) return 0;
    return this.stepTie[this.slotOffset(bank, channel, stepIdx)];
  }

  public getStepRatchetRaw(bank: number, channel: number, stepIdx: number): number {
    if (stepIdx < 0 || stepIdx >= MAX_TOTAL_STEPS) return 1;
    return this.stepRatchet[this.slotOffset(bank, channel, stepIdx)];
  }

  public getStepLevelRaw(bank: number, channel: number, stepIdx: number): number {
    if (stepIdx < 0 || stepIdx >= MAX_TOTAL_STEPS) return 1.0;
    return this.stepLevel[this.slotOffset(bank, channel, stepIdx)];
  }

  public getStepGateOverrideRaw(bank: number, channel: number, stepIdx: number): number {
    if (stepIdx < 0 || stepIdx >= MAX_TOTAL_STEPS) return -1.0;
    return this.stepGateOverride[this.slotOffset(bank, channel, stepIdx)];
  }

  public getStepEnabled(stepIdx: number): number {
    return this.getStepEnabledRaw(this.selectedBank, this.getCurrentChannel(), stepIdx);
  }

  public getStepMode(stepIdx: number): number {
    const bank = this.selectedBank;
    const ch = this.getCurrentChannel();
    if (this.getStepEnabledRaw(bank, ch, stepIdx) === 0) return 0;
    return this.getStepLevelRaw(bank, ch, stepIdx) >= ACCENT_LEVEL_THRESHOLD ? 2 : 1;
  }

  public getStepTie(stepIdx: number): number {
    return this.getStepTieRaw(this.selectedBank, this.getCurrentChannel(), stepIdx);
  }

  public getStepRatchet(stepIdx: number): number {
    return this.getStepRatchetRaw(this.selectedBank, this.getCurrentChannel(), stepIdx);
  }

  public getStepLevel(stepIdx: number): number {
    return this.getStepLevelRaw(this.selectedBank, this.getCurrentChannel(), stepIdx);
  }

  public getStepGateOverride(stepIdx: number): number {
    return this.getStepGateOverrideRaw(this.selectedBank, this.getCurrentChannel(), stepIdx);
  }

  public getStepStaccato(stepIdx: number): number {
    const bank = this.selectedBank;
    const ch = this.getCurrentChannel();
    if (this.getStepEnabledRaw(bank, ch, stepIdx) === 0) return 0;
    const gate = this.getStepGateOverrideRaw(bank, ch, stepIdx);
    return gate >= 0.0 && gate <= STACCATO_THRESHOLD ? 1 : 0;
  }

  public getKnobDefaultValue(knobIdx: number): number {
    if (knobIdx === PARAM_DEPTH) return 1.0;
    if (knobIdx === PARAM_GATE) return (0.72 - 0.01) / 0.99;
    if (knobIdx === PARAM_MIX) return 1.0;
    if (knobIdx === PARAM_SWING) return 0.0;
    return 0.0;
  }

  public getKnobValue(knobIdx: number): number {
    if (knobIdx === PARAM_DEPTH) return this.depth;
    if (knobIdx === PARAM_GATE) return this.gate;
    if (knobIdx === PARAM_MIX) return this.mix;
    if (knobIdx === PARAM_SWING) return this.swing;
    return 0;
  }

  // Host -> GUI silent sync (NEVER pushes outgoing UI events!)
  public setKnobNormalizedFromHost(knobIdx: number, normValue: number): void {
    const v = clamp01(normValue);
    if (knobIdx === PARAM_DEPTH) {
      if (Math.abs(this.depth - v) < 1e-6) return;
      this.depth = v;
    } else if (knobIdx === PARAM_GATE) {
      if (Math.abs(this.gate - v) < 1e-6) return;
      this.gate = v;
    } else if (knobIdx === PARAM_MIX) {
      if (Math.abs(this.mix - v) < 1e-6) return;
      this.mix = v;
    } else if (knobIdx === PARAM_SWING) {
      if (Math.abs(this.swing - v) < 1e-6) return;
      this.swing = v;
    } else {
      return;
    }
    this.markKnobsDirty();
  }

  public setKnobValue(knobIdx: number, value: number): void {
    this.setKnobNormalizedFromHost(knobIdx, value);
  }

  public getKnobDisplayPercent(knobIdx: number): number {
    if (knobIdx === PARAM_DEPTH) return Math.round(this.depth * 100);
    if (knobIdx === PARAM_GATE) return Math.round((0.01 + this.gate * 0.99) * 100);
    if (knobIdx === PARAM_MIX) return Math.round(this.mix * 100);
    // Swing normalized [0..1] == visual 0..100% == DSP 0.50..0.75
    if (knobIdx === PARAM_SWING) return Math.round(this.swing * 100);
    return 0;
  }

  public setHostParameter(vst3ParamId: number, normalizedValue: number): void {
    const n = clamp01(normalizedValue);
    if (vst3ParamId === VST3_PARAM_BYPASS) {
      const b = n >= 0.5 ? 1 : 0;
      if (this.bypass !== b) {
        this.bypass = b;
        this.markHeaderDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_BPM) {
      const bpmVal = 30.0 + n * 270.0;
      if (Math.abs(this.internalBpm - bpmVal) > 1e-4) {
        this.internalBpm = bpmVal;
        if (this.hostSyncActive === 0) {
          this.effectiveBpm = bpmVal;
        }
        this.markTimingDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_SYNC) {
      const s = n >= 0.5 ? 1 : 0;
      if (this.syncEnabled !== s) {
        this.syncEnabled = s;
        if (s === 0) {
          this.hostSyncActive = 0;
          this.effectiveBpm = this.internalBpm;
        }
        this.markTimingDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_DIVISION) {
      const d = clampRange(Math.round(n * (NUM_DIVISIONS - 1)), 0, NUM_DIVISIONS - 1);
      if (this.divisionIndex !== d) {
        this.divisionIndex = d;
        this.markTimingDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_STEPS) {
      const len = clampRange(Math.round(1.0 + n * (MAX_TOTAL_STEPS - 1)), 1, MAX_TOTAL_STEPS);
      this.setActiveLengthFromHost(len);
    } else if (vst3ParamId === VST3_PARAM_SWING) {
      this.setKnobNormalizedFromHost(PARAM_SWING, n);
    } else if (vst3ParamId === VST3_PARAM_GATE) {
      this.setKnobNormalizedFromHost(PARAM_GATE, n);
    } else if (vst3ParamId === VST3_PARAM_SHAPE) {
      const sh = clampRange(Math.round(n * (NUM_SHAPES - 1)), 0, NUM_SHAPES - 1);
      if (this.shapeId !== sh) {
        this.shapeId = sh;
        this.markSequencerDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_DEPTH) {
      this.setKnobNormalizedFromHost(PARAM_DEPTH, n);
    } else if (vst3ParamId === VST3_PARAM_MIX) {
      this.setKnobNormalizedFromHost(PARAM_MIX, n);
    } else if (vst3ParamId === VST3_PARAM_STEREO_MODE) {
      const sm = clampRange(Math.round(n * (NUM_STEREO_MODES - 1)), 0, NUM_STEREO_MODES - 1);
      if (this.stereoMode !== sm) {
        this.stereoMode = sm;
        if (sm !== 3) this.editingChannel = 0;
        this.markSequencerDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_PATTERN) {
      const bank = n >= 0.5 ? 1 : 0;
      if (this.selectedBank !== bank) {
        this.selectedBank = bank;
        this.markHeaderDirty();
        this.markSequencerDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_CHAIN) {
      const ch = clampRange(Math.round(n * (NUM_CHAIN_MODES - 1)), 0, NUM_CHAIN_MODES - 1);
      if (this.chainMode !== ch) {
        this.chainMode = ch;
        this.markHeaderDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_QUANTIZE) {
      const q = n >= 0.5 ? 1 : 0;
      if (this.quantize !== q) {
        this.quantize = q;
        this.markHeaderDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_FACTORY_PRESET) {
      const p = clampRange(Math.round(n * (NUM_FACTORY_PRESETS - 1)), 0, NUM_FACTORY_PRESETS - 1);
      if (this.presetIndex !== p) {
        this.presetIndex = p;
        this.markHeaderDirty();
      }
    }
  }

  public updateTelemetry(
    stepIndex: number,
    stepPhase: number,
    cycleProgress: number,
    playingBank: number,
    pendingBank: number,
    hostSyncActive: number,
    isPlaying: number,
    effectiveBpm: number,
    envL: number,
    envR: number
  ): void {
    const safeStep = stepIndex < 0 ? 0 : stepIndex % MAX_TOTAL_STEPS;
    const safePhase = clamp01(stepPhase);
    const safeCycle = clamp01(cycleProgress);
    const safeBank = playingBank !== 0 ? 1 : 0;
    const safePending = pendingBank >= 0 ? (pendingBank !== 0 ? 1 : 0) : -1;
    const safeSync = hostSyncActive !== 0 ? 1 : 0;
    const safePlay = isPlaying !== 0 ? 1 : 0;
    const safeBpm = clampRange(effectiveBpm, 30.0, 300.0);
    const safeEnvL = clamp01(envL);
    const safeEnvR = clamp01(envR);

    let headerChanged = false;
    let timingChanged = false;
    let playheadChanged = false;

    if (this.playingBank !== safeBank || this.pendingBank !== safePending) {
      this.playingBank = safeBank;
      this.pendingBank = safePending;
      headerChanged = true;
      playheadChanged = true;
    }
    if (this.hostSyncActive !== safeSync || Math.abs(this.effectiveBpm - safeBpm) > 0.05) {
      this.hostSyncActive = safeSync;
      this.effectiveBpm = safeBpm;
      timingChanged = true;
    }
    if (this.isPlaying !== safePlay) {
      this.isPlaying = safePlay;
      timingChanged = true;
      playheadChanged = true;
    }
    if (
      this.playheadStep !== safeStep ||
      Math.abs(this.stepPhase - safePhase) > 0.015 ||
      Math.abs(this.cycleProgress - safeCycle) > 0.008 ||
      Math.abs(this.envL - safeEnvL) > 0.015 ||
      Math.abs(this.envR - safeEnvR) > 0.015
    ) {
      this.playheadStep = safeStep;
      this.stepPhase = safePhase;
      this.cycleProgress = safeCycle;
      this.envL = safeEnvL;
      this.envR = safeEnvR;
      playheadChanged = true;
    }

    if (headerChanged) this.markHeaderDirty();
    if (timingChanged) this.markTimingDirty();
    if (playheadChanged) this.markPlayheadDirty();
  }
}
