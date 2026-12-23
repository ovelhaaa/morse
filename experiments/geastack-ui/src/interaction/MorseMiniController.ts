/**
 * MORSE M3.0 — Canonical Native Plugin UI Controller (GeaStack-strict)
 *
 * Processes pointer down/move/up/cancel/wheel gestures into canonical
 * `MorseMiniState` mutations and emits exact consumable `UiEventQueue` events:
 *  - Pure hover NEVER emits parameter edits.
 *  - All 7 rotary knobs (Depth, Gate, Mix, Swing, Attack, Release, Output) emit
 *    strict `Begin -> Change* -> End` sequences with 4x Shift fine precision
 *    and double-click canonical default reset.
 *  - Step Sequencer supports:
 *      * Click toggle (OFF <-> ON, cleaning ties on mute)
 *      * Horizontal drag painting (single initial intent, zero re-toggle flicker)
 *      * Vertical drag level editing (non-conflicting directional lock)
 *      * Click Tie bridge (adjacent, beat-group gap, 16->17, circular wrap)
 *      * Alt+Click or bottom strip Staccato toggle
 *      * Shift+Click Accent toggle (0.85 <-> 1.00)
 *      * Right-Click Contextual Step Editor popover (Enabled/Level/Gate/Tie/Ratchet/Staccato)
 *      * Pattern Tools popover (Clear/Fill/Invert/Shift/Reverse/Copy/Swap/Random/Euclid)
 *      * Local 32-step Undo/Redo (1 gesture = 1 history checkpoint, strictly non-RT)
 */

import { clamp01, clampRange, pointInCircle, pointInRect } from '../geapanel/Geometry';
import {
  POINTER_MOD_ALT,
  POINTER_MOD_DOUBLE_CLICK,
  POINTER_MOD_RIGHT_OR_CTRL,
  POINTER_MOD_SHIFT,
  computeDragDeltaNorm,
  hasModifier,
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
  NUM_PATTERN_TOOLS,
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
  copyBankChannel,
  patternClear,
  patternEuclidean,
  patternFill,
  patternInvert,
  patternRandomize,
  patternReverse,
  patternShift,
  swapBankChannels,
} from '../core/MorsePatternTools';
import {
  MAX_TOTAL_STEPS,
  MorseMiniState,
  NUM_CHAIN_MODES,
  NUM_DIVISIONS,
  NUM_FACTORY_PRESETS,
  NUM_SHAPES,
  NUM_STEREO_MODES,
  OVERLAY_ABOUT,
  OVERLAY_NONE,
  OVERLAY_PATTERN_TOOLS,
  OVERLAY_PRESETS,
  OVERLAY_STEP_EDITOR,
  PARAM_ATTACK,
  PARAM_DEPTH,
  PARAM_GATE,
  PARAM_MIX,
  PARAM_OUTPUT,
  PARAM_RELEASE,
  PARAM_SWING,
  POPOVER_DRAG_GATE,
  POPOVER_DRAG_LEVEL,
  POPOVER_DRAG_NONE,
  STACCATO_THRESHOLD,
  STEP_DRAG_LEVEL,
  STEP_DRAG_NONE,
  STEP_DRAG_PAINT,
  STEP_DRAG_PENDING,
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
  GRID_STEP_H, GRID_STEP_W, GRID_Y,
  HIT_ABOUT, HIT_ABOUT_CLOSE, HIT_BANK_A, HIT_BANK_B, HIT_BPM, HIT_BYPASS,
  HIT_CHAIN_BASE, HIT_CH_L, HIT_CH_R, HIT_DIVISION, HIT_DIV_NEXT, HIT_DIV_PREV,
  HIT_KNOB_BASE, HIT_LEN_DEC, HIT_LEN_INC, HIT_NONE, HIT_OFFSET_DEC, HIT_OFFSET_INC,
  HIT_PAGE_1, HIT_PAGE_2, HIT_POPOVER_BODY, HIT_POPOVER_CLOSE, HIT_POPOVER_ENABLED,
  HIT_POPOVER_GATE, HIT_POPOVER_GATE_AUTO, HIT_POPOVER_LEVEL, HIT_POPOVER_RATCHET_BASE,
  HIT_POPOVER_STAC, HIT_POPOVER_TIE, HIT_PRESET_ITEM_BASE, HIT_PRESET_MENU,
  HIT_PRESET_NEXT, HIT_PRESET_PREV, HIT_PRESET_REVERT, HIT_QUANTIZE, HIT_REDO,
  HIT_SHAPE_BASE, HIT_STAC_BASE, HIT_STEP_BASE, HIT_STEREO_BASE, HIT_SYNC,
  HIT_TAP, HIT_TIE_BASE, HIT_TOOLS_BTN, HIT_TOOL_ITEM_BASE, HIT_UNDO,
  LEN_DEC_H, LEN_DEC_W, LEN_DEC_X, LEN_DEC_Y,
  LEN_INC_H, LEN_INC_W, LEN_INC_X, LEN_INC_Y,
  NUM_KNOBS,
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
  SHAPE_SEG_H, SHAPE_SEG_ITEM_W, SHAPE_SEG_X, SHAPE_SEG_Y,
  STEP_POPOVER_H, STEP_POPOVER_W,
  STEP_STAC_STRIP_H, STEP_STAC_STRIP_Y_OFFSET,
  STEREO_SEG_H, STEREO_SEG_ITEM_W, STEREO_SEG_X, STEREO_SEG_Y,
  SYNC_BTN_H, SYNC_BTN_W, SYNC_BTN_X, SYNC_BTN_Y,
  TAP_BTN_H, TAP_BTN_W, TAP_BTN_X, TAP_BTN_Y,
  TOOLS_BTN_H, TOOLS_BTN_W, TOOLS_BTN_X, TOOLS_BTN_Y,
  TOOLS_MENU_H, TOOLS_MENU_W, TOOLS_MENU_X, TOOLS_MENU_Y,
  UNDO_BTN_H, UNDO_BTN_W, UNDO_BTN_X, UNDO_BTN_Y,
  getKnobCx, getKnobCy, getKnobHitRadius, getStepPopoverX, getStepPopoverY,
  getStepX, getTieGapWidth,
} from '../layout/MorseLayout';

const DRAG_BPM_ID = 100;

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

export class MorseMiniController {
  // Pre-allocated scratch buffer for multi-step articulation mutations (zero alloc)
  private modScratch: Int32Array = new Int32Array(8);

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
      // Close button top-right
      if (pointInRect(x, y, px + STEP_POPOVER_W - 26, py + 6, 20, 20)) {
        return HIT_POPOVER_CLOSE;
      }
      // Row 1 toggles (y = py + 34, h = 24): ENABLED | STACCATO | TIE
      if (pointInRect(x, y, px + 10, py + 34, 72, 24)) return HIT_POPOVER_ENABLED;
      if (pointInRect(x, y, px + 88, py + 34, 76, 24)) return HIT_POPOVER_STAC;
      if (pointInRect(x, y, px + 170, py + 34, 72, 24)) return HIT_POPOVER_TIE;

      // Row 2: LEVEL slider (y = py + 76, h = 22)
      if (pointInRect(x, y, px + 10, py + 74, STEP_POPOVER_W - 20, 24)) {
        return HIT_POPOVER_LEVEL;
      }

      // Row 3: GATE slider + AUTO button (y = py + 114, h = 22)
      if (pointInRect(x, y, px + STEP_POPOVER_W - 56, py + 112, 46, 22)) {
        return HIT_POPOVER_GATE_AUTO;
      }
      if (pointInRect(x, y, px + 10, py + 112, STEP_POPOVER_W - 72, 22)) {
        return HIT_POPOVER_GATE;
      }

      // Row 4: RATCHET 1x..4x (y = py + 152, h = 24)
      const rTrackX = px + 74;
      const rItemW = 42;
      for (let r = 0; r < 4; r++) {
        if (pointInRect(x, y, rTrackX + r * rItemW, py + 152, rItemW, 24)) {
          return HIT_POPOVER_RATCHET_BASE + r;
        }
      }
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

    return HIT_NONE;
  }

  public hitTest(x: number, y: number, state: MorseMiniState): number {
    if (state.openOverlay !== OVERLAY_NONE) {
      return this.hitTestOverlay(x, y, state);
    }

    // Region A — Header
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

    // Region B — 7 Rotary Knobs (Amplitude, Envelope, Groove)
    for (let i = 0; i < NUM_KNOBS; i++) {
      if (pointInCircle(x, y, getKnobCx(i), getKnobCy(i), getKnobHitRadius(i))) {
        return HIT_KNOB_BASE + i;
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

    // Region D — Sequencer Toolbar
    if (pointInRect(x, y, PAGE_1_X, PAGE_1_Y, PAGE_1_W, PAGE_1_H)) return HIT_PAGE_1;
    if (pointInRect(x, y, PAGE_2_X, PAGE_2_Y, PAGE_2_W, PAGE_2_H)) return HIT_PAGE_2;
    if (state.stereoMode === 3) {
      if (pointInRect(x, y, CH_L_X, CH_L_Y, CH_L_W, CH_L_H)) return HIT_CH_L;
      if (pointInRect(x, y, CH_R_X, CH_R_Y, CH_R_W, CH_R_H)) return HIT_CH_R;
    }
    if (pointInRect(x, y, TOOLS_BTN_X, TOOLS_BTN_Y, TOOLS_BTN_W, TOOLS_BTN_H)) return HIT_TOOLS_BTN;

    // Region D — Step Sequencer Grid
    // Pass 1: Tie connectors (adjacent gaps, beat-group gaps, cross-page 16->17, circular wrap)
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

    // Pass 2: Staccato strip and main step pad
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

    // Region E — Footer (Chain segmented bar + Quantize toggle)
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
    const targetCh = isIndep ? state.editingChannel : 2; // 2 = both L+R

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
    if (state.stepDragPaintedMask[absIdx] !== 0) return; // Never flip twice in one stroke!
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
  // POINTER DOWN
  // ===========================================================================
  public onPointerDown(state: MorseMiniState, x: number, y: number, modifiers: number = 0): void {
    const target = this.hitTest(x, y, state);
    state.pressedTarget = target;
    state.hoverTarget = target;

    // Handle active overlays first
    if (state.openOverlay !== OVERLAY_NONE) {
      if (target === HIT_NONE || target === HIT_POPOVER_CLOSE || target === HIT_ABOUT_CLOSE) {
        state.openOverlay = OVERLAY_NONE;
        state.popoverStepIndex = -1;
        state.popoverDragControl = POPOVER_DRAG_NONE;
        state.markFullDirty();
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

    // 5. About / Settings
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

    // 8. BPM vertical drag or double-click reset (disabled when host-locked)
    if (target === HIT_BPM) {
      if (state.hostSyncActive !== 0) return;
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
      state.events.pushBeginParam(VST3_PARAM_BPM);
      state.markControlsDirty();
      state.markFooterDirty();
      return;
    }

    // 9. Bidirectional Division selector (< / box / >) across all 14 canonical divisions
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

    // 10. All 7 Continuous Rotary Knobs (Depth, Gate, Mix, Swing, Attack, Release, Output)
    if (target >= HIT_KNOB_BASE && target < HIT_KNOB_BASE + NUM_KNOBS) {
      const kIdx = target - HIT_KNOB_BASE;
      const paramId = knobIndexToVst3Param(kIdx);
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
      state.events.pushBeginParam(paramId);
      state.markControlsDirty();
      state.markFooterDirty();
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
        state.activeLength = nextLen;
        if (nextLen <= VISIBLE_STEPS && state.gridPage !== 0) {
          state.gridPage = 0;
        }
        state.markUserModified();
        state.markControlsDirty();
        state.markEnvelopeChanged();
        state.markSequencerDirty();
        state.events.pushInstantParam(VST3_PARAM_STEPS, (nextLen - 1) / (MAX_TOTAL_STEPS - 1));
      }
      return;
    }

    // 13. Stereo Offset - / + (0..31, active in Offset mode)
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

    // 15. Sequencer toolbar: Page 1-16 / 17-32, Independent L/R, Pattern Tools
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
    if (target === HIT_TOOLS_BTN) {
      state.openOverlay = OVERLAY_PATTERN_TOOLS;
      state.markFullDirty();
      return;
    }

    // 16. Footer: Chain mode segmented bar & Quantize toggle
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

      if (hasModifier(modifiers, POINTER_MOD_RIGHT_OR_CTRL)) {
        state.openOverlay = OVERLAY_STEP_EDITOR;
        state.popoverStepIndex = absIdx;
        state.popoverDragControl = POPOVER_DRAG_NONE;
        state.markFullDirty();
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

      // Begin disambiguated step gesture (click toggle vs horizontal paint vs vertical level drag)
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
    // 1. Active popover slider drag (Level or Gate Override)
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

    // 2. Active continuous knob or BPM drag
    if (state.activeDragKnob >= 0) {
      const isFine = hasModifier(modifiers, POINTER_MOD_SHIFT);
      state.dragFineActive = isFine ? 1 : 0;
      const dyStep = state.dragLastY - y;
      state.dragLastY = y;
      const baseSensitivity = state.activeDragKnob === DRAG_BPM_ID ? 220.0 : 160.0;
      const nextNorm = clamp01(state.dragCurrentValue + computeDragDeltaNorm(dyStep, baseSensitivity, isFine));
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

    // 3. Active Step Sequencer gesture (Pending -> Paint or Level Drag)
    if (state.stepDragMode !== STEP_DRAG_NONE && state.stepDragStartStep >= 0) {
      const dx = Math.abs(x - state.stepDragStartX);
      const dy = Math.abs(y - state.stepDragStartY);
      const hoveredStep = this.findVisibleStepAtX(x, state);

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
      } else if (hit >= HIT_STEP_BASE) {
        state.markSequencerDirty();
        state.markFooterDirty();
      } else {
        state.markHeaderDirty();
        state.markControlsDirty();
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
      state.popoverDragControl = POPOVER_DRAG_NONE;
      state.commitUndoCheckpoint();
      state.markFullDirty();
    }

    // 2. Finish continuous knob / BPM drag
    if (state.activeDragKnob >= 0) {
      const finished = state.activeDragKnob;
      state.activeDragKnob = -1;
      state.dragFineActive = 0;
      if (finished === DRAG_BPM_ID) {
        state.events.pushEndParam(VST3_PARAM_BPM);
      } else {
        state.events.pushEndParam(knobIndexToVst3Param(finished));
      }
      state.markControlsDirty();
      state.markFooterDirty();
    }

    // 3. Finish Step Sequencer click / paint / level drag (1 gesture = 1 Undo checkpoint!)
    if (state.stepDragMode !== STEP_DRAG_NONE) {
      if (state.stepDragMode === STEP_DRAG_PENDING && state.stepDragStartStep >= 0) {
        // Pure click: toggle OFF <-> ON cleanly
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
      } else if (state.stepDragUndoPushed !== 0) {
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
    // Cancel pending click without toggling if pointer left/cancelled
    if (state.stepDragMode === STEP_DRAG_PENDING) {
      state.stepDragMode = STEP_DRAG_NONE;
      state.stepDragStartStep = -1;
      state.stepDragUndoPushed = 0;
    }
    this.onPointerUp(state);
    if (state.hoverTarget !== HIT_NONE) {
      state.hoverTarget = HIT_NONE;
      state.markFullDirty();
    }
  }

  // ===========================================================================
  // MOUSE WHEEL
  // ===========================================================================
  public onWheel(state: MorseMiniState, x: number, y: number, deltaY: number): void {
    if (state.openOverlay !== OVERLAY_NONE) return;
    const target = this.hitTest(x, y, state);
    const stepSign = deltaY < 0 ? 1.0 : deltaY > 0 ? -1.0 : 0.0;
    if (stepSign === 0.0) return;

    if (target >= HIT_KNOB_BASE && target < HIT_KNOB_BASE + NUM_KNOBS) {
      const kIdx = target - HIT_KNOB_BASE;
      const paramId = knobIndexToVst3Param(kIdx);
      const cur = state.getKnobValue(kIdx);
      const next = clamp01(cur + stepSign * 0.05);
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
