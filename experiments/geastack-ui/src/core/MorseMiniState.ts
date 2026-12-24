/**
 * MORSE M3.1 — Canonical Native Plugin UI State (GeaStack-strict, zero-alloc)
 *
 * Mirrors all 19 canonical VST3 parameters (`100..118`) + 4 full 32-step banks
 * (A.L, A.R, B.L, B.R) + real DSP telemetry + cached 512-pt peak-preserving
 * Rhythm Envelope curve + 32-step local UI Undo/Redo stack + Tap Tempo +
 * Pointer-leave/capture safety state + Follow Playback + Multi-Step Selection +
 * Live-Preview Euclidean/Mutate + Direct Numeric Edit popover state.
 */

import { DirtyRegionTracker, clamp01, clampRange } from '../geapanel/Geometry';
import { UiEventQueue } from '../geapanel/UiEvents';
import { MorseEnvelopePreviewCache } from './MorseEnvelopePreview';
import { MUTATE_DEFAULT_FLAGS } from './MorsePatternTools';
import {
  MorseMidiUiModel,
  UI_FLAG_LOCK_GRID,
  UI_FLAG_PERFORMANCE_MODE,
} from '../midi/MorseMidiModel';
import {
  CONTROLS_H,
  CONTROLS_Y,
  EDITOR_BASE_HEIGHT,
  EDITOR_BASE_WIDTH,
  ENV_PLOT_H,
  ENV_PLOT_W,
  ENV_PLOT_X,
  ENV_PLOT_Y,
  FOOTER_H,
  FOOTER_W,
  FOOTER_X,
  FOOTER_Y,
  GRID_H,
  GRID_W,
  GRID_X,
  GRID_Y,
  HIT_NONE,
  LAYOUT_HEADER_H,
  SEQ_PANEL_H,
  SEQ_PANEL_W,
  SEQ_PANEL_X,
  SEQ_PANEL_Y,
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

// Knob slot indices (0..3 preserve M2.7 compatibility; 4..6 are M3.0+ secondary knobs)
export const PARAM_DEPTH = 0;
export const PARAM_GATE = 1;
export const PARAM_MIX = 2;
export const PARAM_SWING = 3;
export const PARAM_ATTACK = 4;
export const PARAM_RELEASE = 5;
export const PARAM_OUTPUT = 6;

// Special targets for drag / direct numeric edit
export const DRAG_BPM_ID = 100;
export const NUM_EDIT_STEPS_ID = 101;

export const MAX_TOTAL_STEPS = 32;
export const TOTAL_STEP_SLOTS = MAX_TOTAL_STEPS * 4; // 128 slots (A.L, A.R, B.L, B.R)
export const VISIBLE_STEPS = 16;
export const NUM_FACTORY_PRESETS = 16;
export const NUM_DIVISIONS = 14;
export const NUM_CHAIN_MODES = 6;
export const NUM_SHAPES = 4;
export const NUM_STEREO_MODES = 4;

export const ACCENT_LEVEL_THRESHOLD = 0.94;
export const STACCATO_GATE_OVERRIDE = 0.25;
export const STACCATO_THRESHOLD = 0.40;

// Overlays
export const OVERLAY_NONE = 0;
export const OVERLAY_PRESETS = 1;
export const OVERLAY_STEP_EDITOR = 2;
export const OVERLAY_PATTERN_TOOLS = 3;
export const OVERLAY_ABOUT = 4;
export const OVERLAY_EUCLIDEAN = 5;
export const OVERLAY_MUTATE = 6;
export const OVERLAY_NUMERIC_EDIT = 7;
export const OVERLAY_SELECTION_TOOLS = 8;
export const OVERLAY_MIDI_SETTINGS = 9;
export const OVERLAY_USER_PRESETS = 10;
export const OVERLAY_PERF_LOCK = 11;

// Step drag sub-modes
export const STEP_DRAG_NONE = 0;
export const STEP_DRAG_PENDING = 1;
export const STEP_DRAG_PAINT = 2;
export const STEP_DRAG_LEVEL = 3;
export const STEP_DRAG_SELECT = 4;

// Popover slider drag modes
export const POPOVER_DRAG_NONE = 0;
export const POPOVER_DRAG_LEVEL = 1;
export const POPOVER_DRAG_GATE = 2;
export const POPOVER_DRAG_MUTATE_AMT = 3;

// Local UI Undo/Redo stack capacity
export const MAX_UNDO_HISTORY = 32;

// Exact Attack / Release / Output mapping constants (match MorseParameterDefinitions.h)
const ATTACK_MIN_MS = 0.1;
const ATTACK_MAX_MS = 150.0;
const ATTACK_RATIO = ATTACK_MAX_MS / ATTACK_MIN_MS;
const ATTACK_LOG_DEN = Math.log(ATTACK_RATIO);

const RELEASE_MIN_MS = 0.1;
const RELEASE_MAX_MS = 250.0;
const RELEASE_RATIO = RELEASE_MAX_MS / RELEASE_MIN_MS;
const RELEASE_LOG_DEN = Math.log(RELEASE_RATIO);

const OUTPUT_MIN_DB = -24.0;
const OUTPUT_MAX_DB = 12.0;
const OUTPUT_SPAN_DB = OUTPUT_MAX_DB - OUTPUT_MIN_DB;

export function attackNormalizedToMs(norm: number): number {
  return clampRange(ATTACK_MIN_MS * Math.pow(ATTACK_RATIO, clamp01(norm)), ATTACK_MIN_MS, ATTACK_MAX_MS);
}

export function attackMsToNormalized(ms: number): number {
  const safe = clampRange(ms, ATTACK_MIN_MS, ATTACK_MAX_MS);
  return clamp01(Math.log(safe / ATTACK_MIN_MS) / ATTACK_LOG_DEN);
}

export function releaseNormalizedToMs(norm: number): number {
  return clampRange(RELEASE_MIN_MS * Math.pow(RELEASE_RATIO, clamp01(norm)), RELEASE_MIN_MS, RELEASE_MAX_MS);
}

export function releaseMsToNormalized(ms: number): number {
  const safe = clampRange(ms, RELEASE_MIN_MS, RELEASE_MAX_MS);
  return clamp01(Math.log(safe / RELEASE_MIN_MS) / RELEASE_LOG_DEN);
}

export function outputNormalizedToDb(norm: number): number {
  return clampRange(OUTPUT_MIN_DB + clamp01(norm) * OUTPUT_SPAN_DB, OUTPUT_MIN_DB, OUTPUT_MAX_DB);
}

export function outputDbToNormalized(db: number): number {
  const safe = clampRange(db, OUTPUT_MIN_DB, OUTPUT_MAX_DB);
  return clamp01((safe - OUTPUT_MIN_DB) / OUTPUT_SPAN_DB);
}

export function gateNormalizedToPlain(norm: number): number {
  return clampRange(0.01 + clamp01(norm) * 0.99, 0.01, 1.0);
}

export function gatePlainToNormalized(plain: number): number {
  return clamp01((clampRange(plain, 0.01, 1.0) - 0.01) / 0.99);
}

export function swingPlainToNormalized(plain: number): number {
  return clamp01((plain - 0.5) / 0.25);
}

export function swingNormalizedToPlain(norm: number): number {
  return 0.5 + clamp01(norm) * 0.25;
}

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

export function getShapeShortLabel(shapeId: number): string {
  if (shapeId === 0) return 'LIN';
  if (shapeId === 1) return 'SMTH';
  if (shapeId === 2) return 'EXP';
  if (shapeId === 3) return 'OPT';
  return 'SMTH';
}

export function getStereoModeLabel(modeId: number): string {
  if (modeId === 0) return 'LINKED';
  if (modeId === 1) return 'OFFSET';
  if (modeId === 2) return 'INVERSE';
  if (modeId === 3) return 'INDEP L/R';
  return 'LINKED';
}

export function getStereoShortLabel(modeId: number): string {
  if (modeId === 0) return 'LINK';
  if (modeId === 1) return 'OFFS';
  if (modeId === 2) return 'INV';
  if (modeId === 3) return 'L/R';
  return 'LINK';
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

export function formatOneDecimal(v: number): string {
  const neg = v < -0.05;
  const absV = Math.abs(v);
  const rounded = Math.round(absV * 10.0);
  const whole = Math.floor(rounded / 10);
  const frac = rounded - whole * 10;
  return neg ? `-${whole}.${frac}` : `${whole}.${frac}`;
}

export function formatSignedDb(db: number): string {
  const rounded = Math.round(db * 10.0);
  if (rounded === 0) return '0.0 dB';
  const sign = rounded > 0 ? '+' : '-';
  const absR = Math.abs(rounded);
  const whole = Math.floor(absR / 10);
  const frac = absR - whole * 10;
  return `${sign}${whole}.${frac} dB`;
}

export function formatMsValue(ms: number): string {
  if (ms >= 100.0) return `${Math.round(ms)} ms`;
  return `${formatOneDecimal(ms)} ms`;
}

export class MorseMiniState {
  // All 7 rotary knobs stored as normalized [0..1] (exact VST3 normalized domain)
  public depth: number = 1.0;                              // 0..1 -> 0..100%
  public gate: number = gatePlainToNormalized(0.72);       // 0.01..1.00
  public mix: number = 1.0;                                // 0..1 -> 0..100%
  public swing: number = 0.0;                              // 0..1 -> 0.50..0.75 DSP -> 0..100%
  public attackNorm: number = attackMsToNormalized(2.0);   // log 0.1..150 ms
  public releaseNorm: number = releaseMsToNormalized(4.5); // log 0.1..250 ms
  public outputNorm: number = outputDbToNormalized(0.0);   // -24..+12 dB (0.0 dB detent at 2/3)

  // Musical & global parameters
  public internalBpm: number = 122.0;
  public effectiveBpm: number = 122.0;
  public syncEnabled: number = 1;
  public divisionIndex: number = 4;  // 1/16
  public activeLength: number = 16;  // 1..32
  public shapeId: number = 1;        // SMOOTH
  public stereoMode: number = 0;     // LINKED
  public stereoOffset: number = 0;   // 0..31
  public selectedBank: number = 0;   // 0=A, 1=B (kParamPattern)
  public chainMode: number = 0;      // 0..5 (kParamChain)
  public quantize: number = 1;       // 0/1 (kParamQuantize)
  public bypass: number = 0;         // 0/1 (kParamBypass)
  public presetIndex: number = 2;    // 0..15 (03. MORSE CODE default)
  public presetModified: number = 0; // 1 when user modified state after loading preset

  // Editor-only view navigation & performance state
  public gridPage: number = 0;       // 0 = steps 1..16, 1 = steps 17..32
  public editingChannel: number = 0; // 0 = L (or shared), 1 = R (when stereoMode == 3)
  public followPlayback: number = 0; // 0 = manual editing bank/page, 1 = locally follow playing bank/page

  // Envelope click-to-select & Multi-Step Selection state
  public selectedStepIndex: number = -1; // single focused step (-1 = none)
  public selModeActive: number = 0;      // 1 when SELECT mode is toggled on
  public selAnchor: number = -1;         // drag/range anchor
  public selStart: number = -1;          // inclusive selection start (0..31, -1 = none)
  public selEnd: number = -1;            // inclusive selection end (0..31, -1 = none)

  // Local multi-step clipboard (UI-thread only)
  public clipLen: number = 0;
  public clipEnabled: Uint8Array = new Uint8Array(MAX_TOTAL_STEPS);
  public clipTie: Uint8Array = new Uint8Array(MAX_TOTAL_STEPS);
  public clipRatchet: Uint8Array = new Uint8Array(MAX_TOTAL_STEPS);
  public clipLevel: Float64Array = new Float64Array(MAX_TOTAL_STEPS);
  public clipGate: Float64Array = new Float64Array(MAX_TOTAL_STEPS);

  // Overlays & popovers (UI-thread only)
  public openOverlay: number = OVERLAY_NONE;
  public popoverStepIndex: number = -1; // absolute step 0..31
  public popoverDragControl: number = POPOVER_DRAG_NONE;

  // Live Preview snapshot buffers (shared by Euclidean & Mutate popovers)
  public previewActive: number = 0;
  public previewBackupBank: number = 0;
  public previewBackupChannel: number = 0;
  public previewBackupLength: number = 16;
  public previewBackupEnabled: Uint8Array = new Uint8Array(MAX_TOTAL_STEPS);
  public previewBackupTie: Uint8Array = new Uint8Array(MAX_TOTAL_STEPS);
  public previewBackupRatchet: Uint8Array = new Uint8Array(MAX_TOTAL_STEPS);
  public previewBackupLevel: Float64Array = new Float64Array(MAX_TOTAL_STEPS);
  public previewBackupGate: Float64Array = new Float64Array(MAX_TOTAL_STEPS);

  // Configurable Euclidean Popover parameters
  public euclidSteps: number = 16;
  public euclidPulses: number = 5;
  public euclidRotation: number = 0;
  public euclidKeepLevels: number = 1;

  // Controlled Musical Mutate Popover parameters
  public mutateAmount: number = 25; // 0..100%
  public mutateFlags: number = MUTATE_DEFAULT_FLAGS;
  public mutateSeed: number = 0x51a7c329;

  // Direct Numeric Edit Popover state
  public numEditTarget: number = -1; // 0..6 knob, 100 BPM, 101 Steps
  public numEditText: string = '';
  public numEditError: string = '';
  public numEditOriginalNorm: number = 0.0;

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
  public stepEnabled: Uint8Array = new Uint8Array(TOTAL_STEP_SLOTS);
  public stepTie: Uint8Array = new Uint8Array(TOTAL_STEP_SLOTS);
  public stepRatchet: Uint8Array = new Uint8Array(TOTAL_STEP_SLOTS);
  public stepLevel: Float64Array = new Float64Array(TOTAL_STEP_SLOTS);
  public stepGateOverride: Float64Array = new Float64Array(TOTAL_STEP_SLOTS);

  // Tap Tempo state (INTERNAL mode only, bounded 4-tap window)
  public uiTimeMs: number = 0.0;
  public tapTimesMs: Float64Array = new Float64Array(4);
  public tapCount: number = 0;
  public tapLastMs: number = -10000.0;

  // Deterministic RNG seed for Pattern Tools Randomize
  public randomSeed: number = 0x51a7c329;

  // Local UI Undo / Redo stack (32 full pattern snapshots, pre-allocated flat arrays)
  private undoEnabled: Uint8Array = new Uint8Array(MAX_UNDO_HISTORY * TOTAL_STEP_SLOTS);
  private undoTie: Uint8Array = new Uint8Array(MAX_UNDO_HISTORY * TOTAL_STEP_SLOTS);
  private undoRatchet: Uint8Array = new Uint8Array(MAX_UNDO_HISTORY * TOTAL_STEP_SLOTS);
  private undoLevel: Float64Array = new Float64Array(MAX_UNDO_HISTORY * TOTAL_STEP_SLOTS);
  private undoGate: Float64Array = new Float64Array(MAX_UNDO_HISTORY * TOTAL_STEP_SLOTS);
  private undoLength: Int32Array = new Int32Array(MAX_UNDO_HISTORY);
  private undoCursor: number = 0;
  private undoDepth: number = 0;
  private redoDepth: number = 0;

  // Continuous knob / BPM drag state + M3.1 PointerLeave / Capture Safety state
  public activeDragKnob: number = -1;       // 0..6 for knobs, 100 for BPM drag
  public dragStartY: number = 0;
  public dragLastY: number = 0;
  public dragStartValue: number = 0;
  public dragCurrentValue: number = 0;
  public dragFineActive: number = 0;
  public pointerInsideWindow: number = 1;   // 1 inside editor bounds, 0 outside
  public dragReentryRecalibrate: number = 0; // 1 after leave during drag -> next move recalibrates smoothly
  public dragBeginEditSent: number = 0;     // guarantees exact 1:1 Begin -> End pairing
  public dragActiveParamId: number = -1;    // VST3 param ID of active drag

  // Step sequencer paint, vertical level, and multi-select drag state
  public stepDragMode: number = STEP_DRAG_NONE;
  public stepDragStartStep: number = -1;
  public stepDragStartX: number = 0;
  public stepDragStartY: number = 0;
  public stepDragStartLevel: number = 0.85;
  public stepDragPaintTarget: number = 1;
  public stepDragUndoPushed: number = 0;
  public stepDragPaintedMask: Uint8Array = new Uint8Array(MAX_TOTAL_STEPS);

  // Hover & press state
  public hoverTarget: number = HIT_NONE;
  public pressedTarget: number = HIT_NONE;

  // Cached canonical DSP Rhythm Envelope curve (512-pt peak-preserving)
  public readonly envelopeCache: MorseEnvelopePreviewCache = new MorseEnvelopePreviewCache();
  public envelopeRevision: number = 1;

  // M3.2 MIDI, Performance Mode, Performance Lock & User Presets state
  public readonly midi: MorseMidiUiModel = new MorseMidiUiModel();

  // Consumable outgoing UI events + dirty-region tracker
  public readonly events: UiEventQueue = new UiEventQueue();
  public readonly dirtyRegion: DirtyRegionTracker = new DirtyRegionTracker();

  // Compatibility counters
  public dirty: number = 1;
  public revision: number = 1;

  constructor() {
    this.loadDefaultPatterns();
    this.saveCurrentToUndoSlot(0);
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
    this.envelopeRevision += 1;
  }

  public getAttackMs(): number {
    return attackNormalizedToMs(this.attackNorm);
  }

  public getReleaseMs(): number {
    return releaseNormalizedToMs(this.releaseNorm);
  }

  public getOutputDb(): number {
    return outputNormalizedToDb(this.outputNorm);
  }

  public getGatePlain(): number {
    return gateNormalizedToPlain(this.gate);
  }

  public getSwingPlain(): number {
    return swingNormalizedToPlain(this.swing);
  }

  public channelBaseOffset(bank: number, channel: number): number {
    const b = bank !== 0 ? 1 : 0;
    const c = channel !== 0 ? 1 : 0;
    return (b * 2 + c) * MAX_TOTAL_STEPS;
  }

  private slotOffset(bank: number, channel: number, stepIdx: number): number {
    return this.channelBaseOffset(bank, channel) + stepIdx;
  }

  // ===========================================================================
  // SELECTION HELPERS
  // ===========================================================================
  public hasSelection(): boolean {
    return this.selStart >= 0 && this.selEnd >= this.selStart && this.selStart < this.activeLength;
  }

  public getSelectionCount(): number {
    if (!this.hasSelection()) return 0;
    const e = this.selEnd >= this.activeLength ? this.activeLength - 1 : this.selEnd;
    return e - this.selStart + 1;
  }

  public clearSelection(): void {
    this.selAnchor = -1;
    this.selStart = -1;
    this.selEnd = -1;
  }

  public setSelectionRange(a: number, b: number): void {
    const maxS = this.activeLength - 1;
    if (maxS < 0) {
      this.clearSelection();
      return;
    }
    const ca = clampRange(a | 0, 0, maxS);
    const cb = clampRange(b | 0, 0, maxS);
    this.selStart = ca <= cb ? ca : cb;
    this.selEnd = ca <= cb ? cb : ca;
    this.selectedStepIndex = cb;
  }

  public isStepSelected(absIdx: number): boolean {
    if (!this.hasSelection()) return false;
    return absIdx >= this.selStart && absIdx <= this.selEnd;
  }

  // ===========================================================================
  // LIVE PREVIEW SNAPSHOT HELPERS (EUCLIDEAN & MUTATE)
  // ===========================================================================
  public capturePreviewBackup(): void {
    const bank = this.selectedBank;
    const ch = this.getCurrentChannel();
    const baseOff = this.channelBaseOffset(bank, ch);
    this.previewBackupBank = bank;
    this.previewBackupChannel = ch;
    this.previewBackupLength = this.activeLength;
    for (let i = 0; i < MAX_TOTAL_STEPS; i++) {
      const o = baseOff + i;
      this.previewBackupEnabled[i] = this.stepEnabled[o];
      this.previewBackupTie[i] = this.stepTie[o];
      this.previewBackupRatchet[i] = this.stepRatchet[o];
      this.previewBackupLevel[i] = this.stepLevel[o];
      this.previewBackupGate[i] = this.stepGateOverride[o];
    }
    this.previewActive = 1;
  }

  public savePreviewBackupToCurrentUndoSlot(): void {
    // Save current full state first, then overlay the pre-preview channel so Undo returns to exact pre-preview!
    this.saveCurrentToUndoSlot(this.undoCursor);
    const base = this.undoCursor * TOTAL_STEP_SLOTS;
    const bank = this.previewBackupBank;
    const ch = this.previewBackupChannel;
    const isIndep = this.stereoMode === 3;
    const chOff = this.channelBaseOffset(bank, ch);
    const chOffR = this.channelBaseOffset(bank, 1);
    for (let i = 0; i < MAX_TOTAL_STEPS; i++) {
      this.undoEnabled[base + chOff + i] = this.previewBackupEnabled[i];
      this.undoTie[base + chOff + i] = this.previewBackupTie[i];
      this.undoRatchet[base + chOff + i] = this.previewBackupRatchet[i];
      this.undoLevel[base + chOff + i] = this.previewBackupLevel[i];
      this.undoGate[base + chOff + i] = this.previewBackupGate[i];
      if (!isIndep && ch === 0) {
        this.undoEnabled[base + chOffR + i] = this.previewBackupEnabled[i];
        this.undoTie[base + chOffR + i] = this.previewBackupTie[i];
        this.undoRatchet[base + chOffR + i] = this.previewBackupRatchet[i];
        this.undoLevel[base + chOffR + i] = this.previewBackupLevel[i];
        this.undoGate[base + chOffR + i] = this.previewBackupGate[i];
      }
    }
    this.undoLength[this.undoCursor] = this.previewBackupLength;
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
    this.presetModified = 0;
    this.envelopeRevision += 1;
    this.markFullDirty();
  }

  // ===========================================================================
  // LOCAL UI UNDO / REDO (32-step ring buffer, strictly non-RT)
  // ===========================================================================
  private saveCurrentToUndoSlot(slot: number): void {
    const base = slot * TOTAL_STEP_SLOTS;
    for (let i = 0; i < TOTAL_STEP_SLOTS; i++) {
      this.undoEnabled[base + i] = this.stepEnabled[i];
      this.undoTie[base + i] = this.stepTie[i];
      this.undoRatchet[base + i] = this.stepRatchet[i];
      this.undoLevel[base + i] = this.stepLevel[i];
      this.undoGate[base + i] = this.stepGateOverride[i];
    }
    this.undoLength[slot] = this.activeLength;
  }

  private restoreFromUndoSlotAndEmit(slot: number): void {
    const base = slot * TOTAL_STEP_SLOTS;
    const isIndep = this.stereoMode === 3;
    const savedLen = this.undoLength[slot];
    if (savedLen >= 1 && savedLen <= MAX_TOTAL_STEPS && savedLen !== this.activeLength) {
      this.activeLength = savedLen;
      if (this.activeLength <= VISIBLE_STEPS && this.gridPage !== 0) {
        this.gridPage = 0;
      }
      this.events.pushInstantParam(VST3_PARAM_STEPS, (this.activeLength - 1) / (MAX_TOTAL_STEPS - 1));
      this.markControlsDirty();
    }
    for (let bank = 0; bank < 2; bank++) {
      for (let ch = 0; ch < 2; ch++) {
        const chOff = this.channelBaseOffset(bank, ch);
        for (let s = 0; s < MAX_TOTAL_STEPS; s++) {
          const idx = chOff + s;
          const en = this.undoEnabled[base + idx];
          const tie = this.undoTie[base + idx];
          const rat = this.undoRatchet[base + idx];
          const lvl = this.undoLevel[base + idx];
          const gate = this.undoGate[base + idx];
          const changed =
            this.stepEnabled[idx] !== en ||
            this.stepTie[idx] !== tie ||
            this.stepRatchet[idx] !== rat ||
            Math.abs(this.stepLevel[idx] - lvl) > 1e-6 ||
            Math.abs(this.stepGateOverride[idx] - gate) > 1e-6;
          if (changed) {
            this.stepEnabled[idx] = en;
            this.stepTie[idx] = tie;
            this.stepRatchet[idx] = rat;
            this.stepLevel[idx] = lvl;
            this.stepGateOverride[idx] = gate;
            if (isIndep || ch === 0) {
              this.events.pushStepEdit(bank, isIndep ? ch : 2, s, en, tie, rat, lvl, gate);
            }
          }
        }
      }
    }
    this.envelopeRevision += 1;
    this.markHeaderDirty();
    this.markEnvelopeDirty();
    this.markSequencerDirty();
  }

  public canUndo(): boolean {
    return this.undoDepth > 0;
  }

  public canRedo(): boolean {
    return this.redoDepth > 0;
  }

  public getUndoDepth(): number {
    return this.undoDepth;
  }

  public getRedoDepth(): number {
    return this.redoDepth;
  }

  public resetUndoHistory(): void {
    this.undoCursor = 0;
    this.undoDepth = 0;
    this.redoDepth = 0;
    this.saveCurrentToUndoSlot(0);
  }

  public commitUndoCheckpoint(): void {
    const nextSlot = (this.undoCursor + 1) % MAX_UNDO_HISTORY;
    this.saveCurrentToUndoSlot(nextSlot);
    this.undoCursor = nextSlot;
    if (this.undoDepth < MAX_UNDO_HISTORY - 1) {
      this.undoDepth += 1;
    }
    this.redoDepth = 0;
    this.markHeaderDirty();
  }

  public beginUndoablePatternGesture(): void {
    this.saveCurrentToUndoSlot(this.undoCursor);
  }

  public performUndo(): boolean {
    if (this.undoDepth <= 0) return false;
    this.saveCurrentToUndoSlot(this.undoCursor);
    const prevSlot = (this.undoCursor - 1 + MAX_UNDO_HISTORY) % MAX_UNDO_HISTORY;
    this.undoCursor = prevSlot;
    this.undoDepth -= 1;
    if (this.redoDepth < MAX_UNDO_HISTORY - 1) {
      this.redoDepth += 1;
    }
    this.restoreFromUndoSlotAndEmit(prevSlot);
    return true;
  }

  public performRedo(): boolean {
    if (this.redoDepth <= 0) return false;
    const nextSlot = (this.undoCursor + 1) % MAX_UNDO_HISTORY;
    this.undoCursor = nextSlot;
    this.redoDepth -= 1;
    if (this.undoDepth < MAX_UNDO_HISTORY - 1) {
      this.undoDepth += 1;
    }
    this.restoreFromUndoSlotAndEmit(nextSlot);
    return true;
  }

  // ===========================================================================
  // TAP TEMPO (INTERNAL mode only)
  // ===========================================================================
  public setUiTimeMs(timeMs: number): void {
    if (timeMs >= 0.0 && Number.isFinite(timeMs)) {
      this.uiTimeMs = timeMs;
    }
  }

  public recordTap(timeMs: number): number {
    if (this.syncEnabled !== 0) return -1.0;

    const dt = timeMs - this.tapLastMs;
    if (dt > 2000.0 || dt <= 80.0 || this.tapCount === 0) {
      this.tapTimesMs[0] = timeMs;
      this.tapCount = 1;
      this.tapLastMs = timeMs;
      return -1.0;
    }

    if (this.tapCount < 4) {
      this.tapTimesMs[this.tapCount] = timeMs;
      this.tapCount += 1;
    } else {
      this.tapTimesMs[0] = this.tapTimesMs[1];
      this.tapTimesMs[1] = this.tapTimesMs[2];
      this.tapTimesMs[2] = this.tapTimesMs[3];
      this.tapTimesMs[3] = timeMs;
    }
    this.tapLastMs = timeMs;

    const span = this.tapTimesMs[this.tapCount - 1] - this.tapTimesMs[0];
    const intervals = this.tapCount - 1;
    if (span <= 0.0 || intervals <= 0) return -1.0;

    const avgMs = span / intervals;
    const rawBpm = 60000.0 / avgMs;
    const clampedBpm = Math.round(clampRange(rawBpm, 30.0, 300.0) * 10.0) / 10.0;
    this.internalBpm = clampedBpm;
    if (this.hostSyncActive === 0) {
      this.effectiveBpm = clampedBpm;
    }
    this.envelopeRevision += 1;
    this.markControlsDirty();
    this.markEnvelopeDirty();
    return clampedBpm;
  }

  // ===========================================================================
  // DIRTY-REGION INVALIDATION
  // ===========================================================================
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

  public markControlsDirty(): void {
    this.dirty = 1;
    this.revision += 1;
    this.dirtyRegion.markRect(0, CONTROLS_Y - 2, EDITOR_BASE_WIDTH, CONTROLS_H + 4);
  }

  public markTimingDirty(): void {
    this.markControlsDirty();
  }

  public markKnobsDirty(): void {
    this.markControlsDirty();
  }

  public markEnvelopeDirty(): void {
    this.dirty = 1;
    this.revision += 1;
    this.dirtyRegion.markRect(ENV_PLOT_X - 2, ENV_PLOT_Y - 2, ENV_PLOT_W + 4, ENV_PLOT_H + 4);
  }

  public markSequencerDirty(): void {
    this.dirty = 1;
    this.revision += 1;
    this.dirtyRegion.markRect(SEQ_PANEL_X - 2, SEQ_PANEL_Y - 2, SEQ_PANEL_W + 4, SEQ_PANEL_H + 4);
  }

  public markFooterDirty(): void {
    this.dirty = 1;
    this.revision += 1;
    this.dirtyRegion.markRect(FOOTER_X - 2, FOOTER_Y - 2, FOOTER_W + 4, FOOTER_H + 4);
  }

  public markPlayheadDirty(): void {
    this.dirty = 1;
    this.revision += 1;
    this.dirtyRegion.markRect(ENV_PLOT_X - 2, ENV_PLOT_Y - 2, ENV_PLOT_W + 4, ENV_PLOT_H + 4);
    this.dirtyRegion.markRect(GRID_X - 10, GRID_Y - 6, GRID_W + 20, GRID_H + 14);
    this.dirtyRegion.markRect(FOOTER_X - 2, FOOTER_Y - 2, FOOTER_W + 4, FOOTER_H + 4);
  }

  public markDirty(): void {
    this.markFullDirty();
  }

  public markEnvelopeChanged(): void {
    this.envelopeRevision += 1;
    this.markEnvelopeDirty();
  }

  public markUserModified(): void {
    if (this.presetModified === 0) {
      this.presetModified = 1;
      this.markHeaderDirty();
    }
  }

  // ===========================================================================
  // ENVELOPE PREVIEW SYNC
  // ===========================================================================
  public ensureEnvelopePreviewUpToDate(): void {
    const bank = this.selectedBank;
    const baseL = this.channelBaseOffset(bank, 0);
    const baseR = this.channelBaseOffset(bank, 1);
    this.envelopeCache.ensureUpToDate(
      this.envelopeRevision,
      this.stepEnabled,
      this.stepTie,
      this.stepRatchet,
      this.stepLevel,
      this.stepGateOverride,
      baseL,
      baseR,
      this.activeLength,
      this.bpm,
      this.divisionIndex,
      this.getSwingPlain(),
      this.getGatePlain(),
      this.getAttackMs(),
      this.getReleaseMs(),
      this.shapeId,
      this.depth,
      this.stereoMode,
      this.stereoOffset
    );
  }

  // ===========================================================================
  // STEP ACCESSORS
  // ===========================================================================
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
    if (this.selectedStepIndex >= this.activeLength) {
      this.selectedStepIndex = -1;
    }
    if (this.selStart >= this.activeLength) {
      this.clearSelection();
    } else if (this.selEnd >= this.activeLength) {
      this.selEnd = this.activeLength - 1;
    }
    this.envelopeRevision += 1;
    this.markControlsDirty();
    this.markEnvelopeDirty();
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
    this.envelopeRevision += 1;
    this.markEnvelopeDirty();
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

  // ===========================================================================
  // KNOB ACCESSORS (0..6)
  // ===========================================================================
  public getKnobDefaultValue(knobIdx: number): number {
    if (knobIdx === PARAM_DEPTH) return 1.0;
    if (knobIdx === PARAM_GATE) return gatePlainToNormalized(0.72);
    if (knobIdx === PARAM_MIX) return 1.0;
    if (knobIdx === PARAM_SWING) return 0.0;
    if (knobIdx === PARAM_ATTACK) return attackMsToNormalized(2.0);
    if (knobIdx === PARAM_RELEASE) return releaseMsToNormalized(4.5);
    if (knobIdx === PARAM_OUTPUT) return outputDbToNormalized(0.0);
    return 0.0;
  }

  public getKnobNominalNorm(knobIdx: number): number {
    if (knobIdx === PARAM_OUTPUT) return outputDbToNormalized(0.0);
    return -1.0;
  }

  public getKnobValue(knobIdx: number): number {
    if (knobIdx === PARAM_DEPTH) return this.depth;
    if (knobIdx === PARAM_GATE) return this.gate;
    if (knobIdx === PARAM_MIX) return this.mix;
    if (knobIdx === PARAM_SWING) return this.swing;
    if (knobIdx === PARAM_ATTACK) return this.attackNorm;
    if (knobIdx === PARAM_RELEASE) return this.releaseNorm;
    if (knobIdx === PARAM_OUTPUT) return this.outputNorm;
    return 0.0;
  }

  public setKnobNormalizedFromHost(knobIdx: number, normValue: number): void {
    if (!Number.isFinite(normValue)) return;
    const v = clamp01(normValue);
    let affectsEnvelope = false;
    if (knobIdx === PARAM_DEPTH) {
      if (Math.abs(this.depth - v) < 1e-6) return;
      this.depth = v;
      affectsEnvelope = true;
    } else if (knobIdx === PARAM_GATE) {
      if (Math.abs(this.gate - v) < 1e-6) return;
      this.gate = v;
      affectsEnvelope = true;
    } else if (knobIdx === PARAM_MIX) {
      if (Math.abs(this.mix - v) < 1e-6) return;
      this.mix = v;
    } else if (knobIdx === PARAM_SWING) {
      if (Math.abs(this.swing - v) < 1e-6) return;
      this.swing = v;
      affectsEnvelope = true;
    } else if (knobIdx === PARAM_ATTACK) {
      if (Math.abs(this.attackNorm - v) < 1e-6) return;
      this.attackNorm = v;
      affectsEnvelope = true;
    } else if (knobIdx === PARAM_RELEASE) {
      if (Math.abs(this.releaseNorm - v) < 1e-6) return;
      this.releaseNorm = v;
      affectsEnvelope = true;
    } else if (knobIdx === PARAM_OUTPUT) {
      if (Math.abs(this.outputNorm - v) < 1e-6) return;
      this.outputNorm = v;
    } else {
      return;
    }
    this.markControlsDirty();
    if (affectsEnvelope) {
      this.envelopeRevision += 1;
      this.markEnvelopeDirty();
    }
  }

  public setKnobValue(knobIdx: number, value: number): void {
    this.setKnobNormalizedFromHost(knobIdx, value);
  }

  public getKnobDisplayPercent(knobIdx: number): number {
    if (knobIdx === PARAM_DEPTH) return Math.round(this.depth * 100);
    if (knobIdx === PARAM_GATE) return Math.round(this.getGatePlain() * 100);
    if (knobIdx === PARAM_MIX) return Math.round(this.mix * 100);
    if (knobIdx === PARAM_SWING) return Math.round(this.swing * 100);
    return Math.round(this.getKnobValue(knobIdx) * 100);
  }

  public getKnobDisplayText(knobIdx: number): string {
    if (knobIdx === PARAM_DEPTH) return `${Math.round(this.depth * 100)}%`;
    if (knobIdx === PARAM_GATE) return `${Math.round(this.getGatePlain() * 100)}%`;
    if (knobIdx === PARAM_MIX) return `${Math.round(this.mix * 100)}%`;
    if (knobIdx === PARAM_SWING) return `${Math.round(this.swing * 100)}%`;
    if (knobIdx === PARAM_ATTACK) return formatMsValue(this.getAttackMs());
    if (knobIdx === PARAM_RELEASE) return formatMsValue(this.getReleaseMs());
    if (knobIdx === PARAM_OUTPUT) return formatSignedDb(this.getOutputDb());
    return '0%';
  }

  public getKnobLabel(knobIdx: number): string {
    if (knobIdx === PARAM_DEPTH) return 'DEPTH';
    if (knobIdx === PARAM_GATE) return 'GATE';
    if (knobIdx === PARAM_MIX) return 'MIX';
    if (knobIdx === PARAM_SWING) return 'SWING';
    if (knobIdx === PARAM_ATTACK) return 'ATTACK';
    if (knobIdx === PARAM_RELEASE) return 'RELEASE';
    if (knobIdx === PARAM_OUTPUT) return 'OUTPUT';
    return 'PARAM';
  }

  // ===========================================================================
  // SILENT HOST -> GUI PARAMETER SYNC (ALL 19 VST3 PARAMETERS, 0 OUTGOING EVENTS)
  // ===========================================================================
  public setHostParameter(vst3ParamId: number, normalizedValue: number): void {
    if (!Number.isFinite(normalizedValue)) return;
    const n = clamp01(normalizedValue);
    if (vst3ParamId === VST3_PARAM_BYPASS) {
      const b = n >= 0.5 ? 1 : 0;
      if (this.bypass !== b) {
        this.bypass = b;
        this.markHeaderDirty();
        this.markEnvelopeDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_BPM) {
      const bpmVal = 30.0 + n * 270.0;
      if (Math.abs(this.internalBpm - bpmVal) > 1e-4) {
        this.internalBpm = bpmVal;
        if (this.hostSyncActive === 0) {
          this.effectiveBpm = bpmVal;
          this.envelopeRevision += 1;
          this.markEnvelopeDirty();
        }
        this.markControlsDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_SYNC) {
      const s = n >= 0.5 ? 1 : 0;
      if (this.syncEnabled !== s) {
        this.syncEnabled = s;
        if (s === 0) {
          this.hostSyncActive = 0;
          this.effectiveBpm = this.internalBpm;
          this.envelopeRevision += 1;
          this.markEnvelopeDirty();
        }
        this.markControlsDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_DIVISION) {
      const d = clampRange(Math.round(n * (NUM_DIVISIONS - 1)), 0, NUM_DIVISIONS - 1);
      if (this.divisionIndex !== d) {
        this.divisionIndex = d;
        this.envelopeRevision += 1;
        this.markControlsDirty();
        this.markEnvelopeDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_STEPS) {
      const len = clampRange(Math.round(1.0 + n * (MAX_TOTAL_STEPS - 1)), 1, MAX_TOTAL_STEPS);
      this.setActiveLengthFromHost(len);
    } else if (vst3ParamId === VST3_PARAM_GATE) {
      this.setKnobNormalizedFromHost(PARAM_GATE, n);
    } else if (vst3ParamId === VST3_PARAM_ATTACK_MS) {
      this.setKnobNormalizedFromHost(PARAM_ATTACK, n);
    } else if (vst3ParamId === VST3_PARAM_RELEASE_MS) {
      this.setKnobNormalizedFromHost(PARAM_RELEASE, n);
    } else if (vst3ParamId === VST3_PARAM_DEPTH) {
      this.setKnobNormalizedFromHost(PARAM_DEPTH, n);
    } else if (vst3ParamId === VST3_PARAM_SHAPE) {
      const sh = clampRange(Math.round(n * (NUM_SHAPES - 1)), 0, NUM_SHAPES - 1);
      if (this.shapeId !== sh) {
        this.shapeId = sh;
        this.envelopeRevision += 1;
        this.markControlsDirty();
        this.markEnvelopeDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_SWING) {
      this.setKnobNormalizedFromHost(PARAM_SWING, n);
    } else if (vst3ParamId === VST3_PARAM_MIX) {
      this.setKnobNormalizedFromHost(PARAM_MIX, n);
    } else if (vst3ParamId === VST3_PARAM_OUTPUT_DB) {
      this.setKnobNormalizedFromHost(PARAM_OUTPUT, n);
    } else if (vst3ParamId === VST3_PARAM_STEREO_MODE) {
      const sm = clampRange(Math.round(n * (NUM_STEREO_MODES - 1)), 0, NUM_STEREO_MODES - 1);
      if (this.stereoMode !== sm) {
        this.stereoMode = sm;
        if (sm !== 3) this.editingChannel = 0;
        this.envelopeRevision += 1;
        this.markControlsDirty();
        this.markEnvelopeDirty();
        this.markSequencerDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_STEREO_OFFSET) {
      const off = clampRange(Math.round(n * (MAX_TOTAL_STEPS - 1)), 0, MAX_TOTAL_STEPS - 1);
      if (this.stereoOffset !== off) {
        this.stereoOffset = off;
        this.envelopeRevision += 1;
        this.markControlsDirty();
        this.markEnvelopeDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_PATTERN) {
      const bank = n >= 0.5 ? 1 : 0;
      if (this.selectedBank !== bank) {
        this.selectedBank = bank;
        this.envelopeRevision += 1;
        this.markHeaderDirty();
        this.markEnvelopeDirty();
        this.markSequencerDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_CHAIN) {
      const ch = clampRange(Math.round(n * (NUM_CHAIN_MODES - 1)), 0, NUM_CHAIN_MODES - 1);
      if (this.chainMode !== ch) {
        this.chainMode = ch;
        this.markHeaderDirty();
        this.markFooterDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_QUANTIZE) {
      const q = n >= 0.5 ? 1 : 0;
      if (this.quantize !== q) {
        this.quantize = q;
        this.markFooterDirty();
      }
    } else if (vst3ParamId === VST3_PARAM_FACTORY_PRESET) {
      const p = clampRange(Math.round(n * (NUM_FACTORY_PRESETS - 1)), 0, NUM_FACTORY_PRESETS - 1);
      if (this.presetIndex !== p || this.presetModified !== 0) {
        this.presetIndex = p;
        this.presetModified = 0;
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
    let controlsChanged = false;
    let playheadChanged = false;
    let seqChanged = false;

    if (this.playingBank !== safeBank || this.pendingBank !== safePending) {
      this.playingBank = safeBank;
      this.pendingBank = safePending;
      headerChanged = true;
      playheadChanged = true;
    }

    // M3.1 Follow Playback (strictly local UI view tracking — ZERO host/DSP events!)
    if (this.followPlayback !== 0 && safePlay !== 0 && this.openOverlay === OVERLAY_NONE && this.previewActive === 0) {
      if (this.selectedBank !== safeBank) {
        this.selectedBank = safeBank;
        this.envelopeRevision += 1;
        headerChanged = true;
        seqChanged = true;
      }
      if (this.activeLength > VISIBLE_STEPS) {
        const targetPage = safeStep >= VISIBLE_STEPS ? 1 : 0;
        if (this.gridPage !== targetPage) {
          this.gridPage = targetPage;
          seqChanged = true;
        }
      }
    }

    if (this.hostSyncActive !== safeSync || Math.abs(this.effectiveBpm - safeBpm) > 0.05) {
      this.hostSyncActive = safeSync;
      this.effectiveBpm = safeBpm;
      controlsChanged = true;
      this.envelopeRevision += 1;
    }
    if (this.isPlaying !== safePlay) {
      this.isPlaying = safePlay;
      controlsChanged = true;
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
    if (controlsChanged) this.markControlsDirty();
    if (seqChanged) {
      this.markEnvelopeDirty();
      this.markSequencerDirty();
    }
    if (playheadChanged) this.markPlayheadDirty();
  }

  // ===========================================================================
  // M3.2 SILENT MIDI / PERFORMANCE LOCK / UI FLAGS SYNC (ZERO OUTGOING EVENTS)
  // ===========================================================================
  public getUiFlagsBitmask(): number {
    let flags = 0;
    if (this.midi.performanceMode !== 0) flags |= UI_FLAG_PERFORMANCE_MODE;
    if (this.midi.lockGrid !== 0) flags |= UI_FLAG_LOCK_GRID;
    return flags;
  }

  public syncPerfLockAndFlagsFromHost(lockMask: number, uiFlags: number): void {
    const cleanLock = lockMask & 0xff;
    const perfMode = (uiFlags & UI_FLAG_PERFORMANCE_MODE) !== 0 ? 1 : 0;
    const lockGrid = (uiFlags & UI_FLAG_LOCK_GRID) !== 0 ? 1 : 0;
    if (
      this.midi.perfLockMask !== cleanLock ||
      this.midi.performanceMode !== perfMode ||
      this.midi.lockGrid !== lockGrid
    ) {
      this.midi.perfLockMask = cleanLock;
      this.midi.performanceMode = perfMode;
      this.midi.lockGrid = lockGrid;
      this.markFullDirty();
    }
  }

  public syncMidiHeaderFromHost(
    enabled: number,
    pgmEnabled: number,
    channelFilter: number,
    profileId: number
  ): void {
    this.midi.midiEnabled = enabled !== 0 ? 1 : 0;
    this.midi.programChangeEnabled = pgmEnabled !== 0 ? 1 : 0;
    this.midi.channelFilter = clampRange(channelFilter | 0, 0, 16);
    this.midi.activeProfileId = clampRange(profileId | 0, 0, 5);
    this.markFullDirty();
  }

  public syncMidiSlotFromHost(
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
    this.midi.setSlot(idx, enabled, ch, cc, kind, targetId, mode, curve, invert, pickup, minNorm, maxNorm);
    this.markFullDirty();
  }

  public syncMidiLearnFromHost(
    status: number,
    targetKind: number,
    targetId: number,
    mode: number,
    ch: number,
    cc: number,
    hostLiveSeen: number
  ): void {
    this.midi.learnStatus = status | 0;
    this.midi.learnTargetKind = targetKind | 0;
    this.midi.learnTargetId = targetId | 0;
    this.midi.learnMode = mode | 0;
    this.midi.learnCapturedChannel = ch | 0;
    this.midi.learnCapturedCc = cc | 0;
    this.midi.hostLiveLearnSeen = hostLiveSeen !== 0 ? 1 : 0;
    this.markFullDirty();
  }

  public pushMidiMonitorFromHost(
    source: number,
    channel: number,
    cc: number,
    val: number,
    targetKind: number,
    targetId: number,
    norm: number,
    pickupWait: number
  ): void {
    this.midi.pushMonitorEntry(source, channel, cc, val, targetKind, targetId, norm, pickupWait);
    this.markHeaderDirty();
    if (this.openOverlay === OVERLAY_MIDI_SETTINGS) {
      this.markFullDirty();
    }
  }
}
