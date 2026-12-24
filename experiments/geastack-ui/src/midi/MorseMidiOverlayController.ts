/**
 * MORSE M3.2 — MIDI Settings, Performance Lock, User Presets & Performance Mode
 * Hit-Testing & Interaction Controller (100% GeaStack-strict)
 */

import { clampRange, pointInCircle, pointInRect } from '../geapanel/Geometry';
import {
  MorseMiniState,
  NUM_FACTORY_PRESETS,
  OVERLAY_MIDI_SETTINGS,
  OVERLAY_NONE,
  OVERLAY_PERF_LOCK,
  OVERLAY_USER_PRESETS,
  PARAM_DEPTH,
  PARAM_GATE,
  PARAM_MIX,
  PARAM_SWING,
  VISIBLE_STEPS,
} from '../core/MorseMiniState';
import {
  LEARN_ARMED,
  MAX_MIDI_SLOTS,
  MIDI_ACTION_NEXT_PRESET,
  MIDI_ACTION_PREV_PRESET,
  MIDI_ACTION_RESTART_PATTERN,
  MIDI_ACTION_SELECT_BANK_A,
  MIDI_ACTION_SELECT_BANK_B,
  MIDI_ACTION_TAP_TEMPO,
  MIDI_ACTION_TOGGLE_BANK_AB,
  MIDI_ACTION_TOGGLE_BYPASS,
  MIDI_ACTION_TOGGLE_PERF_MODE,
  MIDI_ACTION_TOGGLE_QUANTIZE,
  MIDI_ACTION_TOGGLE_SYNC,
  MIDI_CURVE_LINEAR,
  MIDI_MODE_DIRECT,
  MIDI_MODE_TOGGLE,
  MIDI_MODE_TRIGGER,
  MIDI_OUTPUT_SAFE_MAX_NORM,
  MIDI_OUTPUT_SAFE_MIN_NORM,
  MIDI_TAB_ASSIGN,
  MIDI_TAB_EXPR,
  MIDI_TAB_FOOT,
  MIDI_TAB_MONITOR,
  MIDI_TAB_PGM,
  MIDI_TAB_PROFILES,
  MIDI_TARGET_ACTION,
  MIDI_TARGET_NONE,
  MIDI_TARGET_PARAMETER,
  NUM_MIDI_CURVES,
  NUM_MIDI_MODES,
  NUM_MIDI_PROFILES,
  NUM_MIDI_TABS,
  PERF_LOCK_ALL,
} from './MorseMidiModel';
import {
  HIT_BANK_A,
  HIT_BANK_B,
  HIT_BPM,
  HIT_BYPASS,
  HIT_DIVISION,
  HIT_DIV_NEXT,
  HIT_DIV_PREV,
  HIT_KNOB_BASE,
  HIT_LOCK_ALL,
  HIT_LOCK_BTN,
  HIT_LOCK_CLEAR,
  HIT_LOCK_CLOSE,
  HIT_LOCK_ITEM_BASE,
  HIT_MIDI_BTN,
  HIT_MIDI_CC_DEC,
  HIT_MIDI_CC_INC,
  HIT_MIDI_CH_DEC,
  HIT_MIDI_CH_INC,
  HIT_MIDI_CLOSE,
  HIT_MIDI_CURVE_BASE,
  HIT_MIDI_ENABLE,
  HIT_MIDI_INVERT,
  HIT_MIDI_LEARN_BTN,
  HIT_MIDI_LEARN_CANCEL,
  HIT_MIDI_MAX_DEC,
  HIT_MIDI_MAX_INC,
  HIT_MIDI_MIN_DEC,
  HIT_MIDI_MIN_INC,
  HIT_MIDI_MODE_BASE,
  HIT_MIDI_MONITOR_CLEAR,
  HIT_MIDI_PGM_ENABLE,
  HIT_MIDI_PICKUP,
  HIT_MIDI_PROFILE_BASE,
  HIT_MIDI_SLOT_ADD,
  HIT_MIDI_SLOT_BASE,
  HIT_MIDI_SLOT_CH_DEC,
  HIT_MIDI_SLOT_CH_INC,
  HIT_MIDI_SLOT_CLEAR,
  HIT_MIDI_TAB_BASE,
  HIT_MIDI_TARGET_NEXT,
  HIT_MIDI_TARGET_PREV,
  HIT_NONE,
  HIT_PERF_LOCK_GRID,
  HIT_PERF_STEP_BASE,
  HIT_PERF_TOGGLE,
  HIT_POPOVER_BODY,
  HIT_PRESET_MENU,
  HIT_PRESET_NEXT,
  HIT_PRESET_PREV,
  HIT_SYNC,
  HIT_TAP,
  HIT_USER_BTN,
  HIT_USER_CLOSE,
  HIT_USER_CONFIRM_DEL_NO,
  HIT_USER_CONFIRM_DEL_YES,
  HIT_USER_DEL_BASE,
  HIT_USER_DUP_BASE,
  HIT_USER_FAV_BASE,
  HIT_USER_FAV_FILTER,
  HIT_USER_LOAD_BASE,
  HIT_USER_REN_BASE,
  HIT_USER_SAVE_NEW,
  LOCK_MODAL_H,
  LOCK_MODAL_W,
  LOCK_MODAL_X,
  LOCK_MODAL_Y,
  MIDI_MODAL_H,
  MIDI_MODAL_W,
  MIDI_MODAL_X,
  MIDI_MODAL_Y,
  PERF_BANK_A_W,
  PERF_BANK_A_X,
  PERF_BANK_B_W,
  PERF_BANK_B_X,
  PERF_BPM_H,
  PERF_BPM_W,
  PERF_BPM_X,
  PERF_BPM_Y,
  PERF_BYPASS_W,
  PERF_BYPASS_X,
  PERF_DIV_BOX_H,
  PERF_DIV_BOX_W,
  PERF_DIV_BOX_X,
  PERF_DIV_BOX_Y,
  PERF_DIV_NEXT_H,
  PERF_DIV_NEXT_W,
  PERF_DIV_NEXT_X,
  PERF_DIV_NEXT_Y,
  PERF_DIV_PREV_H,
  PERF_DIV_PREV_W,
  PERF_DIV_PREV_X,
  PERF_DIV_PREV_Y,
  PERF_EDIT_H,
  PERF_EDIT_W,
  PERF_EDIT_X,
  PERF_EDIT_Y,
  PERF_FOOT_H,
  PERF_FOOT_Y,
  PERF_KNOB_CY,
  PERF_KNOB_HIT_R,
  PERF_LOCK_GRID_H,
  PERF_LOCK_GRID_W,
  PERF_LOCK_GRID_X,
  PERF_LOCK_GRID_Y,
  PERF_LOCK_H,
  PERF_LOCK_W,
  PERF_LOCK_X,
  PERF_LOCK_Y,
  PERF_MIDI_H,
  PERF_MIDI_W,
  PERF_MIDI_X,
  PERF_MIDI_Y,
  PERF_PST_BOX_H,
  PERF_PST_BOX_W,
  PERF_PST_BOX_X,
  PERF_PST_BOX_Y,
  PERF_PST_NEXT_H,
  PERF_PST_NEXT_W,
  PERF_PST_NEXT_X,
  PERF_PST_NEXT_Y,
  PERF_PST_PREV_H,
  PERF_PST_PREV_W,
  PERF_PST_PREV_X,
  PERF_PST_PREV_Y,
  PERF_STEPS_H,
  PERF_STEPS_W,
  PERF_STEPS_X,
  PERF_STEPS_Y,
  PERF_SYNC_H,
  PERF_SYNC_W,
  PERF_SYNC_X,
  PERF_SYNC_Y,
  PERF_TAP_W,
  PERF_TAP_X,
  PERF_USER_H,
  PERF_USER_W,
  PERF_USER_X,
  PERF_USER_Y,
  USER_MODAL_H,
  USER_MODAL_W,
  USER_MODAL_X,
  USER_MODAL_Y,
  getPerfKnobCx,
} from '../layout/MorseLayout';

// Cycleable targets list (11 musical params + 11 discrete actions = 22 items)
const CYCLE_TARGET_KINDS: Int32Array = new Int32Array([
  MIDI_TARGET_PARAMETER, MIDI_TARGET_PARAMETER, MIDI_TARGET_PARAMETER,
  MIDI_TARGET_PARAMETER, MIDI_TARGET_PARAMETER, MIDI_TARGET_PARAMETER,
  MIDI_TARGET_PARAMETER, MIDI_TARGET_PARAMETER, MIDI_TARGET_PARAMETER,
  MIDI_TARGET_PARAMETER, MIDI_TARGET_PARAMETER,
  MIDI_TARGET_ACTION, MIDI_TARGET_ACTION, MIDI_TARGET_ACTION,
  MIDI_TARGET_ACTION, MIDI_TARGET_ACTION, MIDI_TARGET_ACTION,
  MIDI_TARGET_ACTION, MIDI_TARGET_ACTION, MIDI_TARGET_ACTION,
  MIDI_TARGET_ACTION, MIDI_TARGET_ACTION,
]);

const CYCLE_TARGET_IDS: Int32Array = new Int32Array([
  108, 111, 105, 110, 106, 107, 112, 103, 109, 113, 114,
  MIDI_ACTION_TOGGLE_BYPASS, MIDI_ACTION_TOGGLE_BANK_AB,
  MIDI_ACTION_SELECT_BANK_A, MIDI_ACTION_SELECT_BANK_B,
  MIDI_ACTION_PREV_PRESET, MIDI_ACTION_NEXT_PRESET,
  MIDI_ACTION_TAP_TEMPO, MIDI_ACTION_RESTART_PATTERN,
  MIDI_ACTION_TOGGLE_PERF_MODE,
  MIDI_ACTION_TOGGLE_SYNC, MIDI_ACTION_TOGGLE_QUANTIZE,
]);

function findCycleIndex(kind: number, id: number): number {
  for (let i = 0; i < CYCLE_TARGET_IDS.length; i++) {
    if (CYCLE_TARGET_KINDS[i] === kind && CYCLE_TARGET_IDS[i] === id) return i;
  }
  return 0;
}

export function hitTestPerformanceMode(x: number, y: number, state: MorseMiniState): number {
  // Stage Header
  if (pointInRect(x, y, PERF_PST_PREV_X, PERF_PST_PREV_Y, PERF_PST_PREV_W, PERF_PST_PREV_H)) return HIT_PRESET_PREV;
  if (pointInRect(x, y, PERF_PST_BOX_X, PERF_PST_BOX_Y, PERF_PST_BOX_W, PERF_PST_BOX_H)) return HIT_PRESET_MENU;
  if (pointInRect(x, y, PERF_PST_NEXT_X, PERF_PST_NEXT_Y, PERF_PST_NEXT_W, PERF_PST_NEXT_H)) return HIT_PRESET_NEXT;
  if (pointInRect(x, y, PERF_USER_X, PERF_USER_Y, PERF_USER_W, PERF_USER_H)) return HIT_USER_BTN;
  if (pointInRect(x, y, PERF_LOCK_X, PERF_LOCK_Y, PERF_LOCK_W, PERF_LOCK_H)) return HIT_LOCK_BTN;
  if (pointInRect(x, y, PERF_MIDI_X, PERF_MIDI_Y, PERF_MIDI_W, PERF_MIDI_H)) return HIT_MIDI_BTN;
  if (pointInRect(x, y, PERF_EDIT_X, PERF_EDIT_Y, PERF_EDIT_W, PERF_EDIT_H)) return HIT_PERF_TOGGLE;

  // Stage Clock Card
  if (pointInRect(x, y, PERF_BPM_X, PERF_BPM_Y, PERF_BPM_W, PERF_BPM_H)) return HIT_BPM;
  if (pointInRect(x, y, PERF_SYNC_X, PERF_SYNC_Y, PERF_SYNC_W, PERF_SYNC_H)) return HIT_SYNC;
  if (pointInRect(x, y, PERF_DIV_PREV_X, PERF_DIV_PREV_Y, PERF_DIV_PREV_W, PERF_DIV_PREV_H)) return HIT_DIV_PREV;
  if (pointInRect(x, y, PERF_DIV_BOX_X, PERF_DIV_BOX_Y, PERF_DIV_BOX_W, PERF_DIV_BOX_H)) return HIT_DIVISION;
  if (pointInRect(x, y, PERF_DIV_NEXT_X, PERF_DIV_NEXT_Y, PERF_DIV_NEXT_W, PERF_DIV_NEXT_H)) return HIT_DIV_NEXT;

  // 4 Oversized Stage Knobs (DEPTH=0, GATE=1, MIX=2, SWING=3)
  const knobIds = [PARAM_DEPTH, PARAM_GATE, PARAM_MIX, PARAM_SWING];
  for (let i = 0; i < 4; i++) {
    if (pointInCircle(x, y, getPerfKnobCx(i), PERF_KNOB_CY, PERF_KNOB_HIT_R)) {
      return HIT_KNOB_BASE + knobIds[i];
    }
  }

  // Row 2: Lock Grid toggle + compact steps (only clickable when lockGrid == 0)
  if (pointInRect(x, y, PERF_LOCK_GRID_X, PERF_LOCK_GRID_Y, PERF_LOCK_GRID_W, PERF_LOCK_GRID_H)) {
    return HIT_PERF_LOCK_GRID;
  }
  if (state.midi.lockGrid === 0 && pointInRect(x, y, PERF_STEPS_X, PERF_STEPS_Y, PERF_STEPS_W, PERF_STEPS_H)) {
    const cellW = PERF_STEPS_W / VISIBLE_STEPS;
    const vis = clampRange(Math.floor((x - PERF_STEPS_X) / cellW), 0, VISIBLE_STEPS - 1);
    return HIT_PERF_STEP_BASE + vis;
  }

  // Row 3: Giant Footswitch Bar
  if (pointInRect(x, y, PERF_BANK_A_X, PERF_FOOT_Y, PERF_BANK_A_W, PERF_FOOT_H)) return HIT_BANK_A;
  if (pointInRect(x, y, PERF_BANK_B_X, PERF_FOOT_Y, PERF_BANK_B_W, PERF_FOOT_H)) return HIT_BANK_B;
  if (pointInRect(x, y, PERF_BYPASS_X, PERF_FOOT_Y, PERF_BYPASS_W, PERF_FOOT_H)) return HIT_BYPASS;
  if (pointInRect(x, y, PERF_TAP_X, PERF_FOOT_Y, PERF_TAP_W, PERF_FOOT_H)) return HIT_TAP;

  return HIT_NONE;
}

export function hitTestM32Overlay(x: number, y: number, state: MorseMiniState): number {
  if (state.openOverlay === OVERLAY_MIDI_SETTINGS) {
    const px = MIDI_MODAL_X;
    const py = MIDI_MODAL_Y;
    if (!pointInRect(x, y, px, py, MIDI_MODAL_W, MIDI_MODAL_H)) return HIT_NONE;

    // Header buttons
    if (pointInRect(x, y, px + MIDI_MODAL_W - 34, py + 12, 24, 24)) return HIT_MIDI_CLOSE;
    if (pointInRect(x, y, px + MIDI_MODAL_W - 134, py + 12, 92, 24)) return HIT_MIDI_ENABLE;
    if (state.midi.learnStatus === LEARN_ARMED && pointInRect(x, y, px + MIDI_MODAL_W - 230, py + 50, 100, 22)) {
      return HIT_MIDI_LEARN_CANCEL;
    }

    // 6 Tabs (y = py + 48, h = 28)
    const tabW = 142;
    for (let t = 0; t < NUM_MIDI_TABS; t++) {
      if (pointInRect(x, y, px + 14 + t * (tabW + 4), py + 48, tabW, 28)) {
        return HIT_MIDI_TAB_BASE + t;
      }
    }

    const tab = state.midi.activeMidiTab;
    const bodyY = py + 88;

    if (tab === MIDI_TAB_ASSIGN || tab === MIDI_TAB_EXPR || tab === MIDI_TAB_FOOT) {
      // Left Slot List (12 visible rows, x = px + 14, w = 360)
      for (let r = 0; r < 12; r++) {
        if (pointInRect(x, y, px + 14, bodyY + 24 + r * 30, 360, 26)) {
          return HIT_MIDI_SLOT_BASE + r;
        }
      }
      // Add Slot button at bottom-left
      if (pointInRect(x, y, px + 14, py + MIDI_MODAL_H - 40, 110, 26)) return HIT_MIDI_SLOT_ADD;

      // Right Inspector Card (x = px + 390, w = 496)
      const rx = px + 390;
      if (tab === MIDI_TAB_ASSIGN) {
        if (pointInRect(x, y, rx + 110, bodyY + 34, 30, 26)) return HIT_MIDI_TARGET_PREV;
        if (pointInRect(x, y, rx + 356, bodyY + 34, 30, 26)) return HIT_MIDI_TARGET_NEXT;
        if (pointInRect(x, y, rx + 110, bodyY + 74, 30, 26)) return HIT_MIDI_CC_DEC;
        if (pointInRect(x, y, rx + 216, bodyY + 74, 30, 26)) return HIT_MIDI_CC_INC;
        if (pointInRect(x, y, rx + 340, bodyY + 74, 30, 26)) return HIT_MIDI_SLOT_CH_DEC;
        if (pointInRect(x, y, rx + 446, bodyY + 74, 30, 26)) return HIT_MIDI_SLOT_CH_INC;
        // 6 Mode buttons (2 rows of 3)
        for (let m = 0; m < NUM_MIDI_MODES; m++) {
          const col = m % 3;
          const row = Math.floor(m / 3);
          if (pointInRect(x, y, rx + 16 + col * 154, bodyY + 132 + row * 32, 146, 26)) {
            return HIT_MIDI_MODE_BASE + m;
          }
        }
        if (pointInRect(x, y, rx + 16, bodyY + 218, 176, 32)) return HIT_MIDI_LEARN_BTN;
        if (pointInRect(x, y, rx + 204, bodyY + 218, 110, 32)) return HIT_MIDI_LEARN_CANCEL;
        if (pointInRect(x, y, rx + 326, bodyY + 218, 152, 32)) return HIT_MIDI_SLOT_CLEAR;
      } else if (tab === MIDI_TAB_EXPR) {
        if (pointInRect(x, y, rx + 110, bodyY + 34, 30, 26)) return HIT_MIDI_MIN_DEC;
        if (pointInRect(x, y, rx + 204, bodyY + 34, 30, 26)) return HIT_MIDI_MIN_INC;
        if (pointInRect(x, y, rx + 340, bodyY + 34, 30, 26)) return HIT_MIDI_MAX_DEC;
        if (pointInRect(x, y, rx + 434, bodyY + 34, 30, 26)) return HIT_MIDI_MAX_INC;
        for (let c = 0; c < NUM_MIDI_CURVES; c++) {
          if (pointInRect(x, y, rx + 16 + c * 116, bodyY + 86, 110, 28)) {
            return HIT_MIDI_CURVE_BASE + c;
          }
        }
        if (pointInRect(x, y, rx + 16, bodyY + 130, 224, 30)) return HIT_MIDI_INVERT;
        if (pointInRect(x, y, rx + 252, bodyY + 130, 226, 30)) return HIT_MIDI_PICKUP;
      } else if (tab === MIDI_TAB_FOOT) {
        if (pointInRect(x, y, rx + 110, bodyY + 34, 30, 26)) return HIT_MIDI_TARGET_PREV;
        if (pointInRect(x, y, rx + 356, bodyY + 34, 30, 26)) return HIT_MIDI_TARGET_NEXT;
        if (pointInRect(x, y, rx + 110, bodyY + 74, 30, 26)) return HIT_MIDI_CC_DEC;
        if (pointInRect(x, y, rx + 216, bodyY + 74, 30, 26)) return HIT_MIDI_CC_INC;
        for (let m = 1; m < NUM_MIDI_MODES; m++) {
          const idx = m - 1;
          const col = idx % 3;
          const row = Math.floor(idx / 3);
          if (pointInRect(x, y, rx + 16 + col * 154, bodyY + 132 + row * 34, 146, 28)) {
            return HIT_MIDI_MODE_BASE + m;
          }
        }
        if (pointInRect(x, y, rx + 16, bodyY + 218, 220, 32)) return HIT_MIDI_LEARN_BTN;
        if (pointInRect(x, y, rx + 248, bodyY + 218, 220, 32)) return HIT_MIDI_SLOT_CLEAR;
      }
      return HIT_POPOVER_BODY;
    }

    if (tab === MIDI_TAB_PGM) {
      if (pointInRect(x, y, px + 24, bodyY + 24, 240, 32)) return HIT_MIDI_PGM_ENABLE;
      if (pointInRect(x, y, px + 420, bodyY + 24, 32, 32)) return HIT_MIDI_CH_DEC;
      if (pointInRect(x, y, px + 548, bodyY + 24, 32, 32)) return HIT_MIDI_CH_INC;
      return HIT_POPOVER_BODY;
    }

    if (tab === MIDI_TAB_MONITOR) {
      if (pointInRect(x, y, px + MIDI_MODAL_W - 134, bodyY + 10, 114, 26)) return HIT_MIDI_MONITOR_CLEAR;
      return HIT_POPOVER_BODY;
    }

    if (tab === MIDI_TAB_PROFILES) {
      for (let p = 0; p < NUM_MIDI_PROFILES; p++) {
        const col = p % 2;
        const row = Math.floor(p / 2);
        const bx = px + 20 + col * 436;
        const by = bodyY + 24 + row * 102;
        if (pointInRect(x, y, bx, by, 424, 88)) {
          return HIT_MIDI_PROFILE_BASE + p;
        }
      }
      return HIT_POPOVER_BODY;
    }

    return HIT_POPOVER_BODY;
  }

  if (state.openOverlay === OVERLAY_PERF_LOCK) {
    const px = LOCK_MODAL_X;
    const py = LOCK_MODAL_Y;
    if (!pointInRect(x, y, px, py, LOCK_MODAL_W, LOCK_MODAL_H)) return HIT_NONE;
    if (pointInRect(x, y, px + LOCK_MODAL_W - 34, py + 12, 24, 24)) return HIT_LOCK_CLOSE;

    for (let i = 0; i < 8; i++) {
      const col = i % 4;
      const row = Math.floor(i / 4);
      const bx = px + 20 + col * 142;
      const by = py + 84 + row * 94;
      if (pointInRect(x, y, bx, by, 132, 78)) {
        return HIT_LOCK_ITEM_BASE + i;
      }
    }
    if (pointInRect(x, y, px + 20, py + LOCK_MODAL_H - 48, 110, 30)) return HIT_LOCK_ALL;
    if (pointInRect(x, y, px + 140, py + LOCK_MODAL_H - 48, 110, 30)) return HIT_LOCK_CLEAR;
    if (pointInRect(x, y, px + LOCK_MODAL_W - 110, py + LOCK_MODAL_H - 48, 90, 30)) return HIT_LOCK_CLOSE;
    return HIT_POPOVER_BODY;
  }

  if (state.openOverlay === OVERLAY_USER_PRESETS) {
    const px = USER_MODAL_X;
    const py = USER_MODAL_Y;
    if (!pointInRect(x, y, px, py, USER_MODAL_W, USER_MODAL_H)) return HIT_NONE;
    if (pointInRect(x, y, px + USER_MODAL_W - 34, py + 12, 24, 24)) return HIT_USER_CLOSE;
    if (pointInRect(x, y, px + 18, py + 50, 196, 28)) return HIT_USER_SAVE_NEW;
    if (pointInRect(x, y, px + 224, py + 50, 140, 28)) return HIT_USER_FAV_FILTER;

    if (state.midi.userPresetConfirmDeleteIdx >= 0) {
      if (pointInRect(x, y, px + USER_MODAL_W - 210, py + USER_MODAL_H - 46, 98, 28)) return HIT_USER_CONFIRM_DEL_YES;
      if (pointInRect(x, y, px + USER_MODAL_W - 102, py + USER_MODAL_H - 46, 84, 28)) return HIT_USER_CONFIRM_DEL_NO;
    }

    let visRow = 0;
    for (let i = 0; i < state.midi.userPresetCount && visRow < 8; i++) {
      if (state.midi.userPresetFavoritesOnly !== 0 && state.midi.userPresetFav[i] === 0) continue;
      const ry = py + 92 + visRow * 36;
      if (pointInRect(x, y, px + 18, ry, 30, 28)) return HIT_USER_FAV_BASE + i;
      if (pointInRect(x, y, px + 54, ry, 370, 28)) return HIT_USER_LOAD_BASE + i;
      if (pointInRect(x, y, px + 432, ry, 68, 28)) return HIT_USER_LOAD_BASE + i;
      if (pointInRect(x, y, px + 506, ry, 68, 28)) return HIT_USER_DUP_BASE + i;
      if (pointInRect(x, y, px + 580, ry, 68, 28)) return HIT_USER_REN_BASE + i;
      if (pointInRect(x, y, px + 654, ry, 68, 28)) return HIT_USER_DEL_BASE + i;
      visRow += 1;
    }
    return HIT_POPOVER_BODY;
  }

  return HIT_NONE;
}

export function handleM32OverlayClick(state: MorseMiniState, target: number): boolean {
  const m = state.midi;

  if (state.openOverlay === OVERLAY_MIDI_SETTINGS) {
    if (target === HIT_MIDI_CLOSE) {
      state.openOverlay = OVERLAY_NONE;
      state.markFullDirty();
      return true;
    }
    if (target === HIT_MIDI_ENABLE) {
      m.midiEnabled = m.midiEnabled !== 0 ? 0 : 1;
      state.events.pushMidiConfigChanged(m.activeProfileId, -1);
      state.markFullDirty();
      return true;
    }
    if (target === HIT_MIDI_PGM_ENABLE) {
      m.programChangeEnabled = m.programChangeEnabled !== 0 ? 0 : 1;
      state.events.pushMidiConfigChanged(m.activeProfileId, -1);
      state.markFullDirty();
      return true;
    }
    if (target === HIT_MIDI_CH_DEC || target === HIT_MIDI_CH_INC) {
      const d = target === HIT_MIDI_CH_INC ? 1 : -1;
      m.channelFilter = (m.channelFilter + d + 17) % 17;
      state.events.pushMidiConfigChanged(m.activeProfileId, -1);
      state.markFullDirty();
      return true;
    }
    if (target >= HIT_MIDI_TAB_BASE && target < HIT_MIDI_TAB_BASE + NUM_MIDI_TABS) {
      m.activeMidiTab = target - HIT_MIDI_TAB_BASE;
      state.markFullDirty();
      return true;
    }
    if (target >= HIT_MIDI_SLOT_BASE && target < HIT_MIDI_SLOT_BASE + 12) {
      m.selectedSlotIndex = target - HIT_MIDI_SLOT_BASE;
      state.markFullDirty();
      return true;
    }

    const sIdx = clampRange(m.selectedSlotIndex, 0, MAX_MIDI_SLOTS - 1);

    if (target === HIT_MIDI_SLOT_ADD) {
      for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
        if (m.slotEnabled[i] === 0) {
          m.setSlot(i, 1, 0, clampRange(30 + i, 0, 119), MIDI_TARGET_PARAMETER, 108, MIDI_MODE_DIRECT, MIDI_CURVE_LINEAR, 0, 0, 0.0, 1.0);
          m.selectedSlotIndex = i;
          state.events.pushMidiConfigChanged(m.activeProfileId, i);
          state.markFullDirty();
          return true;
        }
      }
      return true;
    }

    if (target === HIT_MIDI_TARGET_PREV || target === HIT_MIDI_TARGET_NEXT) {
      const curIdx = findCycleIndex(m.slotTargetKind[sIdx], m.slotTargetId[sIdx]);
      const delta = target === HIT_MIDI_TARGET_NEXT ? 1 : -1;
      const nextIdx = (curIdx + delta + CYCLE_TARGET_IDS.length) % CYCLE_TARGET_IDS.length;
      const nextKind = CYCLE_TARGET_KINDS[nextIdx];
      const nextId = CYCLE_TARGET_IDS[nextIdx];
      m.slotEnabled[sIdx] = 1;
      m.slotTargetKind[sIdx] = nextKind;
      m.slotTargetId[sIdx] = nextId;
      if (nextKind === MIDI_TARGET_ACTION && m.slotMode[sIdx] === MIDI_MODE_DIRECT) {
        m.slotMode[sIdx] = MIDI_MODE_TRIGGER;
      } else if (nextKind === MIDI_TARGET_PARAMETER && nextId === 112) {
        m.slotMinNorm[sIdx] = MIDI_OUTPUT_SAFE_MIN_NORM;
        m.slotMaxNorm[sIdx] = MIDI_OUTPUT_SAFE_MAX_NORM;
        m.slotPickup[sIdx] = 1;
      }
      state.events.pushMidiConfigChanged(m.activeProfileId, sIdx);
      state.markFullDirty();
      return true;
    }

    if (target === HIT_MIDI_CC_DEC || target === HIT_MIDI_CC_INC) {
      const delta = target === HIT_MIDI_CC_INC ? 1 : -1;
      m.slotEnabled[sIdx] = 1;
      m.slotCc[sIdx] = (m.slotCc[sIdx] + delta + 120) % 120; // Strictly 0..119 (never 120..127!)
      state.events.pushMidiConfigChanged(m.activeProfileId, sIdx);
      state.markFullDirty();
      return true;
    }

    if (target === HIT_MIDI_SLOT_CH_DEC || target === HIT_MIDI_SLOT_CH_INC) {
      const delta = target === HIT_MIDI_SLOT_CH_INC ? 1 : -1;
      m.slotEnabled[sIdx] = 1;
      m.slotChannel[sIdx] = (m.slotChannel[sIdx] + delta + 17) % 17;
      state.events.pushMidiConfigChanged(m.activeProfileId, sIdx);
      state.markFullDirty();
      return true;
    }

    if (target >= HIT_MIDI_MODE_BASE && target < HIT_MIDI_MODE_BASE + NUM_MIDI_MODES) {
      m.slotEnabled[sIdx] = 1;
      m.slotMode[sIdx] = target - HIT_MIDI_MODE_BASE;
      state.events.pushMidiConfigChanged(m.activeProfileId, sIdx);
      state.markFullDirty();
      return true;
    }

    if (target >= HIT_MIDI_CURVE_BASE && target < HIT_MIDI_CURVE_BASE + NUM_MIDI_CURVES) {
      m.slotEnabled[sIdx] = 1;
      m.slotCurve[sIdx] = target - HIT_MIDI_CURVE_BASE;
      state.events.pushMidiConfigChanged(m.activeProfileId, sIdx);
      state.markFullDirty();
      return true;
    }

    if (target === HIT_MIDI_INVERT) {
      m.slotInvert[sIdx] = m.slotInvert[sIdx] !== 0 ? 0 : 1;
      state.events.pushMidiConfigChanged(m.activeProfileId, sIdx);
      state.markFullDirty();
      return true;
    }

    if (target === HIT_MIDI_PICKUP) {
      m.slotPickup[sIdx] = m.slotPickup[sIdx] !== 0 ? 0 : 1;
      state.events.pushMidiConfigChanged(m.activeProfileId, sIdx);
      state.markFullDirty();
      return true;
    }

    if (target === HIT_MIDI_MIN_DEC || target === HIT_MIDI_MIN_INC) {
      const delta = target === HIT_MIDI_MIN_INC ? 0.05 : -0.05;
      m.slotMinNorm[sIdx] = clampRange(Math.round((m.slotMinNorm[sIdx] + delta) * 20.0) / 20.0, 0.0, 1.0);
      state.events.pushMidiConfigChanged(m.activeProfileId, sIdx);
      state.markFullDirty();
      return true;
    }

    if (target === HIT_MIDI_MAX_DEC || target === HIT_MIDI_MAX_INC) {
      const delta = target === HIT_MIDI_MAX_INC ? 0.05 : -0.05;
      m.slotMaxNorm[sIdx] = clampRange(Math.round((m.slotMaxNorm[sIdx] + delta) * 20.0) / 20.0, 0.0, 1.0);
      state.events.pushMidiConfigChanged(m.activeProfileId, sIdx);
      state.markFullDirty();
      return true;
    }

    if (target === HIT_MIDI_LEARN_BTN) {
      const hasSlotTarget = m.slotTargetKind[sIdx] !== MIDI_TARGET_NONE && m.slotTargetId[sIdx] !== 0;
      const kind = hasSlotTarget ? m.slotTargetKind[sIdx] : MIDI_TARGET_PARAMETER;
      const tid = hasSlotTarget ? m.slotTargetId[sIdx] : 108;
      const mode = m.slotMode[sIdx];
      m.armLearn(kind, tid, mode);
      state.events.pushMidiLearnCmd(1, kind, tid, mode);
      state.markFullDirty();
      return true;
    }

    if (target === HIT_MIDI_LEARN_CANCEL) {
      m.cancelLearn();
      state.events.pushMidiLearnCmd(0, 0, 0, 0);
      state.markFullDirty();
      return true;
    }

    if (target === HIT_MIDI_SLOT_CLEAR) {
      m.slotEnabled[sIdx] = 0;
      state.events.pushMidiConfigChanged(m.activeProfileId, sIdx);
      state.markFullDirty();
      return true;
    }

    if (target === HIT_MIDI_MONITOR_CLEAR) {
      m.clearMonitor();
      state.markFullDirty();
      return true;
    }

    if (target >= HIT_MIDI_PROFILE_BASE && target < HIT_MIDI_PROFILE_BASE + NUM_MIDI_PROFILES) {
      const pid = target - HIT_MIDI_PROFILE_BASE;
      m.loadBuiltinProfile(pid);
      state.events.pushMidiConfigChanged(pid, -1);
      state.markFullDirty();
      return true;
    }

    return true;
  }

  if (state.openOverlay === OVERLAY_PERF_LOCK) {
    if (target === HIT_LOCK_CLOSE) {
      state.openOverlay = OVERLAY_NONE;
      state.markFullDirty();
      return true;
    }
    if (target >= HIT_LOCK_ITEM_BASE && target < HIT_LOCK_ITEM_BASE + 8) {
      const bit = 1 << (target - HIT_LOCK_ITEM_BASE);
      m.perfLockMask = m.perfLockMask ^ bit;
      state.events.pushPerfLockChanged(m.perfLockMask, state.getUiFlagsBitmask());
      state.markFullDirty();
      return true;
    }
    if (target === HIT_LOCK_ALL) {
      m.perfLockMask = PERF_LOCK_ALL;
      state.events.pushPerfLockChanged(m.perfLockMask, state.getUiFlagsBitmask());
      state.markFullDirty();
      return true;
    }
    if (target === HIT_LOCK_CLEAR) {
      m.perfLockMask = 0;
      state.events.pushPerfLockChanged(m.perfLockMask, state.getUiFlagsBitmask());
      state.markFullDirty();
      return true;
    }
    return true;
  }

  if (state.openOverlay === OVERLAY_USER_PRESETS) {
    if (target === HIT_USER_CLOSE) {
      m.userPresetConfirmDeleteIdx = -1;
      state.openOverlay = OVERLAY_NONE;
      state.markFullDirty();
      return true;
    }
    if (target === HIT_USER_SAVE_NEW) {
      const num = m.userPresetCount + 1;
      const newName = `USER PATTERN ${num}`;
      const idx = m.saveNewUserPreset(newName, state.activeLength, state.bpm, state.divisionIndex, state.presetIndex);
      if (idx >= 0) {
        state.events.pushUserPresetAction(1, idx); // 1 = Save Current
      }
      state.markFullDirty();
      return true;
    }
    if (target === HIT_USER_FAV_FILTER) {
      m.userPresetFavoritesOnly = m.userPresetFavoritesOnly !== 0 ? 0 : 1;
      state.markFullDirty();
      return true;
    }
    if (target === HIT_USER_CONFIRM_DEL_YES && m.userPresetConfirmDeleteIdx >= 0) {
      const idx = m.userPresetConfirmDeleteIdx;
      m.deleteUserPreset(idx);
      state.events.pushUserPresetAction(4, idx); // 4 = Delete Confirmed
      state.markFullDirty();
      return true;
    }
    if (target === HIT_USER_CONFIRM_DEL_NO) {
      m.userPresetConfirmDeleteIdx = -1;
      state.markFullDirty();
      return true;
    }
    if (target >= HIT_USER_FAV_BASE && target < HIT_USER_FAV_BASE + 12) {
      const idx = target - HIT_USER_FAV_BASE;
      if (idx < m.userPresetCount) {
        m.userPresetFav[idx] = m.userPresetFav[idx] !== 0 ? 0 : 1;
        state.events.pushUserPresetAction(5, idx); // 5 = Favorite Toggle
        state.markFullDirty();
      }
      return true;
    }
    if (target >= HIT_USER_LOAD_BASE && target < HIT_USER_LOAD_BASE + 12) {
      const idx = target - HIT_USER_LOAD_BASE;
      if (idx < m.userPresetCount) {
        m.userPresetSelected = idx;
        m.userPresetConfirmDeleteIdx = -1;
        const baseFac = clampRange(m.userPresetBaseFactory[idx], 0, NUM_FACTORY_PRESETS - 1);
        state.presetIndex = baseFac;
        state.presetModified = 0;
        state.events.pushUserPresetAction(2, idx); // 2 = Load User Preset
        state.openOverlay = OVERLAY_NONE;
        state.markFullDirty();
      }
      return true;
    }
    if (target >= HIT_USER_DUP_BASE && target < HIT_USER_DUP_BASE + 12) {
      const idx = target - HIT_USER_DUP_BASE;
      const newIdx = m.duplicateUserPreset(idx);
      if (newIdx >= 0) {
        state.events.pushUserPresetAction(3, idx); // 3 = Duplicate source slot idx
      }
      state.markFullDirty();
      return true;
    }
    if (target >= HIT_USER_REN_BASE && target < HIT_USER_REN_BASE + 12) {
      const idx = target - HIT_USER_REN_BASE;
      if (idx < m.userPresetCount) {
        const cur = m.userPresetNames[idx];
        m.userPresetNames[idx] = cur.indexOf('LIVE') >= 0 ? `STAGE PRESET ${idx + 1}` : `${cur.slice(0, 14)} LIVE`;
        state.events.pushUserPresetAction(6, idx); // 6 = Rename
        state.markFullDirty();
      }
      return true;
    }
    if (target >= HIT_USER_DEL_BASE && target < HIT_USER_DEL_BASE + 12) {
      const idx = target - HIT_USER_DEL_BASE;
      if (idx < m.userPresetCount) {
        // Explicit 2-step delete confirmation — NEVER deletes on first click!
        m.userPresetConfirmDeleteIdx = idx;
        state.markFullDirty();
      }
      return true;
    }
    return true;
  }

  return false;
}
