/**
 * Deterministic logical layout geometry for the MORSE Mini Editor (900x420 base).
 * Pure math, zero allocations, 100% shared across Web Canvas 2D and Native C++20.
 */

export const EDITOR_BASE_WIDTH = 900;
export const EDITOR_BASE_HEIGHT = 420;
export const STEP_COUNT = 16;

export interface Rect {
  x: number;
  y: number;
  w: number;
  h: number;
}

export const LAYOUT_HEADER_H = 58;
export const LAYOUT_PAD = 18;

// Header interactive regions
export const BANK_A_X = 560;
export const BANK_A_Y = 14;
export const BANK_BTN_W = 68;
export const BANK_BTN_H = 30;
export const BANK_B_X = 634;
export const BANK_B_Y = 14;

export const BYPASS_X = 768;
export const BYPASS_Y = 14;
export const BYPASS_W = 114;
export const BYPASS_H = 30;

// Top telemetry + controls row (y = 74 .. 204)
export const TOP_ROW_Y = 74;
export const TOP_ROW_H = 128;

// Left timing card (BPM + Division)
export const TIMING_PANEL_X = 18;
export const TIMING_PANEL_Y = 74;
export const TIMING_PANEL_W = 248;
export const TIMING_PANEL_H = 128;

export const BPM_BOX_X = 32;
export const BPM_BOX_Y = 104;
export const BPM_BOX_W = 106;
export const BPM_BOX_H = 44;

export const DIV_BOX_X = 148;
export const DIV_BOX_Y = 104;
export const DIV_BOX_W = 104;
export const DIV_BOX_H = 44;

export const LEN_DEC_X = 148;
export const LEN_DEC_Y = 162;
export const LEN_BTN_W = 30;
export const LEN_BTN_H = 26;
export const LEN_INC_X = 222;
export const LEN_INC_Y = 162;

// Right knob bank panel (Depth, Gate, Mix, Swing)
export const KNOB_PANEL_X = 282;
export const KNOB_PANEL_Y = 74;
export const KNOB_PANEL_W = 600;
export const KNOB_PANEL_H = 128;

export const KNOB_COUNT = 4;
export const KNOB_RADIUS = 25;
export const KNOB_CENTER_Y = 146;

export function getKnobCenterX(index: number): number {
  const slotW = KNOB_PANEL_W / KNOB_COUNT;
  return KNOB_PANEL_X + slotW * index + slotW * 0.5;
}

// Bottom 16-step sequencer panel (y = 218 .. 398)
export const SEQ_PANEL_X = 18;
export const SEQ_PANEL_Y = 218;
export const SEQ_PANEL_W = 864;
export const SEQ_PANEL_H = 184;

export const GRID_X = 34;
export const GRID_Y = 256;
export const GRID_W = 832;
export const GRID_H = 92;
export const STEP_GAP = 8;
export const STEP_CELL_W = (GRID_W - STEP_GAP * (STEP_COUNT - 1)) / STEP_COUNT; // 44.5 px
export const STEP_CELL_H = 74;

export function getStepX(stepIndex: number): number {
  return GRID_X + stepIndex * (STEP_CELL_W + STEP_GAP);
}

// Tie toggle hit zone between step i and step i+1
export function getTieZoneX(stepIndex: number): number {
  return getStepX(stepIndex) + STEP_CELL_W - 4;
}

export const TIE_ZONE_W = STEP_GAP + 8;
export const TIE_ZONE_Y = GRID_Y + 12;
export const TIE_ZONE_H = STEP_CELL_H - 24;

export function hitTestRect(px: number, py: number, x: number, y: number, w: number, h: number): boolean {
  return px >= x && px <= x + w && py >= y && py <= y + h;
}
