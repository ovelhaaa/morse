/**
 * MORSE M3.2 — Performance Mode & MIDI / Lock / User Preset Overlays Renderer
 * (100% GeaStack-strict vector rendering into RenderCommandBuffer)
 */

import {
  RenderCommandBuffer,
  TEXT_ALIGN_CENTER,
  TEXT_ALIGN_LEFT,
  TEXT_ALIGN_RIGHT,
} from '../geapanel/RenderCommandBuffer';
import {
  drawEnvelopePlot,
  drawHardwareButton,
  drawHardwareKnob,
  drawNumericDisplay,
  drawPanelCard,
} from '../geapanel/Widgets';
import {
  RADIUS_CARD,
  RADIUS_CONTROL,
  RADIUS_PAD,
  RADIUS_POPOVER,
  TOKEN_AMBER,
  TOKEN_AMBER_DARK_BG,
  TOKEN_BORDER_LIGHT,
  TOKEN_BORDER_STRONG,
  TOKEN_DARK_BORDER,
  TOKEN_DARK_PANEL,
  TOKEN_GRAPHITE_HOVER,
  TOKEN_GRAPHITE_PANEL,
  TOKEN_GREEN,
  TOKEN_ORANGE,
  TOKEN_ORANGE_DARK_BG,
  TOKEN_ORANGE_LIT,
  TOKEN_ORANGE_PRESSED,
  TOKEN_POPOVER_SHADOW,
  TOKEN_RED,
  TOKEN_RED_DARK_BG,
  TOKEN_SCRIM,
  TOKEN_SURFACE_LIGHT,
  TOKEN_TEXT_DARK,
  TOKEN_TEXT_DARK_MUTED,
  TOKEN_TEXT_LIGHT,
  TOKEN_TEXT_SECONDARY,
} from '../geapanel/ThemeTokens';
import { clampRange } from '../geapanel/Geometry';
import { ENVELOPE_CURVE_POINTS } from '../core/MorseEnvelopePreview';
import {
  ACCENT_LEVEL_THRESHOLD,
  DRAG_BPM_ID,
  MorseMiniState,
  OVERLAY_MIDI_SETTINGS,
  OVERLAY_PERF_LOCK,
  OVERLAY_USER_PRESETS,
  PARAM_DEPTH,
  PARAM_GATE,
  PARAM_MIX,
  PARAM_SWING,
  VISIBLE_STEPS,
  VST3_PARAM_DEPTH,
  VST3_PARAM_GATE,
  VST3_PARAM_MIX,
  VST3_PARAM_SWING,
  formatOneDecimal,
  getChainModeLabel,
  getDivisionLabel,
  getFactoryPresetName,
  getStereoModeLabel,
} from '../core/MorseMiniState';
import {
  LEARN_ARMED,
  LEARN_CANCELLED,
  LEARN_CAPTURED,
  LEARN_REJECTED_RESERVED,
  LEARN_UNSUPPORTED_BY_HOST,
  MAX_MIDI_SLOTS,
  MIDI_ACTION_SELECT_BANK_A,
  MIDI_ACTION_SELECT_BANK_B,
  MIDI_ACTION_TAP_TEMPO,
  MIDI_ACTION_TOGGLE_BANK_AB,
  MIDI_ACTION_TOGGLE_BYPASS,
  MIDI_SRC_HOST_AUTOMATION,
  MIDI_SRC_HOST_PARAM_CHANGE,
  MIDI_SRC_PROGRAM_CHANGE,
  MIDI_TAB_ASSIGN,
  MIDI_TAB_EXPR,
  MIDI_TAB_FOOT,
  MIDI_TAB_MONITOR,
  MIDI_TAB_PGM,
  MIDI_TAB_PROFILES,
  MIDI_TARGET_ACTION,
  MIDI_TARGET_PARAMETER,
  NUM_MIDI_CURVES,
  NUM_MIDI_MODES,
  NUM_MIDI_PROFILES,
  NUM_MIDI_TABS,
  applyMidiCurveTs,
  getMidiCurveLabel,
  getMidiModeLabel,
  getMidiProfileDesc,
  getMidiProfileName,
  getMidiSourceLabel,
  getMidiTargetLabel,
  getPerfLockLabel,
} from './MorseMidiModel';
import {
  EDITOR_BASE_HEIGHT,
  EDITOR_BASE_WIDTH,
  HIT_BANK_A,
  HIT_BANK_B,
  HIT_BPM,
  HIT_BYPASS,
  HIT_DIVISION,
  HIT_DIV_NEXT,
  HIT_DIV_PREV,
  HIT_KNOB_BASE,
  HIT_LOCK_BTN,
  HIT_LOCK_ITEM_BASE,
  HIT_MIDI_BTN,
  HIT_MIDI_CURVE_BASE,
  HIT_MIDI_MODE_BASE,
  HIT_MIDI_PROFILE_BASE,
  HIT_MIDI_SLOT_BASE,
  HIT_MIDI_TAB_BASE,
  HIT_PERF_LOCK_GRID,
  HIT_PERF_TOGGLE,
  HIT_PRESET_MENU,
  HIT_PRESET_NEXT,
  HIT_PRESET_PREV,
  HIT_SYNC,
  HIT_TAP,
  HIT_USER_BTN,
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
  PERF_CLOCK_H,
  PERF_CLOCK_W,
  PERF_CLOCK_X,
  PERF_CLOCK_Y,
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
  PERF_ENV_H,
  PERF_ENV_W,
  PERF_ENV_X,
  PERF_ENV_Y,
  PERF_FOOT_H,
  PERF_FOOT_Y,
  PERF_HEADER_H,
  PERF_KNOBS_H,
  PERF_KNOBS_W,
  PERF_KNOBS_X,
  PERF_KNOBS_Y,
  PERF_KNOB_CY,
  PERF_KNOB_VIS_R,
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
  PERF_VIS_H,
  PERF_VIS_W,
  PERF_VIS_X,
  PERF_VIS_Y,
  USER_MODAL_H,
  USER_MODAL_W,
  USER_MODAL_X,
  USER_MODAL_Y,
  getPerfKnobCx,
} from '../layout/MorseLayout';

function getMidiTabLabel(t: number): string {
  if (t === MIDI_TAB_ASSIGN) return 'ASSIGN';
  if (t === MIDI_TAB_EXPR) return 'EXPRESSION';
  if (t === MIDI_TAB_FOOT) return 'FOOTSWITCH';
  if (t === MIDI_TAB_PGM) return 'PGM CHANGE';
  if (t === MIDI_TAB_MONITOR) return 'MIDI MONITOR';
  return 'PROFILES';
}

export function renderPerformanceMode(state: MorseMiniState, cmd: RenderCommandBuffer): void {
  const m = state.midi;
  const bypassed = state.bypass !== 0;
  const playing = state.isPlaying !== 0;
  const lockCount = m.countPerformanceLocks();

  cmd.clear(0x141618ff, EDITOR_BASE_WIDTH, EDITOR_BASE_HEIGHT);

  // =========================================================================
  // STAGE HEADER (y = 0..72)
  // =========================================================================
  cmd.fillRect(0, 0, EDITOR_BASE_WIDTH, PERF_HEADER_H, TOKEN_GRAPHITE_PANEL);
  cmd.drawLine(0, PERF_HEADER_H, EDITOR_BASE_WIDTH, PERF_HEADER_H, 1.4, TOKEN_DARK_BORDER);

  // Brand emblem & LIVE STAGE tag
  cmd.fillRoundedRect(16, 16, 36, 40, 5, TOKEN_DARK_PANEL);
  cmd.strokeRoundedRect(16, 16, 36, 40, 5, 1.2, TOKEN_ORANGE);
  cmd.fillRoundedRect(22, 24, 11, 4, 2, TOKEN_ORANGE);
  cmd.fillRoundedRect(35, 24, 11, 4, 2, TOKEN_ORANGE);
  cmd.fillRoundedRect(24, 34, 20, 4, 2, TOKEN_ORANGE_LIT);
  cmd.fillCircle(24, 46, 2.3, TOKEN_TEXT_SECONDARY);
  cmd.fillCircle(34, 46, 2.3, TOKEN_TEXT_SECONDARY);
  cmd.fillCircle(44, 46, 2.3, TOKEN_ORANGE);

  cmd.drawText('MORSE', 62, 34, 18, TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, 1);
  cmd.drawText('PERFORMANCE', 62, 50, 9.5, TOKEN_ORANGE_LIT, TEXT_ALIGN_LEFT, 1);

  // Huge Preset Navigation
  drawHardwareButton(
    cmd, PERF_PST_PREV_X, PERF_PST_PREV_Y, PERF_PST_PREV_W, PERF_PST_PREV_H, '< PREV',
    false, state.hoverTarget === HIT_PRESET_PREV, false, TOKEN_ORANGE, 11, RADIUS_CONTROL, true, 0
  );
  cmd.fillRoundedRect(PERF_PST_BOX_X, PERF_PST_BOX_Y, PERF_PST_BOX_W, PERF_PST_BOX_H, RADIUS_CONTROL, TOKEN_DARK_PANEL);
  cmd.strokeRoundedRect(
    PERF_PST_BOX_X, PERF_PST_BOX_Y, PERF_PST_BOX_W, PERF_PST_BOX_H, RADIUS_CONTROL, 1.4,
    state.hoverTarget === HIT_PRESET_MENU ? TOKEN_ORANGE : TOKEN_DARK_BORDER
  );
  const title = state.presetModified !== 0
    ? `${getFactoryPresetName(state.presetIndex)} *`
    : getFactoryPresetName(state.presetIndex);
  cmd.drawText(title, PERF_PST_BOX_X + PERF_PST_BOX_W * 0.5, PERF_PST_BOX_Y + 25, 14, state.presetModified !== 0 ? TOKEN_AMBER : TOKEN_TEXT_LIGHT, TEXT_ALIGN_CENTER, 1);
  cmd.drawText(
    `PRESET ${state.presetIndex + 1}/16  |  ${getMidiProfileName(m.activeProfileId)}`,
    PERF_PST_BOX_X + PERF_PST_BOX_W * 0.5, PERF_PST_BOX_Y + 41, 8.2, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_CENTER, 1
  );
  drawHardwareButton(
    cmd, PERF_PST_NEXT_X, PERF_PST_NEXT_Y, PERF_PST_NEXT_W, PERF_PST_NEXT_H, 'NEXT >',
    false, state.hoverTarget === HIT_PRESET_NEXT, false, TOKEN_ORANGE, 11, RADIUS_CONTROL, true, 0
  );

  // Stage Utility Buttons: USER | LOCK | MIDI | EDIT
  drawHardwareButton(
    cmd, PERF_USER_X, PERF_USER_Y, PERF_USER_W, PERF_USER_H, 'USER',
    false, state.hoverTarget === HIT_USER_BTN, false, TOKEN_ORANGE, 10.5, RADIUS_CONTROL, true, 0
  );
  drawHardwareButton(
    cmd, PERF_LOCK_X, PERF_LOCK_Y, PERF_LOCK_W, PERF_LOCK_H,
    lockCount > 0 ? `LOCK ${lockCount}` : 'LOCK',
    lockCount > 0, state.hoverTarget === HIT_LOCK_BTN, false, TOKEN_AMBER, 10.5, RADIUS_CONTROL, true,
    lockCount > 0 ? TOKEN_TEXT_DARK : 0
  );
  const midiLearnArmed = m.learnStatus === LEARN_ARMED;
  drawHardwareButton(
    cmd, PERF_MIDI_X, PERF_MIDI_Y, PERF_MIDI_W, PERF_MIDI_H,
    midiLearnArmed ? 'LEARN...' : m.midiEnabled !== 0 ? 'MIDI ON' : 'MIDI OFF',
    midiLearnArmed || m.midiEnabled !== 0, state.hoverTarget === HIT_MIDI_BTN, false,
    midiLearnArmed ? TOKEN_AMBER : TOKEN_GREEN, 10.5, RADIUS_CONTROL, true,
    midiLearnArmed ? TOKEN_RED : m.monActivityFlash !== 0 ? TOKEN_GREEN : 0
  );
  drawHardwareButton(
    cmd, PERF_EDIT_X, PERF_EDIT_Y, PERF_EDIT_W, PERF_EDIT_H, 'EDIT MODE',
    true, state.hoverTarget === HIT_PERF_TOGGLE, false, TOKEN_ORANGE, 11, RADIUS_CONTROL, true, 0
  );

  // =========================================================================
  // ROW 1 — STAGE CLOCK & 4 OVERSIZED KNOBS (y = 82..280)
  // =========================================================================
  drawPanelCard(cmd, PERF_CLOCK_X, PERF_CLOCK_Y, PERF_CLOCK_W, PERF_CLOCK_H, RADIUS_CARD, TOKEN_GRAPHITE_PANEL, TOKEN_DARK_BORDER);
  cmd.drawText('TEMPO & SYNC', PERF_CLOCK_X + 14, PERF_CLOCK_Y + 18, 9.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
  cmd.fillCircle(PERF_CLOCK_X + PERF_CLOCK_W - 48, PERF_CLOCK_Y + 14.5, 3.5, playing ? TOKEN_GREEN : TOKEN_DARK_BORDER);
  cmd.drawText(playing ? 'RUN' : 'IDLE', PERF_CLOCK_X + PERF_CLOCK_W - 14, PERF_CLOCK_Y + 18, 9, playing ? TOKEN_GREEN : TOKEN_TEXT_SECONDARY, TEXT_ALIGN_RIGHT, 1);

  const syncLocked = state.hostSyncActive !== 0;
  drawNumericDisplay(
    cmd, PERF_BPM_X, PERF_BPM_Y, PERF_BPM_W, PERF_BPM_H,
    `${formatOneDecimal(state.bpm)} BPM`,
    syncLocked ? 'DAW HOST SYNC LOCKED' : 'INTERNAL CLOCK (DRAG / TAP)',
    syncLocked ? TOKEN_GREEN : TOKEN_ORANGE_LIT,
    state.hoverTarget === HIT_BPM || state.activeDragKnob === DRAG_BPM_ID,
    syncLocked,
    24
  );

  drawHardwareButton(
    cmd, PERF_SYNC_X, PERF_SYNC_Y, PERF_SYNC_W, PERF_SYNC_H,
    state.syncEnabled !== 0 ? 'SYNC ON' : 'INT CLK',
    state.syncEnabled !== 0, state.hoverTarget === HIT_SYNC, false,
    syncLocked ? TOKEN_GREEN : TOKEN_ORANGE, 10, RADIUS_CONTROL, true, 0
  );
  drawHardwareButton(cmd, PERF_DIV_PREV_X, PERF_DIV_PREV_Y, PERF_DIV_PREV_W, PERF_DIV_PREV_H, '<', false, state.hoverTarget === HIT_DIV_PREV, false, TOKEN_ORANGE, 14, RADIUS_CONTROL, true, 0);
  drawNumericDisplay(cmd, PERF_DIV_BOX_X, PERF_DIV_BOX_Y, PERF_DIV_BOX_W, PERF_DIV_BOX_H, getDivisionLabel(state.divisionIndex), 'DIV', TOKEN_TEXT_LIGHT, state.hoverTarget === HIT_DIVISION, false, 15);
  drawHardwareButton(cmd, PERF_DIV_NEXT_X, PERF_DIV_NEXT_Y, PERF_DIV_NEXT_W, PERF_DIV_NEXT_H, '>', false, state.hoverTarget === HIT_DIV_NEXT, false, TOKEN_ORANGE, 14, RADIUS_CONTROL, true, 0);

  cmd.drawText(
    `CHAIN ${getChainModeLabel(state.chainMode)}  |  ${state.activeLength} STEPS  |  ${getStereoModeLabel(state.stereoMode)}`,
    PERF_CLOCK_X + PERF_CLOCK_W * 0.5, PERF_CLOCK_Y + 184, 8.8, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_CENTER, 1
  );

  // 4 Oversized Stage Knobs
  drawPanelCard(cmd, PERF_KNOBS_X, PERF_KNOBS_Y, PERF_KNOBS_W, PERF_KNOBS_H, RADIUS_CARD, TOKEN_SURFACE_LIGHT, TOKEN_BORDER_LIGHT);
  cmd.drawText('LIVE PERFORMANCE CONTROLS', PERF_KNOBS_X + 16, PERF_KNOBS_Y + 18, 9.5, TOKEN_TEXT_DARK_MUTED, TEXT_ALIGN_LEFT, 1);
  cmd.drawText(
    m.monTotalMidiEvents > 0
      ? `MIDI EVENTS: ${m.monTotalMidiEvents}  |  HOST PARAMS: ${m.monTotalHostParamEvents}`
      : 'MIDI READY  |  CLICK MIDI TO CONFIGURE CC / EXPRESSION / FOOTSWITCHES',
    PERF_KNOBS_X + PERF_KNOBS_W - 16, PERF_KNOBS_Y + 18, 8.5, TOKEN_TEXT_DARK_MUTED, TEXT_ALIGN_RIGHT, 1
  );

  const stageKnobIdx = [PARAM_DEPTH, PARAM_GATE, PARAM_MIX, PARAM_SWING];
  const stageVstIds = [VST3_PARAM_DEPTH, VST3_PARAM_GATE, VST3_PARAM_MIX, VST3_PARAM_SWING];
  const fineNow = state.dragFineActive !== 0;

  for (let i = 0; i < 4; i++) {
    const kIdx = stageKnobIdx[i];
    const cx = getPerfKnobCx(i);
    const cy = PERF_KNOB_CY;
    const isLearningThis =
      m.learnStatus === LEARN_ARMED &&
      m.learnTargetKind === MIDI_TARGET_PARAMETER &&
      m.learnTargetId === stageVstIds[i];

    if (isLearningThis) {
      cmd.strokeCircle(cx, cy, PERF_KNOB_VIS_R + 10, 3.0, TOKEN_AMBER);
    }

    drawHardwareKnob(
      cmd, cx, cy, PERF_KNOB_VIS_R,
      state.getKnobValue(kIdx), state.getKnobLabel(kIdx), state.getKnobDisplayText(kIdx),
      true, state.hoverTarget === HIT_KNOB_BASE + kIdx, state.activeDragKnob === kIdx,
      false, false, -1.0, fineNow, 0
    );

    const cc = m.findCcForParam(stageVstIds[i]);
    if (isLearningThis) {
      cmd.fillRoundedRect(cx - 34, PERF_KNOBS_Y + 174, 68, 16, 3, TOKEN_AMBER);
      cmd.drawText('LEARNING', cx, PERF_KNOBS_Y + 185, 8, TOKEN_TEXT_DARK, TEXT_ALIGN_CENTER, 1);
    } else if (cc >= 0) {
      cmd.fillRoundedRect(cx - 26, PERF_KNOBS_Y + 174, 52, 16, 3, TOKEN_DARK_PANEL);
      cmd.drawText(`CC ${cc}`, cx, PERF_KNOBS_Y + 185, 8, TOKEN_ORANGE_LIT, TEXT_ALIGN_CENTER, 1);
    }
  }

  // =========================================================================
  // ROW 2 — LIVE ENVELOPE + COMPACT STEP MONITOR + LOCK GRID (y = 290..468)
  // =========================================================================
  drawPanelCard(cmd, PERF_VIS_X, PERF_VIS_Y, PERF_VIS_W, PERF_VIS_H, RADIUS_CARD, TOKEN_GRAPHITE_PANEL, TOKEN_DARK_BORDER);

  const bankTxt = state.playingBank === 0 ? 'PLAYING BANK A' : 'PLAYING BANK B';
  const pendTxt = state.pendingBank >= 0 && state.pendingBank !== state.playingBank
    ? `  ->  QUEUED BANK ${state.pendingBank === 0 ? 'A' : 'B'}`
    : '';
  cmd.drawText(`${bankTxt}${pendTxt}`, PERF_VIS_X + 16, PERF_VIS_Y + 21, 10.5, state.pendingBank >= 0 ? TOKEN_AMBER : TOKEN_GREEN, TEXT_ALIGN_LEFT, 1);

  drawHardwareButton(
    cmd, PERF_LOCK_GRID_X, PERF_LOCK_GRID_Y, PERF_LOCK_GRID_W, PERF_LOCK_GRID_H,
    m.lockGrid !== 0 ? 'GRID LOCKED' : 'GRID UNLOCKED',
    m.lockGrid !== 0, state.hoverTarget === HIT_PERF_LOCK_GRID, false,
    m.lockGrid !== 0 ? TOKEN_AMBER : TOKEN_GREEN, 8.8, RADIUS_CONTROL, true, 0
  );

  drawEnvelopePlot(
    cmd,
    PERF_ENV_X, PERF_ENV_Y, PERF_ENV_W, PERF_ENV_H,
    state.envelopeCache.curveL, state.envelopeCache.curveR, ENVELOPE_CURVE_POINTS,
    state.stereoMode !== 0, state.envelopeCache.stepGridFractions, state.activeLength,
    state.cycleProgress, playing, 'LIVE RHYTHM ENVELOPE',
    bypassed ? 'BYPASSED' : `${state.activeLength} STEPS`, bypassed, -1, -1
  );

  // Compact 16-step live monitor bar
  const offset = state.getVisibleStepOffset();
  const cellW = (PERF_STEPS_W - (VISIBLE_STEPS - 1) * 4) / VISIBLE_STEPS;
  for (let vis = 0; vis < VISIBLE_STEPS; vis++) {
    const absIdx = offset + vis;
    const sx = PERF_STEPS_X + vis * (cellW + 4);
    const inRange = absIdx < state.activeLength;
    const en = inRange && state.getStepEnabled(absIdx) !== 0;
    const lvl = inRange ? state.getStepLevel(absIdx) : 0.0;
    const isPlay = inRange && state.playheadStep === absIdx && state.playingBank === state.selectedBank;
    const bg = !inRange ? 0x1a1c1eff : en ? TOKEN_ORANGE_DARK_BG : TOKEN_DARK_PANEL;
    cmd.fillRoundedRect(sx, PERF_STEPS_Y, cellW, PERF_STEPS_H, RADIUS_PAD, bg);
    if (en) {
      const h = Math.max(5, lvl * (PERF_STEPS_H - 20));
      cmd.fillRoundedRect(sx + 4, PERF_STEPS_Y + PERF_STEPS_H - 3 - h, cellW - 8, h, 2, lvl >= ACCENT_LEVEL_THRESHOLD ? TOKEN_ORANGE_LIT : TOKEN_ORANGE);
    }
    cmd.strokeRoundedRect(
      sx, PERF_STEPS_Y, cellW, PERF_STEPS_H, RADIUS_PAD,
      isPlay ? 2.4 : 1.0,
      isPlay ? TOKEN_TEXT_LIGHT : en ? TOKEN_ORANGE_PRESSED : TOKEN_DARK_BORDER
    );
    cmd.drawText(`${absIdx + 1}`, sx + cellW * 0.5, PERF_STEPS_Y + 11.5, 8.5, isPlay ? TOKEN_TEXT_LIGHT : TOKEN_TEXT_SECONDARY, TEXT_ALIGN_CENTER, isPlay ? 1 : 0);
  }

  // =========================================================================
  // ROW 3 — GIANT STAGE FOOTSWITCH BAR (y = 478..604)
  // =========================================================================
  const bankAPlay = state.playingBank === 0;
  const bankBPlay = state.playingBank === 1;
  const bankAPend = state.pendingBank === 0 && !bankAPlay;
  const bankBPend = state.pendingBank === 1 && !bankBPlay;

  const bankACc =
    m.findCcForTarget(MIDI_TARGET_ACTION, MIDI_ACTION_SELECT_BANK_A) >= 0
      ? m.findCcForTarget(MIDI_TARGET_ACTION, MIDI_ACTION_SELECT_BANK_A)
      : m.findCcForTarget(MIDI_TARGET_PARAMETER, 115) >= 0
      ? m.findCcForTarget(MIDI_TARGET_PARAMETER, 115)
      : m.findCcForTarget(MIDI_TARGET_ACTION, MIDI_ACTION_TOGGLE_BANK_AB);
  const bankBCc =
    m.findCcForTarget(MIDI_TARGET_ACTION, MIDI_ACTION_SELECT_BANK_B) >= 0
      ? m.findCcForTarget(MIDI_TARGET_ACTION, MIDI_ACTION_SELECT_BANK_B)
      : m.findCcForTarget(MIDI_TARGET_PARAMETER, 115) >= 0
      ? m.findCcForTarget(MIDI_TARGET_PARAMETER, 115)
      : m.findCcForTarget(MIDI_TARGET_ACTION, MIDI_ACTION_TOGGLE_BANK_AB);
  const bypassCc =
    m.findCcForTarget(MIDI_TARGET_PARAMETER, 100) >= 0
      ? m.findCcForTarget(MIDI_TARGET_PARAMETER, 100)
      : m.findCcForTarget(MIDI_TARGET_ACTION, MIDI_ACTION_TOGGLE_BYPASS);
  const tapCc = m.findCcForTarget(MIDI_TARGET_ACTION, MIDI_ACTION_TAP_TEMPO);

  drawStageFootswitch(
    cmd, PERF_BANK_A_X, PERF_BANK_A_W, 'BANK A',
    bankAPlay ? 'PLAYING NOW' : bankAPend ? 'QUEUED NEXT BAR' : bankACc >= 0 ? `CLICK / MIDI CC${bankACc}` : 'CLICK TO SELECT',
    state.selectedBank === 0, bankAPend, state.hoverTarget === HIT_BANK_A,
    TOKEN_ORANGE, bankAPlay ? TOKEN_GREEN : bankAPend ? TOKEN_AMBER : TOKEN_DARK_BORDER
  );

  drawStageFootswitch(
    cmd, PERF_BANK_B_X, PERF_BANK_B_W, 'BANK B',
    bankBPlay ? 'PLAYING NOW' : bankBPend ? 'QUEUED NEXT BAR' : bankBCc >= 0 ? `CLICK / MIDI CC${bankBCc}` : 'CLICK TO SELECT',
    state.selectedBank === 1, bankBPend, state.hoverTarget === HIT_BANK_B,
    TOKEN_AMBER, bankBPlay ? TOKEN_GREEN : bankBPend ? TOKEN_ORANGE : TOKEN_DARK_BORDER
  );

  drawStageFootswitch(
    cmd, PERF_BYPASS_X, PERF_BYPASS_W, bypassed ? 'BYPASSED' : 'ACTIVE',
    bypassed ? 'DRY SIGNAL PASS-THROUGH' : bypassCc >= 0 ? `EFFECT ENGAGED (CC${bypassCc})` : 'EFFECT ENGAGED',
    bypassed, false, state.hoverTarget === HIT_BYPASS,
    TOKEN_RED, bypassed ? TOKEN_RED : TOKEN_GREEN
  );

  drawStageFootswitch(
    cmd, PERF_TAP_X, PERF_TAP_W, 'TAP TEMPO',
    state.syncEnabled !== 0
      ? 'DISABLE SYNC FOR TAP'
      : tapCc >= 0
      ? `${formatOneDecimal(state.internalBpm)} BPM (CC${tapCc})`
      : `${formatOneDecimal(state.internalBpm)} BPM`,
    state.pressedTarget === HIT_TAP, false, state.hoverTarget === HIT_TAP,
    TOKEN_ORANGE_PRESSED, state.syncEnabled === 0 ? TOKEN_ORANGE_LIT : TOKEN_DARK_BORDER
  );
}

function drawStageFootswitch(
  cmd: RenderCommandBuffer,
  x: number,
  w: number,
  titleTxt: string,
  subTxt: string,
  active: boolean,
  pending: boolean,
  hover: boolean,
  accent: number,
  ledCol: number
): void {
  const bg = active ? accent : pending ? TOKEN_AMBER_DARK_BG : hover ? TOKEN_GRAPHITE_HOVER : TOKEN_GRAPHITE_PANEL;
  const border = active ? TOKEN_TEXT_LIGHT : pending ? TOKEN_AMBER : hover ? accent : TOKEN_DARK_BORDER;
  cmd.fillRoundedRect(x, PERF_FOOT_Y, w, PERF_FOOT_H, 8, bg);
  cmd.strokeRoundedRect(x, PERF_FOOT_Y, w, PERF_FOOT_H, 8, active || pending ? 2.4 : 1.4, border);
  cmd.fillCircle(x + w * 0.5, PERF_FOOT_Y + 24, 7, ledCol);
  cmd.strokeCircle(x + w * 0.5, PERF_FOOT_Y + 24, 7, 1.2, TOKEN_TEXT_LIGHT);
  cmd.drawText(titleTxt, x + w * 0.5, PERF_FOOT_Y + 72, 22, TOKEN_TEXT_LIGHT, TEXT_ALIGN_CENTER, 1);
  cmd.drawText(subTxt, x + w * 0.5, PERF_FOOT_Y + 102, 10, active ? TOKEN_TEXT_LIGHT : TOKEN_TEXT_SECONDARY, TEXT_ALIGN_CENTER, 1);
}

export function renderM32Overlays(state: MorseMiniState, cmd: RenderCommandBuffer): boolean {
  const m = state.midi;

  // =========================================================================
  // 1. MIDI SETTINGS MODAL (6 Tabs: ASSIGN, EXPR, FOOT, PGM, MONITOR, PROFILES)
  // =========================================================================
  if (state.openOverlay === OVERLAY_MIDI_SETTINGS) {
    const px = MIDI_MODAL_X;
    const py = MIDI_MODAL_Y;

    cmd.fillRect(0, 0, EDITOR_BASE_WIDTH, EDITOR_BASE_HEIGHT, TOKEN_SCRIM);
    cmd.fillRoundedRect(px + 4, py + 5, MIDI_MODAL_W, MIDI_MODAL_H, RADIUS_POPOVER, TOKEN_POPOVER_SHADOW);
    cmd.fillRoundedRect(px, py, MIDI_MODAL_W, MIDI_MODAL_H, RADIUS_POPOVER, TOKEN_GRAPHITE_PANEL);
    cmd.strokeRoundedRect(px, py, MIDI_MODAL_W, MIDI_MODAL_H, RADIUS_POPOVER, 1.5, m.learnStatus === LEARN_ARMED ? TOKEN_AMBER : TOKEN_ORANGE);

    // Header
    cmd.drawText('MIDI SETTINGS & PERFORMANCE ROUTING', px + 16, py + 29, 12.5, TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, 1);
    cmd.drawText(
      `PROFILE: ${getMidiProfileName(m.activeProfileId)}  (${m.getActiveSlotCount()} SLOTS)`,
      px + 336, py + 29, 9.5, TOKEN_ORANGE_LIT, TEXT_ALIGN_LEFT, 1
    );
    drawHardwareButton(
      cmd, px + MIDI_MODAL_W - 134, py + 12, 92, 24,
      m.midiEnabled !== 0 ? 'MIDI: ON' : 'MIDI: OFF',
      m.midiEnabled !== 0, false, false, TOKEN_GREEN, 9, 4, true, 0
    );
    drawHardwareButton(cmd, px + MIDI_MODAL_W - 34, py + 12, 24, 24, 'X', false, false, false, TOKEN_RED, 10, 4, true, 0);

    // 6 Tabs
    const tabW = 142;
    for (let t = 0; t < NUM_MIDI_TABS; t++) {
      const tx = px + 14 + t * (tabW + 4);
      drawHardwareButton(
        cmd, tx, py + 48, tabW, 28, getMidiTabLabel(t),
        m.activeMidiTab === t, state.hoverTarget === HIT_MIDI_TAB_BASE + t, false,
        TOKEN_ORANGE, 9, 4, true, 0
      );
    }

    const bodyY = py + 88;
    const sIdx = clampRange(m.selectedSlotIndex, 0, MAX_MIDI_SLOTS - 1);

    // Live MIDI Learn Status Banner (when Armed / Captured / Rejected)
    if (m.learnStatus === LEARN_ARMED) {
      cmd.fillRoundedRect(px + 134, py + MIDI_MODAL_H - 40, MIDI_MODAL_W - 148, 26, 4, TOKEN_AMBER_DARK_BG);
      cmd.strokeRoundedRect(px + 134, py + MIDI_MODAL_H - 40, MIDI_MODAL_W - 148, 26, 4, 1.3, TOKEN_AMBER);
      const tgt = getMidiTargetLabel(m.learnTargetKind, m.learnTargetId);
      const fallbackNote = m.hostLiveLearnSeen === 0 ? '(HOST IMIDILEARN OR MANUAL CC)' : '(LIVE HOST IMIDILEARN)';
      cmd.drawText(`LEARN ARMED: ${tgt} - MOVE MIDI CC CONTROLLER ${fallbackNote}`, px + 146, py + MIDI_MODAL_H - 23, 8.8, TOKEN_AMBER, TEXT_ALIGN_LEFT, 1);
    } else if (m.learnStatus === LEARN_CAPTURED) {
      cmd.drawText(
        `CAPTURED: CH ${m.learnCapturedChannel === 0 ? 'OMNI' : m.learnCapturedChannel}  CC ${m.learnCapturedCc}  ->  ${getMidiTargetLabel(m.learnTargetKind, m.learnTargetId)}`,
        px + 140, py + MIDI_MODAL_H - 21, 9, TOKEN_GREEN, TEXT_ALIGN_LEFT, 1
      );
    } else if (m.learnStatus === LEARN_REJECTED_RESERVED) {
      cmd.drawText(
        `REJECTED RESERVED CC ${m.learnCapturedCc} (CC 120-127 ARE CHANNEL MODE MESSAGES)`,
        px + 140, py + MIDI_MODAL_H - 21, 9, TOKEN_RED, TEXT_ALIGN_LEFT, 1
      );
    } else if (m.learnStatus === LEARN_UNSUPPORTED_BY_HOST) {
      cmd.drawText(
        'HOST DOES NOT DELIVER IMIDILEARN — USE MANUAL CC +/- OR REAPER PARAM LEARN',
        px + 140, py + MIDI_MODAL_H - 21, 8.8, TOKEN_AMBER, TEXT_ALIGN_LEFT, 1
      );
    } else if (m.learnStatus === LEARN_CANCELLED) {
      cmd.drawText(
        'MIDI LEARN CANCELLED — SELECT A SLOT OR CLICK MIDI LEARN TO RE-ARM',
        px + 140, py + MIDI_MODAL_H - 21, 8.8, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1
      );
    } else {
      cmd.drawText(
        'VST3 HOST-ROUTED MIDI (ZERO RAW PORTS)  |  MIDI PROFILE IS INDEPENDENT OF MUSICAL PRESETS',
        px + 140, py + MIDI_MODAL_H - 21, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1
      );
    }

    // Tabs 0, 1, 2 share the Left Slot Table + Right Dedicated Inspector
    if (m.activeMidiTab === MIDI_TAB_ASSIGN || m.activeMidiTab === MIDI_TAB_EXPR || m.activeMidiTab === MIDI_TAB_FOOT) {
      cmd.drawText('SLOT    CH    CC     TARGET              MODE', px + 22, bodyY + 14, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      for (let r = 0; r < 12; r++) {
        const ry = bodyY + 24 + r * 30;
        const sel = sIdx === r;
        const hov = state.hoverTarget === HIT_MIDI_SLOT_BASE + r;
        const en = m.slotEnabled[r] !== 0;
        const bg = sel ? TOKEN_ORANGE_DARK_BG : hov ? TOKEN_GRAPHITE_HOVER : TOKEN_DARK_PANEL;
        cmd.fillRoundedRect(px + 14, ry, 360, 26, 4, bg);
        cmd.strokeRoundedRect(px + 14, ry, 360, 26, 4, sel ? 1.4 : 0.8, sel ? TOKEN_ORANGE : TOKEN_DARK_BORDER);

        const chTxt = m.slotChannel[r] === 0 ? 'OMNI' : `${m.slotChannel[r]}`;
        const rowTxt = en
          ? `#${r + 1 < 10 ? '0' : ''}${r + 1}   ${chTxt}   CC${m.slotCc[r]}   ${getMidiTargetLabel(m.slotTargetKind[r], m.slotTargetId[r])}`
          : `#${r + 1 < 10 ? '0' : ''}${r + 1}   ---   ---    (EMPTY SLOT)`;
        cmd.drawText(rowTxt, px + 22, ry + 16.5, 9, en ? TOKEN_TEXT_LIGHT : TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, sel ? 1 : 0);
        if (en) {
          cmd.drawText(getMidiModeLabel(m.slotMode[r]), px + 366, ry + 16.5, 8.5, TOKEN_AMBER, TEXT_ALIGN_RIGHT, 1);
        }
      }
      drawHardwareButton(cmd, px + 14, py + MIDI_MODAL_H - 40, 110, 26, '+ ADD SLOT', false, false, false, TOKEN_ORANGE, 9, 4, true, 0);

      // Right Inspector Card
      const rx = px + 390;
      const rw = 496;
      const rh = 368;
      drawPanelCard(cmd, rx, bodyY, rw, rh, 6, TOKEN_DARK_PANEL, TOKEN_DARK_BORDER);

      if (m.activeMidiTab === MIDI_TAB_ASSIGN) {
        cmd.drawText(`SLOT #${sIdx + 1} ASSIGNMENT`, rx + 16, bodyY + 20, 10, TOKEN_ORANGE_LIT, TEXT_ALIGN_LEFT, 1);

        cmd.drawText('TARGET', rx + 16, bodyY + 51, 9, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
        drawHardwareButton(cmd, rx + 110, bodyY + 34, 30, 26, '<', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);
        drawNumericDisplay(cmd, rx + 144, bodyY + 34, 208, 26, getMidiTargetLabel(m.slotTargetKind[sIdx], m.slotTargetId[sIdx]), '', TOKEN_TEXT_LIGHT, false, false, 11);
        drawHardwareButton(cmd, rx + 356, bodyY + 34, 30, 26, '>', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);

        cmd.drawText('CC (0-119)', rx + 16, bodyY + 91, 9, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
        drawHardwareButton(cmd, rx + 110, bodyY + 74, 30, 26, '-', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);
        drawNumericDisplay(cmd, rx + 144, bodyY + 74, 68, 26, `CC ${m.slotCc[sIdx]}`, '', TOKEN_ORANGE_LIT, true, false, 11);
        drawHardwareButton(cmd, rx + 216, bodyY + 74, 30, 26, '+', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);

        cmd.drawText('CH', rx + 312, bodyY + 91, 9, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
        drawHardwareButton(cmd, rx + 340, bodyY + 74, 30, 26, '-', false, false, false, TOKEN_AMBER, 12, 4, true, 0);
        drawNumericDisplay(cmd, rx + 374, bodyY + 74, 68, 26, m.slotChannel[sIdx] === 0 ? 'OMNI' : `CH ${m.slotChannel[sIdx]}`, '', TOKEN_AMBER, false, false, 11);
        drawHardwareButton(cmd, rx + 446, bodyY + 74, 30, 26, '+', false, false, false, TOKEN_AMBER, 12, 4, true, 0);

        cmd.drawText('BEHAVIOR MODE', rx + 16, bodyY + 122, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
        for (let mo = 0; mo < NUM_MIDI_MODES; mo++) {
          const col = mo % 3;
          const row = Math.floor(mo / 3);
          drawHardwareButton(
            cmd, rx + 16 + col * 154, bodyY + 132 + row * 32, 146, 26, getMidiModeLabel(mo),
            m.slotMode[sIdx] === mo, state.hoverTarget === HIT_MIDI_MODE_BASE + mo, false,
            TOKEN_ORANGE, 9, 4, true, 0
          );
        }

        drawHardwareButton(
          cmd, rx + 16, bodyY + 218, 176, 32,
          m.learnStatus === LEARN_ARMED ? 'LISTENING...' : 'MIDI LEARN',
          m.learnStatus === LEARN_ARMED, false, false, TOKEN_AMBER, 10, 4, true, 0
        );
        drawHardwareButton(cmd, rx + 204, bodyY + 218, 110, 32, 'CANCEL', false, false, false, TOKEN_GRAPHITE_HOVER, 9.5, 4, true, 0);
        drawHardwareButton(cmd, rx + 326, bodyY + 218, 152, 32, 'CLEAR SLOT', false, false, false, TOKEN_RED, 9.5, 4, true, 0);

        cmd.drawText('RESERVED CHANNEL MODE CCs (120-127) ARE AUTOMATICALLY BLOCKED.', rx + 16, bodyY + 286, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 0);
        cmd.drawText('OUTPUT GAIN DEFAULTS TO CONSERVATIVE SAFE RANGE (-18.0 TO 0.0 DB).', rx + 16, bodyY + 306, 8.5, TOKEN_AMBER, TEXT_ALIGN_LEFT, 0);
      } else if (m.activeMidiTab === MIDI_TAB_EXPR) {
        cmd.drawText(`EXPRESSION PEDAL CONFIG - SLOT ${sIdx + 1} (${getMidiTargetLabel(m.slotTargetKind[sIdx], m.slotTargetId[sIdx])})`, rx + 16, bodyY + 20, 10, TOKEN_ORANGE_LIT, TEXT_ALIGN_LEFT, 1);

        cmd.drawText('MIN LIMIT', rx + 16, bodyY + 51, 9, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
        drawHardwareButton(cmd, rx + 110, bodyY + 34, 30, 26, '-', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);
        drawNumericDisplay(cmd, rx + 144, bodyY + 34, 56, 26, `${Math.round(m.slotMinNorm[sIdx] * 100)}%`, '', TOKEN_TEXT_LIGHT, false, false, 11);
        drawHardwareButton(cmd, rx + 204, bodyY + 34, 30, 26, '+', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);

        cmd.drawText('MAX LIMIT', rx + 264, bodyY + 51, 9, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
        drawHardwareButton(cmd, rx + 340, bodyY + 34, 30, 26, '-', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);
        drawNumericDisplay(cmd, rx + 374, bodyY + 34, 56, 26, `${Math.round(m.slotMaxNorm[sIdx] * 100)}%`, '', TOKEN_ORANGE_LIT, true, false, 11);
        drawHardwareButton(cmd, rx + 434, bodyY + 34, 30, 26, '+', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);

        cmd.drawText('RESPONSE CURVE', rx + 16, bodyY + 76, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
        for (let c = 0; c < NUM_MIDI_CURVES; c++) {
          drawHardwareButton(
            cmd, rx + 16 + c * 116, bodyY + 86, 110, 28, getMidiCurveLabel(c),
            m.slotCurve[sIdx] === c, state.hoverTarget === HIT_MIDI_CURVE_BASE + c, false,
            TOKEN_ORANGE, 9, 4, true, 0
          );
        }

        drawHardwareButton(
          cmd, rx + 16, bodyY + 130, 224, 30,
          m.slotInvert[sIdx] !== 0 ? 'INVERT PEDAL: ON' : 'INVERT PEDAL: OFF',
          m.slotInvert[sIdx] !== 0, false, false, TOKEN_AMBER, 9.5, 4, true, 0
        );
        drawHardwareButton(
          cmd, rx + 252, bodyY + 130, 226, 30,
          m.slotPickup[sIdx] !== 0 ? 'PICKUP (SOFT TAKEOVER): ON' : 'PICKUP (SOFT TAKEOVER): OFF',
          m.slotPickup[sIdx] !== 0, false, false, TOKEN_GREEN, 9, 4, true, 0
        );

        // Visual Transfer Curve Graph (x = rx + 16, y = bodyY + 176, w = 462, h = 152)
        const gx = rx + 16;
        const gy = bodyY + 176;
        const gw = 462;
        const gh = 148;
        cmd.fillRoundedRect(gx, gy, gw, gh, 5, 0x111315ff);
        cmd.strokeRoundedRect(gx, gy, gw, gh, 5, 1.0, TOKEN_DARK_BORDER);
        cmd.drawLine(gx + 16, gy + gh - 16, gx + gw - 16, gy + 16, 0.8, 0x33373bff);

        let prevPx = gx + 16;
        let prevPy = gy + gh - 16;
        const segs = 32;
        for (let k = 0; k <= segs; k++) {
          const u = k / segs;
          const t = m.slotInvert[sIdx] !== 0 ? 1.0 - u : u;
          const curved = applyMidiCurveTs(t, m.slotCurve[sIdx]);
          const mapped = m.slotMinNorm[sIdx] + curved * (m.slotMaxNorm[sIdx] - m.slotMinNorm[sIdx]);
          const cx = gx + 16 + u * (gw - 32);
          const cy = gy + gh - 16 - clampRange(mapped, 0.0, 1.0) * (gh - 32);
          if (k > 0) {
            cmd.drawLine(prevPx, prevPy, cx, cy, 2.4, TOKEN_ORANGE_LIT);
          }
          prevPx = cx;
          prevPy = cy;
        }
        cmd.drawText('PEDAL TRANSFER CURVE (CC 0..127 -> TARGET)', gx + 12, gy + 15, 8.2, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
        cmd.drawText('CC 0 (HEEL)', gx + 14, gy + gh - 4, 8, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 0);
        cmd.drawText('CC 127 (TOE)', gx + gw - 14, gy + gh - 4, 8, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_RIGHT, 0);
        cmd.drawText('SMOOTHING PRESERVES CANONICAL M3.1 DSP AUDIO ENGINE (ZERO STEPPING)', rx + 16, bodyY + 346, 8.2, TOKEN_GREEN, TEXT_ALIGN_LEFT, 1);
      } else {
        // FOOTSWITCH TAB
        cmd.drawText(`FOOTSWITCH CONFIG - SLOT ${sIdx + 1}`, rx + 16, bodyY + 20, 10, TOKEN_ORANGE_LIT, TEXT_ALIGN_LEFT, 1);

        cmd.drawText('ACTION', rx + 16, bodyY + 51, 9, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
        drawHardwareButton(cmd, rx + 110, bodyY + 34, 30, 26, '<', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);
        drawNumericDisplay(cmd, rx + 144, bodyY + 34, 208, 26, getMidiTargetLabel(m.slotTargetKind[sIdx], m.slotTargetId[sIdx]), '', TOKEN_TEXT_LIGHT, false, false, 11);
        drawHardwareButton(cmd, rx + 356, bodyY + 34, 30, 26, '>', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);

        cmd.drawText('CC #', rx + 16, bodyY + 91, 9, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
        drawHardwareButton(cmd, rx + 110, bodyY + 74, 30, 26, '-', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);
        drawNumericDisplay(cmd, rx + 144, bodyY + 74, 68, 26, `CC ${m.slotCc[sIdx]}`, '', TOKEN_ORANGE_LIT, true, false, 11);
        drawHardwareButton(cmd, rx + 216, bodyY + 74, 30, 26, '+', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);

        cmd.drawText('SWITCH MODE (DUPLICATE CC DEDUP ENABLED)', rx + 16, bodyY + 122, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
        for (let mo = 1; mo < NUM_MIDI_MODES; mo++) {
          const idx = mo - 1;
          const col = idx % 3;
          const row = Math.floor(idx / 3);
          drawHardwareButton(
            cmd, rx + 16 + col * 154, bodyY + 132 + row * 34, 146, 28, getMidiModeLabel(mo),
            m.slotMode[sIdx] === mo, state.hoverTarget === HIT_MIDI_MODE_BASE + mo, false,
            TOKEN_AMBER, 9, 4, true, 0
          );
        }

        drawHardwareButton(
          cmd, rx + 16, bodyY + 218, 220, 32,
          m.learnStatus === LEARN_ARMED ? 'PRESS FOOTSWITCH...' : 'LEARN FOOTSWITCH',
          m.learnStatus === LEARN_ARMED, false, false, TOKEN_AMBER, 9.5, 4, true, 0
        );
        drawHardwareButton(cmd, rx + 248, bodyY + 218, 220, 32, 'CLEAR FOOTSWITCH', false, false, false, TOKEN_RED, 9.5, 4, true, 0);

        cmd.drawText('RISING EDGE THRESHOLD: >= 64  |  RELEASE: < 64', rx + 16, bodyY + 280, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
        cmd.drawText('REPEATED 127, 127, 127 FRAMES TRIGGER ONLY ONCE UNTIL RELEASE.', rx + 16, bodyY + 300, 8.5, TOKEN_GREEN, TEXT_ALIGN_LEFT, 1);
        cmd.drawText('ESP32 / USB-MIDI FOOTSWITCHES: USE CC80-89 OR LEARN ANY CC 0-119.', rx + 16, bodyY + 320, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 0);
      }
      return true;
    }

    // Tab 3: Program Change
    if (m.activeMidiTab === MIDI_TAB_PGM) {
      drawHardwareButton(
        cmd, px + 24, bodyY + 24, 240, 32,
        m.programChangeEnabled !== 0 ? 'PROGRAM CHANGE: ENABLED' : 'PROGRAM CHANGE: DISABLED',
        m.programChangeEnabled !== 0, false, false, TOKEN_GREEN, 9.5, 4, true, 0
      );
      cmd.drawText('MIDI CHANNEL FILTER', px + 296, bodyY + 44, 9, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      drawHardwareButton(cmd, px + 420, bodyY + 24, 32, 32, '-', false, false, false, TOKEN_ORANGE, 13, 4, true, 0);
      drawNumericDisplay(cmd, px + 456, bodyY + 24, 88, 32, m.channelFilter === 0 ? 'OMNI' : `CH ${m.channelFilter}`, '', TOKEN_AMBER, false, false, 12);
      drawHardwareButton(cmd, px + 548, bodyY + 24, 32, 32, '+', false, false, false, TOKEN_ORANGE, 13, 4, true, 0);

      cmd.drawText('CANONICAL PROGRAM CHANGE TABLE (0..15 -> FACTORY PRESETS 01..16)', px + 24, bodyY + 80, 9.5, TOKEN_ORANGE_LIT, TEXT_ALIGN_LEFT, 1);
      for (let i = 0; i < 16; i++) {
        const col = i < 8 ? 0 : 1;
        const row = i % 8;
        const ix = px + 24 + col * 428;
        const iy = bodyY + 92 + row * 28;
        const active = state.presetIndex === i;
        cmd.fillRoundedRect(ix, iy, 416, 24, 3, active ? TOKEN_ORANGE_DARK_BG : TOKEN_DARK_PANEL);
        cmd.strokeRoundedRect(ix, iy, 416, 24, 3, 0.9, active ? TOKEN_ORANGE : TOKEN_DARK_BORDER);
        cmd.drawText(`PC ${i < 10 ? '0' : ''}${i}  ->  ${getFactoryPresetName(i)}`, ix + 12, iy + 15.5, 9, active ? TOKEN_ORANGE_LIT : TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, active ? 1 : 0);
      }
      cmd.drawText('SAFETY GUARD: PROGRAM CHANGE VALUES >= 16 ARE IGNORED WITHOUT ERROR OR CRASH.', px + 24, bodyY + 340, 9, TOKEN_AMBER, TEXT_ALIGN_LEFT, 1);
      return true;
    }

    // Tab 4: Honest MIDI Monitor
    if (m.activeMidiTab === MIDI_TAB_MONITOR) {
      cmd.drawText(
        `HONEST EVENT TELEMETRY  |  MIDI EVENTS: ${m.monTotalMidiEvents}  |  HOST PARAM CHANGES: ${m.monTotalHostParamEvents}`,
        px + 20, bodyY + 24, 10, TOKEN_ORANGE_LIT, TEXT_ALIGN_LEFT, 1
      );
      drawHardwareButton(cmd, px + MIDI_MODAL_W - 134, bodyY + 10, 114, 26, 'CLEAR LOG', false, false, false, TOKEN_RED, 9, 4, true, 0);

      // Table Header
      cmd.fillRoundedRect(px + 20, bodyY + 46, MIDI_MODAL_W - 40, 26, 4, TOKEN_DARK_PANEL);
      cmd.drawText('SOURCE', px + 34, bodyY + 62, 8.8, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      cmd.drawText('CH', px + 160, bodyY + 62, 8.8, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      cmd.drawText('CC / PC', px + 232, bodyY + 62, 8.8, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      cmd.drawText('VALUE', px + 332, bodyY + 62, 8.8, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      cmd.drawText('DESTINATION', px + 432, bodyY + 62, 8.8, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      cmd.drawText('RESULT / STATE', px + 650, bodyY + 62, 8.8, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);

      if (m.monCount === 0) {
        cmd.drawText('NO MIDI OR HOST EVENTS RECORDED YET — MOVE A MIDI CONTROLLER OR HOST KNOB.', px + MIDI_MODAL_W * 0.5, bodyY + 186, 10, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_CENTER, 1);
      } else {
        for (let i = 0; i < m.monCount; i++) {
          const ry = bodyY + 78 + i * 32;
          const src = m.monSource[i];
          const isHostOnly = src === MIDI_SRC_HOST_PARAM_CHANGE || src === MIDI_SRC_HOST_AUTOMATION;
          const isPgm = src === MIDI_SRC_PROGRAM_CHANGE;
          cmd.fillRoundedRect(px + 20, ry, MIDI_MODAL_W - 40, 28, 4, i === 0 ? 0x26292dff : TOKEN_DARK_PANEL);
          cmd.strokeRoundedRect(px + 20, ry, MIDI_MODAL_W - 40, 28, 4, 0.8, i === 0 ? TOKEN_ORANGE : TOKEN_DARK_BORDER);

          cmd.drawText(getMidiSourceLabel(src), px + 34, ry + 17.5, 9, isHostOnly ? TOKEN_AMBER : TOKEN_GREEN, TEXT_ALIGN_LEFT, 1);
          const chTxt = isHostOnly || m.monChannel[i] < 0 ? '--' : (m.monChannel[i] === 0 ? 'OMNI' : `${m.monChannel[i]}`);
          const ccTxt = isHostOnly || m.monCc[i] < 0 ? '--' : (isPgm ? `PC ${m.monCc[i]}` : `CC ${m.monCc[i]}`);
          const valTxt = isHostOnly || m.monValue[i] < 0 ? '--' : `${m.monValue[i]}`;
          cmd.drawText(chTxt, px + 160, ry + 17.5, 9, TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, 0);
          cmd.drawText(ccTxt, px + 232, ry + 17.5, 9, TOKEN_ORANGE_LIT, TEXT_ALIGN_LEFT, 1);
          cmd.drawText(valTxt, px + 332, ry + 17.5, 9, TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, 0);
          cmd.drawText(getMidiTargetLabel(m.monTargetKind[i], m.monTargetId[i]), px + 432, ry + 17.5, 9, TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, 1);
          const resTxt = m.monPickupWait[i] !== 0
            ? 'WAITING PICKUP'
            : `${Math.round(m.monNorm[i] * 100)}%`;
          cmd.drawText(resTxt, px + 650, ry + 17.5, 9, m.monPickupWait[i] !== 0 ? TOKEN_AMBER : TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
        }
      }
      cmd.drawText('HONESTY POLICY: DIRECT HOST AUTOMATION NEVER INVENTS FAKE MIDI CH OR CC NUMBERS ("--").', px + 20, bodyY + 348, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      return true;
    }

    // Tab 5: 6 Built-In MIDI Profiles
    cmd.drawText('SELECT MIDI PROFILE (DOES NOT OVERWRITE YOUR MUSICAL PRESET OR PATTERNS)', px + 20, bodyY + 14, 9.5, TOKEN_ORANGE_LIT, TEXT_ALIGN_LEFT, 1);
    for (let p = 0; p < NUM_MIDI_PROFILES; p++) {
      const col = p % 2;
      const row = Math.floor(p / 2);
      const bx = px + 20 + col * 436;
      const by = bodyY + 24 + row * 102;
      const active = m.activeProfileId === p;
      const hov = state.hoverTarget === HIT_MIDI_PROFILE_BASE + p;
      cmd.fillRoundedRect(bx, by, 424, 88, 6, active ? TOKEN_ORANGE_DARK_BG : hov ? TOKEN_GRAPHITE_HOVER : TOKEN_DARK_PANEL);
      cmd.strokeRoundedRect(bx, by, 424, 88, 6, active ? 1.8 : 1.0, active ? TOKEN_ORANGE_LIT : TOKEN_DARK_BORDER);
      cmd.drawText(getMidiProfileName(p), bx + 16, by + 28, 11.5, active ? TOKEN_ORANGE_LIT : TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, 1);
      if (active) {
        cmd.fillRoundedRect(bx + 344, by + 12, 66, 18, 3, TOKEN_ORANGE);
        cmd.drawText('ACTIVE', bx + 377, by + 24, 8.5, TOKEN_TEXT_LIGHT, TEXT_ALIGN_CENTER, 1);
      }
      cmd.drawText(getMidiProfileDesc(p), bx + 16, by + 56, 8.8, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 0);
    }
    return true;
  }

  // =========================================================================
  // 2. PERFORMANCE LOCK MODAL
  // =========================================================================
  if (state.openOverlay === OVERLAY_PERF_LOCK) {
    const px = LOCK_MODAL_X;
    const py = LOCK_MODAL_Y;

    cmd.fillRect(0, 0, EDITOR_BASE_WIDTH, EDITOR_BASE_HEIGHT, TOKEN_SCRIM);
    cmd.fillRoundedRect(px + 4, py + 5, LOCK_MODAL_W, LOCK_MODAL_H, RADIUS_POPOVER, TOKEN_POPOVER_SHADOW);
    cmd.fillRoundedRect(px, py, LOCK_MODAL_W, LOCK_MODAL_H, RADIUS_POPOVER, TOKEN_GRAPHITE_PANEL);
    cmd.strokeRoundedRect(px, py, LOCK_MODAL_W, LOCK_MODAL_H, RADIUS_POPOVER, 1.5, TOKEN_AMBER);

    cmd.drawText('PERFORMANCE LOCK', px + 20, py + 30, 13, TOKEN_AMBER, TEXT_ALIGN_LEFT, 1);
    cmd.drawText('PROTECTED DURING PRESET & PROGRAM CHANGE (FULL DAW STATE ALWAYS RESTORES)', px + 20, py + 50, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
    drawHardwareButton(cmd, px + LOCK_MODAL_W - 34, py + 12, 24, 24, 'X', false, false, false, TOKEN_RED, 10, 4, true, 0);

    for (let i = 0; i < 8; i++) {
      const col = i % 4;
      const row = Math.floor(i / 4);
      const bx = px + 20 + col * 142;
      const by = py + 84 + row * 94;
      const locked = (m.perfLockMask & (1 << i)) !== 0;
      const hov = state.hoverTarget === HIT_LOCK_ITEM_BASE + i;
      cmd.fillRoundedRect(bx, by, 132, 78, 6, locked ? TOKEN_AMBER_DARK_BG : hov ? TOKEN_GRAPHITE_HOVER : TOKEN_DARK_PANEL);
      cmd.strokeRoundedRect(bx, by, 132, 78, 6, locked ? 1.8 : 1.0, locked ? TOKEN_AMBER : TOKEN_DARK_BORDER);
      cmd.fillCircle(bx + 18, by + 20, 4.5, locked ? TOKEN_AMBER : TOKEN_DARK_BORDER);
      cmd.drawText(locked ? 'LOCKED' : 'FREE', bx + 30, by + 23.5, 8.5, locked ? TOKEN_AMBER : TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      cmd.drawText(getPerfLockLabel(i), bx + 66, by + 54, 11, TOKEN_TEXT_LIGHT, TEXT_ALIGN_CENTER, 1);
    }

    drawHardwareButton(cmd, px + 20, py + LOCK_MODAL_H - 48, 110, 30, 'LOCK ALL', false, false, false, TOKEN_AMBER, 9.5, 4, true, 0);
    drawHardwareButton(cmd, px + 140, py + LOCK_MODAL_H - 48, 110, 30, 'CLEAR ALL', false, false, false, TOKEN_RED, 9.5, 4, true, 0);
    drawHardwareButton(cmd, px + LOCK_MODAL_W - 110, py + LOCK_MODAL_H - 48, 90, 30, 'DONE', true, false, false, TOKEN_ORANGE, 9.5, 4, true, 0);
    return true;
  }

  // =========================================================================
  // 3. USER PRESETS MANAGER MODAL
  // =========================================================================
  if (state.openOverlay === OVERLAY_USER_PRESETS) {
    const px = USER_MODAL_X;
    const py = USER_MODAL_Y;

    cmd.fillRect(0, 0, EDITOR_BASE_WIDTH, EDITOR_BASE_HEIGHT, TOKEN_SCRIM);
    cmd.fillRoundedRect(px + 4, py + 5, USER_MODAL_W, USER_MODAL_H, RADIUS_POPOVER, TOKEN_POPOVER_SHADOW);
    cmd.fillRoundedRect(px, py, USER_MODAL_W, USER_MODAL_H, RADIUS_POPOVER, TOKEN_GRAPHITE_PANEL);
    cmd.strokeRoundedRect(px, py, USER_MODAL_W, USER_MODAL_H, RADIUS_POPOVER, 1.5, TOKEN_ORANGE);

    cmd.drawText('USER PRESETS (.MORSEPRESET)', px + 18, py + 30, 12.5, TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, 1);
    cmd.drawText(`${m.userPresetCount} SAVED SLOTS`, px + 260, py + 30, 9.5, TOKEN_ORANGE_LIT, TEXT_ALIGN_LEFT, 1);
    drawHardwareButton(cmd, px + USER_MODAL_W - 34, py + 12, 24, 24, 'X', false, false, false, TOKEN_RED, 10, 4, true, 0);

    drawHardwareButton(cmd, px + 18, py + 50, 196, 28, '+ SAVE CURRENT AS USER', true, false, false, TOKEN_ORANGE, 9, 4, true, 0);
    drawHardwareButton(
      cmd, px + 224, py + 50, 140, 28,
      m.userPresetFavoritesOnly !== 0 ? 'FILTER: FAVORITES' : 'FILTER: ALL',
      m.userPresetFavoritesOnly !== 0, false, false, TOKEN_AMBER, 9, 4, true, 0
    );

    let visRow = 0;
    for (let i = 0; i < m.userPresetCount && visRow < 8; i++) {
      if (m.userPresetFavoritesOnly !== 0 && m.userPresetFav[i] === 0) continue;
      const ry = py + 92 + visRow * 36;
      const sel = m.userPresetSelected === i;
      const delPend = m.userPresetConfirmDeleteIdx === i;

      drawHardwareButton(cmd, px + 18, ry, 30, 28, m.userPresetFav[i] !== 0 ? '*' : '-', m.userPresetFav[i] !== 0, false, false, TOKEN_AMBER, 12, 4, true, 0);
      cmd.fillRoundedRect(px + 54, ry, 370, 28, 4, delPend ? TOKEN_RED_DARK_BG : sel ? TOKEN_ORANGE_DARK_BG : TOKEN_DARK_PANEL);
      cmd.strokeRoundedRect(px + 54, ry, 370, 28, 4, 1.0, delPend ? TOKEN_RED : sel ? TOKEN_ORANGE : TOKEN_DARK_BORDER);
      cmd.drawText(m.userPresetNames[i], px + 66, ry + 17.5, 10, TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, 1);
      cmd.drawText(
        `${m.userPresetSteps[i]} ST  |  ${getDivisionLabel(m.userPresetDiv[i])}  |  ${Math.round(m.userPresetBpm[i])} BPM`,
        px + 414, ry + 17.5, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_RIGHT, 0
      );

      drawHardwareButton(cmd, px + 432, ry, 68, 28, 'LOAD', sel, false, false, TOKEN_GREEN, 8.8, 4, true, 0);
      drawHardwareButton(cmd, px + 506, ry, 68, 28, 'DUP', false, false, false, TOKEN_GRAPHITE_HOVER, 8.8, 4, true, 0);
      drawHardwareButton(cmd, px + 580, ry, 68, 28, 'REN', false, false, false, TOKEN_AMBER, 8.8, 4, true, 0);
      drawHardwareButton(cmd, px + 654, ry, 68, 28, 'DEL', delPend, false, false, TOKEN_RED, 8.8, 4, true, 0);
      visRow += 1;
    }

    if (m.userPresetConfirmDeleteIdx >= 0 && m.userPresetConfirmDeleteIdx < m.userPresetCount) {
      cmd.fillRoundedRect(px + 18, py + USER_MODAL_H - 52, USER_MODAL_W - 36, 40, 5, TOKEN_RED_DARK_BG);
      cmd.strokeRoundedRect(px + 18, py + USER_MODAL_H - 52, USER_MODAL_W - 36, 40, 5, 1.4, TOKEN_RED);
      cmd.drawText(
        `CONFIRM DELETE "${m.userPresetNames[m.userPresetConfirmDeleteIdx]}"?`,
        px + 30, py + USER_MODAL_H - 28, 10, TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, 1
      );
      drawHardwareButton(cmd, px + USER_MODAL_W - 210, py + USER_MODAL_H - 46, 98, 28, 'YES DELETE', true, false, false, TOKEN_RED, 9, 4, true, 0);
      drawHardwareButton(cmd, px + USER_MODAL_W - 102, py + USER_MODAL_H - 46, 84, 28, 'CANCEL', false, false, false, TOKEN_GRAPHITE_PANEL, 9, 4, true, 0);
    } else {
      cmd.drawText(
        'ATOMIC USER STORAGE OUTSIDE PLUGIN INSTALL DIR  |  0 AUDIO-THREAD FILE I/O',
        px + 18, py + USER_MODAL_H - 20, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1
      );
    }
    return true;
  }

  return false;
}
