/**
 * MORSE M3.1 — Canonical Native Plugin UI Controller (GeaStack-strict)
 *
 * Implements hardened pointer lifecycle safety (zero PointerLeave jumps, zero
 * sentinel-coordinate deltas, single Begin->Change->End automation pairing,
 * Output 0.0 dB smooth precision detent), Envelope click-to-select, Follow
 * Playback, Multi-Step Selection + batch ops, Configurable Euclidean with live
 * preview, Controlled Musical Mutate with live preview, and Direct Numeric Edit.
 */

import { clamp01, clampRange, pointInCircle, pointInRect } from '../geapanel/Geometry';
import {
  KEY_BACKSPACE,
  KEY_ENTER,
  KEY_ESCAPE,
  POINTER_MOD_ALT,
  POINTER_MOD_DOUBLE_CLICK,
  POINTER_MOD_RIGHT_OR_CTRL,
  POINTER_MOD_SHIFT,
  computeDetentDragDeltaNorm,
  computeDragDeltaNorm,
  hasModifier,
  isValidPointerCoord,
} from '../geapanel/PointerState';
import {
  ART_ACCENT_LEVEL,
  ART_ACCENT_THRESHOLD,
  ART_NORMAL_LEVEL,
  applyStepEnabled,
  applyStepRatchet,
  applyStepStaccato,
  applyStepTie,
  normalizeBankChannel,
} from '../core/MorseArticulation';
import {
  MUTATE_FLAG_ACTIVE,
  MUTATE_FLAG_LEVELS,
  MUTATE_FLAG_PRESERVE_DENSITY,
  MUTATE_FLAG_PRESERVE_DOWNBEAT,
  MUTATE_FLAG_PRESERVE_TIES,
  MUTATE_FLAG_RATCHETS,
  MUTATE_FLAG_STACCATO,
  MUTATE_FLAG_TIES,
  NUM_PATTERN_TOOLS,
  NUM_SEL_OPS,
  SEL_OP_COPY,
  SEL_OP_PASTE,
  TOOL_CLEAR,
  TOOL_COPY_A_TO_B,
  TOOL_COPY_B_TO_A,
  TOOL_EUCLIDEAN_5,
  TOOL_EUCLIDEAN_7,
  TOOL_FILL,
  TOOL_INVERT,
  TOOL_RANDOMIZE,
  TOOL_REVERSE,
  TOOL_SHIFT_LEFT,
  TOOL_SHIFT_RIGHT,
  TOOL_SWAP_AB,
  applySelectionRangeOp,
  copyBankChannel,
  patternClear,
  patternEuclidean,
  patternEuclideanConfig,
  patternFill,
  patternInvert,
  patternMutateFromSnapshot,
  patternRandomize,
  patternReverse,
  patternShift,
  swapBankChannels,
} from '../core/MorsePatternTools';
import {
  DRAG_BPM_ID,
  MAX_TOTAL_STEPS,
  MorseMiniState,
  NUM_CHAIN_MODES,
  NUM_DIVISIONS,
  NUM_EDIT_STEPS_ID,
  NUM_FACTORY_PRESETS,
  NUM_SHAPES,
  NUM_STEREO_MODES,
  OVERLAY_ABOUT,
  OVERLAY_EUCLIDEAN,
  OVERLAY_MIDI_SETTINGS,
  OVERLAY_MUTATE,
  OVERLAY_NONE,
  OVERLAY_NUMERIC_EDIT,
  OVERLAY_PATTERN_TOOLS,
  OVERLAY_PERF_LOCK,
  OVERLAY_PRESETS,
  OVERLAY_SELECTION_TOOLS,
  OVERLAY_STEP_EDITOR,
  OVERLAY_USER_PRESETS,
  PARAM_ATTACK,
  PARAM_DEPTH,
  PARAM_GATE,
  PARAM_MIX,
  PARAM_OUTPUT,
  PARAM_RELEASE,
  PARAM_SWING,
  POPOVER_DRAG_GATE,
  POPOVER_DRAG_LEVEL,
  POPOVER_DRAG_MUTATE_AMT,
  POPOVER_DRAG_NONE,
  STACCATO_THRESHOLD,
  STEP_DRAG_LEVEL,
  STEP_DRAG_NONE,
  STEP_DRAG_PAINT,
  STEP_DRAG_PENDING,
  STEP_DRAG_SELECT,
  VISIBLE_STEPS,
  VST3_PARAM_ATTACK_MS,
  VST3_PARAM_BPM,
  VST3_PARAM_BYPASS,
  VST3_PARAM_CHAIN,
  VST3_PARAM_DEPTH,
  VST3_PARAM_DIVISION,
  VST3_PARAM_FACTORY_PRESET,
  VST3_PARAM_GATE,
  VST3_PARAM_MIX,
  VST3_PARAM_OUTPUT_DB,
  VST3_PARAM_PATTERN,
  VST3_PARAM_QUANTIZE,
  VST3_PARAM_RELEASE_MS,
  VST3_PARAM_SHAPE,
  VST3_PARAM_STEPS,
  VST3_PARAM_STEREO_MODE,
  VST3_PARAM_STEREO_OFFSET,
  VST3_PARAM_SWING,
  VST3_PARAM_SYNC,
  attackMsToNormalized,
  formatOneDecimal,
  gatePlainToNormalized,
  outputDbToNormalized,
  outputNormalizedToDb,
  releaseMsToNormalized,
} from '../core/MorseMiniState';
import {
  ABOUT_BTN_H, ABOUT_BTN_W, ABOUT_BTN_X, ABOUT_BTN_Y,
  ABOUT_MODAL_H, ABOUT_MODAL_W, ABOUT_MODAL_X, ABOUT_MODAL_Y,
  BANK_A_H, BANK_A_W, BANK_A_X, BANK_A_Y,
  BANK_B_H, BANK_B_W, BANK_B_X, BANK_B_Y,
  BPM_BOX_H, BPM_BOX_W, BPM_BOX_X, BPM_BOX_Y,
  BYPASS_BTN_H, BYPASS_BTN_W, BYPASS_BTN_X, BYPASS_BTN_Y,
  CHAIN_SEG_H, CHAIN_SEG_ITEM_W, CHAIN_SEG_X, CHAIN_SEG_Y,
  CH_L_H, CH_L_W, CH_L_X, CH_L_Y,
  CH_R_H, CH_R_W, CH_R_X, CH_R_Y,
  DIV_BOX_H, DIV_BOX_W, DIV_BOX_X, DIV_BOX_Y,
  DIV_NEXT_H, DIV_NEXT_W, DIV_NEXT_X, DIV_NEXT_Y,
  DIV_PREV_H, DIV_PREV_W, DIV_PREV_X, DIV_PREV_Y,
  ENV_PLOT_H, ENV_PLOT_W, ENV_PLOT_X, ENV_PLOT_Y,
  EUCLID_BTN_H, EUCLID_BTN_W, EUCLID_BTN_X, EUCLID_BTN_Y,
  EUCLID_POP_H, EUCLID_POP_W, EUCLID_POP_X, EUCLID_POP_Y,
  FOLLOW_BTN_H, FOLLOW_BTN_W, FOLLOW_BTN_X, FOLLOW_BTN_Y,
  GRID_STEP_H, GRID_STEP_W, GRID_Y,
  HIT_ABOUT, HIT_ABOUT_CLOSE, HIT_BANK_A, HIT_BANK_B, HIT_BPM, HIT_BYPASS,
  HIT_CHAIN_BASE, HIT_CH_L, HIT_CH_R, HIT_DIVISION, HIT_DIV_NEXT, HIT_DIV_PREV,
  HIT_ENV_PLOT, HIT_EUCLID_APPLY, HIT_EUCLID_BTN, HIT_EUCLID_CANCEL,
  HIT_EUCLID_KEEP_LVL, HIT_EUCLID_PULSES_DEC, HIT_EUCLID_PULSES_INC,
  HIT_EUCLID_ROT_DEC, HIT_EUCLID_ROT_INC, HIT_EUCLID_STEPS_DEC, HIT_EUCLID_STEPS_INC,
  HIT_FOLLOW_BTN, HIT_KNOB_BASE, HIT_KNOB_VAL_BASE,
  HIT_LEN_DEC, HIT_LEN_INC, HIT_LEN_VAL,
  HIT_MUTATE_AMT_DEC, HIT_MUTATE_AMT_INC, HIT_MUTATE_AMT_SLIDER,
  HIT_MUTATE_APPLY, HIT_MUTATE_BTN, HIT_MUTATE_CANCEL, HIT_MUTATE_FLAG_BASE, HIT_MUTATE_RESEED,
  HIT_NONE, HIT_NUM_APPLY, HIT_NUM_CANCEL, HIT_NUM_DEFAULT, HIT_NUM_KEY_BASE,
  HIT_OFFSET_DEC, HIT_OFFSET_INC, HIT_PAGE_1, HIT_PAGE_2,
  HIT_POPOVER_BODY, HIT_POPOVER_CLOSE, HIT_POPOVER_ENABLED,
  HIT_POPOVER_GATE, HIT_POPOVER_GATE_AUTO, HIT_POPOVER_LEVEL, HIT_POPOVER_RATCHET_BASE,
  HIT_POPOVER_STAC, HIT_POPOVER_TIE, HIT_PRESET_ITEM_BASE, HIT_PRESET_MENU,
  HIT_PRESET_NEXT, HIT_PRESET_PREV, HIT_PRESET_REVERT, HIT_QUANTIZE, HIT_REDO,
  HIT_SEL_ACT_BTN, HIT_SEL_BTN, HIT_SEL_CLEAR_SEL, HIT_SEL_CLOSE, HIT_SEL_OP_BASE,
  HIT_SHAPE_BASE, HIT_STAC_BASE, HIT_STEP_BASE, HIT_STEREO_BASE, HIT_SYNC,
  HIT_TAP, HIT_TIE_BASE, HIT_TOOLS_BTN, HIT_TOOL_ITEM_BASE, HIT_UNDO,
  LEN_DEC_H, LEN_DEC_W, LEN_DEC_X, LEN_DEC_Y,
  LEN_INC_H, LEN_INC_W, LEN_INC_X, LEN_INC_Y,
  LEN_VAL_H, LEN_VAL_W, LEN_VAL_X, LEN_VAL_Y,
  MUTATE_BTN_H, MUTATE_BTN_W, MUTATE_BTN_X, MUTATE_BTN_Y,
  MUTATE_POP_H, MUTATE_POP_W, MUTATE_POP_X, MUTATE_POP_Y,
  NUM_KNOBS,
  NUM_POP_H, NUM_POP_W, NUM_POP_X, NUM_POP_Y,
  OFFSET_DEC_H, OFFSET_DEC_W, OFFSET_DEC_X, OFFSET_DEC_Y,
  OFFSET_INC_H, OFFSET_INC_W, OFFSET_INC_X, OFFSET_INC_Y,
  PAGE_1_H, PAGE_1_W, PAGE_1_X, PAGE_1_Y,
  PAGE_2_H, PAGE_2_W, PAGE_2_X, PAGE_2_Y,
  PRESET_BOX_H, PRESET_BOX_W, PRESET_BOX_X, PRESET_BOX_Y,
  PRESET_MENU_H, PRESET_MENU_ITEM_H, PRESET_MENU_ITEM_W, PRESET_MENU_ROWS,
  PRESET_MENU_W, PRESET_MENU_X, PRESET_MENU_Y,
  PRESET_NEXT_H, PRESET_NEXT_W, PRESET_NEXT_X, PRESET_NEXT_Y,
  PRESET_PREV_H, PRESET_PREV_W, PRESET_PREV_X, PRESET_PREV_Y,
  PRESET_REVERT_H, PRESET_REVERT_W, PRESET_REVERT_X, PRESET_REVERT_Y,
  QUANTIZE_BTN_H, QUANTIZE_BTN_W, QUANTIZE_BTN_X, QUANTIZE_BTN_Y,
  REDO_BTN_H, REDO_BTN_W, REDO_BTN_X, REDO_BTN_Y,
  SEL_ACT_BTN_H, SEL_ACT_BTN_W, SEL_ACT_BTN_X, SEL_ACT_BTN_Y,
  SEL_BTN_H, SEL_BTN_W, SEL_BTN_X, SEL_BTN_Y,
  SEL_POP_H, SEL_POP_W, SEL_POP_X, SEL_POP_Y,
  SHAPE_SEG_H, SHAPE_SEG_ITEM_W, SHAPE_SEG_X, SHAPE_SEG_Y,
  STEP_POPOVER_H, STEP_POPOVER_W,
  STEP_STAC_STRIP_H, STEP_STAC_STRIP_Y_OFFSET,
  STEREO_SEG_H, STEREO_SEG_ITEM_W, STEREO_SEG_X, STEREO_SEG_Y,
  SYNC_BTN_H, SYNC_BTN_W, SYNC_BTN_X, SYNC_BTN_Y,
  TAP_BTN_H, TAP_BTN_W, TAP_BTN_X, TAP_BTN_Y,
  TOOLS_BTN_H, TOOLS_BTN_W, TOOLS_BTN_X, TOOLS_BTN_Y,
  TOOLS_MENU_H, TOOLS_MENU_W, TOOLS_MENU_X, TOOLS_MENU_Y,
  UNDO_BTN_H, UNDO_BTN_W, UNDO_BTN_X, UNDO_BTN_Y,
  HIT_LOCK_BTN, HIT_MIDI_BTN, HIT_PERF_LOCK_GRID, HIT_PERF_STEP_BASE, HIT_PERF_TOGGLE, HIT_USER_BTN,
  LOCK_BTN_H, LOCK_BTN_W, LOCK_BTN_X, LOCK_BTN_Y,
  MIDI_BTN_H, MIDI_BTN_W, MIDI_BTN_X, MIDI_BTN_Y,
  PERF_TOGGLE_H, PERF_TOGGLE_W, PERF_TOGGLE_X, PERF_TOGGLE_Y,
  USER_BTN_H, USER_BTN_W, USER_BTN_X, USER_BTN_Y,
  getKnobCx, getKnobCy, getKnobHitRadius,
  getKnobValueRectH, getKnobValueRectW, getKnobValueRectX, getKnobValueRectY,
  getStepPopoverX, getStepPopoverY, getStepX, getTieGapWidth,
} from '../layout/MorseLayout';
import {
  handleM32OverlayClick,
  hitTestM32Overlay,
  hitTestPerformanceMode,
} from '../midi/MorseMidiOverlayController';

function knobIndexToVst3Param(knobIdx: number): number {
  if (knobIdx === PARAM_DEPTH) return VST3_PARAM_DEPTH;
  if (knobIdx === PARAM_GATE) return VST3_PARAM_GATE;
  if (knobIdx === PARAM_MIX) return VST3_PARAM_MIX;
  if (knobIdx === PARAM_SWING) return VST3_PARAM_SWING;
  if (knobIdx === PARAM_ATTACK) return VST3_PARAM_ATTACK_MS;
  if (knobIdx === PARAM_RELEASE) return VST3_PARAM_RELEASE_MS;
  if (knobIdx === PARAM_OUTPUT) return VST3_PARAM_OUTPUT_DB;
  return VST3_PARAM_DEPTH;
}

/**
 * Portable, exception-free decimal parser (GeaStack-strict).
 * Returns NaN for empty or malformed inputs.
 */
export function parseDecimalStrict(raw: string): number {
  const n = raw.length;
  let i = 0;
  while (i < n && raw.charCodeAt(i) === 32) i += 1;
  let end = n - 1;
  while (end >= i && raw.charCodeAt(end) === 32) end -= 1;
  if (i > end) return NaN;

  let sign = 1.0;
  const c0 = raw.charCodeAt(i);
  if (c0 === 45) {
    sign = -1.0;
    i += 1;
  } else if (c0 === 43) {
    i += 1;
  }
  if (i > end) return NaN;

  let intPart = 0.0;
  let fracPart = 0.0;
  let fracScale = 0.1;
  let seenDot = false;
  let digitCount = 0;

  for (let k = i; k <= end; k++) {
    const ch = raw.charCodeAt(k);
    if (ch >= 48 && ch <= 57) {
      const d = ch - 48;
      digitCount += 1;
      if (!seenDot) {
        intPart = intPart * 10.0 + d;
      } else {
        fracPart += d * fracScale;
        fracScale *= 0.1;
      }
    } else if (ch === 46 || ch === 44) {
      if (seenDot) return NaN;
      seenDot = true;
    } else {
      return NaN;
    }
  }
  if (digitCount === 0) return NaN;
  const val = sign * (intPart + fracPart);
  return Number.isFinite(val) ? val : NaN;
}

function getMutateFlagBit(idx: number): number {
  if (idx === 0) return MUTATE_FLAG_ACTIVE;
  if (idx === 1) return MUTATE_FLAG_LEVELS;
  if (idx === 2) return MUTATE_FLAG_TIES;
  if (idx === 3) return MUTATE_FLAG_STACCATO;
  if (idx === 4) return MUTATE_FLAG_RATCHETS;
  if (idx === 5) return MUTATE_FLAG_PRESERVE_DOWNBEAT;
  if (idx === 6) return MUTATE_FLAG_PRESERVE_TIES;
  return MUTATE_FLAG_PRESERVE_DENSITY;
}

function digitCharFromCode(code: number): string {
  if (code === 48) return '0';
  if (code === 49) return '1';
  if (code === 50) return '2';
  if (code === 51) return '3';
  if (code === 52) return '4';
  if (code === 53) return '5';
  if (code === 54) return '6';
  if (code === 55) return '7';
  if (code === 56) return '8';
  if (code === 57) return '9';
  return '';
}

export class MorseMiniController {
  private modScratch: Int32Array = new Int32Array(8);

  // ===========================================================================
  // SINGLE-END-EDIT KNOB DRAG TERMINATION HELPER (P0 SAFETY INVARIANT)
  // ===========================================================================
  private finishActiveKnobDrag(state: MorseMiniState): void {
    if (state.activeDragKnob < 0 && state.dragBeginEditSent === 0) {
      return;
    }
    const paramId = state.dragActiveParamId;
    const shouldEnd = state.dragBeginEditSent !== 0 && paramId >= 0;

    state.activeDragKnob = -1;
    state.dragFineActive = 0;
    state.dragReentryRecalibrate = 0;
    state.dragBeginEditSent = 0;
    state.dragActiveParamId = -1;

    if (shouldEnd) {
      state.events.pushEndParam(paramId);
    }
    state.markControlsDirty();
    state.markFooterDirty();
  }

  // ===========================================================================
  // LIVE PREVIEW APPLY / CANCEL HELPERS (EUCLIDEAN & MUTATE)
  // ===========================================================================
  private restoreLivePreviewBackup(state: MorseMiniState): void {
    if (state.previewActive === 0) return;
    const bank = state.previewBackupBank;
    const ch = state.previewBackupChannel;
    const baseOff = state.channelBaseOffset(bank, ch);
    for (let i = 0; i < MAX_TOTAL_STEPS; i++) {
      const o = baseOff + i;
      state.stepEnabled[o] = state.previewBackupEnabled[i];
      state.stepTie[o] = state.previewBackupTie[i];
      state.stepRatchet[o] = state.previewBackupRatchet[i];
      state.stepLevel[o] = state.previewBackupLevel[i];
      state.stepGateOverride[o] = state.previewBackupGate[i];
    }
    if (state.activeLength !== state.previewBackupLength) {
      state.activeLength = state.previewBackupLength;
      if (state.activeLength <= VISIBLE_STEPS && state.gridPage !== 0) {
        state.gridPage = 0;
      }
      state.events.pushInstantParam(VST3_PARAM_STEPS, (state.activeLength - 1) / (MAX_TOTAL_STEPS - 1));
    }
    this.emitFullBankChannelSteps(state, bank, ch);
    state.previewActive = 0;
    state.markEnvelopeChanged();
    state.markControlsDirty();
    state.markSequencerDirty();
  }

  private applyEuclideanLivePreview(state: MorseMiniState): void {
    if (state.previewActive === 0) return;
    const bank = state.previewBackupBank;
    const ch = state.previewBackupChannel;
    const baseOff = state.channelBaseOffset(bank, ch);

    // Start from backup levels so toggling keepLevels preserves original levels faithfully
    for (let i = 0; i < MAX_TOTAL_STEPS; i++) {
      const o = baseOff + i;
      state.stepEnabled[o] = state.previewBackupEnabled[i];
      state.stepTie[o] = state.previewBackupTie[i];
      state.stepRatchet[o] = state.previewBackupRatchet[i];
      state.stepLevel[o] = state.previewBackupLevel[i];
      state.stepGateOverride[o] = state.previewBackupGate[i];
    }

    const steps = clampRange(state.euclidSteps, 1, MAX_TOTAL_STEPS);
    const pulses = clampRange(state.euclidPulses, 0, steps);
    const rot = ((state.euclidRotation % steps) + steps) % steps;
    state.euclidSteps = steps;
    state.euclidPulses = pulses;
    state.euclidRotation = rot;

    if (state.activeLength !== steps) {
      state.activeLength = steps;
      if (steps <= VISIBLE_STEPS && state.gridPage !== 0) {
        state.gridPage = 0;
      }
      state.events.pushInstantParam(VST3_PARAM_STEPS, (steps - 1) / (MAX_TOTAL_STEPS - 1));
    }

    patternEuclideanConfig(
      state.stepEnabled, state.stepTie, state.stepRatchet,
      state.stepLevel, state.stepGateOverride,
      baseOff, steps, pulses, rot, state.euclidKeepLevels
    );
    this.emitFullBankChannelSteps(state, bank, ch);
    state.markEnvelopeChanged();
    state.markControlsDirty();
    state.markSequencerDirty();
  }

  private applyMutateLivePreview(state: MorseMiniState): void {
    if (state.previewActive === 0) return;
    const bank = state.previewBackupBank;
    const ch = state.previewBackupChannel;
    const baseOff = state.channelBaseOffset(bank, ch);

    patternMutateFromSnapshot(
      state.previewBackupEnabled, state.previewBackupTie, state.previewBackupRatchet,
      state.previewBackupLevel, state.previewBackupGate,
      state.stepEnabled, state.stepTie, state.stepRatchet,
      state.stepLevel, state.stepGateOverride,
      baseOff, state.activeLength,
      state.mutateAmount, state.mutateFlags, state.mutateSeed
    );
    this.emitFullBankChannelSteps(state, bank, ch);
    state.markEnvelopeChanged();
    state.markSequencerDirty();
  }

  private commitLivePreview(state: MorseMiniState): void {
    if (state.previewActive === 0) return;
    state.savePreviewBackupToCurrentUndoSlot();
    state.commitUndoCheckpoint();
    state.markUserModified();
    state.previewActive = 0;
    state.openOverlay = OVERLAY_NONE;
    state.popoverDragControl = POPOVER_DRAG_NONE;
    state.markFullDirty();
  }

  private cancelActiveOverlay(state: MorseMiniState): void {
    if (state.previewActive !== 0) {
      this.restoreLivePreviewBackup(state);
    }
    state.openOverlay = OVERLAY_NONE;
    state.popoverStepIndex = -1;
    state.popoverDragControl = POPOVER_DRAG_NONE;
    state.numEditTarget = -1;
    state.numEditError = '';
    state.markFullDirty();
  }

  // ===========================================================================
  // DIRECT NUMERIC EDIT HELPERS
  // ===========================================================================
  private openNumericEditForTarget(state: MorseMiniState, targetId: number): void {
    if (targetId === DRAG_BPM_ID && state.hostSyncActive !== 0) return;
    state.numEditTarget = targetId;
    state.numEditError = '';
    if (targetId === DRAG_BPM_ID) {
      state.numEditOriginalNorm = clamp01((state.internalBpm - 30.0) / 270.0);
      state.numEditText = formatOneDecimal(state.internalBpm);
    } else if (targetId === NUM_EDIT_STEPS_ID) {
      state.numEditOriginalNorm = clamp01((state.activeLength - 1) / (MAX_TOTAL_STEPS - 1));
      state.numEditText = `${state.activeLength}`;
    } else if (targetId >= 0 && targetId < NUM_KNOBS) {
      state.numEditOriginalNorm = state.getKnobValue(targetId);
      if (targetId === PARAM_DEPTH) state.numEditText = `${Math.round(state.depth * 100)}`;
      else if (targetId === PARAM_GATE) state.numEditText = `${Math.round(state.getGatePlain() * 100)}`;
      else if (targetId === PARAM_MIX) state.numEditText = `${Math.round(state.mix * 100)}`;
      else if (targetId === PARAM_SWING) state.numEditText = `${Math.round(state.swing * 100)}`;
      else if (targetId === PARAM_ATTACK) state.numEditText = formatOneDecimal(state.getAttackMs());
      else if (targetId === PARAM_RELEASE) state.numEditText = formatOneDecimal(state.getReleaseMs());
      else if (targetId === PARAM_OUTPUT) state.numEditText = formatOneDecimal(state.getOutputDb());
    } else {
      return;
    }
    state.openOverlay = OVERLAY_NUMERIC_EDIT;
    state.markFullDirty();
  }

  private commitNumericEdit(state: MorseMiniState): boolean {
    const parsed = parseDecimalStrict(state.numEditText);
    if (!Number.isFinite(parsed)) {
      state.numEditError = 'INVALID NUMBER';
      state.markFullDirty();
      return false;
    }

    const t = state.numEditTarget;
    if (t === DRAG_BPM_ID) {
      const clamped = Math.round(clampRange(parsed, 30.0, 300.0) * 10.0) / 10.0;
      const norm = clamp01((clamped - 30.0) / 270.0);
      state.internalBpm = clamped;
      if (state.hostSyncActive === 0) state.effectiveBpm = clamped;
      state.markUserModified();
      state.markEnvelopeChanged();
      state.events.pushInstantParam(VST3_PARAM_BPM, norm);
    } else if (t === NUM_EDIT_STEPS_ID) {
      const clamped = clampRange(Math.round(parsed), 1, MAX_TOTAL_STEPS);
      const norm = clamp01((clamped - 1) / (MAX_TOTAL_STEPS - 1));
      state.setActiveLengthFromHost(clamped);
      state.markUserModified();
      state.events.pushInstantParam(VST3_PARAM_STEPS, norm);
    } else if (t >= 0 && t < NUM_KNOBS) {
      let norm = 0.0;
      if (t === PARAM_DEPTH || t === PARAM_MIX || t === PARAM_SWING) {
        norm = clamp01(parsed * 0.01);
      } else if (t === PARAM_GATE) {
        norm = gatePlainToNormalized(clampRange(parsed * 0.01, 0.01, 1.0));
      } else if (t === PARAM_ATTACK) {
        norm = attackMsToNormalized(parsed);
      } else if (t === PARAM_RELEASE) {
        norm = releaseMsToNormalized(parsed);
      } else if (t === PARAM_OUTPUT) {
        norm = outputDbToNormalized(parsed);
      }
      if (!Number.isFinite(norm)) {
        state.numEditError = 'OUT OF RANGE';
        state.markFullDirty();
        return false;
      }
      state.setKnobNormalizedFromHost(t, norm);
      state.markUserModified();
      state.events.pushInstantParam(knobIndexToVst3Param(t), norm);
    }

    state.openOverlay = OVERLAY_NONE;
    state.numEditTarget = -1;
    state.numEditError = '';
    state.markFullDirty();
    return true;
  }

  private appendNumericEditChar(state: MorseMiniState, ch: string): void {
    if (state.numEditText.length >= 10) return;
    if (ch === '-' && (state.numEditTarget !== PARAM_OUTPUT || state.numEditText.length > 0)) return;
    if (ch === '.' && state.numEditText.indexOf('.') >= 0) return;
    state.numEditText = `${state.numEditText}${ch}`;
    state.numEditError = '';
    state.markFullDirty();
  }

  // ===========================================================================
  // OVERLAY HIT TESTING
  // ===========================================================================
  private hitTestOverlay(x: number, y: number, state: MorseMiniState): number {
    if (state.openOverlay === OVERLAY_PRESETS) {
      if (!pointInRect(x, y, PRESET_MENU_X, PRESET_MENU_Y, PRESET_MENU_W, PRESET_MENU_H)) {
        return HIT_NONE;
      }
      for (let i = 0; i < NUM_FACTORY_PRESETS; i++) {
        const col = i < PRESET_MENU_ROWS ? 0 : 1;
        const row = i % PRESET_MENU_ROWS;
        const ix = PRESET_MENU_X + 8 + col * (PRESET_MENU_ITEM_W + 4);
        const iy = PRESET_MENU_Y + 8 + row * (PRESET_MENU_ITEM_H + 2);
        if (pointInRect(x, y, ix, iy, PRESET_MENU_ITEM_W, PRESET_MENU_ITEM_H)) {
          return HIT_PRESET_ITEM_BASE + i;
        }
      }
      return HIT_POPOVER_BODY;
    }

    if (state.openOverlay === OVERLAY_PATTERN_TOOLS) {
      if (!pointInRect(x, y, TOOLS_MENU_X, TOOLS_MENU_Y, TOOLS_MENU_W, TOOLS_MENU_H)) {
        return HIT_NONE;
      }
      const cols = 3;
      const btnW = 100;
      const btnH = 26;
      for (let i = 0; i < NUM_PATTERN_TOOLS; i++) {
        const col = i % cols;
        const row = Math.floor(i / cols);
        const bx = TOOLS_MENU_X + 10 + col * (btnW + 6);
        const by = TOOLS_MENU_Y + 26 + row * (btnH + 5);
        if (pointInRect(x, y, bx, by, btnW, btnH)) {
          return HIT_TOOL_ITEM_BASE + i;
        }
      }
      return HIT_POPOVER_BODY;
    }

    if (state.openOverlay === OVERLAY_STEP_EDITOR && state.popoverStepIndex >= 0) {
      const vis = state.popoverStepIndex - state.getVisibleStepOffset();
      const clampedVis = clampRange(vis, 0, VISIBLE_STEPS - 1);
      const px = getStepPopoverX(clampedVis);
      const py = getStepPopoverY();
      if (!pointInRect(x, y, px, py, STEP_POPOVER_W, STEP_POPOVER_H)) {
        return HIT_NONE;
      }
      if (pointInRect(x, y, px + STEP_POPOVER_W - 26, py + 6, 20, 20)) return HIT_POPOVER_CLOSE;
      if (pointInRect(x, y, px + 10, py + 34, 72, 24)) return HIT_POPOVER_ENABLED;
      if (pointInRect(x, y, px + 88, py + 34, 76, 24)) return HIT_POPOVER_STAC;
      if (pointInRect(x, y, px + 170, py + 34, 72, 24)) return HIT_POPOVER_TIE;
      if (pointInRect(x, y, px + 10, py + 74, STEP_POPOVER_W - 20, 24)) return HIT_POPOVER_LEVEL;
      if (pointInRect(x, y, px + STEP_POPOVER_W - 56, py + 112, 46, 22)) return HIT_POPOVER_GATE_AUTO;
      if (pointInRect(x, y, px + 10, py + 112, STEP_POPOVER_W - 72, 22)) return HIT_POPOVER_GATE;

      const rTrackX = px + 74;
      const rItemW = 42;
      for (let r = 0; r < 4; r++) {
        if (pointInRect(x, y, rTrackX + r * rItemW, py + 152, rItemW, 24)) {
          return HIT_POPOVER_RATCHET_BASE + r;
        }
      }
      return HIT_POPOVER_BODY;
    }

    if (state.openOverlay === OVERLAY_EUCLIDEAN) {
      const px = EUCLID_POP_X;
      const py = EUCLID_POP_Y;
      if (!pointInRect(x, y, px, py, EUCLID_POP_W, EUCLID_POP_H)) return HIT_NONE;
      if (pointInRect(x, y, px + EUCLID_POP_W - 28, py + 8, 20, 20)) return HIT_EUCLID_CANCEL;
      // Row 1: Steps (y = py + 42)
      if (pointInRect(x, y, px + 188, py + 40, 34, 26)) return HIT_EUCLID_STEPS_DEC;
      if (pointInRect(x, y, px + 298, py + 40, 34, 26)) return HIT_EUCLID_STEPS_INC;
      // Row 2: Pulses (y = py + 76)
      if (pointInRect(x, y, px + 188, py + 74, 34, 26)) return HIT_EUCLID_PULSES_DEC;
      if (pointInRect(x, y, px + 298, py + 74, 34, 26)) return HIT_EUCLID_PULSES_INC;
      // Row 3: Rotation (y = py + 110)
      if (pointInRect(x, y, px + 188, py + 108, 34, 26)) return HIT_EUCLID_ROT_DEC;
      if (pointInRect(x, y, px + 298, py + 108, 34, 26)) return HIT_EUCLID_ROT_INC;
      // Row 4: Keep levels toggle (y = py + 144)
      if (pointInRect(x, y, px + 14, py + 144, 196, 24)) return HIT_EUCLID_KEEP_LVL;
      // Footer buttons: CANCEL | APPLY (y = py + 178)
      if (pointInRect(x, y, px + EUCLID_POP_W - 180, py + 178, 78, 26)) return HIT_EUCLID_CANCEL;
      if (pointInRect(x, y, px + EUCLID_POP_W - 94, py + 178, 80, 26)) return HIT_EUCLID_APPLY;
      return HIT_POPOVER_BODY;
    }

    if (state.openOverlay === OVERLAY_MUTATE) {
      const px = MUTATE_POP_X;
      const py = MUTATE_POP_Y;
      if (!pointInRect(x, y, px, py, MUTATE_POP_W, MUTATE_POP_H)) return HIT_NONE;
      if (pointInRect(x, y, px + MUTATE_POP_W - 28, py + 8, 20, 20)) return HIT_MUTATE_CANCEL;
      // Amount row (y = py + 42)
      if (pointInRect(x, y, px + 84, py + 40, 26, 24)) return HIT_MUTATE_AMT_DEC;
      if (pointInRect(x, y, px + 116, py + 40, 208, 24)) return HIT_MUTATE_AMT_SLIDER;
      if (pointInRect(x, y, px + 330, py + 40, 26, 24)) return HIT_MUTATE_AMT_INC;
      // 5 Mutate Target toggles (y = py + 90): ACTIVE, LEVELS, TIES, STAC, RATCHET
      for (let i = 0; i < 5; i++) {
        if (pointInRect(x, y, px + 14 + i * 84, py + 90, 78, 24)) {
          return HIT_MUTATE_FLAG_BASE + i;
        }
      }
      // 3 Preservation toggles (y = py + 140): KEEP DOWNBEAT, KEEP TIES, KEEP DENSITY
      for (let i = 0; i < 3; i++) {
        if (pointInRect(x, y, px + 14 + i * 142, py + 140, 134, 24)) {
          return HIT_MUTATE_FLAG_BASE + 5 + i;
        }
      }
      // Footer: RESEED | CANCEL | APPLY (y = py + 214)
      if (pointInRect(x, y, px + 14, py + 214, 118, 26)) return HIT_MUTATE_RESEED;
      if (pointInRect(x, y, px + MUTATE_POP_W - 180, py + 214, 78, 26)) return HIT_MUTATE_CANCEL;
      if (pointInRect(x, y, px + MUTATE_POP_W - 94, py + 214, 80, 26)) return HIT_MUTATE_APPLY;
      return HIT_POPOVER_BODY;
    }

    if (state.openOverlay === OVERLAY_SELECTION_TOOLS) {
      const px = SEL_POP_X;
      const py = SEL_POP_Y;
      if (!pointInRect(x, y, px, py, SEL_POP_W, SEL_POP_H)) return HIT_NONE;
      if (pointInRect(x, y, px + SEL_POP_W - 28, py + 8, 20, 20)) return HIT_SEL_CLOSE;
      const cols = 4;
      const btnW = 84;
      const btnH = 26;
      for (let i = 0; i < NUM_SEL_OPS; i++) {
        const col = i % cols;
        const row = Math.floor(i / cols);
        const bx = px + 12 + col * (btnW + 5);
        const by = py + 38 + row * (btnH + 6);
        if (pointInRect(x, y, bx, by, btnW, btnH)) {
          return HIT_SEL_OP_BASE + i;
        }
      }
      if (pointInRect(x, y, px + 12, py + SEL_POP_H - 36, 112, 24)) return HIT_SEL_CLEAR_SEL;
      if (pointInRect(x, y, px + SEL_POP_W - 86, py + SEL_POP_H - 36, 74, 24)) return HIT_SEL_CLOSE;
      return HIT_POPOVER_BODY;
    }

    if (state.openOverlay === OVERLAY_NUMERIC_EDIT) {
      const px = NUM_POP_X;
      const py = NUM_POP_Y;
      if (!pointInRect(x, y, px, py, NUM_POP_W, NUM_POP_H)) return HIT_NONE;
      if (pointInRect(x, y, px + NUM_POP_W - 28, py + 8, 20, 20)) return HIT_NUM_CANCEL;
      // On-screen keypad (4 cols x 4 rows, starting y = py + 84)
      // Row 0: 7, 8, 9, BKSP
      // Row 1: 4, 5, 6, CLR
      // Row 2: 1, 2, 3, -
      // Row 3: 0, ., DEF, APPLY
      const kw = 68;
      const kh = 28;
      for (let r = 0; r < 4; r++) {
        for (let c = 0; c < 4; c++) {
          const kx = px + 14 + c * (kw + 4);
          const ky = py + 86 + r * (kh + 4);
          if (pointInRect(x, y, kx, ky, kw, kh)) {
            const cell = r * 4 + c;
            if (cell === 14) return HIT_NUM_DEFAULT;
            if (cell === 15) return HIT_NUM_APPLY;
            return HIT_NUM_KEY_BASE + cell;
          }
        }
      }
      if (pointInRect(x, y, px + 14, py + NUM_POP_H - 26, 80, 18)) return HIT_NUM_CANCEL;
      return HIT_POPOVER_BODY;
    }

    if (state.openOverlay === OVERLAY_ABOUT) {
      if (!pointInRect(x, y, ABOUT_MODAL_X, ABOUT_MODAL_Y, ABOUT_MODAL_W, ABOUT_MODAL_H)) {
        return HIT_NONE;
      }
      if (pointInRect(x, y, ABOUT_MODAL_X + ABOUT_MODAL_W - 86, ABOUT_MODAL_Y + ABOUT_MODAL_H - 38, 72, 26)) {
        return HIT_ABOUT_CLOSE;
      }
      if (pointInRect(x, y, ABOUT_MODAL_X + ABOUT_MODAL_W - 30, ABOUT_MODAL_Y + 10, 22, 22)) {
        return HIT_ABOUT_CLOSE;
      }
      return HIT_POPOVER_BODY;
    }

    if (
      state.openOverlay === OVERLAY_MIDI_SETTINGS ||
      state.openOverlay === OVERLAY_PERF_LOCK ||
      state.openOverlay === OVERLAY_USER_PRESETS
    ) {
      return hitTestM32Overlay(x, y, state);
    }

    return HIT_NONE;
  }

  public hitTest(x: number, y: number, state: MorseMiniState): number {
    if (!isValidPointerCoord(x, y)) return HIT_NONE;

    if (state.openOverlay !== OVERLAY_NONE) {
      return this.hitTestOverlay(x, y, state);
    }

    if (state.midi.performanceMode !== 0) {
      return hitTestPerformanceMode(x, y, state);
    }

    // Region A — Header (M3.2 non-overlapping PERF + MIDI buttons + preserved M3.0/M3.1 buttons)
    if (pointInRect(x, y, PERF_TOGGLE_X, PERF_TOGGLE_Y, PERF_TOGGLE_W, PERF_TOGGLE_H)) return HIT_PERF_TOGGLE;
    if (pointInRect(x, y, MIDI_BTN_X, MIDI_BTN_Y, MIDI_BTN_W, MIDI_BTN_H)) return HIT_MIDI_BTN;
    if (pointInRect(x, y, PRESET_PREV_X, PRESET_PREV_Y, PRESET_PREV_W, PRESET_PREV_H)) return HIT_PRESET_PREV;
    if (pointInRect(x, y, PRESET_BOX_X, PRESET_BOX_Y, PRESET_BOX_W, PRESET_BOX_H)) return HIT_PRESET_MENU;
    if (pointInRect(x, y, PRESET_NEXT_X, PRESET_NEXT_Y, PRESET_NEXT_W, PRESET_NEXT_H)) return HIT_PRESET_NEXT;
    if (pointInRect(x, y, PRESET_REVERT_X, PRESET_REVERT_Y, PRESET_REVERT_W, PRESET_REVERT_H)) return HIT_PRESET_REVERT;
    if (pointInRect(x, y, BANK_A_X, BANK_A_Y, BANK_A_W, BANK_A_H)) return HIT_BANK_A;
    if (pointInRect(x, y, BANK_B_X, BANK_B_Y, BANK_B_W, BANK_B_H)) return HIT_BANK_B;
    if (pointInRect(x, y, UNDO_BTN_X, UNDO_BTN_Y, UNDO_BTN_W, UNDO_BTN_H)) return HIT_UNDO;
    if (pointInRect(x, y, REDO_BTN_X, REDO_BTN_Y, REDO_BTN_W, REDO_BTN_H)) return HIT_REDO;
    if (pointInRect(x, y, BYPASS_BTN_X, BYPASS_BTN_Y, BYPASS_BTN_W, BYPASS_BTN_H)) return HIT_BYPASS;
    if (pointInRect(x, y, ABOUT_BTN_X, ABOUT_BTN_Y, ABOUT_BTN_W, ABOUT_BTN_H)) return HIT_ABOUT;

    // Region B — Group 1: Clock & Sync
    if (pointInRect(x, y, BPM_BOX_X, BPM_BOX_Y, BPM_BOX_W, BPM_BOX_H)) return HIT_BPM;
    if (pointInRect(x, y, SYNC_BTN_X, SYNC_BTN_Y, SYNC_BTN_W, SYNC_BTN_H)) return HIT_SYNC;
    if (pointInRect(x, y, TAP_BTN_X, TAP_BTN_Y, TAP_BTN_W, TAP_BTN_H)) return HIT_TAP;
    if (pointInRect(x, y, DIV_PREV_X, DIV_PREV_Y, DIV_PREV_W, DIV_PREV_H)) return HIT_DIV_PREV;
    if (pointInRect(x, y, DIV_BOX_X, DIV_BOX_Y, DIV_BOX_W, DIV_BOX_H)) return HIT_DIVISION;
    if (pointInRect(x, y, DIV_NEXT_X, DIV_NEXT_Y, DIV_NEXT_W, DIV_NEXT_H)) return HIT_DIV_NEXT;

    // Region B — 7 Rotary Knobs (circle cap takes priority over numeric readout below)
    for (let i = 0; i < NUM_KNOBS; i++) {
      if (pointInCircle(x, y, getKnobCx(i), getKnobCy(i), getKnobHitRadius(i))) {
        return HIT_KNOB_BASE + i;
      }
    }
    // Region B — Clickable numeric readouts below each knob (opens Direct Numeric Edit)
    for (let i = 0; i < NUM_KNOBS; i++) {
      if (pointInRect(x, y, getKnobValueRectX(i), getKnobValueRectY(i), getKnobValueRectW(i), getKnobValueRectH())) {
        return HIT_KNOB_VAL_BASE + i;
      }
    }

    // Region B — Shape segmented bar
    for (let s = 0; s < NUM_SHAPES; s++) {
      if (pointInRect(x, y, SHAPE_SEG_X + s * SHAPE_SEG_ITEM_W, SHAPE_SEG_Y, SHAPE_SEG_ITEM_W, SHAPE_SEG_H)) {
        return HIT_SHAPE_BASE + s;
      }
    }

    // Region B — Groove & Stereo steppers + Stereo Mode segmented bar
    if (pointInRect(x, y, LEN_DEC_X, LEN_DEC_Y, LEN_DEC_W, LEN_DEC_H)) return HIT_LEN_DEC;
    if (pointInRect(x, y, LEN_VAL_X, LEN_VAL_Y, LEN_VAL_W, LEN_VAL_H)) return HIT_LEN_VAL;
    if (pointInRect(x, y, LEN_INC_X, LEN_INC_Y, LEN_INC_W, LEN_INC_H)) return HIT_LEN_INC;
    if (state.stereoMode === 1) {
      if (pointInRect(x, y, OFFSET_DEC_X, OFFSET_DEC_Y, OFFSET_DEC_W, OFFSET_DEC_H)) return HIT_OFFSET_DEC;
      if (pointInRect(x, y, OFFSET_INC_X, OFFSET_INC_Y, OFFSET_INC_W, OFFSET_INC_H)) return HIT_OFFSET_INC;
    }
    for (let m = 0; m < NUM_STEREO_MODES; m++) {
      if (pointInRect(x, y, STEREO_SEG_X + m * STEREO_SEG_ITEM_W, STEREO_SEG_Y, STEREO_SEG_ITEM_W, STEREO_SEG_H)) {
        return HIT_STEREO_BASE + m;
      }
    }

    // Region C — Rhythm Envelope Plot (click-to-select step / right-click inspector)
    if (pointInRect(x, y, ENV_PLOT_X, ENV_PLOT_Y, ENV_PLOT_W, ENV_PLOT_H)) {
      return HIT_ENV_PLOT;
    }

    // Region D — Sequencer Toolbar
    if (pointInRect(x, y, PAGE_1_X, PAGE_1_Y, PAGE_1_W, PAGE_1_H)) return HIT_PAGE_1;
    if (pointInRect(x, y, PAGE_2_X, PAGE_2_Y, PAGE_2_W, PAGE_2_H)) return HIT_PAGE_2;
    if (state.stereoMode === 3) {
      if (pointInRect(x, y, CH_L_X, CH_L_Y, CH_L_W, CH_L_H)) return HIT_CH_L;
      if (pointInRect(x, y, CH_R_X, CH_R_Y, CH_R_W, CH_R_H)) return HIT_CH_R;
    }
    if (pointInRect(x, y, FOLLOW_BTN_X, FOLLOW_BTN_Y, FOLLOW_BTN_W, FOLLOW_BTN_H)) return HIT_FOLLOW_BTN;
    if (pointInRect(x, y, SEL_BTN_X, SEL_BTN_Y, SEL_BTN_W, SEL_BTN_H)) return HIT_SEL_BTN;
    if (state.hasSelection() && pointInRect(x, y, SEL_ACT_BTN_X, SEL_ACT_BTN_Y, SEL_ACT_BTN_W, SEL_ACT_BTN_H)) {
      return HIT_SEL_ACT_BTN;
    }
    if (pointInRect(x, y, EUCLID_BTN_X, EUCLID_BTN_Y, EUCLID_BTN_W, EUCLID_BTN_H)) return HIT_EUCLID_BTN;
    if (pointInRect(x, y, MUTATE_BTN_X, MUTATE_BTN_Y, MUTATE_BTN_W, MUTATE_BTN_H)) return HIT_MUTATE_BTN;
    if (pointInRect(x, y, TOOLS_BTN_X, TOOLS_BTN_Y, TOOLS_BTN_W, TOOLS_BTN_H)) return HIT_TOOLS_BTN;

    // Region D — Step Sequencer Grid
    const offset = state.getVisibleStepOffset();
    const activeLen = state.getActiveLength();
    for (let vis = 0; vis < VISIBLE_STEPS; vis++) {
      const absIdx = offset + vis;
      if (absIdx >= activeLen) continue;
      const sx = getStepX(vis);
      const isInternalGap = vis < VISIBLE_STEPS - 1 && absIdx + 1 < activeLen;
      const isCrossPage16To17 = vis === VISIBLE_STEPS - 1 && offset === 0 && activeLen > VISIBLE_STEPS;
      const isCircularWrap = absIdx === activeLen - 1;
      if (isInternalGap || isCrossPage16To17 || isCircularWrap) {
        const gapW = isInternalGap ? getTieGapWidth(vis) : 10;
        const hitX = sx + GRID_STEP_W - 2;
        const hitW = gapW + 4;
        if (pointInRect(x, y, hitX, GRID_Y + 26, hitW, 86)) {
          return HIT_TIE_BASE + vis;
        }
      }
    }

    for (let vis = 0; vis < VISIBLE_STEPS; vis++) {
      const absIdx = offset + vis;
      if (absIdx >= activeLen) continue;
      const sx = getStepX(vis);
      if (pointInRect(x, y, sx + 3, GRID_Y + STEP_STAC_STRIP_Y_OFFSET, GRID_STEP_W - 6, STEP_STAC_STRIP_H)) {
        return HIT_STAC_BASE + vis;
      }
      if (pointInRect(x, y, sx, GRID_Y, GRID_STEP_W, GRID_STEP_H)) {
        return HIT_STEP_BASE + vis;
      }
    }

    // Region E — Footer
    if (pointInRect(x, y, LOCK_BTN_X, LOCK_BTN_Y, LOCK_BTN_W, LOCK_BTN_H)) return HIT_LOCK_BTN;
    if (pointInRect(x, y, USER_BTN_X, USER_BTN_Y, USER_BTN_W, USER_BTN_H)) return HIT_USER_BTN;
    for (let c = 0; c < NUM_CHAIN_MODES; c++) {
      if (pointInRect(x, y, CHAIN_SEG_X + c * CHAIN_SEG_ITEM_W, CHAIN_SEG_Y, CHAIN_SEG_ITEM_W, CHAIN_SEG_H)) {
        return HIT_CHAIN_BASE + c;
      }
    }
    if (pointInRect(x, y, QUANTIZE_BTN_X, QUANTIZE_BTN_Y, QUANTIZE_BTN_W, QUANTIZE_BTN_H)) return HIT_QUANTIZE;

    return HIT_NONE;
  }

  // ===========================================================================
  // STEP MUTATION & SYNC HELPERS
  // ===========================================================================
  private finalizeModifiedSteps(state: MorseMiniState, modCount: number): void {
    if (modCount <= 0) return;
    const bank = state.selectedBank;
    const isIndep = state.stereoMode === 3;
    const srcCh = isIndep ? state.editingChannel : 0;
    const targetCh = isIndep ? state.editingChannel : 2;

    for (let i = 0; i < modCount; i++) {
      const stepIdx = this.modScratch[i];
      const en = state.getStepEnabledRaw(bank, srcCh, stepIdx);
      const tie = state.getStepTieRaw(bank, srcCh, stepIdx);
      const rat = state.getStepRatchetRaw(bank, srcCh, stepIdx);
      const lvl = state.getStepLevelRaw(bank, srcCh, stepIdx);
      const gate = state.getStepGateOverrideRaw(bank, srcCh, stepIdx);

      if (!isIndep) {
        state.syncStepRaw(bank, 1, stepIdx, en, tie, rat, lvl, gate);
      }
      state.events.pushStepEdit(bank, targetCh, stepIdx, en, tie, rat, lvl, gate);
    }

    state.markUserModified();
    state.markEnvelopeChanged();
    state.markSequencerDirty();
  }

  private emitFullBankChannelSteps(state: MorseMiniState, bank: number, channel: number): void {
    const isIndep = state.stereoMode === 3;
    const targetCh = isIndep ? channel : 2;
    for (let s = 0; s < MAX_TOTAL_STEPS; s++) {
      const en = state.getStepEnabledRaw(bank, channel, s);
      const tie = state.getStepTieRaw(bank, channel, s);
      const rat = state.getStepRatchetRaw(bank, channel, s);
      const lvl = state.getStepLevelRaw(bank, channel, s);
      const gate = state.getStepGateOverrideRaw(bank, channel, s);
      if (!isIndep && channel === 0) {
        state.syncStepRaw(bank, 1, s, en, tie, rat, lvl, gate);
      }
      state.events.pushStepEdit(bank, targetCh, s, en, tie, rat, lvl, gate);
    }
  }

  private toggleTieCanonical(state: MorseMiniState, absIdx: number, pushUndo: boolean): void {
    if (absIdx < 0 || absIdx >= state.activeLength) return;
    if (pushUndo) state.beginUndoablePatternGesture();
    const bank = state.selectedBank;
    const ch = state.getCurrentChannel();
    const baseOff = state.channelBaseOffset(bank, ch);
    const nextTie = state.getStepTieRaw(bank, ch, absIdx) !== 0 ? 0 : 1;
    const count = applyStepTie(
      state.stepEnabled, state.stepTie, state.stepRatchet,
      state.stepLevel, state.stepGateOverride,
      baseOff, state.activeLength, absIdx, nextTie, this.modScratch
    );
    this.finalizeModifiedSteps(state, count);
    if (pushUndo && count > 0) state.commitUndoCheckpoint();
  }

  private toggleStaccatoCanonical(state: MorseMiniState, absIdx: number, pushUndo: boolean): void {
    if (absIdx < 0 || absIdx >= state.activeLength) return;
    if (pushUndo) state.beginUndoablePatternGesture();
    const bank = state.selectedBank;
    const ch = state.getCurrentChannel();
    const baseOff = state.channelBaseOffset(bank, ch);
    const curEn = state.getStepEnabledRaw(bank, ch, absIdx);
    const curGate = state.getStepGateOverrideRaw(bank, ch, absIdx);
    const isStac = curEn !== 0 && curGate >= 0.0 && curGate <= STACCATO_THRESHOLD;
    const nextStac = isStac ? 0 : 1;
    const count = applyStepStaccato(
      state.stepEnabled, state.stepTie, state.stepRatchet,
      state.stepLevel, state.stepGateOverride,
      baseOff, state.activeLength, absIdx, nextStac, this.modScratch
    );
    this.finalizeModifiedSteps(state, count);
    if (pushUndo && count > 0) state.commitUndoCheckpoint();
  }

  private toggleAccentCanonical(state: MorseMiniState, absIdx: number): void {
    if (absIdx < 0 || absIdx >= state.activeLength) return;
    state.beginUndoablePatternGesture();
    const bank = state.selectedBank;
    const ch = state.getCurrentChannel();
    const off = state.channelBaseOffset(bank, ch) + absIdx;
    const curEn = state.stepEnabled[off];
    const isAccent = curEn !== 0 && state.stepLevel[off] >= ART_ACCENT_THRESHOLD;
    state.stepEnabled[off] = 1;
    state.stepLevel[off] = isAccent ? ART_NORMAL_LEVEL : ART_ACCENT_LEVEL;
    normalizeBankChannel(
      state.stepEnabled, state.stepTie, state.stepRatchet,
      state.stepLevel, state.stepGateOverride,
      state.channelBaseOffset(bank, ch), state.activeLength
    );
    this.modScratch[0] = absIdx;
    this.finalizeModifiedSteps(state, 1);
    state.commitUndoCheckpoint();
  }

  private setStepRatchetCanonical(state: MorseMiniState, absIdx: number, newRat: number, pushUndo: boolean): void {
    if (absIdx < 0 || absIdx >= state.activeLength) return;
    if (pushUndo) state.beginUndoablePatternGesture();
    const bank = state.selectedBank;
    const ch = state.getCurrentChannel();
    const baseOff = state.channelBaseOffset(bank, ch);
    if (newRat > 1 && state.stepEnabled[baseOff + absIdx] === 0) {
      state.stepEnabled[baseOff + absIdx] = 1;
    }
    const count = applyStepRatchet(
      state.stepEnabled, state.stepTie, state.stepRatchet,
      state.stepLevel, state.stepGateOverride,
      baseOff, state.activeLength, absIdx, newRat, this.modScratch
    );
    this.finalizeModifiedSteps(state, count);
    if (pushUndo && count > 0) state.commitUndoCheckpoint();
  }

  private setStepLevelDirect(state: MorseMiniState, absIdx: number, newLevel: number): void {
    if (absIdx < 0 || absIdx >= state.activeLength) return;
    const bank = state.selectedBank;
    const ch = state.getCurrentChannel();
    const baseOff = state.channelBaseOffset(bank, ch);
    const off = baseOff + absIdx;
    const clamped = clampRange(newLevel, 0.10, 1.0);
    if (state.stepEnabled[off] === 1 && Math.abs(state.stepLevel[off] - clamped) < 1e-4) {
      return;
    }
    state.stepEnabled[off] = 1;
    state.stepLevel[off] = clamped;
    this.modScratch[0] = absIdx;
    this.finalizeModifiedSteps(state, 1);
  }

  private setStepGateOverrideDirect(state: MorseMiniState, absIdx: number, newGate: number): void {
    if (absIdx < 0 || absIdx >= state.activeLength) return;
    const bank = state.selectedBank;
    const ch = state.getCurrentChannel();
    const baseOff = state.channelBaseOffset(bank, ch);
    const off = baseOff + absIdx;
    const val = newGate < 0.0 ? -1.0 : clampRange(newGate, 0.05, 1.0);
    if (Math.abs(state.stepGateOverride[off] - val) < 1e-4) return;
    state.stepGateOverride[off] = val;
    if (val >= 0.0 && val <= STACCATO_THRESHOLD) {
      state.stepTie[off] = 0;
    }
    normalizeBankChannel(
      state.stepEnabled, state.stepTie, state.stepRatchet,
      state.stepLevel, state.stepGateOverride,
      baseOff, state.activeLength
    );
    this.modScratch[0] = absIdx;
    this.finalizeModifiedSteps(state, 1);
  }

  private applyPatternTool(state: MorseMiniState, toolId: number): void {
    state.beginUndoablePatternGesture();
    const bank = state.selectedBank;
    const isIndep = state.stereoMode === 3;
    const ch = isIndep ? state.editingChannel : 0;
    const baseOff = state.channelBaseOffset(bank, ch);
    const len = state.activeLength;

    if (toolId === TOOL_CLEAR) {
      patternClear(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride, baseOff, len);
      this.emitFullBankChannelSteps(state, bank, ch);
    } else if (toolId === TOOL_FILL) {
      patternFill(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride, baseOff, len);
      this.emitFullBankChannelSteps(state, bank, ch);
    } else if (toolId === TOOL_INVERT) {
      patternInvert(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride, baseOff, len);
      this.emitFullBankChannelSteps(state, bank, ch);
    } else if (toolId === TOOL_SHIFT_LEFT) {
      patternShift(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride, baseOff, len, -1);
      this.emitFullBankChannelSteps(state, bank, ch);
    } else if (toolId === TOOL_SHIFT_RIGHT) {
      patternShift(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride, baseOff, len, 1);
      this.emitFullBankChannelSteps(state, bank, ch);
    } else if (toolId === TOOL_REVERSE) {
      patternReverse(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride, baseOff, len);
      this.emitFullBankChannelSteps(state, bank, ch);
    } else if (toolId === TOOL_COPY_A_TO_B) {
      copyBankChannel(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride,
        state.channelBaseOffset(0, 0), state.channelBaseOffset(1, 0));
      copyBankChannel(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride,
        state.channelBaseOffset(0, 1), state.channelBaseOffset(1, 1));
      this.emitFullBankChannelSteps(state, 1, 0);
      if (isIndep) this.emitFullBankChannelSteps(state, 1, 1);
    } else if (toolId === TOOL_COPY_B_TO_A) {
      copyBankChannel(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride,
        state.channelBaseOffset(1, 0), state.channelBaseOffset(0, 0));
      copyBankChannel(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride,
        state.channelBaseOffset(1, 1), state.channelBaseOffset(0, 1));
      this.emitFullBankChannelSteps(state, 0, 0);
      if (isIndep) this.emitFullBankChannelSteps(state, 0, 1);
    } else if (toolId === TOOL_SWAP_AB) {
      swapBankChannels(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride,
        state.channelBaseOffset(0, 0), state.channelBaseOffset(1, 0));
      swapBankChannels(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride,
        state.channelBaseOffset(0, 1), state.channelBaseOffset(1, 1));
      this.emitFullBankChannelSteps(state, 0, 0);
      this.emitFullBankChannelSteps(state, 1, 0);
      if (isIndep) {
        this.emitFullBankChannelSteps(state, 0, 1);
        this.emitFullBankChannelSteps(state, 1, 1);
      }
    } else if (toolId === TOOL_RANDOMIZE) {
      state.randomSeed = patternRandomize(
        state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride,
        baseOff, len, state.randomSeed
      );
      this.emitFullBankChannelSteps(state, bank, ch);
    } else if (toolId === TOOL_EUCLIDEAN_5) {
      patternEuclidean(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride, baseOff, len, 5);
      this.emitFullBankChannelSteps(state, bank, ch);
    } else if (toolId === TOOL_EUCLIDEAN_7) {
      patternEuclidean(state.stepEnabled, state.stepTie, state.stepRatchet, state.stepLevel, state.stepGateOverride, baseOff, len, 7);
      this.emitFullBankChannelSteps(state, bank, ch);
    }

    state.markUserModified();
    state.commitUndoCheckpoint();
    state.markEnvelopeChanged();
    state.markSequencerDirty();
  }

  private applySelectionOp(state: MorseMiniState, opId: number): void {
    if (!state.hasSelection()) return;
    const bank = state.selectedBank;
    const ch = state.getCurrentChannel();
    const baseOff = state.channelBaseOffset(bank, ch);
    const s0 = state.selStart;
    const s1 = state.selEnd >= state.activeLength ? state.activeLength - 1 : state.selEnd;

    if (opId === SEL_OP_COPY) {
      const span = s1 - s0 + 1;
      state.clipLen = span;
      for (let k = 0; k < span; k++) {
        const o = baseOff + s0 + k;
        state.clipEnabled[k] = state.stepEnabled[o];
        state.clipTie[k] = k < span - 1 ? state.stepTie[o] : 0;
        state.clipRatchet[k] = state.stepRatchet[o];
        state.clipLevel[k] = state.stepLevel[o];
        state.clipGate[k] = state.stepGateOverride[o];
      }
      state.markFooterDirty();
      return;
    }

    if (opId === SEL_OP_PASTE) {
      if (state.clipLen <= 0) return;
      state.beginUndoablePatternGesture();
      for (let k = 0; k < state.clipLen && s0 + k < state.activeLength; k++) {
        const d = baseOff + s0 + k;
        state.stepEnabled[d] = state.clipEnabled[k];
        state.stepTie[d] = k < state.clipLen - 1 ? state.clipTie[k] : 0;
        state.stepRatchet[d] = state.clipRatchet[k];
        state.stepLevel[d] = state.clipLevel[k];
        state.stepGateOverride[d] = state.clipGate[k];
      }
      normalizeBankChannel(
        state.stepEnabled, state.stepTie, state.stepRatchet,
        state.stepLevel, state.stepGateOverride, baseOff, state.activeLength
      );
      this.emitFullBankChannelSteps(state, bank, ch);
      state.markUserModified();
      state.commitUndoCheckpoint();
      state.markEnvelopeChanged();
      state.markSequencerDirty();
      return;
    }

    state.beginUndoablePatternGesture();
    const changed = applySelectionRangeOp(
      state.stepEnabled, state.stepTie, state.stepRatchet,
      state.stepLevel, state.stepGateOverride,
      baseOff, state.activeLength, s0, s1, opId
    );
    if (changed) {
      this.emitFullBankChannelSteps(state, bank, ch);
      state.markUserModified();
      state.commitUndoCheckpoint();
      state.markEnvelopeChanged();
      state.markSequencerDirty();
    }
  }

  private findVisibleStepAtX(x: number, state: MorseMiniState): number {
    const offset = state.getVisibleStepOffset();
    const activeLen = state.getActiveLength();
    for (let vis = 0; vis < VISIBLE_STEPS; vis++) {
      const absIdx = offset + vis;
      if (absIdx >= activeLen) continue;
      const sx = getStepX(vis);
      if (x >= sx && x <= sx + GRID_STEP_W) {
        return absIdx;
      }
    }
    return -1;
  }

  private applyPaintToStep(state: MorseMiniState, absIdx: number): void {
    if (absIdx < 0 || absIdx >= state.activeLength) return;
    if (state.stepDragPaintedMask[absIdx] !== 0) return;
    state.stepDragPaintedMask[absIdx] = 1;

    const bank = state.selectedBank;
    const ch = state.getCurrentChannel();
    const baseOff = state.channelBaseOffset(bank, ch);
    const targetEn = state.stepDragPaintTarget;
    if (targetEn !== 0 && state.stepLevel[baseOff + absIdx] < 0.10) {
      state.stepLevel[baseOff + absIdx] = ART_NORMAL_LEVEL;
    }
    const count = applyStepEnabled(
      state.stepEnabled, state.stepTie, state.stepRatchet,
      state.stepLevel, state.stepGateOverride,
      baseOff, state.activeLength, absIdx, targetEn, this.modScratch
    );
    this.finalizeModifiedSteps(state, count);
  }

  // ===========================================================================
  // EXPLICIT POINTER LIFECYCLE (P0: LEAVE / ENTER / CAPTURE LOST / KEYDOWN)
  // ===========================================================================
  public onPointerLeave(state: MorseMiniState): void {
    state.pointerInsideWindow = 0;
    if (state.activeDragKnob >= 0) {
      // NEVER mutate knob value, NEVER feed sentinel coordinates, NEVER jump!
      // Arm smooth recalibration so re-entry while held resumes with delta = 0.
      state.dragReentryRecalibrate = 1;
      return;
    }
    if (state.stepDragMode !== STEP_DRAG_NONE || state.popoverDragControl !== POPOVER_DRAG_NONE) {
      // Active step/slider drag keeps current valid state without jumping
      return;
    }
    if (state.hoverTarget !== HIT_NONE) {
      state.hoverTarget = HIT_NONE;
      state.markFullDirty();
    }
  }

  public onPointerEnter(state: MorseMiniState, x: number, y: number): void {
    state.pointerInsideWindow = 1;
    if (!isValidPointerCoord(x, y)) return;

    if (state.activeDragKnob >= 0) {
      // Silently recalibrate baseline Y on re-entry -> ZERO delta jump!
      state.dragLastY = y;
      state.dragReentryRecalibrate = 0;
      return;
    }

    const hit = this.hitTest(x, y, state);
    if (hit !== state.hoverTarget) {
      state.hoverTarget = hit;
      state.markFullDirty();
    }
  }

  public onCaptureLost(state: MorseMiniState): void {
    // End active knob drag safely preserving the exact last valid value (1 endEdit max)
    this.finishActiveKnobDrag(state);

    if (state.popoverDragControl !== POPOVER_DRAG_NONE) {
      const wasStepSlider = state.popoverDragControl === POPOVER_DRAG_LEVEL || state.popoverDragControl === POPOVER_DRAG_GATE;
      state.popoverDragControl = POPOVER_DRAG_NONE;
      if (wasStepSlider) {
        state.commitUndoCheckpoint();
      }
      state.markFullDirty();
    }

    if (state.stepDragMode !== STEP_DRAG_NONE) {
      if (state.stepDragMode !== STEP_DRAG_PENDING && state.stepDragMode !== STEP_DRAG_SELECT && state.stepDragUndoPushed !== 0) {
        state.commitUndoCheckpoint();
      }
      state.stepDragMode = STEP_DRAG_NONE;
      state.stepDragStartStep = -1;
      state.stepDragUndoPushed = 0;
      state.markSequencerDirty();
      state.markFooterDirty();
    }

    state.pressedTarget = HIT_NONE;
    if (state.hoverTarget !== HIT_NONE) {
      state.hoverTarget = HIT_NONE;
      state.markFullDirty();
    }
  }

  /**
   * Keyboard handler for Direct Numeric Edit & Escape overlay dismissal.
   * Returns 1 if the key was consumed, 0 if ignored (never steals DAW shortcuts
   * when no numeric/modal overlay is open!).
   */
  public onKeyDown(state: MorseMiniState, keyCode: number, charCode: number): number {
    if (state.openOverlay === OVERLAY_NUMERIC_EDIT) {
      if (keyCode === KEY_ESCAPE) {
        this.cancelActiveOverlay(state);
        return 1;
      }
      if (keyCode === KEY_ENTER) {
        this.commitNumericEdit(state);
        return 1;
      }
      if (keyCode === KEY_BACKSPACE || keyCode === 127) {
        if (state.numEditText.length > 0) {
          state.numEditText = state.numEditText.substring(0, state.numEditText.length - 1);
          state.numEditError = '';
          state.markFullDirty();
        }
        return 1;
      }
      if (charCode >= 48 && charCode <= 57) {
        this.appendNumericEditChar(state, digitCharFromCode(charCode));
        return 1;
      }
      if (charCode === 46 || charCode === 44) {
        this.appendNumericEditChar(state, '.');
        return 1;
      }
      if (charCode === 45) {
        this.appendNumericEditChar(state, '-');
        return 1;
      }
      return 1;
    }

    // Outside numeric edit, only Escape closes an open popover; all other keys pass through to DAW!
    if (state.openOverlay !== OVERLAY_NONE && keyCode === KEY_ESCAPE) {
      this.cancelActiveOverlay(state);
      return 1;
    }
    return 0;
  }

  // ===========================================================================
  // POINTER DOWN
  // ===========================================================================
  public onPointerDown(state: MorseMiniState, x: number, y: number, modifiers: number = 0): void {
    if (!isValidPointerCoord(x, y)) return;
    state.pointerInsideWindow = 1;

    const target = this.hitTest(x, y, state);
    state.pressedTarget = target;
    state.hoverTarget = target;

    // Handle active overlays first
    if (state.openOverlay !== OVERLAY_NONE) {
      if (
        state.openOverlay === OVERLAY_MIDI_SETTINGS ||
        state.openOverlay === OVERLAY_PERF_LOCK ||
        state.openOverlay === OVERLAY_USER_PRESETS
      ) {
        if (target === HIT_NONE) {
          this.cancelActiveOverlay(state);
          return;
        }
        handleM32OverlayClick(state, target);
        return;
      }

      if (
        target === HIT_NONE ||
        target === HIT_POPOVER_CLOSE ||
        target === HIT_ABOUT_CLOSE ||
        target === HIT_EUCLID_CANCEL ||
        target === HIT_MUTATE_CANCEL ||
        target === HIT_NUM_CANCEL ||
        target === HIT_SEL_CLOSE
      ) {
        this.cancelActiveOverlay(state);
        return;
      }

      if (state.openOverlay === OVERLAY_PRESETS && target >= HIT_PRESET_ITEM_BASE && target < HIT_PRESET_ITEM_BASE + NUM_FACTORY_PRESETS) {
        const idx = target - HIT_PRESET_ITEM_BASE;
        state.presetIndex = idx;
        state.presetModified = 0;
        state.openOverlay = OVERLAY_NONE;
        state.events.pushSelectPreset(idx, idx / (NUM_FACTORY_PRESETS - 1));
        state.markFullDirty();
        return;
      }

      if (state.openOverlay === OVERLAY_PATTERN_TOOLS && target >= HIT_TOOL_ITEM_BASE && target < HIT_TOOL_ITEM_BASE + NUM_PATTERN_TOOLS) {
        const toolId = target - HIT_TOOL_ITEM_BASE;
        this.applyPatternTool(state, toolId);
        state.openOverlay = OVERLAY_NONE;
        state.markFullDirty();
        return;
      }

      if (state.openOverlay === OVERLAY_EUCLIDEAN) {
        if (target === HIT_EUCLID_STEPS_DEC) {
          state.euclidSteps = clampRange(state.euclidSteps - 1, 1, MAX_TOTAL_STEPS);
          if (state.euclidPulses > state.euclidSteps) state.euclidPulses = state.euclidSteps;
          this.applyEuclideanLivePreview(state);
          state.markFullDirty();
          return;
        }
        if (target === HIT_EUCLID_STEPS_INC) {
          state.euclidSteps = clampRange(state.euclidSteps + 1, 1, MAX_TOTAL_STEPS);
          this.applyEuclideanLivePreview(state);
          state.markFullDirty();
          return;
        }
        if (target === HIT_EUCLID_PULSES_DEC) {
          state.euclidPulses = clampRange(state.euclidPulses - 1, 0, state.euclidSteps);
          this.applyEuclideanLivePreview(state);
          state.markFullDirty();
          return;
        }
        if (target === HIT_EUCLID_PULSES_INC) {
          state.euclidPulses = clampRange(state.euclidPulses + 1, 0, state.euclidSteps);
          this.applyEuclideanLivePreview(state);
          state.markFullDirty();
          return;
        }
        if (target === HIT_EUCLID_ROT_DEC) {
          state.euclidRotation = (state.euclidRotation - 1 + state.euclidSteps) % state.euclidSteps;
          this.applyEuclideanLivePreview(state);
          state.markFullDirty();
          return;
        }
        if (target === HIT_EUCLID_ROT_INC) {
          state.euclidRotation = (state.euclidRotation + 1) % state.euclidSteps;
          this.applyEuclideanLivePreview(state);
          state.markFullDirty();
          return;
        }
        if (target === HIT_EUCLID_KEEP_LVL) {
          state.euclidKeepLevels = state.euclidKeepLevels !== 0 ? 0 : 1;
          this.applyEuclideanLivePreview(state);
          state.markFullDirty();
          return;
        }
        if (target === HIT_EUCLID_APPLY) {
          this.commitLivePreview(state);
          return;
        }
        return;
      }

      if (state.openOverlay === OVERLAY_MUTATE) {
        if (target === HIT_MUTATE_AMT_DEC) {
          state.mutateAmount = clampRange(state.mutateAmount - 5, 0, 100);
          this.applyMutateLivePreview(state);
          state.markFullDirty();
          return;
        }
        if (target === HIT_MUTATE_AMT_INC) {
          state.mutateAmount = clampRange(state.mutateAmount + 5, 0, 100);
          this.applyMutateLivePreview(state);
          state.markFullDirty();
          return;
        }
        if (target === HIT_MUTATE_AMT_SLIDER) {
          state.popoverDragControl = POPOVER_DRAG_MUTATE_AMT;
          const norm = clamp01((x - (MUTATE_POP_X + 116)) / 208.0);
          state.mutateAmount = Math.round(norm * 100);
          this.applyMutateLivePreview(state);
          state.markFullDirty();
          return;
        }
        if (target >= HIT_MUTATE_FLAG_BASE && target < HIT_MUTATE_FLAG_BASE + 8) {
          const bit = getMutateFlagBit(target - HIT_MUTATE_FLAG_BASE);
          state.mutateFlags = state.mutateFlags ^ bit;
          this.applyMutateLivePreview(state);
          state.markFullDirty();
          return;
        }
        if (target === HIT_MUTATE_RESEED) {
          let s = (state.mutateSeed >>> 0) || 0x51a7c329;
          s ^= s << 13;
          s ^= s >>> 17;
          s ^= s << 5;
          state.mutateSeed = (s >>> 0) || 0x13579bdf;
          this.applyMutateLivePreview(state);
          state.markFullDirty();
          return;
        }
        if (target === HIT_MUTATE_APPLY) {
          this.commitLivePreview(state);
          return;
        }
        return;
      }

      if (state.openOverlay === OVERLAY_SELECTION_TOOLS) {
        if (target === HIT_SEL_CLEAR_SEL) {
          state.clearSelection();
          state.selModeActive = 0;
          state.openOverlay = OVERLAY_NONE;
          state.markFullDirty();
          return;
        }
        if (target >= HIT_SEL_OP_BASE && target < HIT_SEL_OP_BASE + NUM_SEL_OPS) {
          const opId = target - HIT_SEL_OP_BASE;
          this.applySelectionOp(state, opId);
          state.openOverlay = OVERLAY_NONE;
          state.markFullDirty();
          return;
        }
        return;
      }

      if (state.openOverlay === OVERLAY_NUMERIC_EDIT) {
        if (target === HIT_NUM_APPLY) {
          this.commitNumericEdit(state);
          return;
        }
        if (target === HIT_NUM_DEFAULT) {
          const t = state.numEditTarget;
          if (t === DRAG_BPM_ID) state.numEditText = '120.0';
          else if (t === NUM_EDIT_STEPS_ID) state.numEditText = '16';
          else if (t === PARAM_DEPTH || t === PARAM_MIX) state.numEditText = '100';
          else if (t === PARAM_GATE) state.numEditText = '72';
          else if (t === PARAM_SWING) state.numEditText = '0';
          else if (t === PARAM_ATTACK) state.numEditText = '2.0';
          else if (t === PARAM_RELEASE) state.numEditText = '4.5';
          else if (t === PARAM_OUTPUT) state.numEditText = '0.0';
          state.numEditError = '';
          state.markFullDirty();
          return;
        }
        if (target >= HIT_NUM_KEY_BASE && target < HIT_NUM_KEY_BASE + 16) {
          const cell = target - HIT_NUM_KEY_BASE;
          if (cell === 0) this.appendNumericEditChar(state, '7');
          else if (cell === 1) this.appendNumericEditChar(state, '8');
          else if (cell === 2) this.appendNumericEditChar(state, '9');
          else if (cell === 3) {
            if (state.numEditText.length > 0) {
              state.numEditText = state.numEditText.substring(0, state.numEditText.length - 1);
              state.numEditError = '';
              state.markFullDirty();
            }
          } else if (cell === 4) this.appendNumericEditChar(state, '4');
          else if (cell === 5) this.appendNumericEditChar(state, '5');
          else if (cell === 6) this.appendNumericEditChar(state, '6');
          else if (cell === 7) {
            state.numEditText = '';
            state.numEditError = '';
            state.markFullDirty();
          } else if (cell === 8) this.appendNumericEditChar(state, '1');
          else if (cell === 9) this.appendNumericEditChar(state, '2');
          else if (cell === 10) this.appendNumericEditChar(state, '3');
          else if (cell === 11) this.appendNumericEditChar(state, '-');
          else if (cell === 12) this.appendNumericEditChar(state, '0');
          else if (cell === 13) this.appendNumericEditChar(state, '.');
          return;
        }
        return;
      }

      if (state.openOverlay === OVERLAY_STEP_EDITOR && state.popoverStepIndex >= 0) {
        const absIdx = state.popoverStepIndex;
        const vis = clampRange(absIdx - state.getVisibleStepOffset(), 0, VISIBLE_STEPS - 1);
        const px = getStepPopoverX(vis);

        if (target === HIT_POPOVER_ENABLED) {
          state.beginUndoablePatternGesture();
          const bank = state.selectedBank;
          const ch = state.getCurrentChannel();
          const baseOff = state.channelBaseOffset(bank, ch);
          const nextEn = state.getStepEnabledRaw(bank, ch, absIdx) !== 0 ? 0 : 1;
          if (nextEn !== 0 && state.stepLevel[baseOff + absIdx] < 0.10) {
            state.stepLevel[baseOff + absIdx] = ART_NORMAL_LEVEL;
          }
          const count = applyStepEnabled(
            state.stepEnabled, state.stepTie, state.stepRatchet,
            state.stepLevel, state.stepGateOverride,
            baseOff, state.activeLength, absIdx, nextEn, this.modScratch
          );
          this.finalizeModifiedSteps(state, count);
          state.commitUndoCheckpoint();
          state.markFullDirty();
          return;
        }
        if (target === HIT_POPOVER_STAC) {
          this.toggleStaccatoCanonical(state, absIdx, true);
          state.markFullDirty();
          return;
        }
        if (target === HIT_POPOVER_TIE) {
          this.toggleTieCanonical(state, absIdx, true);
          state.markFullDirty();
          return;
        }
        if (target === HIT_POPOVER_LEVEL) {
          state.beginUndoablePatternGesture();
          state.popoverDragControl = POPOVER_DRAG_LEVEL;
          const trackX = px + 68;
          const trackW = STEP_POPOVER_W - 114;
          const norm = clamp01((x - trackX) / trackW);
          this.setStepLevelDirect(state, absIdx, 0.10 + norm * 0.90);
          state.markFullDirty();
          return;
        }
        if (target === HIT_POPOVER_GATE) {
          state.beginUndoablePatternGesture();
          state.popoverDragControl = POPOVER_DRAG_GATE;
          const trackX = px + 68;
          const trackW = STEP_POPOVER_W - 134;
          const norm = clamp01((x - trackX) / trackW);
          this.setStepGateOverrideDirect(state, absIdx, 0.05 + norm * 0.95);
          state.markFullDirty();
          return;
        }
        if (target === HIT_POPOVER_GATE_AUTO) {
          state.beginUndoablePatternGesture();
          this.setStepGateOverrideDirect(state, absIdx, -1.0);
          state.commitUndoCheckpoint();
          state.markFullDirty();
          return;
        }
        if (target >= HIT_POPOVER_RATCHET_BASE && target < HIT_POPOVER_RATCHET_BASE + 4) {
          const rat = (target - HIT_POPOVER_RATCHET_BASE) + 1;
          this.setStepRatchetCanonical(state, absIdx, rat, true);
          state.markFullDirty();
          return;
        }
      }
      return;
    }

    if (target === HIT_NONE) return;

    // 0. M3.2 Performance Mode toggle (STRICTLY VIEW-ONLY: 0 audio/param/clock events!)
    if (target === HIT_PERF_TOGGLE) {
      state.midi.performanceMode = state.midi.performanceMode !== 0 ? 0 : 1;
      state.events.pushUiFlagsChanged(state.getUiFlagsBitmask());
      state.markFullDirty();
      return;
    }
    if (target === HIT_MIDI_BTN) {
      state.openOverlay = OVERLAY_MIDI_SETTINGS;
      state.markFullDirty();
      return;
    }
    if (target === HIT_LOCK_BTN) {
      state.openOverlay = OVERLAY_PERF_LOCK;
      state.markFullDirty();
      return;
    }
    if (target === HIT_USER_BTN) {
      state.openOverlay = OVERLAY_USER_PRESETS;
      state.markFullDirty();
      return;
    }
    if (target === HIT_PERF_LOCK_GRID) {
      state.midi.lockGrid = state.midi.lockGrid !== 0 ? 0 : 1;
      state.events.pushUiFlagsChanged(state.getUiFlagsBitmask());
      state.markFullDirty();
      return;
    }
    if (target >= HIT_PERF_STEP_BASE && target < HIT_PERF_STEP_BASE + VISIBLE_STEPS) {
      if (state.midi.lockGrid !== 0) return;
      const absIdx = state.getVisibleStepOffset() + (target - HIT_PERF_STEP_BASE);
      if (absIdx >= state.activeLength) return;
      state.beginUndoablePatternGesture();
      const bank = state.selectedBank;
      const ch = state.getCurrentChannel();
      const baseOff = state.channelBaseOffset(bank, ch);
      const nextEn = state.getStepEnabledRaw(bank, ch, absIdx) !== 0 ? 0 : 1;
      if (nextEn !== 0 && state.stepLevel[baseOff + absIdx] < 0.10) {
        state.stepLevel[baseOff + absIdx] = ART_NORMAL_LEVEL;
      }
      const count = applyStepEnabled(
        state.stepEnabled, state.stepTie, state.stepRatchet,
        state.stepLevel, state.stepGateOverride,
        baseOff, state.activeLength, absIdx, nextEn, this.modScratch
      );
      this.finalizeModifiedSteps(state, count);
      if (count > 0) state.commitUndoCheckpoint();
      state.markFullDirty();
      return;
    }

    // 1. Preset controls (< / menu / > / revert)
    if (target === HIT_PRESET_PREV || target === HIT_PRESET_NEXT) {
      const delta = target === HIT_PRESET_NEXT ? 1 : -1;
      const next = (state.presetIndex + delta + NUM_FACTORY_PRESETS) % NUM_FACTORY_PRESETS;
      state.presetIndex = next;
      state.presetModified = 0;
      state.markHeaderDirty();
      state.events.pushSelectPreset(next, next / (NUM_FACTORY_PRESETS - 1));
      return;
    }
    if (target === HIT_PRESET_MENU) {
      state.openOverlay = OVERLAY_PRESETS;
      state.markFullDirty();
      return;
    }
    if (target === HIT_PRESET_REVERT) {
      if (state.presetModified !== 0) {
        state.presetModified = 0;
        state.markHeaderDirty();
        state.events.pushSelectPreset(state.presetIndex, state.presetIndex / (NUM_FACTORY_PRESETS - 1));
      }
      return;
    }

    // 2. Bank A / B (strictly kParamPattern — NEVER mutates kParamChain!)
    if (target === HIT_BANK_A || target === HIT_BANK_B) {
      const nextBank = target === HIT_BANK_B ? 1 : 0;
      state.followPlayback = 0; // manual bank selection yields Follow Playback cleanly
      state.selectedBank = nextBank;
      state.markHeaderDirty();
      state.markEnvelopeChanged();
      state.markSequencerDirty();
      state.events.pushSelectBank(nextBank);
      return;
    }

    // 3. Undo / Redo
    if (target === HIT_UNDO) {
      state.performUndo();
      return;
    }
    if (target === HIT_REDO) {
      state.performRedo();
      return;
    }

    // 4. Bypass
    if (target === HIT_BYPASS) {
      state.bypass = state.bypass !== 0 ? 0 : 1;
      state.markHeaderDirty();
      state.markEnvelopeDirty();
      state.events.pushInstantParam(VST3_PARAM_BYPASS, state.bypass !== 0 ? 1.0 : 0.0);
      return;
    }

    // 5. About / Info
    if (target === HIT_ABOUT) {
      state.openOverlay = OVERLAY_ABOUT;
      state.markFullDirty();
      return;
    }

    // 6. Sync toggle
    if (target === HIT_SYNC) {
      state.syncEnabled = state.syncEnabled !== 0 ? 0 : 1;
      if (state.syncEnabled === 0) {
        state.hostSyncActive = 0;
        state.effectiveBpm = state.internalBpm;
        state.markEnvelopeChanged();
      }
      state.markUserModified();
      state.markControlsDirty();
      state.events.pushInstantParam(VST3_PARAM_SYNC, state.syncEnabled !== 0 ? 1.0 : 0.0);
      return;
    }

    // 7. Tap Tempo (INTERNAL mode only)
    if (target === HIT_TAP) {
      if (state.syncEnabled === 0) {
        const computedBpm = state.recordTap(state.uiTimeMs);
        if (computedBpm > 0.0) {
          state.markUserModified();
          state.events.pushInstantParam(VST3_PARAM_BPM, (computedBpm - 30.0) / 270.0);
        }
        state.markControlsDirty();
      }
      return;
    }

    // 8. BPM vertical drag, double-click reset, or Right/Alt-click Direct Numeric Edit
    if (target === HIT_BPM) {
      if (state.hostSyncActive !== 0) return;
      if (hasModifier(modifiers, POINTER_MOD_RIGHT_OR_CTRL) || hasModifier(modifiers, POINTER_MOD_ALT)) {
        this.openNumericEditForTarget(state, DRAG_BPM_ID);
        return;
      }
      if (hasModifier(modifiers, POINTER_MOD_DOUBLE_CLICK)) {
        const defBpm = 120.0;
        state.internalBpm = defBpm;
        state.effectiveBpm = defBpm;
        state.markUserModified();
        state.markControlsDirty();
        state.markEnvelopeChanged();
        state.events.pushInstantParam(VST3_PARAM_BPM, (defBpm - 30.0) / 270.0);
        return;
      }
      const startNorm = clamp01((state.internalBpm - 30.0) / 270.0);
      state.activeDragKnob = DRAG_BPM_ID;
      state.dragStartY = y;
      state.dragLastY = y;
      state.dragStartValue = startNorm;
      state.dragCurrentValue = startNorm;
      state.dragFineActive = hasModifier(modifiers, POINTER_MOD_SHIFT) ? 1 : 0;
      state.dragReentryRecalibrate = 0;
      state.dragBeginEditSent = 1;
      state.dragActiveParamId = VST3_PARAM_BPM;
      state.events.pushBeginParam(VST3_PARAM_BPM);
      state.markControlsDirty();
      state.markFooterDirty();
      return;
    }

    // 9. Bidirectional Division selector
    if (target === HIT_DIV_PREV || target === HIT_DIV_NEXT || target === HIT_DIVISION) {
      const step =
        target === HIT_DIV_PREV || (target === HIT_DIVISION && hasModifier(modifiers, POINTER_MOD_SHIFT))
          ? -1
          : 1;
      const nextDiv = (state.divisionIndex + step + NUM_DIVISIONS) % NUM_DIVISIONS;
      state.divisionIndex = nextDiv;
      state.markUserModified();
      state.markControlsDirty();
      state.markEnvelopeChanged();
      state.events.pushInstantParam(VST3_PARAM_DIVISION, nextDiv / (NUM_DIVISIONS - 1));
      return;
    }

    // 10. All 7 Continuous Rotary Knobs (Right-click or Value-text click opens Direct Numeric Edit)
    if (target >= HIT_KNOB_BASE && target < HIT_KNOB_BASE + NUM_KNOBS) {
      const kIdx = target - HIT_KNOB_BASE;
      const paramId = knobIndexToVst3Param(kIdx);
      if (hasModifier(modifiers, POINTER_MOD_RIGHT_OR_CTRL)) {
        this.openNumericEditForTarget(state, kIdx);
        return;
      }
      if (hasModifier(modifiers, POINTER_MOD_DOUBLE_CLICK)) {
        const defVal = state.getKnobDefaultValue(kIdx);
        state.setKnobNormalizedFromHost(kIdx, defVal);
        state.markUserModified();
        state.events.pushInstantParam(paramId, defVal);
        return;
      }
      const startVal = state.getKnobValue(kIdx);
      state.activeDragKnob = kIdx;
      state.dragStartY = y;
      state.dragLastY = y;
      state.dragStartValue = startVal;
      state.dragCurrentValue = startVal;
      state.dragFineActive = hasModifier(modifiers, POINTER_MOD_SHIFT) ? 1 : 0;
      state.dragReentryRecalibrate = 0;
      state.dragBeginEditSent = 1;
      state.dragActiveParamId = paramId;
      state.events.pushBeginParam(paramId);
      state.markControlsDirty();
      state.markFooterDirty();
      return;
    }

    // 10b. Direct Numeric Edit via Knob Value Text click or Steps readout click
    if (target >= HIT_KNOB_VAL_BASE && target < HIT_KNOB_VAL_BASE + NUM_KNOBS) {
      this.openNumericEditForTarget(state, target - HIT_KNOB_VAL_BASE);
      return;
    }
    if (target === HIT_LEN_VAL) {
      this.openNumericEditForTarget(state, NUM_EDIT_STEPS_ID);
      return;
    }

    // 11. Envelope Shape segmented selector
    if (target >= HIT_SHAPE_BASE && target < HIT_SHAPE_BASE + NUM_SHAPES) {
      const nextShape = target - HIT_SHAPE_BASE;
      if (state.shapeId !== nextShape) {
        state.shapeId = nextShape;
        state.markUserModified();
        state.markControlsDirty();
        state.markEnvelopeChanged();
        state.events.pushInstantParam(VST3_PARAM_SHAPE, nextShape / (NUM_SHAPES - 1));
      }
      return;
    }

    // 12. Steps length - / + (1..32)
    if (target === HIT_LEN_DEC || target === HIT_LEN_INC) {
      const delta = target === HIT_LEN_INC ? 1 : -1;
      const nextLen = clampRange(state.activeLength + delta, 1, MAX_TOTAL_STEPS);
      if (nextLen !== state.activeLength) {
        state.setActiveLengthFromHost(nextLen);
        state.markUserModified();
        state.events.pushInstantParam(VST3_PARAM_STEPS, (nextLen - 1) / (MAX_TOTAL_STEPS - 1));
      }
      return;
    }

    // 13. Stereo Offset - / + (0..31)
    if (target === HIT_OFFSET_DEC || target === HIT_OFFSET_INC) {
      const delta = target === HIT_OFFSET_INC ? 1 : -1;
      const nextOff = clampRange(state.stereoOffset + delta, 0, MAX_TOTAL_STEPS - 1);
      if (nextOff !== state.stereoOffset) {
        state.stereoOffset = nextOff;
        state.markUserModified();
        state.markControlsDirty();
        state.markEnvelopeChanged();
        state.events.pushInstantParam(VST3_PARAM_STEREO_OFFSET, nextOff / (MAX_TOTAL_STEPS - 1));
      }
      return;
    }

    // 14. Stereo Mode segmented selector
    if (target >= HIT_STEREO_BASE && target < HIT_STEREO_BASE + NUM_STEREO_MODES) {
      const nextStereo = target - HIT_STEREO_BASE;
      if (state.stereoMode !== nextStereo) {
        state.stereoMode = nextStereo;
        if (nextStereo !== 3) state.editingChannel = 0;
        state.markUserModified();
        state.markControlsDirty();
        state.markEnvelopeChanged();
        state.markSequencerDirty();
        state.events.pushInstantParam(VST3_PARAM_STEREO_MODE, nextStereo / (NUM_STEREO_MODES - 1));
      }
      return;
    }

    // 14b. Rhythm Envelope Click-to-Select Step (swing-aware!)
    if (target === HIT_ENV_PLOT) {
      state.ensureEnvelopePreviewUpToDate();
      const plotX = ENV_PLOT_X + 10;
      const plotW = ENV_PLOT_W - 20;
      const frac = clamp01((x - plotX) / plotW);
      const stepIdx = state.envelopeCache.mapFractionToStepIndex(frac);
      state.selectedStepIndex = stepIdx;
      const targetPage = stepIdx >= VISIBLE_STEPS ? 1 : 0;
      if (state.activeLength > VISIBLE_STEPS && state.gridPage !== targetPage) {
        state.gridPage = targetPage;
      }
      if (hasModifier(modifiers, POINTER_MOD_RIGHT_OR_CTRL)) {
        state.openOverlay = OVERLAY_STEP_EDITOR;
        state.popoverStepIndex = stepIdx;
        state.popoverDragControl = POPOVER_DRAG_NONE;
        state.markFullDirty();
        return;
      }
      state.markEnvelopeDirty();
      state.markSequencerDirty();
      state.markFooterDirty();
      return;
    }

    // 15. Sequencer toolbar: Page, L/R, Follow Playback, Multi-Select, Euclidean, Mutate, Tools
    if (target === HIT_PAGE_1) {
      if (state.gridPage !== 0) {
        state.gridPage = 0;
        state.markSequencerDirty();
      }
      return;
    }
    if (target === HIT_PAGE_2) {
      if (state.activeLength > VISIBLE_STEPS && state.gridPage !== 1) {
        state.gridPage = 1;
        state.markSequencerDirty();
      }
      return;
    }
    if (target === HIT_CH_L && state.stereoMode === 3) {
      if (state.editingChannel !== 0) {
        state.editingChannel = 0;
        state.markSequencerDirty();
      }
      return;
    }
    if (target === HIT_CH_R && state.stereoMode === 3) {
      if (state.editingChannel !== 1) {
        state.editingChannel = 1;
        state.markSequencerDirty();
      }
      return;
    }
    if (target === HIT_FOLLOW_BTN) {
      state.followPlayback = state.followPlayback !== 0 ? 0 : 1;
      if (state.followPlayback !== 0) {
        // Immediately align local view with current playing bank & page (ZERO host parameter edits!)
        if (state.selectedBank !== state.playingBank) {
          state.selectedBank = state.playingBank;
          state.envelopeRevision += 1;
        }
        if (state.activeLength > VISIBLE_STEPS) {
          state.gridPage = state.playheadStep >= VISIBLE_STEPS ? 1 : 0;
        }
      }
      state.markHeaderDirty();
      state.markEnvelopeDirty();
      state.markSequencerDirty();
      state.markFooterDirty();
      return;
    }
    if (target === HIT_SEL_BTN) {
      state.selModeActive = state.selModeActive !== 0 ? 0 : 1;
      if (state.selModeActive === 0) {
        state.clearSelection();
      }
      state.markEnvelopeDirty();
      state.markSequencerDirty();
      state.markFooterDirty();
      return;
    }
    if (target === HIT_SEL_ACT_BTN && state.hasSelection()) {
      state.openOverlay = OVERLAY_SELECTION_TOOLS;
      state.markFullDirty();
      return;
    }
    if (target === HIT_EUCLID_BTN) {
      state.capturePreviewBackup();
      state.euclidSteps = state.activeLength;
      if (state.euclidPulses > state.euclidSteps) {
        state.euclidPulses = Math.max(1, Math.floor(state.euclidSteps / 3));
      }
      state.euclidRotation = state.euclidRotation % state.euclidSteps;
      state.openOverlay = OVERLAY_EUCLIDEAN;
      this.applyEuclideanLivePreview(state);
      state.markFullDirty();
      return;
    }
    if (target === HIT_MUTATE_BTN) {
      state.capturePreviewBackup();
      state.openOverlay = OVERLAY_MUTATE;
      this.applyMutateLivePreview(state);
      state.markFullDirty();
      return;
    }
    if (target === HIT_TOOLS_BTN) {
      state.openOverlay = OVERLAY_PATTERN_TOOLS;
      state.markFullDirty();
      return;
    }

    // 16. Footer: Chain mode & Quantize toggle
    if (target >= HIT_CHAIN_BASE && target < HIT_CHAIN_BASE + NUM_CHAIN_MODES) {
      const nextChain = target - HIT_CHAIN_BASE;
      if (state.chainMode !== nextChain) {
        state.chainMode = nextChain;
        state.markUserModified();
        state.markHeaderDirty();
        state.markFooterDirty();
        state.events.pushInstantParam(VST3_PARAM_CHAIN, nextChain / (NUM_CHAIN_MODES - 1));
      }
      return;
    }
    if (target === HIT_QUANTIZE) {
      state.quantize = state.quantize !== 0 ? 0 : 1;
      state.markUserModified();
      state.markFooterDirty();
      state.events.pushInstantParam(VST3_PARAM_QUANTIZE, state.quantize !== 0 ? 1.0 : 0.0);
      return;
    }

    // 17. Tie connector click
    if (target >= HIT_TIE_BASE && target < HIT_TIE_BASE + VISIBLE_STEPS) {
      const absIdx = state.getVisibleStepOffset() + (target - HIT_TIE_BASE);
      this.toggleTieCanonical(state, absIdx, true);
      return;
    }

    // 18. Staccato bottom strip click
    if (target >= HIT_STAC_BASE && target < HIT_STAC_BASE + VISIBLE_STEPS) {
      const absIdx = state.getVisibleStepOffset() + (target - HIT_STAC_BASE);
      this.toggleStaccatoCanonical(state, absIdx, true);
      return;
    }

    // 19. Main Step Pad
    if (target >= HIT_STEP_BASE && target < HIT_STEP_BASE + VISIBLE_STEPS) {
      const absIdx = state.getVisibleStepOffset() + (target - HIT_STEP_BASE);
      if (absIdx >= state.activeLength) return;

      state.selectedStepIndex = absIdx;

      if (hasModifier(modifiers, POINTER_MOD_RIGHT_OR_CTRL)) {
        state.openOverlay = OVERLAY_STEP_EDITOR;
        state.popoverStepIndex = absIdx;
        state.popoverDragControl = POPOVER_DRAG_NONE;
        state.markFullDirty();
        return;
      }

      // Multi-Step Selection mode (click/Shift+click/drag range selection)
      if (state.selModeActive !== 0) {
        if (hasModifier(modifiers, POINTER_MOD_SHIFT) && state.selAnchor >= 0) {
          state.setSelectionRange(state.selAnchor, absIdx);
        } else {
          state.selAnchor = absIdx;
          state.setSelectionRange(absIdx, absIdx);
        }
        state.stepDragMode = STEP_DRAG_SELECT;
        state.stepDragStartStep = absIdx;
        state.markEnvelopeDirty();
        state.markSequencerDirty();
        state.markFooterDirty();
        return;
      }

      if (hasModifier(modifiers, POINTER_MOD_ALT)) {
        this.toggleStaccatoCanonical(state, absIdx, true);
        return;
      }
      if (hasModifier(modifiers, POINTER_MOD_SHIFT)) {
        this.toggleAccentCanonical(state, absIdx);
        return;
      }

      // Normal click toggle / horizontal paint / vertical level drag
      const curEn = state.getStepEnabled(absIdx);
      state.beginUndoablePatternGesture();
      state.stepDragMode = STEP_DRAG_PENDING;
      state.stepDragStartStep = absIdx;
      state.stepDragStartX = x;
      state.stepDragStartY = y;
      state.stepDragStartLevel = state.getStepLevel(absIdx);
      state.stepDragPaintTarget = curEn !== 0 ? 0 : 1;
      state.stepDragUndoPushed = 0;
      for (let i = 0; i < MAX_TOTAL_STEPS; i++) {
        state.stepDragPaintedMask[i] = 0;
      }
      state.markFooterDirty();
    }
  }

  // ===========================================================================
  // POINTER MOVE
  // ===========================================================================
  public onPointerMove(state: MorseMiniState, x: number, y: number, modifiers: number = 0): void {
    // Reject NaN/Infinity/sentinel coordinates (-1000, -1000) cleanly -> ZERO jumps!
    if (!isValidPointerCoord(x, y)) return;

    // 1. Active popover slider drag (Step Level, Step Gate, or Mutate Amount)
    if (state.openOverlay === OVERLAY_MUTATE && state.popoverDragControl === POPOVER_DRAG_MUTATE_AMT) {
      const norm = clamp01((x - (MUTATE_POP_X + 116)) / 208.0);
      const nextAmt = Math.round(norm * 100);
      if (nextAmt !== state.mutateAmount) {
        state.mutateAmount = nextAmt;
        this.applyMutateLivePreview(state);
        state.markFullDirty();
      }
      return;
    }

    if (state.openOverlay === OVERLAY_STEP_EDITOR && state.popoverDragControl !== POPOVER_DRAG_NONE && state.popoverStepIndex >= 0) {
      const absIdx = state.popoverStepIndex;
      const vis = clampRange(absIdx - state.getVisibleStepOffset(), 0, VISIBLE_STEPS - 1);
      const px = getStepPopoverX(vis);
      if (state.popoverDragControl === POPOVER_DRAG_LEVEL) {
        const norm = clamp01((x - (px + 68)) / (STEP_POPOVER_W - 114));
        this.setStepLevelDirect(state, absIdx, 0.10 + norm * 0.90);
      } else if (state.popoverDragControl === POPOVER_DRAG_GATE) {
        const norm = clamp01((x - (px + 68)) / (STEP_POPOVER_W - 134));
        this.setStepGateOverrideDirect(state, absIdx, 0.05 + norm * 0.95);
      }
      state.markFullDirty();
      return;
    }

    // 2. Active continuous knob or BPM drag (hardened against leave/re-entry & spikes)
    if (state.activeDragKnob >= 0) {
      // If pointer left the window and just re-entered without an explicit enter event,
      // recalibrate dragLastY silently so delta is 0.0 (ZERO jump!).
      if (state.dragReentryRecalibrate !== 0) {
        state.dragLastY = y;
        state.dragReentryRecalibrate = 0;
        return;
      }

      const isFine = hasModifier(modifiers, POINTER_MOD_SHIFT);
      state.dragFineActive = isFine ? 1 : 0;
      const dyStep = state.dragLastY - y;
      state.dragLastY = y;

      let deltaNorm = 0.0;
      if (state.activeDragKnob === PARAM_OUTPUT) {
        // Smooth C1 precision zone around 0.0 dB (nominalNorm = 2/3)
        deltaNorm = computeDetentDragDeltaNorm(
          state.dragCurrentValue,
          dyStep,
          185.0,
          isFine,
          outputDbToNormalized(0.0),
          0.055
        );
      } else {
        const baseSensitivity = state.activeDragKnob === DRAG_BPM_ID ? 220.0 : 160.0;
        deltaNorm = computeDragDeltaNorm(dyStep, baseSensitivity, isFine);
      }
      if (!Number.isFinite(deltaNorm)) return;

      let nextNorm = clamp01(state.dragCurrentValue + deltaNorm);

      // Gentle magnetic settle onto exact 0.0 dB when dragging slowly across unity gain
      if (state.activeDragKnob === PARAM_OUTPUT) {
        const zeroNorm = outputDbToNormalized(0.0);
        const crossedZero =
          (state.dragCurrentValue < zeroNorm && nextNorm > zeroNorm) ||
          (state.dragCurrentValue > zeroNorm && nextNorm < zeroNorm);
        if ((crossedZero && Math.abs(dyStep) <= 4.0) || (Math.abs(nextNorm - zeroNorm) < 0.0032 && Math.abs(dyStep) <= 1.2)) {
          nextNorm = zeroNorm;
        }
      }

      state.dragCurrentValue = nextNorm;

      if (state.activeDragKnob === DRAG_BPM_ID) {
        const nextBpm = Math.round((30.0 + nextNorm * 270.0) * 10.0) / 10.0;
        if (Math.abs(state.internalBpm - nextBpm) > 1e-4) {
          state.internalBpm = nextBpm;
          if (state.hostSyncActive === 0) state.effectiveBpm = nextBpm;
          state.markUserModified();
          state.markControlsDirty();
          state.markEnvelopeChanged();
          state.markFooterDirty();
          state.events.pushChangeParam(VST3_PARAM_BPM, (nextBpm - 30.0) / 270.0);
        }
      } else {
        const kIdx = state.activeDragKnob;
        const prevVal = state.getKnobValue(kIdx);
        if (Math.abs(prevVal - nextNorm) > 1e-5) {
          state.setKnobNormalizedFromHost(kIdx, nextNorm);
          state.markUserModified();
          state.markFooterDirty();
          state.events.pushChangeParam(knobIndexToVst3Param(kIdx), nextNorm);
        } else {
          state.markControlsDirty();
        }
      }
      return;
    }

    // 3. Active Step Sequencer gesture (Select / Pending -> Paint or Level Drag)
    if (state.stepDragMode !== STEP_DRAG_NONE && state.stepDragStartStep >= 0) {
      const hoveredStep = this.findVisibleStepAtX(x, state);

      if (state.stepDragMode === STEP_DRAG_SELECT) {
        if (hoveredStep >= 0 && state.selAnchor >= 0) {
          state.setSelectionRange(state.selAnchor, hoveredStep);
          state.markEnvelopeDirty();
          state.markSequencerDirty();
          state.markFooterDirty();
        }
        return;
      }

      const dx = Math.abs(x - state.stepDragStartX);
      const dy = Math.abs(y - state.stepDragStartY);

      if (state.stepDragMode === STEP_DRAG_PENDING) {
        if ((hoveredStep >= 0 && hoveredStep !== state.stepDragStartStep) || (dx >= 8.0 && dx >= dy * 1.15)) {
          state.stepDragMode = STEP_DRAG_PAINT;
          this.applyPaintToStep(state, state.stepDragStartStep);
          if (hoveredStep >= 0) {
            this.applyPaintToStep(state, hoveredStep);
          }
          state.stepDragUndoPushed = 1;
          state.markFooterDirty();
          return;
        }
        if (dy >= 6.0 && dy > dx) {
          state.stepDragMode = STEP_DRAG_LEVEL;
          state.stepDragUndoPushed = 1;
        }
      }

      if (state.stepDragMode === STEP_DRAG_PAINT) {
        if (hoveredStep >= 0) {
          this.applyPaintToStep(state, hoveredStep);
        }
        return;
      }

      if (state.stepDragMode === STEP_DRAG_LEVEL) {
        const dyTotal = state.stepDragStartY - y;
        const sens = hasModifier(modifiers, POINTER_MOD_SHIFT) ? 360.0 : 100.0;
        const baseLvl = state.stepDragStartLevel < 0.10 ? ART_NORMAL_LEVEL : state.stepDragStartLevel;
        const nextLvl = clampRange(baseLvl + dyTotal / sens, 0.10, 1.0);
        this.setStepLevelDirect(state, state.stepDragStartStep, nextLvl);
        state.markFooterDirty();
        return;
      }
      return;
    }

    // 4. Pure hover ONLY updates local hover highlight & footer hint (ZERO outgoing UI events!)
    const hit = this.hitTest(x, y, state);
    if (hit !== state.hoverTarget) {
      state.hoverTarget = hit;
      if (state.openOverlay !== OVERLAY_NONE) {
        state.markFullDirty();
      } else if (hit >= HIT_KNOB_BASE && hit < HIT_KNOB_BASE + NUM_KNOBS) {
        state.markControlsDirty();
        state.markFooterDirty();
      } else if (hit >= HIT_STEP_BASE && hit < HIT_STAC_BASE + VISIBLE_STEPS) {
        state.markSequencerDirty();
        state.markFooterDirty();
      } else {
        state.markHeaderDirty();
        state.markControlsDirty();
        state.markSequencerDirty();
        state.markFooterDirty();
      }
    }
  }

  // ===========================================================================
  // POINTER UP & CANCEL
  // ===========================================================================
  public onPointerUp(state: MorseMiniState): void {
    // 1. Finish popover slider drag
    if (state.popoverDragControl !== POPOVER_DRAG_NONE) {
      const wasStepSlider = state.popoverDragControl === POPOVER_DRAG_LEVEL || state.popoverDragControl === POPOVER_DRAG_GATE;
      state.popoverDragControl = POPOVER_DRAG_NONE;
      if (wasStepSlider) {
        state.commitUndoCheckpoint();
      }
      state.markFullDirty();
    }

    // 2. Finish continuous knob / BPM drag (strictly single endEdit!)
    this.finishActiveKnobDrag(state);

    // 3. Finish Step Sequencer click / paint / level / select gesture
    if (state.stepDragMode !== STEP_DRAG_NONE) {
      if (state.stepDragMode === STEP_DRAG_PENDING && state.stepDragStartStep >= 0) {
        const absIdx = state.stepDragStartStep;
        const bank = state.selectedBank;
        const ch = state.getCurrentChannel();
        const baseOff = state.channelBaseOffset(bank, ch);
        const nextEn = state.stepDragPaintTarget;
        if (nextEn !== 0 && state.stepLevel[baseOff + absIdx] < 0.10) {
          state.stepLevel[baseOff + absIdx] = ART_NORMAL_LEVEL;
        }
        const count = applyStepEnabled(
          state.stepEnabled, state.stepTie, state.stepRatchet,
          state.stepLevel, state.stepGateOverride,
          baseOff, state.activeLength, absIdx, nextEn, this.modScratch
        );
        this.finalizeModifiedSteps(state, count);
        if (count > 0) {
          state.commitUndoCheckpoint();
        }
      } else if (state.stepDragMode !== STEP_DRAG_SELECT && state.stepDragUndoPushed !== 0) {
        state.commitUndoCheckpoint();
      }
      state.stepDragMode = STEP_DRAG_NONE;
      state.stepDragStartStep = -1;
      state.stepDragUndoPushed = 0;
      state.markFooterDirty();
    }

    if (state.pressedTarget !== HIT_NONE) {
      state.pressedTarget = HIT_NONE;
    }
  }

  public onPointerCancel(state: MorseMiniState): void {
    this.onCaptureLost(state);
  }

  // ===========================================================================
  // MOUSE WHEEL
  // ===========================================================================
  public onWheel(state: MorseMiniState, x: number, y: number, deltaY: number): void {
    if (!isValidPointerCoord(x, y) || !Number.isFinite(deltaY)) return;
    if (state.openOverlay !== OVERLAY_NONE) return;
    const target = this.hitTest(x, y, state);
    const stepSign = deltaY < 0 ? 1.0 : deltaY > 0 ? -1.0 : 0.0;
    if (stepSign === 0.0) return;

    if (target >= HIT_KNOB_BASE && target < HIT_KNOB_BASE + NUM_KNOBS) {
      const kIdx = target - HIT_KNOB_BASE;
      const paramId = knobIndexToVst3Param(kIdx);
      const cur = state.getKnobValue(kIdx);
      let next = cur;
      if (kIdx === PARAM_OUTPUT) {
        // Safe 1.0 dB increments with clean snap to 0.0 dB on zero crossing
        const curDb = outputNormalizedToDb(cur);
        let nextDb = Math.round(curDb + stepSign);
        if ((curDb < 0.0 && nextDb > 0.0) || (curDb > 0.0 && nextDb < 0.0)) {
          nextDb = 0.0;
        }
        next = outputDbToNormalized(nextDb);
      } else {
        next = clamp01(cur + stepSign * 0.05);
      }
      if (Math.abs(next - cur) > 1e-6) {
        state.setKnobNormalizedFromHost(kIdx, next);
        state.markUserModified();
        state.events.pushBeginParam(paramId);
        state.events.pushChangeParam(paramId, next);
        state.events.pushEndParam(paramId);
      }
      return;
    }

    if (target === HIT_BPM && state.hostSyncActive === 0) {
      const nextBpm = clampRange(Math.round(state.internalBpm + stepSign), 30.0, 300.0);
      if (Math.abs(nextBpm - state.internalBpm) > 1e-4) {
        state.internalBpm = nextBpm;
        state.effectiveBpm = nextBpm;
        const norm = (nextBpm - 30.0) / 270.0;
        state.markUserModified();
        state.markControlsDirty();
        state.markEnvelopeChanged();
        state.events.pushBeginParam(VST3_PARAM_BPM);
        state.events.pushChangeParam(VST3_PARAM_BPM, norm);
        state.events.pushEndParam(VST3_PARAM_BPM);
      }
    }
  }
}
