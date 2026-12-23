import { describe, expect, it } from 'vitest';
import {
  MorseMiniState,
  PARAM_DEPTH,
  PARAM_SWING,
  VST3_PARAM_CHAIN,
  VST3_PARAM_DEPTH,
  VST3_PARAM_DIVISION,
  VST3_PARAM_STEPS,
  VST3_PARAM_SWING,
  swingNormalizedToPlain,
  swingPlainToNormalized,
} from '../src/core/MorseMiniState';
import { MorseMiniController } from '../src/interaction/MorseMiniController';
import { MorseMiniRenderer } from '../src/controls/MorseMiniRenderer';
import { RenderCommandBuffer } from '../src/geapanel/RenderCommandBuffer';
import {
  UI_EVENT_BEGIN_PARAM_EDIT,
  UI_EVENT_CHANGE_PARAM,
  UI_EVENT_END_PARAM_EDIT,
  UI_EVENT_SELECT_BANK,
  UI_EVENT_STEP_EDIT,
} from '../src/geapanel/UiEvents';

import {
  BANK_B_X,
  BANK_B_Y,
  DIV_NEXT_X,
  DIV_NEXT_Y,
  GRID_Y,
  PAGE_2_X,
  PAGE_2_Y,
  getKnobCx,
  getKnobCy,
  getStepX,
} from '../src/layout/MorseLayout';

describe('MORSE M3.0 Canonical UI Core (GeaPanel + RenderCommandBuffer)', () => {
  it('renders clean studio frame without PoC placeholder strings', () => {
    const state = new MorseMiniState();
    const renderer = new MorseMiniRenderer();
    const cmd = new RenderCommandBuffer();
    renderer.render(state, cmd);

    expect(cmd.count).toBeGreaterThan(100);
    expect(cmd.count).toBeLessThan(1024);

    let text = '';
    for (let i = 0; i < cmd.textArenaUsed; i++) {
      text += String.fromCharCode(cmd.textArena[i]);
    }
    expect(text).toContain('MORSE');
    expect(text).toContain('03. MORSE CODE');
    expect(text).not.toContain('POC');
    expect(text).not.toContain('GEASTACK');
  });

  it('pure hover emits ZERO outgoing parameter edits and Host->GUI sync emits ZERO events', () => {
    const state = new MorseMiniState();
    const ctrl = new MorseMiniController();
    state.setHostParameter(VST3_PARAM_DEPTH, 0.42);
    state.setHostParameter(VST3_PARAM_CHAIN, 0.6);
    expect(state.events.count).toBe(0);

    ctrl.onPointerMove(state, getKnobCx(PARAM_DEPTH), getKnobCy(PARAM_DEPTH));
    ctrl.onPointerMove(state, getKnobCx(PARAM_SWING), getKnobCy(PARAM_SWING));
    ctrl.onPointerMove(state, BANK_B_X + 10, BANK_B_Y + 10);
    expect(state.events.count).toBe(0);
  });

  it('knob drag emits exact Begin -> Change -> End automation sequence', () => {
    const state = new MorseMiniState();
    const ctrl = new MorseMiniController();
    const kx = getKnobCx(PARAM_DEPTH);
    const ky = getKnobCy(PARAM_DEPTH);
    ctrl.onPointerDown(state, kx, ky, 0); // Depth knob
    ctrl.onPointerMove(state, kx, ky + 50); // Drag down
    ctrl.onPointerUp(state);

    expect(state.events.count).toBe(3);
    expect(state.events.types[0]).toBe(UI_EVENT_BEGIN_PARAM_EDIT);
    expect(state.events.idA[0]).toBe(VST3_PARAM_DEPTH);
    expect(state.events.types[1]).toBe(UI_EVENT_CHANGE_PARAM);
    expect(state.events.types[2]).toBe(UI_EVENT_END_PARAM_EDIT);
    expect(state.getKnobValue(PARAM_DEPTH)).toBeLessThan(0.8);
  });

  it('maps Swing canonically across 0/25/50/75/100% <-> 0.5000..0.7500 DSP', () => {
    const anchors = [
      { pct: 0, norm: 0.0, plain: 0.5000 },
      { pct: 25, norm: 0.25, plain: 0.5625 },
      { pct: 50, norm: 0.5, plain: 0.6250 },
      { pct: 75, norm: 0.75, plain: 0.6875 },
      { pct: 100, norm: 1.0, plain: 0.7500 },
    ];
    const state = new MorseMiniState();
    for (const a of anchors) {
      expect(swingPlainToNormalized(a.plain)).toBeCloseTo(a.norm, 6);
      expect(swingNormalizedToPlain(a.norm)).toBeCloseTo(a.plain, 6);
      state.setHostParameter(VST3_PARAM_SWING, a.norm);
      expect(state.getKnobDisplayPercent(PARAM_SWING)).toBe(a.pct);
    }
  });

  it('Bank A/B selection maps strictly to kParamPattern and preserves Chain mode', () => {
    const state = new MorseMiniState();
    const ctrl = new MorseMiniController();
    state.setHostParameter(VST3_PARAM_CHAIN, 3 / 5); // AABB
    expect(state.chainMode).toBe(3);

    ctrl.onPointerDown(state, BANK_B_X + 12, BANK_B_Y + 10, 0); // Bank B
    ctrl.onPointerUp(state);
    expect(state.selectedBank).toBe(1);
    expect(state.chainMode).toBe(3); // Preserved!
    expect(state.events.count).toBe(1);
    expect(state.events.types[0]).toBe(UI_EVENT_SELECT_BANK);
    expect(state.events.idA[0]).toBe(1);
  });

  it('supports all 14 divisions and 1..32 step editing with Page 17-32', () => {
    const state = new MorseMiniState();
    const ctrl = new MorseMiniController();
    state.setHostParameter(VST3_PARAM_DIVISION, 0.0);
    for (let i = 1; i <= 14; i++) {
      ctrl.onPointerDown(state, DIV_NEXT_X + 8, DIV_NEXT_Y + 8, 0);
      ctrl.onPointerUp(state);
      expect(state.divisionIndex).toBe(i % 14);
    }

    state.setHostParameter(VST3_PARAM_STEPS, 23 / 31); // 24 steps
    expect(state.activeLength).toBe(24);
    ctrl.onPointerDown(state, PAGE_2_X + 10, PAGE_2_Y + 10, 0); // Page 17-32
    ctrl.onPointerUp(state);
    expect(state.gridPage).toBe(1);
    state.events.clear();
    ctrl.onPointerDown(state, getStepX(0) + 27, GRID_Y + 60, 0); // Step #17 (index 16)
    ctrl.onPointerUp(state);
    expect(state.events.count).toBe(1);
    expect(state.events.types[0]).toBe(UI_EVENT_STEP_EDIT);
    expect(state.events.idC[0] & 63).toBe(16);
  });

  it('tracks partial dirty regions for steady-state playhead and knob updates', () => {
    const state = new MorseMiniState();
    const renderer = new MorseMiniRenderer();
    const cmd = new RenderCommandBuffer();

    state.updateTelemetry(3, 0.2, 0.2, 0, -1, 1, 1, 120.0, 0.4, 0.4);
    renderer.render(state, cmd);
    expect(state.dirty).toBe(0);

    state.updateTelemetry(4, 0.5, 0.25, 0, -1, 1, 1, 120.0, 0.5, 0.5);
    expect(state.dirtyRegion.hasDirty).toBe(1);
    expect(state.dirtyRegion.isFull).toBe(0);
    expect(state.dirtyRegion.getHeight()).toBeLessThan(400);
  });
});
