import { describe, expect, it } from 'vitest';
import { renderMorseMiniEditor } from '../src/controls/MorseMiniRenderer';
import { MorseMiniState, PARAM_DEPTH } from '../src/core/MorseMiniState';
import {
  handlePointerDown,
  handlePointerMove,
  handlePointerUp,
} from '../src/interaction/MorseMiniController';
import {
  BANK_B_X,
  BANK_B_Y,
  BYPASS_X,
  BYPASS_Y,
  DIV_BOX_X,
  DIV_BOX_Y,
  GRID_Y,
  KNOB_CENTER_Y,
  STEP_CELL_W,
  TIE_ZONE_Y,
  getKnobCenterX,
  getStepX,
  getTieZoneX,
} from '../src/layout/MorseLayout';
import { RenderCommandBuffer } from '../src/rendering/RenderCommandBuffer';
import { Canvas2DLike, renderCommandBufferToCanvas2D } from './canvas2dRenderer';

function createMockCanvas2D() {
  const calls: string[] = [];
  const texts: string[] = [];
  const ctx: Canvas2DLike = {
    fillStyle: '',
    strokeStyle: '',
    lineWidth: 1,
    lineCap: 'butt',
    font: '',
    textAlign: 'left',
    textBaseline: 'top',
    save: () => calls.push('save'),
    restore: () => calls.push('restore'),
    scale: () => calls.push('scale'),
    beginPath: () => calls.push('beginPath'),
    closePath: () => calls.push('closePath'),
    rect: () => calls.push('rect'),
    clip: () => calls.push('clip'),
    fillRect: () => calls.push('fillRect'),
    strokeRect: () => calls.push('strokeRect'),
    moveTo: () => calls.push('moveTo'),
    lineTo: () => calls.push('lineTo'),
    quadraticCurveTo: () => calls.push('quadraticCurveTo'),
    arc: () => calls.push('arc'),
    fill: () => calls.push('fill'),
    stroke: () => calls.push('stroke'),
    fillText: (t: string) => {
      calls.push('fillText');
      texts.push(t);
    },
  };
  return { ctx, calls, texts };
}

describe('MORSE Mini Editor (GeaStack Shared UI Core + Web Canvas 2D)', () => {
  it('renders complete default frame with all visual elements and legend', () => {
    const state = new MorseMiniState();
    const buf = new RenderCommandBuffer();
    renderMorseMiniEditor(state, buf);

    expect(buf.count).toBeGreaterThan(100);
    expect(buf.count).toBeLessThan(512);

    const mock = createMockCanvas2D();
    renderCommandBufferToCanvas2D(mock.ctx, buf, 1);
    expect(mock.texts).toContain('MORSE');
    expect(mock.texts).toContain('BANK A');
    expect(mock.texts).toContain('BANK B');
    expect(mock.texts).toContain('DEPTH');
    expect(mock.texts).toContain('GATE');
    expect(mock.texts).toContain('MIX');
    expect(mock.texts).toContain('SWING');
    expect(mock.texts).toContain('TIED PHRASE');
    expect(mock.texts).toContain('STACCATO CUT');
    expect(mock.texts).toContain('OUT OF LENGTH');
  });

  it('handles knob vertical drag, Bank A/B switch, Bypass toggle, Division cycle, and step/tie edits', () => {
    const state = new MorseMiniState();

    // Drag Depth knob upward
    const depthX = getKnobCenterX(PARAM_DEPTH);
    const beforeDepth = state.depth;
    handlePointerDown(state, depthX, KNOB_CENTER_Y, 0);
    handlePointerMove(state, depthX, KNOB_CENTER_Y - 28);
    handlePointerUp(state);
    expect(state.depth).toBeGreaterThan(beforeDepth);

    // Toggle Bank B
    handlePointerDown(state, BANK_B_X + 10, BANK_B_Y + 10, 0);
    expect(state.selectedBank).toBe(1);

    // Toggle Bypass
    handlePointerDown(state, BYPASS_X + 10, BYPASS_Y + 10, 0);
    expect(state.bypass).toBe(1);

    // Cycle division
    const prevDiv = state.divisionIndex;
    handlePointerDown(state, DIV_BOX_X + 10, DIV_BOX_Y + 10, 0);
    expect(state.divisionIndex).toBe((prevDiv + 1) % 6);

    // Click step 1 (muted in Bank B) -> active -> staccato -> accent -> muted
    const s1x = getStepX(1) + STEP_CELL_W * 0.5;
    const s1y = GRID_Y + 25;
    expect(state.getStepMode(1)).toBe(0);
    handlePointerDown(state, s1x, s1y, 0);
    expect(state.getStepMode(1)).toBe(1);
    expect(state.getStepStaccato(1)).toBe(0);
    handlePointerDown(state, s1x, s1y, 0);
    expect(state.getStepStaccato(1)).toBe(1);

    // Click tie zone between step 0 and step 1 -> creates continuous tie & clears staccato on step 0
    handlePointerDown(state, getTieZoneX(0) + 4, TIE_ZONE_Y + 10, 0);
    expect(state.getStepTie(0)).toBe(1);
    expect(state.getStepStaccato(0)).toBe(0);
  });

  it('preserves strict multi-instance isolation across independent editors', () => {
    const a = new MorseMiniState();
    const b = new MorseMiniState();
    a.setKnobValue(PARAM_DEPTH, 0.25);
    a.selectedBank = 1;
    a.bypass = 1;

    expect(b.depth).toBeCloseTo(0.85, 6);
    expect(b.selectedBank).toBe(0);
    expect(b.bypass).toBe(0);
  });
});
