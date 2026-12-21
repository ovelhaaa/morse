/**
 * Canonical MORSE Mini Editor hit-testing & pointer interaction controller.
 * Pure TypeScript compiled identically for Web Canvas 2D and Native C++20 via GeaStack.
 */

import {
  BANK_A_X,
  BANK_A_Y,
  BANK_B_X,
  BANK_B_Y,
  BANK_BTN_H,
  BANK_BTN_W,
  BYPASS_H,
  BYPASS_W,
  BYPASS_X,
  BYPASS_Y,
  DIV_BOX_H,
  DIV_BOX_W,
  DIV_BOX_X,
  DIV_BOX_Y,
  GRID_Y,
  KNOB_CENTER_Y,
  KNOB_COUNT,
  KNOB_RADIUS,
  LEN_BTN_H,
  LEN_BTN_W,
  LEN_DEC_X,
  LEN_DEC_Y,
  LEN_INC_X,
  LEN_INC_Y,
  STEP_CELL_H,
  STEP_CELL_W,
  STEP_COUNT,
  TIE_ZONE_H,
  TIE_ZONE_W,
  TIE_ZONE_Y,
  getKnobCenterX,
  getStepX,
  getTieZoneX,
  hitTestRect,
} from '../layout/MorseLayout';
import {
  DIVISION_COUNT,
  HIT_BANK_A,
  HIT_BANK_B,
  HIT_BYPASS,
  HIT_DIVISION,
  HIT_KNOB_BASE,
  HIT_LEN_DEC,
  HIT_LEN_INC,
  HIT_NONE,
  HIT_STEP_BASE,
  HIT_TIE_BASE,
  MorseMiniState,
} from '../core/MorseMiniState';

export function hitTestMiniEditor(px: number, py: number): number {
  if (hitTestRect(px, py, BANK_A_X, BANK_A_Y, BANK_BTN_W, BANK_BTN_H)) return HIT_BANK_A;
  if (hitTestRect(px, py, BANK_B_X, BANK_B_Y, BANK_BTN_W, BANK_BTN_H)) return HIT_BANK_B;
  if (hitTestRect(px, py, BYPASS_X, BYPASS_Y, BYPASS_W, BYPASS_H)) return HIT_BYPASS;
  if (hitTestRect(px, py, DIV_BOX_X, DIV_BOX_Y, DIV_BOX_W, DIV_BOX_H)) return HIT_DIVISION;
  if (hitTestRect(px, py, LEN_DEC_X, LEN_DEC_Y, LEN_BTN_W, LEN_BTN_H)) return HIT_LEN_DEC;
  if (hitTestRect(px, py, LEN_INC_X, LEN_INC_Y, LEN_BTN_W, LEN_BTN_H)) return HIT_LEN_INC;

  // Knobs
  for (let k = 0; k < KNOB_COUNT; k++) {
    const cx = getKnobCenterX(k);
    const dx = px - cx;
    const dy = py - KNOB_CENTER_Y;
    const r = KNOB_RADIUS + 10;
    if (dx * dx + dy * dy <= r * r) {
      return HIT_KNOB_BASE + k;
    }
  }

  // Tie bridge zones between step i and step i+1 (checked before step cells so gap clicks work cleanly)
  for (let i = 0; i < STEP_COUNT - 1; i++) {
    if (hitTestRect(px, py, getTieZoneX(i), TIE_ZONE_Y, TIE_ZONE_W, TIE_ZONE_H)) {
      return HIT_TIE_BASE + i;
    }
  }

  // 16 Step cells
  for (let i = 0; i < STEP_COUNT; i++) {
    if (hitTestRect(px, py, getStepX(i), GRID_Y, STEP_CELL_W, STEP_CELL_H)) {
      return HIT_STEP_BASE + i;
    }
  }

  return HIT_NONE;
}

export function handlePointerDown(
  state: MorseMiniState,
  px: number,
  py: number,
  button: number
): number {
  const target = hitTestMiniEditor(px, py);
  state.hoverTarget = target;

  if (target === HIT_BANK_A) {
    if (state.selectedBank !== 0) {
      state.selectedBank = 0;
      state.lastChangedParam = 10;
      state.lastChangedValue = 0;
      state.markDirty();
    }
    return 1;
  }

  if (target === HIT_BANK_B) {
    if (state.selectedBank !== 1) {
      state.selectedBank = 1;
      state.lastChangedParam = 10;
      state.lastChangedValue = 1;
      state.markDirty();
    }
    return 1;
  }

  if (target === HIT_BYPASS) {
    state.bypass = state.bypass !== 0 ? 0 : 1;
    state.lastChangedParam = 11;
    state.lastChangedValue = state.bypass;
    state.markDirty();
    return 1;
  }

  if (target === HIT_DIVISION) {
    state.divisionIndex = (state.divisionIndex + 1) % DIVISION_COUNT;
    state.lastChangedParam = 12;
    state.lastChangedValue = state.divisionIndex;
    state.markDirty();
    return 1;
  }

  if (target === HIT_LEN_DEC) {
    state.setActiveLength(state.getActiveLength() - 1);
    return 1;
  }

  if (target === HIT_LEN_INC) {
    state.setActiveLength(state.getActiveLength() + 1);
    return 1;
  }

  if (target >= HIT_KNOB_BASE && target < HIT_KNOB_BASE + KNOB_COUNT) {
    const k = target - HIT_KNOB_BASE;
    state.activeDragKnob = k;
    state.dragStartY = py;
    state.dragStartValue = state.getKnobValue(k);
    state.markDirty();
    return 1;
  }

  // Tie bridge click: toggle continuous tie between step i and i+1
  if (target >= HIT_TIE_BASE && target < HIT_TIE_BASE + STEP_COUNT - 1) {
    const i = target - HIT_TIE_BASE;
    if (i + 1 < state.getActiveLength()) {
      const curTie = state.getStepTie(i);
      if (curTie !== 0) {
        state.setStepTie(i, 0);
      } else {
        // Ensure both endpoints are active so the tie phrase is immediately audible & visible
        if (state.getStepMode(i) === 0) state.setStepMode(i, 1);
        if (state.getStepMode(i + 1) === 0) state.setStepMode(i + 1, 1);
        state.setStepTie(i, 1);
      }
      return 1;
    }
    return 0;
  }

  // Step cell click:
  //   - Left button (0): cycle Muted -> Active -> Staccato -> Accent -> Muted
  //   - Right button (2): toggle tie to next step
  if (target >= HIT_STEP_BASE && target < HIT_STEP_BASE + STEP_COUNT) {
    const i = target - HIT_STEP_BASE;
    if (i >= state.getActiveLength()) return 0;

    if (button === 2) {
      if (i + 1 < state.getActiveLength()) {
        const nextTie = state.getStepTie(i) !== 0 ? 0 : 1;
        if (nextTie && state.getStepMode(i) === 0) state.setStepMode(i, 1);
        if (nextTie && state.getStepMode(i + 1) === 0) state.setStepMode(i + 1, 1);
        state.setStepTie(i, nextTie);
      }
      return 1;
    }

    const mode = state.getStepMode(i);
    const stac = state.getStepStaccato(i);
    if (mode === 0) {
      state.setStepMode(i, 1);
      state.setStepStaccato(i, 0);
    } else if (mode === 1 && stac === 0) {
      state.setStepStaccato(i, 1);
    } else if (mode === 1 && stac !== 0) {
      state.setStepStaccato(i, 0);
      state.setStepMode(i, 2);
    } else {
      state.setStepMode(i, 0);
    }
    return 1;
  }

  return 0;
}

export function handlePointerMove(state: MorseMiniState, px: number, py: number): number {
  if (state.activeDragKnob >= 0) {
    const delta = (state.dragStartY - py) / 140.0;
    state.setKnobValue(state.activeDragKnob, state.dragStartValue + delta);
    return 1;
  }
  const nextHover = hitTestMiniEditor(px, py);
  if (nextHover !== state.hoverTarget) {
    state.hoverTarget = nextHover;
    state.markDirty();
    return 1;
  }
  return 0;
}

export function handlePointerUp(state: MorseMiniState): number {
  if (state.activeDragKnob >= 0) {
    state.activeDragKnob = -1;
    state.markDirty();
    return 1;
  }
  return 0;
}

export function handleWheel(state: MorseMiniState, px: number, py: number, deltaY: number): number {
  const target = hitTestMiniEditor(px, py);
  if (target >= HIT_KNOB_BASE && target < HIT_KNOB_BASE + KNOB_COUNT) {
    const k = target - HIT_KNOB_BASE;
    const step = deltaY < 0 ? 0.04 : -0.04;
    state.setKnobValue(k, state.getKnobValue(k) + step);
    return 1;
  }
  return 0;
}
