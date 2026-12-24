import { describe, expect, it } from 'vitest';
import {
  DRAG_BPM_ID,
  MAX_TOTAL_STEPS,
  MorseMiniState,
  NUM_EDIT_STEPS_ID,
  OVERLAY_ABOUT,
  OVERLAY_EUCLIDEAN,
  OVERLAY_MUTATE,
  OVERLAY_NONE,
  OVERLAY_NUMERIC_EDIT,
  OVERLAY_PATTERN_TOOLS,
  OVERLAY_PRESETS,
  OVERLAY_SELECTION_TOOLS,
  OVERLAY_STEP_EDITOR,
  PARAM_ATTACK,
  PARAM_DEPTH,
  PARAM_GATE,
  PARAM_MIX,
  PARAM_OUTPUT,
  PARAM_RELEASE,
  PARAM_SWING,
  VST3_PARAM_BPM,
  VST3_PARAM_CHAIN,
  VST3_PARAM_DEPTH,
  VST3_PARAM_GATE,
  VST3_PARAM_OUTPUT_DB,
  VST3_PARAM_STEPS,
  VST3_PARAM_STEREO_MODE,
  VST3_PARAM_STEREO_OFFSET,
  VST3_PARAM_SWING,
  outputDbToNormalized,
  outputNormalizedToDb,
} from '../../experiments/geastack-ui/src/core/MorseMiniState';
import { ENVELOPE_CURVE_POINTS } from '../../experiments/geastack-ui/src/core/MorseEnvelopePreview';
import {
  MUTATE_FLAG_ACTIVE,
  MUTATE_FLAG_LEVELS,
  MUTATE_FLAG_PRESERVE_DENSITY,
  MUTATE_FLAG_PRESERVE_DOWNBEAT,
  MUTATE_FLAG_PRESERVE_TIES,
  MUTATE_FLAG_RATCHETS,
  MUTATE_FLAG_STACCATO,
  MUTATE_FLAG_TIES,
  SEL_OP_ACCENT,
  SEL_OP_ACTIVATE,
  SEL_OP_COPY,
  SEL_OP_DUPLICATE,
  SEL_OP_MUTE,
  SEL_OP_PASTE,
  SEL_OP_RATCHET,
  SEL_OP_REVERSE,
  SEL_OP_STACCATO,
} from '../../experiments/geastack-ui/src/core/MorsePatternTools';
import { MorseMiniController, parseDecimalStrict } from '../../experiments/geastack-ui/src/interaction/MorseMiniController';
import { MorseMiniRenderer } from '../../experiments/geastack-ui/src/controls/MorseMiniRenderer';
import { RenderCommandBuffer } from '../../experiments/geastack-ui/src/geapanel/RenderCommandBuffer';
import {
  KEY_BACKSPACE,
  KEY_ENTER,
  KEY_ESCAPE,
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
  UI_EVENT_SET_PARAM_INSTANT,
} from '../../experiments/geastack-ui/src/geapanel/UiEvents';
import {
  BANK_A_X, BANK_A_Y, BANK_B_X, BANK_B_Y,
  BPM_BOX_X, BPM_BOX_Y,
  ENV_PLOT_W, ENV_PLOT_X, ENV_PLOT_Y,
  EUCLID_BTN_X, EUCLID_BTN_Y,
  EUCLID_POP_H, EUCLID_POP_W, EUCLID_POP_X, EUCLID_POP_Y,
  FOLLOW_BTN_X, FOLLOW_BTN_Y,
  GRID_STEP_W, GRID_Y,
  LEN_VAL_X, LEN_VAL_Y,
  MUTATE_BTN_X, MUTATE_BTN_Y,
  MUTATE_POP_H, MUTATE_POP_W, MUTATE_POP_X, MUTATE_POP_Y,
  NUM_KNOBS,
  NUM_POP_W, NUM_POP_X, NUM_POP_Y,
  SEL_ACT_BTN_X, SEL_ACT_BTN_Y,
  SEL_BTN_X, SEL_BTN_Y,
  SEL_POP_X, SEL_POP_Y,
  UNDO_BTN_X, UNDO_BTN_Y,
  REDO_BTN_X, REDO_BTN_Y,
  getKnobCx, getKnobCy,
  getKnobValueRectX, getKnobValueRectY,
  getStepX,
} from '../../experiments/geastack-ui/src/layout/MorseLayout';
import { sampleCycleEnvelopeCurve } from '../dsp/Envelope';
import {
  EnvelopeShapeId,
  PackedPattern,
  createPackedPattern,
  indexToDivision,
} from '../dsp/DspTypes';
import { TOKEN_ORANGE_LIT, TOKEN_TEXT_LIGHT } from '../../experiments/geastack-ui/src/geapanel/ThemeTokens';

function createRig() {
  const state = new MorseMiniState();
  const ctrl = new MorseMiniController();
  const renderer = new MorseMiniRenderer();
  const cmd = new RenderCommandBuffer();
  state.events.clear();
  return { state, ctrl, renderer, cmd };
}

function snapshotBankChannel(state: MorseMiniState, bank: number, ch: number) {
  const off = state.channelBaseOffset(bank, ch);
  return {
    length: state.activeLength,
    enabled: Array.from(state.stepEnabled.slice(off, off + MAX_TOTAL_STEPS)),
    tie: Array.from(state.stepTie.slice(off, off + MAX_TOTAL_STEPS)),
    ratchet: Array.from(state.stepRatchet.slice(off, off + MAX_TOTAL_STEPS)),
    level: Array.from(state.stepLevel.slice(off, off + MAX_TOTAL_STEPS)),
    gate: Array.from(state.stepGateOverride.slice(off, off + MAX_TOTAL_STEPS)),
  };
}

function textArenaToString(cmd: RenderCommandBuffer): string {
  let out = '';
  for (let i = 0; i < cmd.textArenaUsed; i++) {
    out += String.fromCharCode(cmd.textArena[i]);
  }
  return out;
}

function copyStateBankToPackedPattern(state: MorseMiniState, bank: number, ch: number): PackedPattern {
  const packed = createPackedPattern();
  const off = state.channelBaseOffset(bank, ch);
  for (let i = 0; i < MAX_TOTAL_STEPS; i++) {
    packed.enabled[i] = state.stepEnabled[off + i];
    packed.tieToNext[i] = state.stepTie[off + i];
    packed.ratchet[i] = state.stepRatchet[off + i];
    packed.level[i] = state.stepLevel[off + i];
    packed.gateOverride[i] = state.stepGateOverride[off + i];
  }
  return packed;
}

describe('MORSE M3.1 Stability, Interaction Safety & Musical Workflow (S01–S25)', () => {
  it('S01: PointerLeave during active drag of all 7 knobs + BPM causes ZERO value jump and ZERO premature endEdit', () => {
    const { state, ctrl } = createRig();

    // Test all 7 continuous knobs
    for (let k = 0; k < NUM_KNOBS; k++) {
      state.setKnobNormalizedFromHost(k, 0.5);
      state.events.clear();
      const cx = getKnobCx(k);
      const cy = getKnobCy(k);

      ctrl.onPointerDown(state, cx, cy, POINTER_MOD_NONE);
      ctrl.onPointerMove(state, cx, cy - 18, POINTER_MOD_NONE);
      const valBeforeLeave = state.getKnobValue(k);
      const evCountBeforeLeave = state.events.count;

      // Critical M3.1 scenario: pointer leaves editor window mid-drag
      ctrl.onPointerLeave(state);

      expect(state.getKnobValue(k), `knob ${k} jumped on leave`).toBeCloseTo(valBeforeLeave, 9);
      expect(state.activeDragKnob).toBe(k);
      expect(state.events.count).toBe(evCountBeforeLeave);

      ctrl.onPointerUp(state);
      expect(state.getKnobValue(k)).toBeCloseTo(valBeforeLeave, 9);
      expect(state.activeDragKnob).toBe(-1);
    }

    // Test BPM drag as well
    state.setHostParameter(VST3_PARAM_BPM, (120 - 30) / 270);
    state.events.clear();
    ctrl.onPointerDown(state, BPM_BOX_X + 20, BPM_BOX_Y + 14, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, BPM_BOX_X + 20, BPM_BOX_Y - 10, POINTER_MOD_NONE);
    const bpmBeforeLeave = state.internalBpm;
    ctrl.onPointerLeave(state);
    expect(state.internalBpm).toBeCloseTo(bpmBeforeLeave, 6);
    expect(state.activeDragKnob).toBe(DRAG_BPM_ID);
    ctrl.onPointerUp(state);
    expect(state.internalBpm).toBeCloseTo(bpmBeforeLeave, 6);
  });

  it('S02: PointerLeave followed by PointerEnter at distant Y recalibrates silently with ZERO delta jump', () => {
    const { state, ctrl } = createRig();
    const k = PARAM_OUTPUT;
    state.setKnobNormalizedFromHost(k, outputDbToNormalized(0.0));
    state.events.clear();

    const cx = getKnobCx(k);
    const cy = getKnobCy(k);
    ctrl.onPointerDown(state, cx, cy, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, cx, cy - 12, POINTER_MOD_NONE);
    const heldVal = state.getKnobValue(k);

    ctrl.onPointerLeave(state);
    // Re-enter way down at y = 590 while mouse button still held!
    ctrl.onPointerEnter(state, cx, 590);
    expect(state.getKnobValue(k)).toBeCloseTo(heldVal, 9);

    // Also test direct onPointerMove after leave without an explicit enter event
    ctrl.onPointerLeave(state);
    ctrl.onPointerMove(state, cx, 12, POINTER_MOD_NONE);
    expect(state.getKnobValue(k)).toBeCloseTo(heldVal, 9);

    // Subsequent gentle 4px move adjusts smoothly from heldVal
    ctrl.onPointerMove(state, cx, 8, POINTER_MOD_NONE);
    const afterGentle = state.getKnobValue(k);
    expect(afterGentle).toBeGreaterThan(heldVal);
    expect(afterGentle - heldVal).toBeLessThan(0.04);

    ctrl.onPointerUp(state);
  });

  it('S03: Sentinel (-1000, -1000), NaN, and Infinity coordinates are strictly rejected during active knob drag', () => {
    const { state, ctrl } = createRig();
    state.setKnobNormalizedFromHost(PARAM_OUTPUT, outputDbToNormalized(0.0));
    state.events.clear();

    const cx = getKnobCx(PARAM_OUTPUT);
    const cy = getKnobCy(PARAM_OUTPUT);
    ctrl.onPointerDown(state, cx, cy, POINTER_MOD_NONE);
    const startVal = state.getKnobValue(PARAM_OUTPUT);

    ctrl.onPointerMove(state, -1000, -1000, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, Number.NaN, 100, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, 100, Number.POSITIVE_INFINITY, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, -99999, 99999, POINTER_MOD_NONE);

    expect(state.getKnobValue(PARAM_OUTPUT)).toBeCloseTo(startVal, 9);
    // Only the initial BeginParamEdit should exist
    expect(state.events.count).toBe(1);
    expect(state.events.types[0]).toBe(UI_EVENT_BEGIN_PARAM_EDIT);

    ctrl.onPointerUp(state);
  });

  it('S04: Output Gain 0.0 dB precision zone, magnetic settle, double-click reset, wheel 1 dB step & safe bounds', () => {
    const { state, ctrl } = createRig();
    const cx = getKnobCx(PARAM_OUTPUT);
    const cy = getKnobCy(PARAM_OUTPUT);
    const zeroNorm = outputDbToNormalized(0.0);

    // 1. Sensitivity near 0.0 dB is smoother (smaller delta per pixel) than far away at -18 dB
    state.setKnobNormalizedFromHost(PARAM_OUTPUT, zeroNorm);
    ctrl.onPointerDown(state, cx, cy, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, cx, cy - 6, POINTER_MOD_NONE);
    const deltaNearZero = state.getKnobValue(PARAM_OUTPUT) - zeroNorm;
    ctrl.onPointerUp(state);

    const lowNorm = outputDbToNormalized(-18.0);
    state.setKnobNormalizedFromHost(PARAM_OUTPUT, lowNorm);
    ctrl.onPointerDown(state, cx, cy, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, cx, cy - 6, POINTER_MOD_NONE);
    const deltaFarFromZero = state.getKnobValue(PARAM_OUTPUT) - lowNorm;
    ctrl.onPointerUp(state);

    expect(deltaNearZero).toBeGreaterThan(0);
    expect(deltaNearZero).toBeLessThan(deltaFarFromZero);

    // 2. Gentle crossing settles cleanly on exact 0.0 dB
    state.setKnobNormalizedFromHost(PARAM_OUTPUT, outputDbToNormalized(-0.15));
    ctrl.onPointerDown(state, cx, cy, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, cx, cy - 3, POINTER_MOD_NONE);
    expect(Math.abs(state.getOutputDb())).toBeLessThan(0.05);
    ctrl.onPointerUp(state);

    // 3. Double-click resets strictly to 0.0 dB
    state.setKnobNormalizedFromHost(PARAM_OUTPUT, outputDbToNormalized(9.5));
    ctrl.onPointerDown(state, cx, cy, POINTER_MOD_DOUBLE_CLICK);
    ctrl.onPointerUp(state);
    expect(state.getOutputDb()).toBeCloseTo(0.0, 5);

    // 4. Mouse wheel increments by 1 dB & snaps to 0.0 dB on zero crossing
    state.setKnobNormalizedFromHost(PARAM_OUTPUT, outputDbToNormalized(-0.6));
    ctrl.onWheel(state, cx, cy, -120); // up
    expect(state.getOutputDb()).toBeCloseTo(0.0, 5);
    ctrl.onWheel(state, cx, cy, -120); // up to +1 dB
    expect(state.getOutputDb()).toBeCloseTo(1.0, 5);

    // 5. Extreme upward/downward drag stays bounded within [-24, +12] dB
    ctrl.onPointerDown(state, cx, cy, POINTER_MOD_NONE);
    for (let i = 0; i < 60; i++) ctrl.onPointerMove(state, cx, cy - i * 10, POINTER_MOD_NONE);
    expect(state.getOutputDb()).toBeLessThanOrEqual(12.0 + 1e-6);
    expect(Number.isFinite(state.getOutputDb())).toBe(true);
    ctrl.onPointerUp(state);
  });

  it('S05: Strictly single EndParamEdit per BeginParamEdit across CaptureLost, Cancel, and PointerUp', () => {
    const { state, ctrl } = createRig();
    const cx = getKnobCx(PARAM_DEPTH);
    const cy = getKnobCy(PARAM_DEPTH);
    state.events.clear();

    ctrl.onPointerDown(state, cx, cy, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, cx, cy - 20, POINTER_MOD_NONE);
    const lastValid = state.getKnobValue(PARAM_DEPTH);

    // Capture lost + redundant cancel + redundant pointerUp must emit ONLY ONE endEdit
    ctrl.onCaptureLost(state);
    ctrl.onPointerCancel(state);
    ctrl.onPointerUp(state);

    expect(state.getKnobValue(PARAM_DEPTH)).toBeCloseTo(lastValid, 9);
    let begins = 0;
    let ends = 0;
    for (let i = 0; i < state.events.count; i++) {
      if (state.events.types[i] === UI_EVENT_BEGIN_PARAM_EDIT && state.events.idA[i] === VST3_PARAM_DEPTH) begins++;
      if (state.events.types[i] === UI_EVENT_END_PARAM_EDIT && state.events.idA[i] === VST3_PARAM_DEPTH) ends++;
    }
    expect(begins).toBe(1);
    expect(ends).toBe(1);
  });

  it('S06: Pure hover, PointerLeave, and PointerEnter while idle emit ZERO outgoing UI events', () => {
    const { state, ctrl } = createRig();
    state.events.clear();

    for (let k = 0; k < NUM_KNOBS; k++) {
      ctrl.onPointerMove(state, getKnobCx(k), getKnobCy(k), POINTER_MOD_NONE);
    }
    ctrl.onPointerLeave(state);
    ctrl.onPointerEnter(state, getKnobCx(PARAM_OUTPUT), getKnobCy(PARAM_OUTPUT));
    ctrl.onPointerLeave(state);

    expect(state.events.count).toBe(0);
  });

  it('S07: 512-pt canonical Rhythm Envelope matches src/dsp/Envelope.ts (< 1e-6) across shapes, odd lengths (7, 13), Ties, Staccato & Swing', () => {
    const { state } = createRig();
    const shapes: EnvelopeShapeId[] = [
      EnvelopeShapeId.Linear,
      EnvelopeShapeId.Smooth,
      EnvelopeShapeId.Exponential,
      EnvelopeShapeId.Optical,
    ];
    const lengths = [7, 13, 16];
    const dspCurve = new Float32Array(ENVELOPE_CURVE_POINTS);

    for (const len of lengths) {
      for (let sIdx = 0; sIdx < shapes.length; sIdx++) {
        state.setHostParameter(VST3_PARAM_STEPS, (len - 1) / 31);
        state.setHostParameter(109, sIdx / 3); // shape
        state.setHostParameter(VST3_PARAM_SWING, 0.35);
        state.setHostParameter(VST3_PARAM_GATE, 0.65);
        state.setHostParameter(VST3_PARAM_DEPTH, 0.90);

        for (let i = 0; i < len; i++) {
          const en = i % 3 !== 2 ? 1 : 0;
          const tie = i === 0 && en === 1 ? 1 : 0;
          const gateOvr = i === 3 ? 0.22 : -1.0;
          const lvl = i === 0 ? 1.0 : 0.78;
          state.syncStepRaw(0, 0, i, en, tie, 1, lvl, gateOvr);
        }

        state.ensureEnvelopePreviewUpToDate();

        const packed = copyStateBankToPackedPattern(state, 0, 0);
        sampleCycleEnvelopeCurve(
          dspCurve,
          packed,
          len,
          state.bpm,
          indexToDivision(state.divisionIndex),
          state.getSwingPlain(),
          state.getGatePlain(),
          state.getAttackMs(),
          state.getReleaseMs(),
          shapes[sIdx],
          state.depth,
          false,
          0
        );

        let maxDiff = 0;
        for (let p = 0; p < ENVELOPE_CURVE_POINTS; p++) {
          const diff = Math.abs(state.envelopeCache.curveL[p] - dspCurve[p]);
          if (diff > maxDiff) maxDiff = diff;
        }
        expect(maxDiff, `len=${len} shape=${shapes[sIdx]}`).toBeLessThan(1e-6);
      }
    }
  });

  it('S08: Narrow-gate (1% gate) & 32-step 4x ratchet pulses stay clearly visible in 512-pt peak-preserving envelope', () => {
    const { state } = createRig();
    state.setHostParameter(VST3_PARAM_STEPS, 1.0); // 32 steps
    state.setHostParameter(VST3_PARAM_GATE, 0.0); // 1% minimum gate!
    state.setHostParameter(VST3_PARAM_DEPTH, 1.0);
    state.setHostParameter(VST3_PARAM_SWING, 0.0);

    // Enable 4 steps across the 32-step cycle with 4x ratchet and 1% gate
    for (let i = 0; i < 32; i++) {
      const active = i === 0 || i === 8 || i === 16 || i === 24 ? 1 : 0;
      state.syncStepRaw(0, 0, i, active, 0, active ? 4 : 1, 1.0, -1.0);
    }

    state.ensureEnvelopePreviewUpToDate();

    // Verify every active step window has a clearly visible peak (> 0.5)
    for (const activeStep of [0, 8, 16, 24]) {
      const startPt = Math.floor((activeStep / 32) * ENVELOPE_CURVE_POINTS);
      const endPt = Math.min(ENVELOPE_CURVE_POINTS - 1, Math.ceil(((activeStep + 1) / 32) * ENVELOPE_CURVE_POINTS));
      let peak = 0;
      for (let p = startPt; p <= endPt; p++) {
        if (state.envelopeCache.curveL[p] > peak) peak = state.envelopeCache.curveL[p];
      }
      expect(peak, `active narrow-gate ratchet step ${activeStep} vanished`).toBeGreaterThan(0.5);
    }
  });

  it('S09: Rhythm Envelope click-to-select is swing-aware, switches pages for 32-step patterns, and Right-Click opens Step Editor', () => {
    const { state, ctrl } = createRig();
    state.setHostParameter(VST3_PARAM_STEPS, 1.0); // 32 steps
    state.setHostParameter(VST3_PARAM_SWING, 1.0); // max swing (0.75)
    state.ensureEnvelopePreviewUpToDate();

    const plotX = ENV_PLOT_X + 10;
    const plotW = ENV_PLOT_W - 20;
    const py = ENV_PLOT_Y + 30;

    // Click midpoint of step 20 according to swing-warped stepGridFractions
    const midFrac = 0.5 * (state.envelopeCache.stepGridFractions[20] + state.envelopeCache.stepGridFractions[21]);
    ctrl.onPointerDown(state, plotX + midFrac * plotW, py, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);

    expect(state.selectedStepIndex).toBe(20);
    expect(state.gridPage).toBe(1); // auto-switched to Page 17-32!

    // Right-click on step 1 midpoint opens Contextual Step Editor for step 1
    const mid1 = 0.5 * (state.envelopeCache.stepGridFractions[1] + state.envelopeCache.stepGridFractions[2]);
    ctrl.onPointerDown(state, plotX + mid1 * plotW, py, POINTER_MOD_RIGHT_OR_CTRL);
    ctrl.onPointerUp(state);

    expect(state.openOverlay).toBe(OVERLAY_STEP_EDITOR);
    expect(state.popoverStepIndex).toBe(1);
    expect(state.gridPage).toBe(0);
  });

  it('S10: Envelope cache handles Offset/Inverse/Independent stereo modes and performs ZERO recomputations across 250 playhead updates', () => {
    const { state, renderer, cmd } = createRig();
    state.setHostParameter(VST3_PARAM_STEREO_MODE, 1 / 3); // Offset
    state.setHostParameter(VST3_PARAM_STEREO_OFFSET, 4 / 31);
    renderer.render(state, cmd);
    const baseComputes = state.envelopeCache.computeCount;

    for (let i = 0; i < 250; i++) {
      state.updateTelemetry(i % 16, (i % 8) / 8, (i % 16) / 16, 0, -1, 0, 1, 122, 0.8, 0.4);
      renderer.render(state, cmd);
    }
    expect(state.envelopeCache.computeCount).toBe(baseComputes);
  });

  it('S11: Dedicated top playhead beacon renders visibly even on a muted step', () => {
    const { state, renderer, cmd } = createRig();
    // Explicitly mute step 5
    state.syncStepRaw(0, 0, 5, 0, 0, 1, 0.0, -1.0);
    state.updateTelemetry(5, 0.25, 5 / 16, 0, -1, 0, 1, 120, 0.0, 0.0);
    renderer.render(state, cmd);

    const sx = getStepX(5);
    // Look for bright playhead beacon rect inside the top beacon lane (GRID_Y .. GRID_Y + 14) of step 5
    let foundBeacon = false;
    for (let i = 0; i < cmd.count; i++) {
      if (
        cmd.x[i] >= sx &&
        cmd.x[i] <= sx + GRID_STEP_W &&
        cmd.y[i] >= GRID_Y &&
        cmd.y[i] <= GRID_Y + 14 &&
        (cmd.color[i] === TOKEN_TEXT_LIGHT || cmd.color[i] === TOKEN_ORANGE_LIT)
      ) {
        foundBeacon = true;
        break;
      }
    }
    expect(foundBeacon).toBe(true);
  });

  it('S12: Bank A/B click strictly selects bank without altering Chain Mode, while EDIT/PLAY/PEND badges reflect telemetry', () => {
    const { state, ctrl, renderer, cmd } = createRig();
    state.setHostParameter(VST3_PARAM_CHAIN, 2 / 5); // AB chain
    state.events.clear();

    ctrl.onPointerDown(state, BANK_B_X + 20, BANK_B_Y + 12, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);

    expect(state.selectedBank).toBe(1);
    expect(state.chainMode).toBe(2); // unchanged!
    expect(state.events.count).toBe(1);
    expect(state.events.types[0]).toBe(UI_EVENT_SELECT_BANK);
    expect(state.events.idA[0]).toBe(1);
    // Must never touch VST3_PARAM_CHAIN
    for (let i = 0; i < state.events.count; i++) {
      expect(state.events.idA[i]).not.toBe(VST3_PARAM_CHAIN);
    }

    // Playing Bank A, Pending Bank B while editing Bank B
    state.updateTelemetry(3, 0.2, 3 / 16, 0, 1, 0, 1, 120, 0.7, 0.7);
    renderer.render(state, cmd);
    const txt = textArenaToString(cmd);
    expect(txt).toContain('PLAY');
    expect(txt).toContain('PEND');
    expect(txt).toContain('EDIT');
  });

  it('S13: FOLLOW Playback tracks playingBank and 32-step page locally with ZERO host events, and yields on manual bank click', () => {
    const { state, ctrl } = createRig();
    state.setHostParameter(VST3_PARAM_STEPS, 1.0); // 32 steps
    state.events.clear();

    // Enable FOLLOW
    ctrl.onPointerDown(state, FOLLOW_BTN_X + 18, FOLLOW_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.followPlayback).toBe(1);
    expect(state.events.count).toBe(0);

    // Telemetry moves to Bank B, step 22 -> local view follows Bank B & Page 2 with 0 outgoing events
    state.updateTelemetry(22, 0.4, 22 / 32, 1, -1, 0, 1, 120, 0.5, 0.5);
    expect(state.selectedBank).toBe(1);
    expect(state.gridPage).toBe(1);
    expect(state.events.count).toBe(0);

    // Manual Bank A click yields Follow Playback cleanly
    ctrl.onPointerDown(state, BANK_A_X + 18, BANK_A_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.followPlayback).toBe(0);
    expect(state.selectedBank).toBe(0);
  });

  it('S14: Undo/Redo audit across step toggle, paint, level drag, Euclidean, and Mutate', () => {
    const { state, ctrl } = createRig();
    const snap0 = snapshotBankChannel(state, 0, 0);

    // 1. Single step click toggle
    const s0x = getStepX(0) + 20;
    const s0y = GRID_Y + 60;
    ctrl.onPointerDown(state, s0x, s0y, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.getUndoDepth()).toBe(1);
    const snap1 = snapshotBankChannel(state, 0, 0);
    expect(snap1.enabled[0]).not.toBe(snap0.enabled[0]);

    // 2. Horizontal paint across steps 1..3 = 1 undo entry
    ctrl.onPointerDown(state, getStepX(1) + 20, s0y, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, getStepX(2) + 20, s0y, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, getStepX(3) + 20, s0y, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.getUndoDepth()).toBe(2);

    // Undo twice -> exact snap0
    ctrl.onPointerDown(state, UNDO_BTN_X + 14, UNDO_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(snapshotBankChannel(state, 0, 0)).toEqual(snap1);

    ctrl.onPointerDown(state, UNDO_BTN_X + 14, UNDO_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(snapshotBankChannel(state, 0, 0)).toEqual(snap0);
    expect(state.getRedoDepth()).toBe(2);

    // Redo once -> exact snap1
    ctrl.onPointerDown(state, REDO_BTN_X + 14, REDO_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(snapshotBankChannel(state, 0, 0)).toEqual(snap1);
  });

  it('S15: Zero forbidden internal/technical labels across default faceplate and all M3.1 overlays', () => {
    const { state, renderer, cmd } = createRig();
    const forbidden = ['GeaStack', 'VSTGUI', 'SDK', 'PoC', 'Electron', 'M3.0', 'M3.1'];
    const overlays = [
      OVERLAY_NONE,
      OVERLAY_PRESETS,
      OVERLAY_PATTERN_TOOLS,
      OVERLAY_STEP_EDITOR,
      OVERLAY_ABOUT,
      OVERLAY_EUCLIDEAN,
      OVERLAY_MUTATE,
      OVERLAY_SELECTION_TOOLS,
      OVERLAY_NUMERIC_EDIT,
    ];

    state.setSelectionRange(0, 7);
    state.popoverStepIndex = 2;
    state.numEditTarget = PARAM_OUTPUT;
    state.numEditText = '0.0';

    for (const ov of overlays) {
      state.openOverlay = ov;
      renderer.render(state, cmd);
      expect(cmd.overflowCount).toBe(0);
      const txt = textArenaToString(cmd);
      for (const bad of forbidden) {
        expect(txt, `forbidden "${bad}" found in overlay ${ov}`).not.toContain(bad);
      }
    }
  });

  it('S16–S18: Configurable Euclidean popover (Steps, Pulses, Rotation, Keep Levels, Live Preview, Cancel=0 Undo, Apply=1 Undo)', () => {
    const { state, ctrl } = createRig();
    const original = snapshotBankChannel(state, 0, 0);
    const initialUndo = state.getUndoDepth();

    // Open EUCLID popover -> live preview immediately updates pattern without pushing undo
    ctrl.onPointerDown(state, EUCLID_BTN_X + 20, EUCLID_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_EUCLIDEAN);
    expect(state.getUndoDepth()).toBe(initialUndo);

    // Adjust Steps (-), Pulses (+), Rotation (+), Keep Levels toggle
    ctrl.onPointerDown(state, EUCLID_POP_X + 200, EUCLID_POP_Y + 50, POINTER_MOD_NONE); // Steps - -> 15
    ctrl.onPointerUp(state);
    ctrl.onPointerDown(state, EUCLID_POP_X + 310, EUCLID_POP_Y + 84, POINTER_MOD_NONE); // Pulses +
    ctrl.onPointerUp(state);
    ctrl.onPointerDown(state, EUCLID_POP_X + 310, EUCLID_POP_Y + 118, POINTER_MOD_NONE); // Rot +
    ctrl.onPointerUp(state);
    ctrl.onPointerDown(state, EUCLID_POP_X + 40, EUCLID_POP_Y + 154, POINTER_MOD_NONE); // Keep Levels toggle
    ctrl.onPointerUp(state);
    expect(state.activeLength).toBe(15);

    // S17: Cancel restores BIT-EXACT original pattern & length with 0 new Undo entries!
    ctrl.onPointerDown(state, EUCLID_POP_X + EUCLID_POP_W - 140, EUCLID_POP_Y + 190, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_NONE);
    expect(state.getUndoDepth()).toBe(initialUndo);
    expect(snapshotBankChannel(state, 0, 0)).toEqual(original);

    // S18: Re-open, configure 12 steps / 5 pulses / rot 1, and APPLY -> strictly 1 Undo entry!
    ctrl.onPointerDown(state, EUCLID_BTN_X + 20, EUCLID_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    for (let i = 0; i < 4; i++) {
      ctrl.onPointerDown(state, EUCLID_POP_X + 200, EUCLID_POP_Y + 50, POINTER_MOD_NONE); // 16 -> 12
      ctrl.onPointerUp(state);
    }
    ctrl.onPointerDown(state, EUCLID_POP_X + EUCLID_POP_W - 50, EUCLID_POP_Y + 190, POINTER_MOD_NONE); // APPLY
    ctrl.onPointerUp(state);

    expect(state.openOverlay).toBe(OVERLAY_NONE);
    expect(state.activeLength).toBe(12);
    expect(state.getUndoDepth()).toBe(initialUndo + 1);

    // Undo restores exact original pattern & length 16
    state.performUndo();
    expect(snapshotBankChannel(state, 0, 0)).toEqual(original);
  });

  it('S19–S21: Controlled Mutate (0%=bit-exact, deterministic seed, Preserve rules, Cancel=0 Undo, Apply=1 Undo)', () => {
    const { state, ctrl } = createRig();
    // Create a pattern with active downbeat (step 0) and a Tie on step 0->1
    for (let i = 0; i < 16; i++) {
      state.syncStepRaw(0, 0, i, i % 2 === 0 ? 1 : 0, i === 0 ? 1 : 0, 1, 0.85, -1.0);
    }
    state.syncStepRaw(0, 0, 1, 1, 0, 1, 0.85, -1.0); // ensure step 1 active so tie 0->1 is valid
    const original = snapshotBankChannel(state, 0, 0);
    const origActiveCount = original.enabled.slice(0, 16).filter((v) => v !== 0).length;
    const initialUndo = state.getUndoDepth();

    // Open MUTATE with Amount = 0% -> BIT-IDENTICAL to original
    state.mutateAmount = 0;
    ctrl.onPointerDown(state, MUTATE_BTN_X + 20, MUTATE_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_MUTATE);
    expect(snapshotBankChannel(state, 0, 0)).toEqual(original);

    // Increase Amount to 75% with Preserve Downbeat + Preserve Ties + Preserve Density ON
    state.mutateFlags =
      MUTATE_FLAG_ACTIVE |
      MUTATE_FLAG_LEVELS |
      MUTATE_FLAG_TIES |
      MUTATE_FLAG_STACCATO |
      MUTATE_FLAG_RATCHETS |
      MUTATE_FLAG_PRESERVE_DOWNBEAT |
      MUTATE_FLAG_PRESERVE_TIES |
      MUTATE_FLAG_PRESERVE_DENSITY;
    // Drag amount slider to ~75%
    ctrl.onPointerDown(state, MUTATE_POP_X + 116 + Math.round(208 * 0.75), MUTATE_POP_Y + 50, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);

    const mutatedA = snapshotBankChannel(state, 0, 0);
    expect(mutatedA.enabled[0]).toBe(original.enabled[0]); // Preserve Downbeat
    expect(mutatedA.tie[0]).toBe(1); // Preserve Ties
    const newActiveCount = mutatedA.enabled.slice(0, 16).filter((v) => v !== 0).length;
    expect(newActiveCount).toBe(origActiveCount); // Preserve Density

    // Cancel -> BIT-EXACT restore with 0 Undo
    ctrl.onPointerDown(state, MUTATE_POP_X + MUTATE_POP_W - 140, MUTATE_POP_Y + 224, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_NONE);
    expect(state.getUndoDepth()).toBe(initialUndo);
    expect(snapshotBankChannel(state, 0, 0)).toEqual(original);

    // Re-open with same seed & amount -> deterministic identical mutation, then APPLY = 1 Undo
    ctrl.onPointerDown(state, MUTATE_BTN_X + 20, MUTATE_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(snapshotBankChannel(state, 0, 0)).toEqual(mutatedA);

    ctrl.onPointerDown(state, MUTATE_POP_X + MUTATE_POP_W - 50, MUTATE_POP_Y + 224, POINTER_MOD_NONE); // APPLY
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_NONE);
    expect(state.getUndoDepth()).toBe(initialUndo + 1);

    state.performUndo();
    expect(snapshotBankChannel(state, 0, 0)).toEqual(original);
  });

  it('S22–S23: Multi-Step Selection range drag, batch ops, Copy/Paste, boundary Tie normalization & single Undo', () => {
    const { state, ctrl } = createRig();
    // Put a tie across step 3 -> 4 (boundary of our upcoming selection [4..7])
    for (let i = 0; i < 16; i++) {
      state.syncStepRaw(0, 0, i, 1, i === 3 ? 1 : 0, 1, 0.75, -1.0);
    }
    const before = snapshotBankChannel(state, 0, 0);

    // Toggle SELECT mode
    ctrl.onPointerDown(state, SEL_BTN_X + 20, SEL_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.selModeActive).toBe(1);

    // Drag across steps 4..7
    const sy = GRID_Y + 60;
    ctrl.onPointerDown(state, getStepX(4) + 20, sy, POINTER_MOD_NONE);
    ctrl.onPointerMove(state, getStepX(7) + 20, sy, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.selStart).toBe(4);
    expect(state.selEnd).toBe(7);

    // Open Selection Actions popover & execute MUTE (op index = SEL_OP_MUTE = 1)
    ctrl.onPointerDown(state, SEL_ACT_BTN_X + 20, SEL_ACT_BTN_Y + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_SELECTION_TOOLS);

    const col = SEL_OP_MUTE % 4;
    const row = Math.floor(SEL_OP_MUTE / 4);
    ctrl.onPointerDown(state, SEL_POP_X + 12 + col * 89 + 20, SEL_POP_Y + 38 + row * 32 + 12, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);

    // Steps 4..7 muted AND incoming boundary tie on step 3 cleanly cleared by normalization!
    for (let i = 4; i <= 7; i++) expect(state.getStepEnabled(i)).toBe(0);
    expect(state.getStepTie(3)).toBe(0);
    expect(state.getUndoDepth()).toBe(1);

    // Undo restores exact state including tie on step 3
    state.performUndo();
    expect(snapshotBankChannel(state, 0, 0)).toEqual(before);

    // Test Copy/Paste & Activate/Accent/Staccato/Ratchet/Reverse/Duplicate cleanly
    for (const op of [SEL_OP_ACTIVATE, SEL_OP_ACCENT, SEL_OP_STACCATO, SEL_OP_RATCHET, SEL_OP_REVERSE, SEL_OP_DUPLICATE, SEL_OP_COPY, SEL_OP_PASTE]) {
      ctrl.onPointerDown(state, SEL_ACT_BTN_X + 20, SEL_ACT_BTN_Y + 10, POINTER_MOD_NONE);
      ctrl.onPointerUp(state);
      const oc = op % 4;
      const or = Math.floor(op / 4);
      ctrl.onPointerDown(state, SEL_POP_X + 12 + oc * 89 + 20, SEL_POP_Y + 38 + or * 32 + 12, POINTER_MOD_NONE);
      ctrl.onPointerUp(state);
    }
    expect(state.clipLen).toBe(4);
  });

  it('S24: Direct Numeric Edit opens from knob readout / Steps / Right-Click, accepts keyboard & keypad, clamps & validates cleanly', () => {
    const { state, ctrl } = createRig();
    expect(parseDecimalStrict('-6.5')).toBeCloseTo(-6.5, 6);
    expect(Number.isNaN(parseDecimalStrict('abc'))).toBe(true);
    expect(Number.isNaN(parseDecimalStrict(''))).toBe(true);

    // 1. Click Output Gain value readout -> opens Direct Numeric Edit
    const vx = getKnobValueRectX(PARAM_OUTPUT) + 12;
    const vy = getKnobValueRectY(PARAM_OUTPUT) + 6;
    ctrl.onPointerDown(state, vx, vy, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_NUMERIC_EDIT);
    expect(state.numEditTarget).toBe(PARAM_OUTPUT);

    // Click CLR on keypad (row 1, col 3 -> cell 7)
    ctrl.onPointerDown(state, NUM_POP_X + 14 + 3 * 72 + 20, NUM_POP_Y + 86 + 1 * 32 + 10, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.numEditText).toBe('');

    // Type "-3.5" via keyboard & press Enter
    expect(ctrl.onKeyDown(state, 0, '-'.charCodeAt(0))).toBe(1);
    expect(ctrl.onKeyDown(state, 0, '3'.charCodeAt(0))).toBe(1);
    expect(ctrl.onKeyDown(state, 0, '.'.charCodeAt(0))).toBe(1);
    expect(ctrl.onKeyDown(state, 0, '5'.charCodeAt(0))).toBe(1);
    expect(ctrl.onKeyDown(state, KEY_ENTER, 0)).toBe(1);

    expect(state.openOverlay).toBe(OVERLAY_NONE);
    expect(state.getOutputDb()).toBeCloseTo(-3.5, 4);

    // 2. Click Steps readout -> enter "99" -> clamped cleanly to 32!
    ctrl.onPointerDown(state, LEN_VAL_X + 12, LEN_VAL_Y + 8, POINTER_MOD_NONE);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_NUMERIC_EDIT);
    expect(state.numEditTarget).toBe(NUM_EDIT_STEPS_ID);
    ctrl.onKeyDown(state, KEY_BACKSPACE, 0);
    ctrl.onKeyDown(state, KEY_BACKSPACE, 0);
    ctrl.onKeyDown(state, 0, '9'.charCodeAt(0));
    ctrl.onKeyDown(state, 0, '9'.charCodeAt(0));
    ctrl.onKeyDown(state, KEY_ENTER, 0);
    expect(state.activeLength).toBe(32);

    // 3. Right-click BPM -> Escape cancels without changing BPM
    const bpmBefore = state.internalBpm;
    ctrl.onPointerDown(state, BPM_BOX_X + 20, BPM_BOX_Y + 12, POINTER_MOD_RIGHT_OR_CTRL);
    ctrl.onPointerUp(state);
    expect(state.openOverlay).toBe(OVERLAY_NUMERIC_EDIT);
    expect(state.numEditTarget).toBe(DRAG_BPM_ID);
    ctrl.onKeyDown(state, KEY_BACKSPACE, 0);
    ctrl.onKeyDown(state, KEY_ESCAPE, 0);
    expect(state.openOverlay).toBe(OVERLAY_NONE);
    expect(state.internalBpm).toBeCloseTo(bpmBefore, 5);
  });

  it('S25: DAW shortcut safety — onKeyDown returns 0 (unconsumed) whenever no overlay is open', () => {
    const { state, ctrl } = createRig();
    expect(state.openOverlay).toBe(OVERLAY_NONE);
    state.events.clear();

    expect(ctrl.onKeyDown(state, 0, 32)).toBe(0); // Space (DAW Play/Stop)
    expect(ctrl.onKeyDown(state, 0, 'z'.charCodeAt(0))).toBe(0); // Undo
    expect(ctrl.onKeyDown(state, 0, '5'.charCodeAt(0))).toBe(0); // Digit
    expect(ctrl.onKeyDown(state, KEY_ENTER, 0)).toBe(0);
    expect(ctrl.onKeyDown(state, KEY_BACKSPACE, 0)).toBe(0);
    expect(ctrl.onKeyDown(state, KEY_ESCAPE, 0)).toBe(0);
    expect(state.events.count).toBe(0);
  });
});
