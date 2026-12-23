/**
 * MORSE Native Plugin UI Controller (M2.7.1)
 *
 * Processes pointer down/move/up/cancel/wheel gestures into canonical
 * MorseMiniState mutations AND pushes exact consumable events into
 * state.events (UiEventQueue):
 *  - Pure hover NEVER emits parameter edits.
 *  - Continuous drags emit strict Begin -> Change* -> End sequences.
 *  - Shift-drag (modifiers & 1) provides 4x fine precision with zero jump.
 *  - Double-click (modifiers & 4) resets knobs & BPM to canonical defaults.
 *  - Right/Ctrl-click (modifiers & 8) on step pads cycles Ratchet (1..4).
 *  - Bank A/B click maps strictly to kParamPattern (preserving kParamChain!).
 *  - All step/Tie/Staccato/Mute/Ratchet gestures delegate to canonical
 *    `MorseArticulation.ts` (matching `src/dsp/PatternEngine.ts` 1:1) and
 *    emit `UI_EVENT_STEP_EDIT` for EVERY modified step in the gesture so
 *    multi-step edits arrive atomically at the DSP processor.
 */

import { clamp01, clampRange, pointInCircle, pointInRect } from '../geapanel/Geometry';
import {
  applyStepPadCycle,
  applyStepRatchet,
  applyStepStaccato,
  applyStepTie,
} from '../core/MorseArticulation';
import {
  MAX_TOTAL_STEPS,
  MorseMiniState,
  NUM_CHAIN_MODES,
  NUM_DIVISIONS,
  NUM_FACTORY_PRESETS,
  NUM_SHAPES,
  NUM_STEREO_MODES,
  PARAM_DEPTH,
  PARAM_GATE,
  PARAM_MIX,
  PARAM_SWING,
  STACCATO_THRESHOLD,
  VISIBLE_STEPS,
  VST3_PARAM_BPM,
  VST3_PARAM_BYPASS,
  VST3_PARAM_CHAIN,
  VST3_PARAM_DEPTH,
  VST3_PARAM_DIVISION,
  VST3_PARAM_FACTORY_PRESET,
  VST3_PARAM_GATE,
  VST3_PARAM_MIX,
  VST3_PARAM_PATTERN,
  VST3_PARAM_QUANTIZE,
  VST3_PARAM_SHAPE,
  VST3_PARAM_STEPS,
  VST3_PARAM_STEREO_MODE,
  VST3_PARAM_SWING,
  VST3_PARAM_SYNC,
} from '../core/MorseMiniState';
import {
  BANK_A_H, BANK_A_W, BANK_A_X, BANK_A_Y,
  BANK_B_H, BANK_B_W, BANK_B_X, BANK_B_Y,
  BPM_BOX_H, BPM_BOX_W, BPM_BOX_X, BPM_BOX_Y,
  BYPASS_BTN_H, BYPASS_BTN_W, BYPASS_BTN_X, BYPASS_BTN_Y,
  CHAIN_BTN_H, CHAIN_BTN_W, CHAIN_BTN_X, CHAIN_BTN_Y,
  CH_L_H, CH_L_W, CH_L_X, CH_L_Y,
  CH_R_H, CH_R_W, CH_R_X, CH_R_Y,
  DIV_BOX_H, DIV_BOX_W, DIV_BOX_X, DIV_BOX_Y,
  GRID_STEP_GAP, GRID_STEP_H, GRID_STEP_W, GRID_Y,
  HIT_BANK_A, HIT_BANK_B, HIT_BPM, HIT_BYPASS, HIT_CHAIN,
  HIT_CH_L, HIT_CH_R, HIT_DIVISION, HIT_KNOB_BASE,
  HIT_LEN_DEC, HIT_LEN_INC, HIT_NONE, HIT_PAGE_1, HIT_PAGE_2,
  HIT_PRESET_NEXT, HIT_PRESET_PREV, HIT_QUANTIZE, HIT_SHAPE,
  HIT_STAC_BASE, HIT_STEP_BASE, HIT_STEREO, HIT_SYNC, HIT_TIE_BASE,
  KNOB_HIT_RADIUS, KNOB_Y,
  LEN_DEC_H, LEN_DEC_W, LEN_DEC_X, LEN_DEC_Y,
  LEN_INC_H, LEN_INC_W, LEN_INC_X, LEN_INC_Y,
  PAGE_1_H, PAGE_1_W, PAGE_1_X, PAGE_1_Y,
  PAGE_2_H, PAGE_2_W, PAGE_2_X, PAGE_2_Y,
  PRESET_NEXT_H, PRESET_NEXT_W, PRESET_NEXT_X, PRESET_NEXT_Y,
  PRESET_PREV_H, PRESET_PREV_W, PRESET_PREV_X, PRESET_PREV_Y,
  QUANTIZE_BTN_H, QUANTIZE_BTN_W, QUANTIZE_BTN_X, QUANTIZE_BTN_Y,
  SHAPE_BTN_H, SHAPE_BTN_W, SHAPE_BTN_X, SHAPE_BTN_Y,
  STEREO_BTN_H, STEREO_BTN_W, STEREO_BTN_X, STEREO_BTN_Y,
  SYNC_PILL_H, SYNC_PILL_W, SYNC_PILL_X, SYNC_PILL_Y,
  getKnobCx, getStepX,
} from '../layout/MorseLayout';

const DRAG_BPM_ID = 100;
const MOD_SHIFT = 1;
const MOD_ALT = 2;
const MOD_DOUBLE_CLICK = 4;
const MOD_RIGHT_OR_CTRL = 8;

function knobIndexToVst3Param(knobIdx: number): number {
  if (knobIdx === PARAM_DEPTH) return VST3_PARAM_DEPTH;
  if (knobIdx === PARAM_GATE) return VST3_PARAM_GATE;
  if (knobIdx === PARAM_MIX) return VST3_PARAM_MIX;
  if (knobIdx === PARAM_SWING) return VST3_PARAM_SWING;
  return VST3_PARAM_DEPTH;
}

export class MorseMiniController {
  // Pre-allocated scratch buffer for multi-step articulation mutations (zero alloc)
  private modScratch: Int32Array = new Int32Array(4);

  public hitTest(x: number, y: number, state: MorseMiniState): number {
    // Top bar
    if (pointInRect(x, y, PRESET_PREV_X, PRESET_PREV_Y, PRESET_PREV_W, PRESET_PREV_H)) return HIT_PRESET_PREV;
    if (pointInRect(x, y, PRESET_NEXT_X, PRESET_NEXT_Y, PRESET_NEXT_W, PRESET_NEXT_H)) return HIT_PRESET_NEXT;
    if (pointInRect(x, y, BANK_A_X, BANK_A_Y, BANK_A_W, BANK_A_H)) return HIT_BANK_A;
    if (pointInRect(x, y, BANK_B_X, BANK_B_Y, BANK_B_W, BANK_B_H)) return HIT_BANK_B;
    if (pointInRect(x, y, CHAIN_BTN_X, CHAIN_BTN_Y, CHAIN_BTN_W, CHAIN_BTN_H)) return HIT_CHAIN;
    if (pointInRect(x, y, QUANTIZE_BTN_X, QUANTIZE_BTN_Y, QUANTIZE_BTN_W, QUANTIZE_BTN_H)) return HIT_QUANTIZE;
    if (pointInRect(x, y, BYPASS_BTN_X, BYPASS_BTN_Y, BYPASS_BTN_W, BYPASS_BTN_H)) return HIT_BYPASS;

    // Timing panel
    if (pointInRect(x, y, SYNC_PILL_X, SYNC_PILL_Y, SYNC_PILL_W, SYNC_PILL_H)) return HIT_SYNC;
    if (pointInRect(x, y, BPM_BOX_X, BPM_BOX_Y, BPM_BOX_W, BPM_BOX_H)) return HIT_BPM;
    if (pointInRect(x, y, DIV_BOX_X, DIV_BOX_Y, DIV_BOX_W, DIV_BOX_H)) return HIT_DIVISION;
    if (pointInRect(x, y, LEN_DEC_X, LEN_DEC_Y, LEN_DEC_W, LEN_DEC_H)) return HIT_LEN_DEC;
    if (pointInRect(x, y, LEN_INC_X, LEN_INC_Y, LEN_INC_W, LEN_INC_H)) return HIT_LEN_INC;

    // 4 Rotary Knobs
    for (let i = 0; i < 4; i++) {
      if (pointInCircle(x, y, getKnobCx(i), KNOB_Y, KNOB_HIT_RADIUS)) {
        return HIT_KNOB_BASE + i;
      }
    }

    // Sequencer toolbar
    if (pointInRect(x, y, PAGE_1_X, PAGE_1_Y, PAGE_1_W, PAGE_1_H)) return HIT_PAGE_1;
    if (pointInRect(x, y, PAGE_2_X, PAGE_2_Y, PAGE_2_W, PAGE_2_H)) return HIT_PAGE_2;
    if (state.stereoMode === 3) {
      if (pointInRect(x, y, CH_L_X, CH_L_Y, CH_L_W, CH_L_H)) return HIT_CH_L;
      if (pointInRect(x, y, CH_R_X, CH_R_Y, CH_R_W, CH_R_H)) return HIT_CH_R;
    }
    if (pointInRect(x, y, STEREO_BTN_X, STEREO_BTN_Y, STEREO_BTN_W, STEREO_BTN_H)) return HIT_STEREO;
    if (pointInRect(x, y, SHAPE_BTN_X, SHAPE_BTN_Y, SHAPE_BTN_W, SHAPE_BTN_H)) return HIT_SHAPE;

    // Sequencer grid:
    // Pass 1: Tie connectors (adjacent gaps + cross-page 16->17 + circular wrap len-1->0)
    // Checked before step pads so widened tie connector tabs are always easy to click,
    // stopping strictly above the bottom 22px Staccato strip.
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
        const hitX = sx + GRID_STEP_W - 2;
        const hitW = isInternalGap ? GRID_STEP_GAP + 4 : 12;
        if (pointInRect(x, y, hitX, GRID_Y + 14, hitW, GRID_STEP_H - 38)) {
          return HIT_TIE_BASE + vis;
        }
      }
    }

    // Pass 2: Staccato sub-button and main step pad
    for (let vis = 0; vis < VISIBLE_STEPS; vis++) {
      const absIdx = offset + vis;
      if (absIdx >= activeLen) continue;
      const sx = getStepX(vis);
      // Staccato sub-button at bottom 22px of step pad
      if (pointInRect(x, y, sx + 2, GRID_Y + GRID_STEP_H - 22, GRID_STEP_W - 4, 20)) {
        return HIT_STAC_BASE + vis;
      }
      // Main step pad
      if (pointInRect(x, y, sx, GRID_Y, GRID_STEP_W, GRID_STEP_H)) {
        return HIT_STEP_BASE + vis;
      }
    }

    return HIT_NONE;
  }

  /**
   * Mirrors modified steps from the active channel into R when not Independent stereo,
   * marks sequencer dirty, and enqueues `UI_EVENT_STEP_EDIT` for EVERY modified step
   * so multi-step edits arrive atomically at the DSP processor.
   */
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

    state.markSequencerDirty();
  }

  private toggleTieCanonical(state: MorseMiniState, absIdx: number): void {
    if (absIdx < 0 || absIdx >= state.activeLength) return;
    const bank = state.selectedBank;
    const ch = state.getCurrentChannel();
    const baseOff = state.channelBaseOffset(bank, ch);
    const nextTie = state.getStepTieRaw(bank, ch, absIdx) !== 0 ? 0 : 1;
    const count = applyStepTie(
      state.stepEnabled,
      state.stepTie,
      state.stepRatchet,
      state.stepLevel,
      state.stepGateOverride,
      baseOff,
      state.activeLength,
      absIdx,
      nextTie,
      this.modScratch
    );
    this.finalizeModifiedSteps(state, count);
  }

  private toggleStaccatoCanonical(state: MorseMiniState, absIdx: number): void {
    if (absIdx < 0 || absIdx >= state.activeLength) return;
    const bank = state.selectedBank;
    const ch = state.getCurrentChannel();
    const baseOff = state.channelBaseOffset(bank, ch);
    const curEn = state.getStepEnabledRaw(bank, ch, absIdx);
    const curGate = state.getStepGateOverrideRaw(bank, ch, absIdx);
    const isStac = curEn !== 0 && curGate >= 0.0 && curGate <= STACCATO_THRESHOLD;
    const nextStac = isStac ? 0 : 1;
    const count = applyStepStaccato(
      state.stepEnabled,
      state.stepTie,
      state.stepRatchet,
      state.stepLevel,
      state.stepGateOverride,
      baseOff,
      state.activeLength,
      absIdx,
      nextStac,
      this.modScratch
    );
    this.finalizeModifiedSteps(state, count);
  }

  private cycleRatchetCanonical(state: MorseMiniState, absIdx: number): void {
    if (absIdx < 0 || absIdx >= state.activeLength) return;
    const bank = state.selectedBank;
    const ch = state.getCurrentChannel();
    const baseOff = state.channelBaseOffset(bank, ch);
    const curRat = state.getStepRatchetRaw(bank, ch, absIdx);
    const nextRat = (curRat % 4) + 1;
    // Ensure step is enabled when cycling ratchet > 1 so effect is audible immediately
    if (nextRat > 1 && state.stepEnabled[baseOff + absIdx] === 0) {
      state.stepEnabled[baseOff + absIdx] = 1;
    }
    const count = applyStepRatchet(
      state.stepEnabled,
      state.stepTie,
      state.stepRatchet,
      state.stepLevel,
      state.stepGateOverride,
      baseOff,
      state.activeLength,
      absIdx,
      nextRat,
      this.modScratch
    );
    this.finalizeModifiedSteps(state, count);
  }

  public onPointerDown(state: MorseMiniState, x: number, y: number, modifiers: number = 0): void {
    const target = this.hitTest(x, y, state);
    state.pressedTarget = target;
    state.hoverTarget = target;

    if (target === HIT_NONE) return;

    // 1. Factory preset < / >
    if (target === HIT_PRESET_PREV || target === HIT_PRESET_NEXT) {
      const delta = target === HIT_PRESET_NEXT ? 1 : -1;
      const next = (state.presetIndex + delta + NUM_FACTORY_PRESETS) % NUM_FACTORY_PRESETS;
      state.presetIndex = next;
      state.markHeaderDirty();
      const norm = next / (NUM_FACTORY_PRESETS - 1);
      state.events.pushSelectPreset(next, norm);
      return;
    }

    // 2. Bank A / B (strictly kParamPattern — NEVER mutates kParamChain!)
    if (target === HIT_BANK_A || target === HIT_BANK_B) {
      const nextBank = target === HIT_BANK_B ? 1 : 0;
      state.selectedBank = nextBank;
      state.markHeaderDirty();
      state.markSequencerDirty();
      state.events.pushSelectBank(nextBank);
      return;
    }

    // 3. Chain mode selector (A / B / AB / AABB / AAAB / ABBA)
    if (target === HIT_CHAIN) {
      const nextChain = (state.chainMode + 1) % NUM_CHAIN_MODES;
      state.chainMode = nextChain;
      state.markHeaderDirty();
      state.events.pushInstantParam(VST3_PARAM_CHAIN, nextChain / (NUM_CHAIN_MODES - 1));
      return;
    }

    // 4. Quantize toggle
    if (target === HIT_QUANTIZE) {
      state.quantize = state.quantize !== 0 ? 0 : 1;
      state.markHeaderDirty();
      state.events.pushInstantParam(VST3_PARAM_QUANTIZE, state.quantize !== 0 ? 1.0 : 0.0);
      return;
    }

    // 5. Bypass toggle
    if (target === HIT_BYPASS) {
      state.bypass = state.bypass !== 0 ? 0 : 1;
      state.markHeaderDirty();
      state.events.pushInstantParam(VST3_PARAM_BYPASS, state.bypass !== 0 ? 1.0 : 0.0);
      return;
    }

    // 6. Sync toggle
    if (target === HIT_SYNC) {
      state.syncEnabled = state.syncEnabled !== 0 ? 0 : 1;
      if (state.syncEnabled === 0) {
        state.hostSyncActive = 0;
        state.effectiveBpm = state.internalBpm;
      }
      state.markTimingDirty();
      state.events.pushInstantParam(VST3_PARAM_SYNC, state.syncEnabled !== 0 ? 1.0 : 0.0);
      return;
    }

    // 7. BPM vertical drag (or double-click reset to 120.0 BPM)
    if (target === HIT_BPM) {
      if ((modifiers & MOD_DOUBLE_CLICK) !== 0) {
        const defBpm = 120.0;
        state.internalBpm = defBpm;
        if (state.hostSyncActive === 0) state.effectiveBpm = defBpm;
        state.markTimingDirty();
        state.events.pushInstantParam(VST3_PARAM_BPM, (defBpm - 30.0) / 270.0);
        return;
      }
      const startNorm = clamp01((state.internalBpm - 30.0) / 270.0);
      state.activeDragKnob = DRAG_BPM_ID;
      state.dragStartY = y;
      state.dragLastY = y;
      state.dragStartValue = startNorm;
      state.dragCurrentValue = startNorm;
      state.dragFineActive = (modifiers & MOD_SHIFT) !== 0 ? 1 : 0;
      state.events.pushBeginParam(VST3_PARAM_BPM);
      state.markTimingDirty();
      return;
    }

    // 8. Division cycle (all 14 canonical divisions!)
    if (target === HIT_DIVISION) {
      const step = (modifiers & MOD_SHIFT) !== 0 ? -1 : 1;
      const nextDiv = (state.divisionIndex + step + NUM_DIVISIONS) % NUM_DIVISIONS;
      state.divisionIndex = nextDiv;
      state.markTimingDirty();
      state.events.pushInstantParam(VST3_PARAM_DIVISION, nextDiv / (NUM_DIVISIONS - 1));
      return;
    }

    // 9. Steps length - / + (1..32)
    if (target === HIT_LEN_DEC || target === HIT_LEN_INC) {
      const delta = target === HIT_LEN_INC ? 1 : -1;
      const nextLen = clampRange(state.activeLength + delta, 1, MAX_TOTAL_STEPS);
      if (nextLen !== state.activeLength) {
        state.activeLength = nextLen;
        if (nextLen <= VISIBLE_STEPS && state.gridPage !== 0) {
          state.gridPage = 0;
        }
        state.markTimingDirty();
        state.markSequencerDirty();
        state.events.pushInstantParam(VST3_PARAM_STEPS, (nextLen - 1) / (MAX_TOTAL_STEPS - 1));
      }
      return;
    }

    // 10. Continuous Rotary Knobs (double-click resets to canonical default; drag emits Begin->Change*->End)
    if (target >= HIT_KNOB_BASE && target < HIT_KNOB_BASE + 4) {
      const kIdx = target - HIT_KNOB_BASE;
      const paramId = knobIndexToVst3Param(kIdx);
      if ((modifiers & MOD_DOUBLE_CLICK) !== 0) {
        const defVal = state.getKnobDefaultValue(kIdx);
        state.setKnobNormalizedFromHost(kIdx, defVal);
        state.events.pushInstantParam(paramId, defVal);
        return;
      }
      const startVal = state.getKnobValue(kIdx);
      state.activeDragKnob = kIdx;
      state.dragStartY = y;
      state.dragLastY = y;
      state.dragStartValue = startVal;
      state.dragCurrentValue = startVal;
      state.dragFineActive = (modifiers & MOD_SHIFT) !== 0 ? 1 : 0;
      state.events.pushBeginParam(paramId);
      state.markKnobsDirty();
      return;
    }

    // 11. Editor-only Grid Page 1-16 / 17-32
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

    // 12. Independent L/R editing channel selector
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

    // 13. Stereo mode cycle
    if (target === HIT_STEREO) {
      const nextStereo = (state.stereoMode + 1) % NUM_STEREO_MODES;
      state.stereoMode = nextStereo;
      if (nextStereo !== 3) state.editingChannel = 0;
      state.markSequencerDirty();
      state.events.pushInstantParam(VST3_PARAM_STEREO_MODE, nextStereo / (NUM_STEREO_MODES - 1));
      return;
    }

    // 14. Envelope shape cycle
    if (target === HIT_SHAPE) {
      const nextShape = (state.shapeId + 1) % NUM_SHAPES;
      state.shapeId = nextShape;
      state.markSequencerDirty();
      state.events.pushInstantParam(VST3_PARAM_SHAPE, nextShape / (NUM_SHAPES - 1));
      return;
    }

    // 15. Tie toggle connector (including 16->17 cross-page and circular wrap len-1->0)
    if (target >= HIT_TIE_BASE && target < HIT_TIE_BASE + VISIBLE_STEPS) {
      const absIdx = state.getVisibleStepOffset() + (target - HIT_TIE_BASE);
      this.toggleTieCanonical(state, absIdx);
      return;
    }

    // 16. Staccato sub-button toggle
    if (target >= HIT_STAC_BASE && target < HIT_STAC_BASE + VISIBLE_STEPS) {
      const absIdx = state.getVisibleStepOffset() + (target - HIT_STAC_BASE);
      this.toggleStaccatoCanonical(state, absIdx);
      return;
    }

    // 17. Main step pad:
    //     Right/Ctrl-click = cycle Ratchet (1..4)
    //     Shift-click      = Tie
    //     Alt-click        = Staccato
    //     Normal click     = cycle OFF -> ON -> ACCENT -> OFF (cleaning incoming/outgoing ties on OFF)
    if (target >= HIT_STEP_BASE && target < HIT_STEP_BASE + VISIBLE_STEPS) {
      const absIdx = state.getVisibleStepOffset() + (target - HIT_STEP_BASE);
      if (absIdx < state.activeLength) {
        if ((modifiers & MOD_RIGHT_OR_CTRL) !== 0) {
          this.cycleRatchetCanonical(state, absIdx);
        } else if ((modifiers & MOD_SHIFT) !== 0) {
          this.toggleTieCanonical(state, absIdx);
        } else if ((modifiers & MOD_ALT) !== 0) {
          this.toggleStaccatoCanonical(state, absIdx);
        } else {
          const bank = state.selectedBank;
          const ch = state.getCurrentChannel();
          const baseOff = state.channelBaseOffset(bank, ch);
          const count = applyStepPadCycle(
            state.stepEnabled,
            state.stepTie,
            state.stepRatchet,
            state.stepLevel,
            state.stepGateOverride,
            baseOff,
            state.activeLength,
            absIdx,
            this.modScratch
          );
          this.finalizeModifiedSteps(state, count);
        }
      }
    }
  }

  public onPointerMove(state: MorseMiniState, x: number, y: number, modifiers: number = 0): void {
    // Active continuous drag (incremental delta supports Shift fine-drag without jumps!)
    if (state.activeDragKnob >= 0) {
      const isFine = (modifiers & MOD_SHIFT) !== 0;
      state.dragFineActive = isFine ? 1 : 0;
      const dyStep = state.dragLastY - y;
      state.dragLastY = y;
      const baseSensitivity = state.activeDragKnob === DRAG_BPM_ID ? 220.0 : 160.0;
      const sensitivity = isFine ? baseSensitivity * 4.0 : baseSensitivity;
      const nextNorm = clamp01(state.dragCurrentValue + dyStep / sensitivity);
      state.dragCurrentValue = nextNorm;

      if (state.activeDragKnob === DRAG_BPM_ID) {
        const nextBpm = Math.round((30.0 + nextNorm * 270.0) * 10.0) / 10.0;
        if (Math.abs(state.internalBpm - nextBpm) > 1e-4) {
          state.internalBpm = nextBpm;
          if (state.hostSyncActive === 0) state.effectiveBpm = nextBpm;
          state.markTimingDirty();
          state.events.pushChangeParam(VST3_PARAM_BPM, (nextBpm - 30.0) / 270.0);
        }
      } else {
        const kIdx = state.activeDragKnob;
        const prevVal = state.getKnobValue(kIdx);
        if (Math.abs(prevVal - nextNorm) > 1e-5) {
          state.setKnobNormalizedFromHost(kIdx, nextNorm);
          state.events.pushChangeParam(knobIndexToVst3Param(kIdx), nextNorm);
        } else {
          state.markKnobsDirty();
        }
      }
      return;
    }

    // Pure hover ONLY updates local hover highlight (ZERO outgoing UI events!)
    const hit = this.hitTest(x, y, state);
    if (hit !== state.hoverTarget) {
      state.hoverTarget = hit;
      if (hit >= HIT_KNOB_BASE && hit < HIT_KNOB_BASE + 4) {
        state.markKnobsDirty();
      } else if (hit >= HIT_STEP_BASE) {
        state.markSequencerDirty();
      } else {
        state.markHeaderDirty();
        state.markTimingDirty();
      }
    }
  }

  public onPointerUp(state: MorseMiniState): void {
    if (state.activeDragKnob >= 0) {
      const finished = state.activeDragKnob;
      state.activeDragKnob = -1;
      state.dragFineActive = 0;
      if (finished === DRAG_BPM_ID) {
        state.events.pushEndParam(VST3_PARAM_BPM);
        state.markTimingDirty();
      } else {
        state.events.pushEndParam(knobIndexToVst3Param(finished));
        state.markKnobsDirty();
      }
    }
    if (state.pressedTarget !== HIT_NONE) {
      state.pressedTarget = HIT_NONE;
    }
  }

  public onPointerCancel(state: MorseMiniState): void {
    this.onPointerUp(state);
    if (state.hoverTarget !== HIT_NONE) {
      state.hoverTarget = HIT_NONE;
      state.markFullDirty();
    }
  }

  public onWheel(state: MorseMiniState, x: number, y: number, deltaY: number): void {
    const target = this.hitTest(x, y, state);
    const stepSign = deltaY < 0 ? 1.0 : deltaY > 0 ? -1.0 : 0.0;
    if (stepSign === 0.0) return;

    if (target >= HIT_KNOB_BASE && target < HIT_KNOB_BASE + 4) {
      const kIdx = target - HIT_KNOB_BASE;
      const paramId = knobIndexToVst3Param(kIdx);
      const cur = state.getKnobValue(kIdx);
      const next = clamp01(cur + stepSign * 0.05);
      if (Math.abs(next - cur) > 1e-6) {
        state.setKnobNormalizedFromHost(kIdx, next);
        state.events.pushBeginParam(paramId);
        state.events.pushChangeParam(paramId, next);
        state.events.pushEndParam(paramId);
      }
      return;
    }

    if (target === HIT_BPM) {
      const nextBpm = clampRange(Math.round(state.internalBpm + stepSign), 30.0, 300.0);
      if (Math.abs(nextBpm - state.internalBpm) > 1e-4) {
        state.internalBpm = nextBpm;
        if (state.hostSyncActive === 0) state.effectiveBpm = nextBpm;
        const norm = (nextBpm - 30.0) / 270.0;
        state.markTimingDirty();
        state.events.pushBeginParam(VST3_PARAM_BPM);
        state.events.pushChangeParam(VST3_PARAM_BPM, norm);
        state.events.pushEndParam(VST3_PARAM_BPM);
      }
    }
  }
}
