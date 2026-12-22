/**
 * MORSE Native Plugin Editor Layout (900x420 logical coordinates, scalable 75%..200%)
 *
 * Clean, deterministic geometry shared across hit-testing, partial dirty-region
 * invalidation, VSTGUI vector rendering, Canvas 2D, and automated tests.
 */

export type { Rect } from '../geapanel/Geometry';

export const EDITOR_BASE_WIDTH = 900;
export const EDITOR_BASE_HEIGHT = 420;
export const EDITOR_MIN_WIDTH = 675;
export const EDITOR_MIN_HEIGHT = 315;
export const EDITOR_MAX_WIDTH = 1800;
export const EDITOR_MAX_HEIGHT = 840;

export const LAYOUT_HEADER_H = 54;

// Top bar controls (y=12, h=30)
export const PRESET_PREV_X = 216;
export const PRESET_PREV_Y = 12;
export const PRESET_PREV_W = 26;
export const PRESET_PREV_H = 30;

export const PRESET_BOX_X = 246;
export const PRESET_BOX_Y = 12;
export const PRESET_BOX_W = 184;
export const PRESET_BOX_H = 30;

export const PRESET_NEXT_X = 434;
export const PRESET_NEXT_Y = 12;
export const PRESET_NEXT_W = 26;
export const PRESET_NEXT_H = 30;

export const BANK_A_X = 492;
export const BANK_A_Y = 12;
export const BANK_A_W = 54;
export const BANK_A_H = 30;

export const BANK_B_X = 550;
export const BANK_B_Y = 12;
export const BANK_B_W = 54;
export const BANK_B_H = 30;

export const CHAIN_BTN_X = 616;
export const CHAIN_BTN_Y = 12;
export const CHAIN_BTN_W = 86;
export const CHAIN_BTN_H = 30;

export const QUANTIZE_BTN_X = 710;
export const QUANTIZE_BTN_Y = 12;
export const QUANTIZE_BTN_W = 54;
export const QUANTIZE_BTN_H = 30;

export const BYPASS_BTN_X = 776;
export const BYPASS_BTN_Y = 12;
export const BYPASS_BTN_W = 104;
export const BYPASS_BTN_H = 30;

// Upper Row Panels (y=66..206, h=140)
export const TIMING_PANEL_X = 20;
export const TIMING_PANEL_Y = 66;
export const TIMING_PANEL_W = 248;
export const TIMING_PANEL_H = 140;

export const SYNC_PILL_X = 176;
export const SYNC_PILL_Y = 76;
export const SYNC_PILL_W = 80;
export const SYNC_PILL_H = 24;

export const BPM_BOX_X = 34;
export const BPM_BOX_Y = 106;
export const BPM_BOX_W = 112;
export const BPM_BOX_H = 40;

export const DIV_BOX_X = 154;
export const DIV_BOX_Y = 106;
export const DIV_BOX_W = 102;
export const DIV_BOX_H = 40;

export const LEN_DEC_X = 154;
export const LEN_DEC_Y = 160;
export const LEN_DEC_W = 28;
export const LEN_DEC_H = 28;

export const LEN_VAL_X = 186;
export const LEN_VAL_Y = 160;
export const LEN_VAL_W = 36;
export const LEN_VAL_H = 28;

export const LEN_INC_X = 226;
export const LEN_INC_Y = 160;
export const LEN_INC_W = 28;
export const LEN_INC_H = 28;

// Knobs Panel (x=282..880, y=66..206)
export const KNOB_PANEL_X = 282;
export const KNOB_PANEL_Y = 66;
export const KNOB_PANEL_W = 598;
export const KNOB_PANEL_H = 140;

export const KNOB_Y = 146;
export const KNOB_RADIUS = 28;
export const KNOB_HIT_RADIUS = 38;
export const KNOB_CX_0 = 357; // DEPTH
export const KNOB_CX_1 = 507; // GATE
export const KNOB_CX_2 = 657; // MIX
export const KNOB_CX_3 = 807; // SWING

// Lower Sequencer Panel (x=20..880, y=218..404, h=186)
export const SEQ_PANEL_X = 20;
export const SEQ_PANEL_Y = 218;
export const SEQ_PANEL_W = 860;
export const SEQ_PANEL_H = 186;

// Sequencer Toolbar (y=224..246)
export const PAGE_1_X = 336;
export const PAGE_1_Y = 224;
export const PAGE_1_W = 56;
export const PAGE_1_H = 20;

export const PAGE_2_X = 396;
export const PAGE_2_Y = 224;
export const PAGE_2_W = 56;
export const PAGE_2_H = 20;

export const CH_L_X = 462;
export const CH_L_Y = 224;
export const CH_L_W = 30;
export const CH_L_H = 20;

export const CH_R_X = 496;
export const CH_R_Y = 224;
export const CH_R_W = 30;
export const CH_R_H = 20;

export const STEREO_BTN_X = 540;
export const STEREO_BTN_Y = 224;
export const STEREO_BTN_W = 128;
export const STEREO_BTN_H = 20;

export const SHAPE_BTN_X = 678;
export const SHAPE_BTN_Y = 224;
export const SHAPE_BTN_W = 104;
export const SHAPE_BTN_H = 20;

// 16 visible step pads per page (Page 1: steps 1..16, Page 2: steps 17..32)
export const GRID_X = 34;
export const GRID_Y = 256;
export const GRID_STEP_W = 44.5;
export const GRID_STEP_GAP = 8.0;
export const GRID_STEP_STRIDE = 52.5; // GRID_STEP_W + GRID_STEP_GAP
export const GRID_STEP_H = 98;
export const GRID_W = 16 * GRID_STEP_STRIDE - GRID_STEP_GAP; // 832
export const GRID_H = GRID_STEP_H;

// Playhead progress strip & output meter bar inside sequencer footer
export const PROGRESS_BAR_X = 34;
export const PROGRESS_BAR_Y = 374;
export const PROGRESS_BAR_W = 560;
export const PROGRESS_BAR_H = 10;

export const METER_X = 620;
export const METER_Y = 372;
export const METER_W = 246;
export const METER_H = 14;

// Hit target IDs
export const HIT_NONE = 0;
export const HIT_PRESET_PREV = 1;
export const HIT_PRESET_NEXT = 2;
export const HIT_BANK_A = 3;
export const HIT_BANK_B = 4;
export const HIT_CHAIN = 5;
export const HIT_QUANTIZE = 6;
export const HIT_BYPASS = 7;
export const HIT_SYNC = 8;
export const HIT_BPM = 9;
export const HIT_DIVISION = 10;
export const HIT_LEN_DEC = 11;
export const HIT_LEN_INC = 12;
export const HIT_PAGE_1 = 13;
export const HIT_PAGE_2 = 14;
export const HIT_CH_L = 15;
export const HIT_CH_R = 16;
export const HIT_STEREO = 17;
export const HIT_SHAPE = 18;

export const HIT_KNOB_BASE = 100;  // 100..103
export const HIT_STEP_BASE = 200;  // 200..215 (visible steps 0..15)
export const HIT_TIE_BASE = 300;   // 300..315 (tie connectors after visible steps 0..15)
export const HIT_STAC_BASE = 400;  // 400..415 (staccato badge area at bottom of visible steps)

export function getKnobCx(idx: number): number {
  if (idx === 0) return KNOB_CX_0;
  if (idx === 1) return KNOB_CX_1;
  if (idx === 2) return KNOB_CX_2;
  return KNOB_CX_3;
}

export function getStepX(visibleIdx: number): number {
  return GRID_X + visibleIdx * GRID_STEP_STRIDE;
}
