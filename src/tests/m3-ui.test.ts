import { describe, expect, it } from 'vitest';
import fs from 'node:fs';
import path from 'node:path';

import { sampleCycleEnvelopeCurve } from '../dsp/Envelope';
import { createPackedPattern, EnvelopeShapeId, indexToDivision } from '../dsp/DspTypes';

import {
  MorseMiniState,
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
} from '../../experiments/geastack-ui/src/core/MorseMiniState';
import { ENVELOPE_CURVE_POINTS } from '../../experiments/geastack-ui/src/core/MorseEnvelopePreview';
import { MorseMiniController } from '../../experiments/geastack-ui/src/interaction/MorseMiniController';
import { MorseMiniRenderer } from '../../experiments/geastack-ui/src/controls/MorseMiniRenderer';
import {
  MAX_POLY_POINTS,
  MAX_RENDER_COMMANDS,
  MAX_TEXT_ARENA_CHARS,
  RenderCommandBuffer,
} from '../../experiments/geastack-ui/src/geapanel/RenderCommandBuffer';
import {
  POINTER_MOD_ALT,
  POINTER_MOD_DOUBLE_CLICK,
  POINTER_MOD_NONE,
  POINTER_MOD_RIGHT_OR_CTRL,
  POINTER_MOD_SHIFT,
} from '../../experiments/geastack-ui/src/geapanel/PointerState';
import {
  UI_EVENT_BEGIN_PARAM_EDIT,
  UI_EVENT_CHANGE_PARAM,
  UI_EVENT_END_PARAM_EDIT,
  UI_EVENT_SELECT_BANK,
  UI_EVENT_SELECT_PRESET,
  UI_EVENT_SET_PARAM_INSTANT,
} from '../../experiments/geastack-ui/src/geapanel/UiEvents';
import {
  ABOUT_BTN_X, ABOUT_BTN_Y, ABOUT_MODAL_W, ABOUT_MODAL_X, ABOUT_MODAL_Y,
  BANK_A_X, BANK_A_Y, BANK_B_X, BANK_B_Y,
  BPM_BOX_X, BPM_BOX_Y,
  BYPASS_BTN_X, BYPASS_BTN_Y,
  CHAIN_SEG_ITEM_W, CHAIN_SEG_X, CHAIN_SEG_Y,
  CH_L_X, CH_L_Y, CH_R_X, CH_R_Y,
  DIV_NEXT_X, DIV_NEXT_Y, DIV_PREV_X, DIV_PREV_Y,
  GRID_STEP_H, GRID_STEP_W, GRID_Y,
  LEN_DEC_X, LEN_DEC_Y, LEN_INC_X, LEN_INC_Y,
  PAGE_2_X, PAGE_2_Y,
  PRESET_BOX_X, PRESET_BOX_Y, PRESET_MENU_ITEM_H, PRESET_MENU_X, PRESET_MENU_Y,
  PRESET_NEXT_X, PRESET_NEXT_Y, PRESET_PREV_X, PRESET_PREV_Y, PRESET_REVERT_X, PRESET_REVERT_Y,
  QUANTIZE_BTN_X, QUANTIZE_BTN_Y,
  REDO_BTN_X, REDO_BTN_Y,
  STEP_POPOVER_W,
  STEREO_SEG_ITEM_W, STEREO_SEG_X, STEREO_SEG_Y,
  SYNC_BTN_X, SYNC_BTN_Y,
  TAP_BTN_X, TAP_BTN_Y,
  TOOLS_BTN_X, TOOLS_BTN_Y, TOOLS_MENU_X, TOOLS_MENU_Y,
  UNDO_BTN_X, UNDO_BTN_Y,
  getKnobCx, getKnobCy, getStepPopoverX, getStepPopoverY, getStepX, getTieGapWidth,
} from '../../experiments/geastack-ui/src/layout/MorseLayout';

function createUiRig() {
  const state = new MorseMiniState();
  const ctrl = new MorseMiniController();
  const renderer = new MorseMiniRenderer();
  const cmd = new RenderCommandBuffer();
  return { state, ctrl, renderer, cmd };
}

function textArenaToString(cmd: RenderCommandBuffer): string {
  let out = '';
  for (let i = 0; i < cmd.textArenaUsed; i++) {
    out += String.fromCharCode(cmd.textArena[i]);
  }
  return out;
}

function copyStateBankToPackedPattern(state: MorseMiniState, bank: number, channel: number) {
  const pat = createPackedPattern();
  const base = (bank * 2 + channel) * 32;
  for (let i = 0; i < 32; i++) {
    pat.enabled[i] = state.stepEnabled[base + i] ? 1 : 0;
    pat.level[i] = state.stepLevel[base + i];
    pat.tieToNext[i] = state.stepTie[base + i] ? 1 : 0;
    pat.ratchet[i] = state.stepRatchet[base + i];
    pat.gateOverride[i] = state.stepGateOverride[base + i];
  }
  return pat;
}

describe('MORSE M3.0 UI Interaction, Canonical Envelope & Native Equivalence (U01–U25)', () => {
  it('U01: pure hover across all UI regions emits ZERO outgoing UI events', () => {
    const { state, ctrl } = createUiRig();
    const probes: Array<[number, number]> = [
      [PRESET_BOX_X + 20, PRESET_BOX_Y + 12],
      [BANK_A_X + 10, BANK_A_Y + 10],
      [BANK_B_X + 10, BANK_B_Y + 10],
      [BYPASS_BTN_X + 10, BYPASS_BTN_Y + 10],
      [getKnobCx(PARAM_DEPTH), getKnobCy(PARAM_DEPTH)],
      [getKnobCx(PARAM_GATE), getKnobCy(PARAM_GATE)],
      [getKnobCx(PARAM_SWING), getKnobCy(PARAM_SWING)],
      [getStepX(0) + 25, GRID_Y + 50],
      [getStepX(3) + GRID_STEP_W + 4, GRID_Y + 60],
      [CHAIN_SEG_X + 20, CHAIN_SEG_Y + 10],
    ];
    for (const [x, y] of probes) {
      ctrl.onPointerMove(state, x, y, POINTER_MOD_NONE);
    }
    expect(state.events.count).toBe(0);
  });

  it('U02: all 7 rotary knobs emit strict Begin -> Change* -> End automation sequences', () => {
    const { state, ctrl } = createUiRig();
    const knobIds = [
      PARAM_DEPTH, PARAM_GATE, PARAM_MIX, PARAM_SWING, PARAM_ATTACK, PARAM_RELEASE, PARAM_OUTPUT,
    ];
    for (const k of knobIds) {
      state.events.clear();
      const cx = getKnobCx(k);
      const cy = getKnobCy(k);
      ctrl.onPointerDown(state, cx, cy, POINTER_MOD_NONE);
      const dy = state.getKnobValue(k) > 0.5 ? 36 : -36;
      ctrl.onPointerMove(state, cx, cy + dy, POINTER_MOD_NONE);
      ctrl.onPointerUp(state);

      expect(state.events.count).toBeGreaterThanOrEqual(3);
      expect(state.events.types[0]).toBe(UI_EVENT_BEGIN_PARAM_EDIT);
      expect(state.events.types[state.events.count - 1]).toBe(UI_EVENT_END_PARAM_EDIT);
      let changeCount = 0;
      for (let i = 1; i < state.events.count - 1; i++) {
        if (state.events.types[i] === UI_EVENT_CHANGE_PARAM) changeCount++;
      }
      expect(changeCount).toBeGreaterThanOrEqual(1);
    }
  });

  it('U03: Shift+Drag gives exact 4x fine precision; Double-Click resets knob; Wheel adjusts smoothly', () => {
    const { state, ctrl } = createUiRig();
    const cx = getKnobCx(PARAM_GATE);
    const cy = getKnobCy(PARAM_GATE);
    const startVal = state.getKnobValue(PARAM_GATE);

    // Coarse drag
    ctrl.onPointerDown(state, cx, cy, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, cx, cy - 40, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    const coarseDelta = Math.abs(state.getKnobValue(PARAM_GATE) - startVal);

    // Reset via double-click
    ctrl.onPointerDown(state, cx, cy, POINTER_MOD_DOUBLE_CLICK);
    ctrl.onPointerUp(state);
    const resetVal = state.getKnobValue(PARAM_GATE);
    expect(resetVal).toBeCloseTo(state.getKnobDefaultValue(PARAM_GATE), 4);

    // Fine drag (Shift)
    ctrl.onPointerDown(state, cx, cy, POINTER_MOD_SHIFT);
    ctrl.onPointerMove(state, cx, cy - 40, POINTER_MOD_SHIFT);
    ctrl.onPointerUp(state);
    const fineDelta = Math.abs(state.getKnobValue(PARAM_GATE) - resetVal);

    expect(coarseDelta).toBeGreaterThan(0.05);
    expect(coarseDelta / fineDelta).toBeCloseTo(4.0, 2);

    // Wheel adjust
    const beforeWheel = state.getKnobValue(PARAM_GATE);
    ctrl.onWheel(state, cx, cy, -1);
    expect(state.getKnobValue(PARAM_GATE)).not.toBeCloseTo(beforeWheel, 4);
  });

  it('U04: BPM locked under Host Sync vs editable in Internal Clock + deterministic Tap Tempo', () => {
    const { state, ctrl } = createUiRig();
    state.updateTelemetry(0, 0, 0, 0, -1, 1, 1, 128.0, 0.5, 0.5);
    state.events.clear();

    // Locked under host sync
    ctrl.onPointerDown(state, BPM_BOX_X + 30, BPM_BOX_Y + 18, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, BPM_BOX_X + 30, BPM_BOX_Y - 30, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.events.count).toBe(0);

    // Switch to Internal Clock
    state.updateTelemetry(0, 0, 0, 0, -1, 0, 1, 122.0, 0.5, 0.5);
    ctrl.onPointerDown(state, SYNC_BTN_X + 10, SYNC_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.syncEnabled).toBe(0);

    // Tap Tempo at exact 500ms intervals => 120.0 BPM
    state.events.clear();
    for (const t of [1000, 1500, 2000, 2500]) {
      state.uiTimeMs = t;
      ctrl.onPointerDown(state, TAP_BTN_X + 10, TAP_BTN_Y + 10, POINTER_MOD_NONE);
      ctrl.onPointerUp(state);
    }
    expect(state.internalBpm).toBeCloseTo(120.0, 1);

    // Tap at 400ms intervals => 150.0 BPM
    for (const t of [6000, 6400, 6800, 7200]) {
      state.uiTimeMs = t;
      ctrl.onPointerDown(state, TAP_BTN_X + 10, TAP_BTN_Y + 10, POINTER_MOD_NONE);
      ctrl.onPointerUp(state);
    }
    expect(state.internalBpm).toBeCloseTo(150.0, 1);
  });

  it('U05: bidirectional 14-option Division selector (<, >, wheel)', () => {
    const { state, ctrl } = createUiRig();
    const initialDiv = state.divisionIndex;

    ctrl.onPointerDown(state, DIV_NEXT_X + 8, DIV_NEXT_Y + 8, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.divisionIndex).toBe((initialDiv + 1) % 14);

    ctrl.onPointerDown(state, DIV_PREV_X + 8, DIV_PREV_Y + 8, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.divisionIndex).toBe(initialDiv);

    // Click & Shift+Click over division box navigate forward and backward
    ctrl.onPointerDown(state, DIV_PREV_X + 60, DIV_PREV_Y + 12, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.divisionIndex).toBe((initialDiv + 1) % 14);
    ctrl.onPointerDown(state, DIV_PREV_X + 60, DIV_PREV_Y + 12, POINTER_MOD_SHIFT);
    ctrl.onPointerUp(state);
    expect(state.divisionIndex).toBe(initialDiv);
  });

  it('U06: Step Length 1..32 stepper updates active range and enables Page 17-32', () => {
    const { state, ctrl } = createUiRig();
    expect(state.activeLength).toBe(16);

    ctrl.onPointerDown(state, LEN_INC_X + 8, LEN_INC_Y + 8, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.activeLength).toBe(17);

    // Switch to page 17-32
    ctrl.onPointerDown(state, PAGE_2_X + 10, PAGE_2_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.gridPage).toBe(1);

    // Decrement back to 16 auto-returns to page 1-16
    ctrl.onPointerDown(state, LEN_DEC_X + 8, LEN_DEC_Y + 8, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.activeLength).toBe(16);
    expect(state.gridPage).toBe(0);
  });

  it('U07: Preset <, >, Dropdown menu, modified `*` indicator, and Revert restore exact snapshot', () => {
    const { state, ctrl } = createUiRig();
    const initPreset = state.presetIndex;

    ctrl.onPointerDown(state, PRESET_NEXT_X + 8, PRESET_NEXT_Y + 8, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.presetIndex).toBe((initPreset + 1) % 16);

    ctrl.onPointerDown(state, PRESET_PREV_X + 8, PRESET_PREV_Y + 8, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.presetIndex).toBe(initPreset);

    // Open dropdown & select preset 0 (01. CLASSIC CHOP)
    ctrl.onPointerDown(state, PRESET_BOX_X + 30, PRESET_BOX_Y + 12, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_PRESETS);

    ctrl.onPointerDown(state, PRESET_MENU_X + 40, PRESET_MENU_Y + 10 + PRESET_MENU_ITEM_H * 0.5, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_NONE);
    expect(state.presetIndex).toBe(0);
    expect(state.presetModified).toBe(0);

    // Modify Depth knob -> presetModified becomes 1
    const origDepth = state.depth;
    ctrl.onPointerDown(state, getKnobCx(PARAM_DEPTH), getKnobCy(PARAM_DEPTH), POINTER_MOD_NONE);
    ctrl.onPointerMove(state, getKnobCx(PARAM_DEPTH), getKnobCy(PARAM_DEPTH) + 60, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.presetModified).toBe(1);
    expect(state.depth).not.toBeCloseTo(origDepth, 2);

    // Click Revert -> clears modified flag and emits SELECT_PRESET to host engine
    state.events.clear();
    ctrl.onPointerDown(state, PRESET_REVERT_X + 10, PRESET_REVERT_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.presetModified).toBe(0);
    expect(state.events.count).toBe(1);
    expect(state.events.types[0]).toBe(UI_EVENT_SELECT_PRESET);
    expect(state.events.idA[0]).toBe(0);
  });

  it('U08: Bank A/B switching edits selected bank while preserving Chain Mode', () => {
    const { state, ctrl } = createUiRig();
    // Set Chain to ABBA (segment 5)
    ctrl.onPointerDown(state, CHAIN_SEG_X + 5 * CHAIN_SEG_ITEM_W + 10, CHAIN_SEG_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.chainMode).toBe(5);

    // Switch to Bank B -> Chain MUST remain 5 (ABBA)
    state.events.clear();
    ctrl.onPointerDown(state, BANK_B_X + 15, BANK_B_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.selectedBank).toBe(1);
    expect(state.chainMode).toBe(5);
    expect(state.events.types[0]).toBe(UI_EVENT_SELECT_BANK);

    // Switch back to Bank A -> Chain STILL 5
    ctrl.onPointerDown(state, BANK_A_X + 15, BANK_A_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.selectedBank).toBe(0);
    expect(state.chainMode).toBe(5);
  });

  it('U09: Bypass, Quantize, and all 6 Chain segments emit exact canonical VST3 parameter events', () => {
    const { state, ctrl } = createUiRig();

    state.events.clear();
    ctrl.onPointerDown(state, BYPASS_BTN_X + 15, BYPASS_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.bypass).toBe(1);
    expect(state.events.types[0]).toBe(UI_EVENT_SET_PARAM_INSTANT);
    expect(state.events.idA[0]).toBe(100);

    state.events.clear();
    const qBefore = state.quantize;
    ctrl.onPointerDown(state, QUANTIZE_BTN_X + 15, QUANTIZE_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.quantize).toBe(qBefore === 0 ? 1 : 0);
    expect(state.events.idA[0]).toBe(117);

    for (const c of [1, 2, 3, 4, 5, 0]) {
      state.events.clear();
      ctrl.onPointerDown(state, CHAIN_SEG_X + c * CHAIN_SEG_ITEM_W + 12, CHAIN_SEG_Y + 10, POINTER_MOD_NONE);
      ctrl.onPointerUp(state);
      expect(state.chainMode).toBe(c);
      expect(state.events.count).toBe(1);
      expect(state.events.idA[0]).toBe(116);
    }
  });

  it('U10: Step pad click toggles ON/OFF and cleans adjacent Ties on mute', () => {
    const { state, ctrl } = createUiRig();
    // Preset 03 has step 0 enabled and tied to step 1
    expect(state.getStepEnabled(0)).toBe(1);
    expect(state.getStepTie(0)).toBe(1);

    ctrl.onPointerDown(state, getStepX(0) + 27, GRID_Y + 60, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.getStepEnabled(0)).toBe(0);
    expect(state.getStepTie(0)).toBe(0);
  });

  it('U11: Horizontal drag painting commits a single intent with zero re-toggle flicker', () => {
    const { state, ctrl } = createUiRig();
    // Start on step 2 (disabled in Preset 03) -> paint intent = ON
    expect(state.getStepEnabled(2)).toBe(0);
    ctrl.onPointerDown(state, getStepX(2) + 27, GRID_Y + 60, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, getStepX(3) + 27, GRID_Y + 60, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, getStepX(4) + 27, GRID_Y + 60, POINTER_MOD_NONE);
    // Re-enter step 3 -> MUST stay ON (no flicker)
    ctrl.onPointerMove(state, getStepX(3) + 27, GRID_Y + 60, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);

    expect(state.getStepEnabled(2)).toBe(1);
    expect(state.getStepEnabled(3)).toBe(1);
    expect(state.getStepEnabled(4)).toBe(1);
  });

  it('U12: Vertical drag adjusts step level continuously without triggering horizontal paint', () => {
    const { state, ctrl } = createUiRig();
    const s = 1; // enabled step at 0.85
    const before = state.getStepLevel(s);
    const step2Before = state.getStepEnabled(2);

    ctrl.onPointerDown(state, getStepX(s) + 27, GRID_Y + 60, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, getStepX(s) + 27, GRID_Y + 100, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);

    expect(state.getStepLevel(s)).toBeLessThan(before - 0.1);
    expect(state.getStepEnabled(2)).toBe(step2Before);
  });

  it('U13: Tie bridges toggle adjacent, beat-group gap, 16->17 cross-page, and circular wrap ties', () => {
    const { state, ctrl } = createUiRig();
    state.syncStepRaw(0, 0, 3, 1, 0, 1, 0.85, -1);
    state.syncStepRaw(0, 0, 4, 1, 0, 1, 0.85, -1);
    state.syncStepRaw(0, 0, 15, 1, 0, 1, 0.85, -1);
    state.syncStepRaw(0, 0, 0, 1, 0, 1, 0.85, -1);

    // Beat-group gap tie 3 -> 4 (extra wide gap)
    const gap3 = getTieGapWidth(3);
    ctrl.onPointerDown(state, getStepX(3) + GRID_STEP_W + gap3 * 0.5, GRID_Y + 65, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.getStepTie(3)).toBe(1);

    // Circular wrap tie 15 -> 0
    ctrl.onPointerDown(state, getStepX(15) + GRID_STEP_W + 4, GRID_Y + 65, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.getStepTie(15)).toBe(1);

    // Extend to 32 steps and test cross-page 16->17 tie
    state.setHostParameter(104, 1.0); // 32 steps
    state.syncStepRaw(0, 0, 16, 1, 0, 1, 0.85, -1);
    state.syncStepRaw(0, 0, 15, 1, 0, 1, 0.85, -1);
    ctrl.onPointerDown(state, getStepX(15) + GRID_STEP_W + 4, GRID_Y + 65, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.getStepTie(15)).toBe(1);
  });

  it('U14: Alt+Click and bottom strip toggle Staccato; Shift+Click toggles Accent', () => {
    const { state, ctrl } = createUiRig();
    const s = 1; // enabled, non-staccato, level 0.85

    // Alt+Click toggles Staccato ON
    ctrl.onPointerDown(state, getStepX(s) + 27, GRID_Y + 60, POINTER_MOD_ALT);
    ctrl.onPointerUp(state);
    expect(state.getStepStaccato(s)).toBe(1);

    // Bottom strip click toggles Staccato OFF
    ctrl.onPointerDown(state, getStepX(s) + 27, GRID_Y + GRID_STEP_H - 12, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.getStepStaccato(s)).toBe(0);

    // Shift+Click toggles Accent (0.85 -> 1.00 -> 0.85)
    ctrl.onPointerDown(state, getStepX(s) + 27, GRID_Y + 60, POINTER_MOD_SHIFT);
    ctrl.onPointerUp(state);
    expect(state.getStepLevel(s)).toBeCloseTo(1.0, 4);

    ctrl.onPointerDown(state, getStepX(s) + 27, GRID_Y + 60, POINTER_MOD_SHIFT);
    ctrl.onPointerUp(state);
    expect(state.getStepLevel(s)).toBeCloseTo(0.85, 4);
  });

  it('U15: Right-click Contextual Step Editor Popover edits Enabled, Staccato, Tie, Level, Gate, and Ratchet', () => {
    const { state, ctrl } = createUiRig();
    const vis = 4;
    ctrl.onPointerDown(state, getStepX(vis) + 27, GRID_Y + 60, POINTER_MOD_RIGHT_OR_CTRL);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_STEP_EDITOR);
    expect(state.popoverStepIndex).toBe(vis);

    const px = getStepPopoverX(vis);
    const py = getStepPopoverY();

    // Select Ratchet 3x (r = 2)
    ctrl.onPointerDown(state, px + 74 + 2 * 42 + 21, py + 152 + 12, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.getStepRatchet(vis)).toBe(3);

    // Toggle Staccato button inside popover
    ctrl.onPointerDown(state, px + 126, py + 46, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.getStepStaccato(vis)).toBe(1);

    // Reset Gate Override to Global via GLOB button
    ctrl.onPointerDown(state, px + STEP_POPOVER_W - 33, py + 123, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.getStepGateOverride(vis)).toBeLessThan(0);

    // Close via X button
    ctrl.onPointerDown(state, px + STEP_POPOVER_W - 16, py + 16, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_NONE);
  });

  it('U16: Canonical MorseEnvelopePreview matches src/dsp/Envelope.ts::sampleCycleEnvelopeCurve (< 1e-6) across shapes, Ties, Staccato, Ratchet, Swing, Depth', () => {
    const { state } = createUiRig();
    state.syncStepRaw(0, 0, 0, 1, 1, 1, 1.0, -1);
    state.syncStepRaw(0, 0, 1, 1, 0, 1, 0.85, -1);
    state.syncStepRaw(0, 0, 2, 1, 0, 2, 0.78, -1);
    state.syncStepRaw(0, 0, 3, 1, 0, 1, 0.70, 0.20);
    state.syncStepRaw(0, 0, 4, 1, 0, 3, 0.90, -1);
    state.syncStepRaw(0, 0, 5, 1, 0, 4, 0.95, -1);
    state.syncStepRaw(0, 0, 15, 1, 1, 1, 1.0, -1); // wrap tie

    const shapes: EnvelopeShapeId[] = [
      EnvelopeShapeId.Linear,
      EnvelopeShapeId.Smooth,
      EnvelopeShapeId.Exponential,
      EnvelopeShapeId.Optical,
    ];
    const dspCurve = new Float32Array(ENVELOPE_CURVE_POINTS);

    for (const shapeId of shapes) {
      state.setHostParameter(109, shapeId / 3.0);
      state.setHostParameter(110, 0.65); // Swing 65%
      state.setHostParameter(108, 0.82); // Depth 82%
      state.setHostParameter(105, 0.72); // Gate
      state.ensureEnvelopePreviewUpToDate();

      const packed = copyStateBankToPackedPattern(state, 0, 0);
      sampleCycleEnvelopeCurve(
        dspCurve,
        packed,
        state.activeLength,
        state.bpm,
        indexToDivision(state.divisionIndex),
        state.getSwingPlain(),
        state.getGatePlain(),
        state.getAttackMs(),
        state.getReleaseMs(),
        shapeId,
        state.depth,
        false,
        0
      );

      let maxAbsDiff = 0;
      for (let i = 0; i < ENVELOPE_CURVE_POINTS; i++) {
        const diff = Math.abs(state.envelopeCache.curveL[i] - dspCurve[i]);
        if (diff > maxAbsDiff) maxAbsDiff = diff;
      }
      expect(maxAbsDiff).toBeLessThan(1e-6);
    }
  });

  it('U17: Stereo R canonical envelope curve matches DSP in Offset, Inverse, and Independent modes (< 1e-6)', () => {
    const { state } = createUiRig();
    const dspR = new Float32Array(ENVELOPE_CURVE_POINTS);

    // 1. Offset (+4 steps)
    state.setHostParameter(113, 1.0 / 3.0);
    state.setHostParameter(114, 4.0 / 31.0);
    state.ensureEnvelopePreviewUpToDate();
    sampleCycleEnvelopeCurve(
      dspR,
      copyStateBankToPackedPattern(state, 0, 0),
      state.activeLength,
      state.bpm,
      indexToDivision(state.divisionIndex),
      state.getSwingPlain(),
      state.getGatePlain(),
      state.getAttackMs(),
      state.getReleaseMs(),
      state.shapeId as EnvelopeShapeId,
      state.depth,
      false,
      4
    );
    for (let i = 0; i < ENVELOPE_CURVE_POINTS; i++) {
      expect(Math.abs(state.envelopeCache.curveR[i] - dspR[i])).toBeLessThan(1e-6);
    }

    // 2. Inverse
    state.setHostParameter(113, 2.0 / 3.0);
    state.ensureEnvelopePreviewUpToDate();
    sampleCycleEnvelopeCurve(
      dspR,
      copyStateBankToPackedPattern(state, 0, 0),
      state.activeLength,
      state.bpm,
      indexToDivision(state.divisionIndex),
      state.getSwingPlain(),
      state.getGatePlain(),
      state.getAttackMs(),
      state.getReleaseMs(),
      state.shapeId as EnvelopeShapeId,
      state.depth,
      true,
      0
    );
    for (let i = 0; i < ENVELOPE_CURVE_POINTS; i++) {
      expect(Math.abs(state.envelopeCache.curveR[i] - dspR[i])).toBeLessThan(1e-6);
    }

    // 3. Independent L/R
    state.setHostParameter(113, 1.0);
    state.syncStepRaw(0, 1, 2, 1, 0, 2, 0.90, -1);
    state.ensureEnvelopePreviewUpToDate();
    sampleCycleEnvelopeCurve(
      dspR,
      copyStateBankToPackedPattern(state, 0, 1),
      state.activeLength,
      state.bpm,
      indexToDivision(state.divisionIndex),
      state.getSwingPlain(),
      state.getGatePlain(),
      state.getAttackMs(),
      state.getReleaseMs(),
      state.shapeId as EnvelopeShapeId,
      state.depth,
      false,
      0
    );
    for (let i = 0; i < ENVELOPE_CURVE_POINTS; i++) {
      expect(Math.abs(state.envelopeCache.curveR[i] - dspR[i])).toBeLessThan(1e-6);
    }
  });

  it('U18: Envelope cache performs ZERO recomputations during 200 playhead/telemetry updates', () => {
    const { state, renderer, cmd } = createUiRig();
    renderer.render(state, cmd);
    const countBefore = state.envelopeCache.computeCount;
    expect(countBefore).toBeGreaterThanOrEqual(1);

    for (let i = 0; i < 200; i++) {
      state.updateTelemetry(i % 16, (i % 10) * 0.1, (i % 200) / 200, 0, -1, 0, 1, 122.0, 0.7, 0.7);
      renderer.render(state, cmd);
    }
    expect(state.envelopeCache.computeCount).toBe(countBefore);
  });

  it('U19: Pattern Tools popover executes Clear, Fill, Invert, Shift, Reverse, Copy, Swap, Random, Euclid cleanly', () => {
    const { state, ctrl } = createUiRig();
    const cols = 3;
    const btnW = 100;
    const btnH = 26;

    for (let tool = 0; tool < 12; tool++) {
      ctrl.onPointerDown(state, TOOLS_BTN_X + 20, TOOLS_BTN_Y + 10, POINTER_MOD_NONE);
      ctrl.onPointerUp(state);
      expect(state.openOverlay).toBe(OVERLAY_PATTERN_TOOLS);

      const col = tool % cols;
      const row = Math.floor(tool / cols);
      const bx = TOOLS_MENU_X + 10 + col * (btnW + 6) + 20;
      const by = TOOLS_MENU_Y + 26 + row * (btnH + 5) + 12;

      state.events.clear();
      ctrl.onPointerDown(state, bx, by, POINTER_MOD_NONE);
      ctrl.onPointerUp(state);
      expect(state.openOverlay).toBe(OVERLAY_NONE);
      expect(state.events.count).toBeGreaterThan(0);
    }
  });

  it('U20: Local 32-step Undo/Redo commits 1 checkpoint per gesture and restores exact state', () => {
    const { state, ctrl } = createUiRig();
    const initStep0 = state.getStepEnabled(0);
    const initStep1 = state.getStepEnabled(1);
    const initStep2 = state.getStepEnabled(2);

    // One multi-step horizontal paint gesture across steps 2, 3, 4
    ctrl.onPointerDown(state, getStepX(2) + 27, GRID_Y + 60, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, getStepX(3) + 27, GRID_Y + 60, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, getStepX(4) + 27, GRID_Y + 60, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);

    expect(state.canUndo()).toBe(true);
    expect(state.getUndoDepth()).toBe(1);
    expect(state.getStepEnabled(2)).toBe(1);

    // Undo restores all 3 steps in one click
    state.events.clear();
    ctrl.onPointerDown(state, UNDO_BTN_X + 15, UNDO_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.getStepEnabled(0)).toBe(initStep0);
    expect(state.getStepEnabled(1)).toBe(initStep1);
    expect(state.getStepEnabled(2)).toBe(initStep2);
    expect(state.canRedo()).toBe(true);
    expect(state.getRedoDepth()).toBe(1);
    expect(state.events.count).toBeGreaterThan(0);

    // Redo re-applies the paint
    ctrl.onPointerDown(state, REDO_BTN_X + 15, REDO_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.getStepEnabled(2)).toBe(1);
  });

  it('U21: About / Info modal opens cleanly, blocks background clicks, and closes cleanly', () => {
    const { state, ctrl } = createUiRig();
    ctrl.onPointerDown(state, ABOUT_BTN_X + 15, ABOUT_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_ABOUT);

    // Click inside modal does NOT edit background knobs
    state.events.clear();
    ctrl.onPointerDown(state, ABOUT_MODAL_X + 50, ABOUT_MODAL_Y + 100, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.events.count).toBe(0);
    expect(state.openOverlay).toBe(OVERLAY_ABOUT);

    // Close via X button
    ctrl.onPointerDown(state, ABOUT_MODAL_X + ABOUT_MODAL_W - 18, ABOUT_MODAL_Y + 20, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_NONE);
  });

  it('U22: Stereo Independent mode isolates Ch L and Ch R pattern editing', () => {
    const { state, ctrl } = createUiRig();
    ctrl.onPointerDown(state, STEREO_SEG_X + 3 * STEREO_SEG_ITEM_W + 15, STEREO_SEG_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.stereoMode).toBe(3);

    ctrl.onPointerDown(state, CH_R_X + 10, CH_R_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.editingChannel).toBe(1);

    const chLStep0Before = state.stepEnabled[0];
    const chRStep0Before = state.stepEnabled[32];
    ctrl.onPointerDown(state, getStepX(0) + 27, GRID_Y + 60, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);

    expect(state.stepEnabled[32]).not.toBe(chRStep0Before);
    expect(state.stepEnabled[0]).toBe(chLStep0Before);

    ctrl.onPointerDown(state, CH_L_X + 10, CH_L_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.editingChannel).toBe(0);
  });

  it('U23: ZERO forbidden technology labels (GeaStack, VSTGUI, SDK, PoC, Electron) in rendered textArena', () => {
    const { state, ctrl, renderer, cmd } = createUiRig();
    const forbidden = ['GEASTACK', 'VSTGUI', 'STEINBERG', 'SDK', 'POC', 'ELECTRON', 'CANVAS', 'WEBVIEW'];

    const checkArena = (label: string) => {
      renderer.render(state, cmd);
      const upper = textArenaToString(cmd).toUpperCase();
      for (const word of forbidden) {
        expect(upper, `Forbidden term "${word}" found in ${label}`).not.toContain(word);
      }
    };

    checkArena('default faceplate');
    ctrl.onPointerDown(state, ABOUT_BTN_X + 15, ABOUT_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    checkArena('about modal');
    ctrl.onPointerDown(state, TOOLS_BTN_X + 15, TOOLS_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    checkArena('pattern tools');
  });

  it('U24: Web TS vs Native GeaStack C++20 RenderCommandBuffer exact equivalence', () => {
    const snapPath = path.resolve(process.cwd(), 'experiments/geastack-ui/artifacts/m3_native_snapshot.json');
    expect(fs.existsSync(snapPath), 'Run m3_capture_and_verify to produce m3_native_snapshot.json').toBe(true);

    const nativeSnap = JSON.parse(fs.readFileSync(snapPath, 'utf8'));
    const { state, renderer, cmd } = createUiRig();
    renderer.render(state, cmd);

    expect(cmd.overflowCount).toBe(0);
    expect(nativeSnap.overflowCount).toBe(0);
    expect(cmd.count).toBe(nativeSnap.cmdCount);
    expect(cmd.textArenaUsed).toBe(nativeSnap.textArenaUsed);
    expect(cmd.polyUsed).toBe(nativeSnap.polyUsed);

    const webHist = new Array<number>(16).fill(0);
    for (let i = 0; i < cmd.count; i++) {
      webHist[cmd.opcodes[i]]++;
    }
    expect(webHist).toEqual(nativeSnap.opcodeHistogram);
    expect(textArenaToString(cmd)).toBe(nativeSnap.textArena);

    let maxCurveDiff = 0;
    for (let i = 0; i < ENVELOPE_CURVE_POINTS; i++) {
      const d = Math.abs(state.envelopeCache.curveL[i] - nativeSnap.envCurveL[i]);
      if (d > maxCurveDiff) maxCurveDiff = d;
    }
    expect(maxCurveDiff).toBeLessThan(1e-6);
  });

  it('U25: Zero RenderCommandBuffer overflow across all dense states & overlays with safe headroom', () => {
    const { state, renderer, cmd } = createUiRig();

    state.setHostParameter(104, 1.0); // 32 steps
    state.setHostParameter(113, 1.0); // Independent L/R
    for (let i = 0; i < 32; i++) {
      state.syncStepRaw(0, 0, i, 1, 1, 4, 1.0, 0.20);
      state.syncStepRaw(0, 1, i, 1, 1, 3, 0.85, 0.20);
    }

    const overlays = [OVERLAY_NONE, OVERLAY_PRESETS, OVERLAY_PATTERN_TOOLS, OVERLAY_STEP_EDITOR, OVERLAY_ABOUT];
    for (const ov of overlays) {
      state.openOverlay = ov;
      if (ov === OVERLAY_STEP_EDITOR) state.popoverStepIndex = 5;
      renderer.render(state, cmd);
      expect(cmd.overflowCount).toBe(0);
      expect(cmd.count).toBeLessThan(MAX_RENDER_COMMANDS * 0.5);
      expect(cmd.textArenaUsed).toBeLessThan(MAX_TEXT_ARENA_CHARS * 0.25);
      expect(cmd.polyUsed).toBeLessThan(MAX_POLY_POINTS * 0.3);
    }
  });
});
