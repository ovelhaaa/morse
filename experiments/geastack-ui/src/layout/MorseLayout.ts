/**
 * MORSE M3.1 — Canonical Hardware Faceplate Layout (1080x620 logical coordinates)
 *
 * Preserves 100% of M3.0 core control coordinates while adding M3.1 workflow
 * controls (Follow Playback, Multi-Step Select, Configurable Euclidean,
 * Musical Mutate, Direct Numeric Edit) with generous breathing room and zero
 * overlaps across 80%–200% scale factors.
 */

export type { Rect } from '../geapanel/Geometry';

export const EDITOR_BASE_WIDTH = 1080;
export const EDITOR_BASE_HEIGHT = 620;
export const EDITOR_MIN_WIDTH = 864;   // 80%
export const EDITOR_MIN_HEIGHT = 496;  // 80%
export const EDITOR_MAX_WIDTH = 2160;  // 200%
export const EDITOR_MAX_HEIGHT = 1240; // 200%

export const MARGIN_X = 16;
export const CONTENT_W = 1048; // 1080 - 32

// =============================================================================
// REGION A — HEADER (y = 0..64)
// =============================================================================
export const LAYOUT_HEADER_H = 64;

export const PRESET_PREV_X = 286;
export const PRESET_PREV_Y = 16;
export const PRESET_PREV_W = 28;
export const PRESET_PREV_H = 32;

export const PRESET_BOX_X = 318;
export const PRESET_BOX_Y = 16;
export const PRESET_BOX_W = 236;
export const PRESET_BOX_H = 32;

export const PRESET_NEXT_X = 558;
export const PRESET_NEXT_Y = 16;
export const PRESET_NEXT_W = 28;
export const PRESET_NEXT_H = 32;

export const PRESET_REVERT_X = 590;
export const PRESET_REVERT_Y = 16;
export const PRESET_REVERT_W = 42;
export const PRESET_REVERT_H = 32;

export const BANK_TRACK_X = 648;
export const BANK_TRACK_Y = 16;
export const BANK_TRACK_W = 144;
export const BANK_TRACK_H = 32;

export const BANK_A_X = 648;
export const BANK_A_Y = 16;
export const BANK_A_W = 72;
export const BANK_A_H = 32;

export const BANK_B_X = 720;
export const BANK_B_Y = 16;
export const BANK_B_W = 72;
export const BANK_B_H = 32;

export const UNDO_BTN_X = 808;
export const UNDO_BTN_Y = 16;
export const UNDO_BTN_W = 44;
export const UNDO_BTN_H = 32;

export const REDO_BTN_X = 856;
export const REDO_BTN_Y = 16;
export const REDO_BTN_W = 44;
export const REDO_BTN_H = 32;

export const BYPASS_BTN_X = 910;
export const BYPASS_BTN_Y = 16;
export const BYPASS_BTN_W = 96;
export const BYPASS_BTN_H = 32;

export const ABOUT_BTN_X = 1014;
export const ABOUT_BTN_Y = 16;
export const ABOUT_BTN_W = 50;
export const ABOUT_BTN_H = 32;

// =============================================================================
// REGION B — PRIMARY CONTROLS (y = 74..258, h = 184)
// =============================================================================
export const CONTROLS_Y = 74;
export const CONTROLS_H = 184;

// Group 1: Clock & Sync
export const CLOCK_PANEL_X = 16;
export const CLOCK_PANEL_Y = CONTROLS_Y;
export const CLOCK_PANEL_W = 254;
export const CLOCK_PANEL_H = CONTROLS_H;

export const BPM_BOX_X = 28;
export const BPM_BOX_Y = 104;
export const BPM_BOX_W = 136;
export const BPM_BOX_H = 44;

export const SYNC_BTN_X = 172;
export const SYNC_BTN_Y = 104;
export const SYNC_BTN_W = 86;
export const SYNC_BTN_H = 20;

export const TAP_BTN_X = 172;
export const TAP_BTN_Y = 128;
export const TAP_BTN_W = 86;
export const TAP_BTN_H = 20;

export const DIV_PREV_X = 28;
export const DIV_PREV_Y = 162;
export const DIV_PREV_W = 28;
export const DIV_PREV_H = 42;

export const DIV_BOX_X = 60;
export const DIV_BOX_Y = 162;
export const DIV_BOX_W = 166;
export const DIV_BOX_H = 42;

export const DIV_NEXT_X = 230;
export const DIV_NEXT_Y = 162;
export const DIV_NEXT_W = 28;
export const DIV_NEXT_H = 42;

// Group 2: Amplitude
export const AMP_PANEL_X = 280;
export const AMP_PANEL_Y = CONTROLS_Y;
export const AMP_PANEL_W = 258;
export const AMP_PANEL_H = CONTROLS_H;

// Group 3: Envelope
export const ENV_CTRL_PANEL_X = 548;
export const ENV_CTRL_PANEL_Y = CONTROLS_Y;
export const ENV_CTRL_PANEL_W = 264;
export const ENV_CTRL_PANEL_H = CONTROLS_H;

export const SHAPE_SEG_X = 560;
export const SHAPE_SEG_Y = 222;
export const SHAPE_SEG_W = 240;
export const SHAPE_SEG_H = 24;
export const SHAPE_SEG_ITEM_W = 60; // 4 items x 60 = 240

// Group 4: Groove & Stereo
export const GROOVE_PANEL_X = 822;
export const GROOVE_PANEL_Y = CONTROLS_Y;
export const GROOVE_PANEL_W = 242;
export const GROOVE_PANEL_H = CONTROLS_H;

export const LEN_DEC_X = 934;
export const LEN_DEC_Y = 120;
export const LEN_DEC_W = 30;
export const LEN_DEC_H = 26;

export const LEN_VAL_X = 968;
export const LEN_VAL_Y = 120;
export const LEN_VAL_W = 50;
export const LEN_VAL_H = 26;

export const LEN_INC_X = 1022;
export const LEN_INC_Y = 120;
export const LEN_INC_W = 30;
export const LEN_INC_H = 26;

export const OFFSET_DEC_X = 934;
export const OFFSET_DEC_Y = 174;
export const OFFSET_DEC_W = 30;
export const OFFSET_DEC_H = 26;

export const OFFSET_VAL_X = 968;
export const OFFSET_VAL_Y = 174;
export const OFFSET_VAL_W = 50;
export const OFFSET_VAL_H = 26;

export const OFFSET_INC_X = 1022;
export const OFFSET_INC_Y = 174;
export const OFFSET_INC_W = 30;
export const OFFSET_INC_H = 26;

export const STEREO_SEG_X = 834;
export const STEREO_SEG_Y = 222;
export const STEREO_SEG_W = 218;
export const STEREO_SEG_H = 24;
export const STEREO_SEG_ITEM_W = 54.5; // 4 items x 54.5 = 218

// All 7 Rotary Knobs (3 Primary: Depth, Gate, Mix + 4 Secondary: Swing, Attack, Release, Output)
// Index order preserves M2.7/M3.0 compatibility:
//   0 = DEPTH (Primary)
//   1 = GATE (Primary)
//   2 = MIX (Primary)
//   3 = SWING (Secondary)
//   4 = ATTACK (Secondary)
//   5 = RELEASE (Secondary)
//   6 = OUTPUT (Secondary, with 0.0 dB nominal detent)
export const NUM_KNOBS = 7;

export const KNOB_PRIMARY_HIT_R = 35;
export const KNOB_SECONDARY_HIT_R = 26;

export const KNOB_DEPTH_CX = 338;
export const KNOB_DEPTH_CY = 160;

export const KNOB_MIX_CX = 424;
export const KNOB_MIX_CY = 160;

export const KNOB_OUTPUT_CX = 500;
export const KNOB_OUTPUT_CY = 164;

export const KNOB_GATE_CX = 606;
export const KNOB_GATE_CY = 154;

export const KNOB_ATTACK_CX = 692;
export const KNOB_ATTACK_CY = 158;

export const KNOB_RELEASE_CX = 768;
export const KNOB_RELEASE_CY = 158;

export const KNOB_SWING_CX = 878;
export const KNOB_SWING_CY = 154;

// =============================================================================
// REGION C — RHYTHM ENVELOPE VISUALIZATION (y = 268..364, h = 96)
// =============================================================================
export const ENV_PLOT_X = 16;
export const ENV_PLOT_Y = 268;
export const ENV_PLOT_W = 1048;
export const ENV_PLOT_H = 96;

// =============================================================================
// REGION D — STEP SEQUENCER (y = 374..574, h = 200)
// =============================================================================
export const SEQ_PANEL_X = 16;
export const SEQ_PANEL_Y = 374;
export const SEQ_PANEL_W = 1048;
export const SEQ_PANEL_H = 200;

// Sequencer toolbar (y = 382, h = 24)
export const PAGE_SEG_X = 296;
export const PAGE_SEG_Y = 382;
export const PAGE_SEG_W = 116;
export const PAGE_SEG_H = 24;

export const PAGE_1_X = 296;
export const PAGE_1_Y = 382;
export const PAGE_1_W = 58;
export const PAGE_1_H = 24;

export const PAGE_2_X = 354;
export const PAGE_2_Y = 382;
export const PAGE_2_W = 58;
export const PAGE_2_H = 24;

export const CH_SEG_X = 420;
export const CH_SEG_Y = 382;
export const CH_SEG_W = 68;
export const CH_SEG_H = 24;

export const CH_L_X = 420;
export const CH_L_Y = 382;
export const CH_L_W = 34;
export const CH_L_H = 24;

export const CH_R_X = 454;
export const CH_R_Y = 382;
export const CH_R_W = 34;
export const CH_R_H = 24;

// M3.1 Musical Workflow Toolbar Buttons (x = 498 .. 946)
export const FOLLOW_BTN_X = 498;
export const FOLLOW_BTN_Y = 382;
export const FOLLOW_BTN_W = 76;
export const FOLLOW_BTN_H = 24;

export const SEL_BTN_X = 580;
export const SEL_BTN_Y = 382;
export const SEL_BTN_W = 68;
export const SEL_BTN_H = 24;

export const SEL_ACT_BTN_X = 654;
export const SEL_ACT_BTN_Y = 382;
export const SEL_ACT_BTN_W = 112;
export const SEL_ACT_BTN_H = 24;

export const EUCLID_BTN_X = 776;
export const EUCLID_BTN_Y = 382;
export const EUCLID_BTN_W = 84;
export const EUCLID_BTN_H = 24;

export const MUTATE_BTN_X = 866;
export const MUTATE_BTN_Y = 382;
export const MUTATE_BTN_W = 82;
export const MUTATE_BTN_H = 24;

export const TOOLS_BTN_X = 954;
export const TOOLS_BTN_Y = 382;
export const TOOLS_BTN_W = 98;
export const TOOLS_BTN_H = 24;

// 16 visible step pads grouped in 4 groups of 4
export const GRID_X = 32;
export const GRID_Y = 414;
export const GRID_STEP_W = 54;
export const GRID_STEP_H = 144;
export const GRID_STEP_GAP = 8;
export const GRID_GROUP_EXTRA_GAP = 8; // Total 16px between beat groups 1-4, 5-8, 9-12, 13-16
export const GRID_W = 1008;
export const GRID_H = GRID_STEP_H;

// Internal zones of each step pad
export const STEP_BAR_TOP_OFFSET = 24;
export const STEP_BAR_BOTTOM_OFFSET = 116; // bar height max 92px
export const STEP_STAC_STRIP_Y_OFFSET = 120;
export const STEP_STAC_STRIP_H = 20;

// =============================================================================
// REGION E — FOOTER (y = 582..614, h = 32)
// =============================================================================
export const FOOTER_X = 16;
export const FOOTER_Y = 582;
export const FOOTER_W = 1048;
export const FOOTER_H = 32;

export const CHAIN_SEG_X = 478;
export const CHAIN_SEG_Y = 587;
export const CHAIN_SEG_W = 204;
export const CHAIN_SEG_H = 22;
export const CHAIN_SEG_ITEM_W = 34; // 6 items x 34 = 204

export const QUANTIZE_BTN_X = 692;
export const QUANTIZE_BTN_Y = 587;
export const QUANTIZE_BTN_W = 76;
export const QUANTIZE_BTN_H = 22;

export const METER_X = 816;
export const METER_Y = 589;
export const METER_W = 236;
export const METER_H = 18;

// =============================================================================
// OVERLAYS / POPOVERS
// =============================================================================
export const PRESET_MENU_X = 286;
export const PRESET_MENU_Y = 54;
export const PRESET_MENU_W = 336;
export const PRESET_MENU_H = 256;
export const PRESET_MENU_COLS = 2;
export const PRESET_MENU_ROWS = 8;
export const PRESET_MENU_ITEM_W = 160;
export const PRESET_MENU_ITEM_H = 28;

export const TOOLS_MENU_X = 720;
export const TOOLS_MENU_Y = 412;
export const TOOLS_MENU_W = 332;
export const TOOLS_MENU_H = 152;

export const STEP_POPOVER_W = 252;
export const STEP_POPOVER_H = 188;

export const ABOUT_MODAL_X = 320;
export const ABOUT_MODAL_Y = 156;
export const ABOUT_MODAL_W = 440;
export const ABOUT_MODAL_H = 296;

// M3.1 Popovers
export const EUCLID_POP_X = 340;
export const EUCLID_POP_Y = 148;
export const EUCLID_POP_W = 400;
export const EUCLID_POP_H = 216;

export const MUTATE_POP_X = 316;
export const MUTATE_POP_Y = 114;
export const MUTATE_POP_W = 448;
export const MUTATE_POP_H = 254;

export const SEL_POP_X = 352;
export const SEL_POP_Y = 158;
export const SEL_POP_W = 376;
export const SEL_POP_H = 212;

export const NUM_POP_X = 384;
export const NUM_POP_Y = 162;
export const NUM_POP_W = 312;
export const NUM_POP_H = 244;

// =============================================================================
// HIT TARGET IDS (M3.0 IDs preserved 1:1; M3.1 IDs added at 600+)
// =============================================================================
export const HIT_NONE = 0;
export const HIT_PRESET_PREV = 1;
export const HIT_PRESET_NEXT = 2;
export const HIT_PRESET_MENU = 3;
export const HIT_PRESET_REVERT = 4;
export const HIT_BANK_A = 5;
export const HIT_BANK_B = 6;
export const HIT_UNDO = 7;
export const HIT_REDO = 8;
export const HIT_BYPASS = 9;
export const HIT_ABOUT = 10;

export const HIT_SYNC = 11;
export const HIT_BPM = 12;
export const HIT_TAP = 13;
export const HIT_DIV_PREV = 14;
export const HIT_DIVISION = 15;
export const HIT_DIV_NEXT = 16;

export const HIT_LEN_DEC = 17;
export const HIT_LEN_INC = 18;
export const HIT_OFFSET_DEC = 19;
export const HIT_OFFSET_INC = 20;

export const HIT_PAGE_1 = 21;
export const HIT_PAGE_2 = 22;
export const HIT_CH_L = 23;
export const HIT_CH_R = 24;
export const HIT_TOOLS_BTN = 25;
export const HIT_QUANTIZE = 26;

export const HIT_SHAPE_BASE = 40;   // 40..43 (LIN, SMTH, EXP, OPT)
export const HIT_STEREO_BASE = 50;  // 50..53 (LINK, OFFS, INV, L/R)
export const HIT_CHAIN_BASE = 60;   // 60..65 (A, B, AB, AABB, AAAB, ABBA)

export const HIT_KNOB_BASE = 100;   // 100..106 (Depth, Gate, Mix, Swing, Attack, Release, Output)
export const HIT_STEP_BASE = 200;   // 200..215 (visible steps 0..15)
export const HIT_TIE_BASE = 300;    // 300..315 (tie bridges after visible steps 0..15)
export const HIT_STAC_BASE = 400;   // 400..415 (staccato bottom strip of visible steps 0..15)

export const HIT_PRESET_ITEM_BASE = 500; // 500..515
export const HIT_TOOL_ITEM_BASE = 530;   // 530..541
export const HIT_POPOVER_CLOSE = 560;
export const HIT_POPOVER_ENABLED = 561;
export const HIT_POPOVER_STAC = 562;
export const HIT_POPOVER_TIE = 563;
export const HIT_POPOVER_LEVEL = 564;
export const HIT_POPOVER_GATE = 565;
export const HIT_POPOVER_GATE_AUTO = 566;
export const HIT_POPOVER_RATCHET_BASE = 570; // 570..573 (1x..4x)
export const HIT_POPOVER_BODY = 580;
export const HIT_ABOUT_CLOSE = 590;

// M3.1 Hit Targets
export const HIT_FOLLOW_BTN = 600;
export const HIT_SEL_BTN = 601;
export const HIT_SEL_ACT_BTN = 602;
export const HIT_EUCLID_BTN = 603;
export const HIT_MUTATE_BTN = 604;
export const HIT_ENV_PLOT = 605;
export const HIT_LEN_VAL = 606;
export const HIT_KNOB_VAL_BASE = 610; // 610..616 (numeric readout click for knobs 0..6)

// Euclidean popover hits
export const HIT_EUCLID_STEPS_DEC = 630;
export const HIT_EUCLID_STEPS_INC = 631;
export const HIT_EUCLID_PULSES_DEC = 632;
export const HIT_EUCLID_PULSES_INC = 633;
export const HIT_EUCLID_ROT_DEC = 634;
export const HIT_EUCLID_ROT_INC = 635;
export const HIT_EUCLID_KEEP_LVL = 636;
export const HIT_EUCLID_APPLY = 637;
export const HIT_EUCLID_CANCEL = 638;

// Mutate popover hits
export const HIT_MUTATE_AMT_SLIDER = 650;
export const HIT_MUTATE_AMT_DEC = 651;
export const HIT_MUTATE_AMT_INC = 652;
export const HIT_MUTATE_RESEED = 653;
export const HIT_MUTATE_FLAG_BASE = 660; // 660..667 (8 toggle flags)
export const HIT_MUTATE_APPLY = 670;
export const HIT_MUTATE_CANCEL = 671;

// Multi-Step Selection Tools popover hits
export const HIT_SEL_OP_BASE = 680; // 680..693 (14 selection ops)
export const HIT_SEL_CLEAR_SEL = 698;
export const HIT_SEL_CLOSE = 699;

// Direct Numeric Edit popover hits
export const HIT_NUM_KEY_BASE = 710; // 710..723 (0..9, '.', '-', 'BKSP', 'CLR')
export const HIT_NUM_APPLY = 730;
export const HIT_NUM_CANCEL = 731;
export const HIT_NUM_DEFAULT = 732;

// =============================================================================
// M3.2 — EDIT MODE ACCESS BUTTONS (ZERO OVERLAP WITH M3.0/M3.1 CONTROLS!)
// =============================================================================
export const PERF_TOGGLE_X = 166;
export const PERF_TOGGLE_Y = 16;
export const PERF_TOGGLE_W = 54;
export const PERF_TOGGLE_H = 32;

export const MIDI_BTN_X = 224;
export const MIDI_BTN_Y = 16;
export const MIDI_BTN_W = 56;
export const MIDI_BTN_H = 32;

export const LOCK_BTN_X = 312;
export const LOCK_BTN_Y = 587;
export const LOCK_BTN_W = 58;
export const LOCK_BTN_H = 22;

export const USER_BTN_X = 374;
export const USER_BTN_Y = 587;
export const USER_BTN_W = 56;
export const USER_BTN_H = 22;

// =============================================================================
// M3.2 — PERFORMANCE MODE STAGE LAYOUT (1080x620)
// =============================================================================
export const PERF_HEADER_H = 72;

export const PERF_PST_PREV_X = 164;
export const PERF_PST_PREV_Y = 12;
export const PERF_PST_PREV_W = 72;
export const PERF_PST_PREV_H = 48;

export const PERF_PST_BOX_X = 242;
export const PERF_PST_BOX_Y = 12;
export const PERF_PST_BOX_W = 318;
export const PERF_PST_BOX_H = 48;

export const PERF_PST_NEXT_X = 566;
export const PERF_PST_NEXT_Y = 12;
export const PERF_PST_NEXT_W = 72;
export const PERF_PST_NEXT_H = 48;

export const PERF_USER_X = 654;
export const PERF_USER_Y = 12;
export const PERF_USER_W = 68;
export const PERF_USER_H = 48;

export const PERF_LOCK_X = 728;
export const PERF_LOCK_Y = 12;
export const PERF_LOCK_W = 86;
export const PERF_LOCK_H = 48;

export const PERF_MIDI_X = 820;
export const PERF_MIDI_Y = 12;
export const PERF_MIDI_W = 116;
export const PERF_MIDI_H = 48;

export const PERF_EDIT_X = 942;
export const PERF_EDIT_Y = 12;
export const PERF_EDIT_W = 122;
export const PERF_EDIT_H = 48;

// Stage Row 1: Clock & 4 Oversized Knobs
export const PERF_CLOCK_X = 16;
export const PERF_CLOCK_Y = 82;
export const PERF_CLOCK_W = 276;
export const PERF_CLOCK_H = 198;

export const PERF_BPM_X = 28;
export const PERF_BPM_Y = 104;
export const PERF_BPM_W = 252;
export const PERF_BPM_H = 62;

export const PERF_SYNC_X = 28;
export const PERF_SYNC_Y = 176;
export const PERF_SYNC_W = 92;
export const PERF_SYNC_H = 38;

export const PERF_DIV_PREV_X = 128;
export const PERF_DIV_PREV_Y = 176;
export const PERF_DIV_PREV_W = 30;
export const PERF_DIV_PREV_H = 38;

export const PERF_DIV_BOX_X = 162;
export const PERF_DIV_BOX_Y = 176;
export const PERF_DIV_BOX_W = 84;
export const PERF_DIV_BOX_H = 38;

export const PERF_DIV_NEXT_X = 250;
export const PERF_DIV_NEXT_Y = 176;
export const PERF_DIV_NEXT_W = 30;
export const PERF_DIV_NEXT_H = 38;

export const PERF_KNOBS_X = 304;
export const PERF_KNOBS_Y = 82;
export const PERF_KNOBS_W = 760;
export const PERF_KNOBS_H = 198;
export const PERF_KNOB_CY = 176;
export const PERF_KNOB_VIS_R = 36;
export const PERF_KNOB_HIT_R = 48;

export function getPerfKnobCx(slot: number): number {
  if (slot === 0) return 400; // DEPTH
  if (slot === 1) return 588; // GATE
  if (slot === 2) return 776; // MIX
  return 964;                 // SWING
}

// Stage Row 2: Live Envelope + Step Overview + Lock Grid
export const PERF_VIS_X = 16;
export const PERF_VIS_Y = 290;
export const PERF_VIS_W = 1048;
export const PERF_VIS_H = 178;

export const PERF_LOCK_GRID_X = 918;
export const PERF_LOCK_GRID_Y = 296;
export const PERF_LOCK_GRID_W = 134;
export const PERF_LOCK_GRID_H = 26;

export const PERF_ENV_X = 28;
export const PERF_ENV_Y = 328;
export const PERF_ENV_W = 1024;
export const PERF_ENV_H = 82;

export const PERF_STEPS_X = 28;
export const PERF_STEPS_Y = 416;
export const PERF_STEPS_W = 1024;
export const PERF_STEPS_H = 42;

// Stage Row 3: Giant Footswitch Bar
export const PERF_FOOT_Y = 478;
export const PERF_FOOT_H = 126;

export const PERF_BANK_A_X = 16;
export const PERF_BANK_A_W = 252;

export const PERF_BANK_B_X = 282;
export const PERF_BANK_B_W = 252;

export const PERF_BYPASS_X = 548;
export const PERF_BYPASS_W = 252;

export const PERF_TAP_X = 814;
export const PERF_TAP_W = 250;

// =============================================================================
// M3.2 — MODALS (MIDI SETTINGS, USER PRESETS, PERFORMANCE LOCK)
// =============================================================================
export const MIDI_MODAL_X = 90;
export const MIDI_MODAL_Y = 56;
export const MIDI_MODAL_W = 900;
export const MIDI_MODAL_H = 508;

export const USER_MODAL_X = 170;
export const USER_MODAL_Y = 82;
export const USER_MODAL_W = 740;
export const USER_MODAL_H = 456;

export const LOCK_MODAL_X = 240;
export const LOCK_MODAL_Y = 126;
export const LOCK_MODAL_W = 600;
export const LOCK_MODAL_H = 368;

// =============================================================================
// M3.2 — HIT TARGET IDS (750+)
// =============================================================================
export const HIT_PERF_TOGGLE = 750;
export const HIT_MIDI_BTN = 751;
export const HIT_LOCK_BTN = 752;
export const HIT_USER_BTN = 753;
export const HIT_PERF_LOCK_GRID = 754;
export const HIT_PERF_STEP_BASE = 760; // 760..775

// MIDI Settings Modal Hits
export const HIT_MIDI_CLOSE = 800;
export const HIT_MIDI_ENABLE = 801;
export const HIT_MIDI_PGM_ENABLE = 802;
export const HIT_MIDI_CH_DEC = 803;
export const HIT_MIDI_CH_INC = 804;
export const HIT_MIDI_TAB_BASE = 810; // 810..815 (6 tabs)
export const HIT_MIDI_SLOT_BASE = 820; // 820..831 (12 visible slot rows)
export const HIT_MIDI_CC_DEC = 840;
export const HIT_MIDI_CC_INC = 841;
export const HIT_MIDI_SLOT_CH_DEC = 842;
export const HIT_MIDI_SLOT_CH_INC = 843;
export const HIT_MIDI_TARGET_PREV = 844;
export const HIT_MIDI_TARGET_NEXT = 845;
export const HIT_MIDI_MODE_BASE = 850; // 850..855
export const HIT_MIDI_CURVE_BASE = 860; // 860..863
export const HIT_MIDI_INVERT = 865;
export const HIT_MIDI_PICKUP = 866;
export const HIT_MIDI_MIN_DEC = 867;
export const HIT_MIDI_MIN_INC = 868;
export const HIT_MIDI_MAX_DEC = 869;
export const HIT_MIDI_MAX_INC = 870;
export const HIT_MIDI_LEARN_BTN = 871;
export const HIT_MIDI_LEARN_CANCEL = 872;
export const HIT_MIDI_SLOT_CLEAR = 873;
export const HIT_MIDI_SLOT_ADD = 874;
export const HIT_MIDI_MONITOR_CLEAR = 875;
export const HIT_MIDI_PROFILE_BASE = 880; // 880..885 (6 profiles)

// Performance Lock Modal Hits
export const HIT_LOCK_CLOSE = 900;
export const HIT_LOCK_ITEM_BASE = 910; // 910..917 (8 lock toggles)
export const HIT_LOCK_ALL = 920;
export const HIT_LOCK_CLEAR = 921;

// User Presets Modal Hits
export const HIT_USER_CLOSE = 940;
export const HIT_USER_SAVE_NEW = 941;
export const HIT_USER_FAV_FILTER = 942;
export const HIT_USER_CONFIRM_DEL_YES = 943;
export const HIT_USER_CONFIRM_DEL_NO = 944;
export const HIT_USER_LOAD_BASE = 950; // 950..961
export const HIT_USER_FAV_BASE = 970; // 970..981
export const HIT_USER_DUP_BASE = 990; // 990..1001
export const HIT_USER_DEL_BASE = 1010; // 1010..1021
export const HIT_USER_REN_BASE = 1030; // 1030..1041


// =============================================================================
// GEOMETRY ACCESSORS (shared between Controller, Renderer, and C++ tests)
// =============================================================================
export function getKnobCx(idx: number): number {
  if (idx === 0) return KNOB_DEPTH_CX;
  if (idx === 1) return KNOB_GATE_CX;
  if (idx === 2) return KNOB_MIX_CX;
  if (idx === 3) return KNOB_SWING_CX;
  if (idx === 4) return KNOB_ATTACK_CX;
  if (idx === 5) return KNOB_RELEASE_CX;
  return KNOB_OUTPUT_CX;
}

export function getKnobCy(idx: number): number {
  if (idx === 0) return KNOB_DEPTH_CY;
  if (idx === 1) return KNOB_GATE_CY;
  if (idx === 2) return KNOB_MIX_CY;
  if (idx === 3) return KNOB_SWING_CY;
  if (idx === 4) return KNOB_ATTACK_CY;
  if (idx === 5) return KNOB_RELEASE_CY;
  return KNOB_OUTPUT_CY;
}

export function isPrimaryKnob(idx: number): boolean {
  return idx === 0 || idx === 1 || idx === 2;
}

export function getKnobVisualRadius(idx: number): number {
  if (idx === 0 || idx === 1 || idx === 2) return 25;
  if (idx === 3) return 19; // Swing: clear secondary encoder inside Groove & Stereo
  return 17;
}

export function getKnobHitRadius(idx: number): number {
  if (idx === 0 || idx === 1 || idx === 2) return KNOB_PRIMARY_HIT_R;
  if (idx === 3) return 28;
  return KNOB_SECONDARY_HIT_R;
}

export function getKnobValueRectX(idx: number): number {
  return getKnobCx(idx) - (isPrimaryKnob(idx) ? 30 : 28);
}

export function getKnobValueRectY(idx: number): number {
  const r = getKnobVisualRadius(idx);
  return getKnobCy(idx) + r + (isPrimaryKnob(idx) ? 10 : 6);
}

export function getKnobValueRectW(idx: number): number {
  return isPrimaryKnob(idx) ? 60 : 56;
}

export function getKnobValueRectH(): number {
  return 18;
}

export function getStepX(visibleIdx: number): number {
  const group = Math.floor(visibleIdx / 4);
  return GRID_X + visibleIdx * (GRID_STEP_W + GRID_STEP_GAP) + group * GRID_GROUP_EXTRA_GAP;
}

export function getTieGapWidth(visibleIdx: number): number {
  if ((visibleIdx % 4) === 3 && visibleIdx < 15) {
    return GRID_STEP_GAP + GRID_GROUP_EXTRA_GAP; // 16px across beat group gap
  }
  return GRID_STEP_GAP; // 8px intra-group gap
}

export function getStepPopoverX(visibleIdx: number): number {
  const sx = getStepX(visibleIdx) + GRID_STEP_W * 0.5;
  let px = sx - STEP_POPOVER_W * 0.5;
  if (px < MARGIN_X + 4) px = MARGIN_X + 4;
  if (px + STEP_POPOVER_W > EDITOR_BASE_WIDTH - MARGIN_X - 4) {
    px = EDITOR_BASE_WIDTH - MARGIN_X - 4 - STEP_POPOVER_W;
  }
  return px;
}

export function getStepPopoverY(): number {
  return GRID_Y - STEP_POPOVER_H - 10;
}
