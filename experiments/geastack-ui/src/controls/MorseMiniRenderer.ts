/**
 * MORSE M3.1 — Industrial Musical Instrument Native UI Renderer (GeaStack-strict)
 *
 * Renders the 1080x620 MORSE hardware faceplate via GeaPanel vector primitives
 * into `RenderCommandBuffer` (shared identically across VSTGUI, Web Canvas 2D,
 * and C++20 offscreen rasterizer).
 *
 * M3.1 visual upgrades:
 *  - Refined typography hierarchy & contrast (Depth/Gate/Mix primary;
 *    Swing/Attack/Release/Output secondary + Output 0.0 dB nominal detent).
 *  - Bank A/B performance clarity (EDIT / PLAY / PEND + local FOLLOW toggle).
 *  - Dedicated top playhead beacon visible even on muted steps.
 *  - Connected Tie bridges, clear Staccato narrowing, distinct Ratchet pulses.
 *  - 512-point peak-preserving Rhythm Envelope with selected-step highlight.
 *  - Crisp hardware popovers for Configurable Euclidean, Musical Mutate,
 *    Multi-Step Selection Actions, and Direct Numeric Edit.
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
  drawMutedButton,
  drawNumericDisplay,
  drawPanelCard,
  drawSegmentedItem,
  drawSegmentedMeter,
  drawSegmentedTrack,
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
  TOKEN_CHASSIS_BG,
  TOKEN_DARK_BORDER,
  TOKEN_DARK_PANEL,
  TOKEN_GRAPHITE_HOVER,
  TOKEN_GRAPHITE_PANEL,
  TOKEN_GREEN,
  TOKEN_ORANGE,
  TOKEN_ORANGE_DARK_BG,
  TOKEN_ORANGE_LIT,
  TOKEN_ORANGE_PRESSED,
  TOKEN_PAD_INACTIVE,
  TOKEN_PAD_INACTIVE_BORDER,
  TOKEN_POPOVER_SHADOW,
  TOKEN_RED,
  TOKEN_RED_DARK_BG,
  TOKEN_SCRIM,
  TOKEN_SURFACE_LIGHT,
  TOKEN_SURFACE_SECONDARY,
  TOKEN_TEXT_DARK,
  TOKEN_TEXT_DARK_MUTED,
  TOKEN_TEXT_DARK_SUBTLE,
  TOKEN_TEXT_LIGHT,
  TOKEN_TEXT_SECONDARY,
} from '../geapanel/ThemeTokens';
import {
  ENVELOPE_CURVE_POINTS,
  computeCanonicalStepDurationSec,
} from '../core/MorseEnvelopePreview';
import {
  MUTATE_FLAG_ACTIVE,
  MUTATE_FLAG_LEVELS,
  MUTATE_FLAG_PRESERVE_DENSITY,
  MUTATE_FLAG_PRESERVE_DOWNBEAT,
  MUTATE_FLAG_PRESERVE_TIES,
  MUTATE_FLAG_RATCHETS,
  MUTATE_FLAG_STACCATO,
  MUTATE_FLAG_TIES,
  NUM_PATTERN_TOOLS,
  NUM_SEL_OPS,
  getPatternToolLabel,
  getSelectionOpLabel,
} from '../core/MorsePatternTools';
import {
  ACCENT_LEVEL_THRESHOLD,
  DRAG_BPM_ID,
  MorseMiniState,
  NUM_CHAIN_MODES,
  NUM_EDIT_STEPS_ID,
  NUM_FACTORY_PRESETS,
  NUM_SHAPES,
  NUM_STEREO_MODES,
  OVERLAY_ABOUT,
  OVERLAY_EUCLIDEAN,
  OVERLAY_MIDI_SETTINGS,
  OVERLAY_MUTATE,
  OVERLAY_NONE,
  OVERLAY_NUMERIC_EDIT,
  OVERLAY_PATTERN_TOOLS,
  OVERLAY_PERF_LOCK,
  OVERLAY_PRESETS,
  OVERLAY_SELECTION_TOOLS,
  OVERLAY_STEP_EDITOR,
  OVERLAY_USER_PRESETS,
  PARAM_ATTACK,
  PARAM_DEPTH,
  PARAM_GATE,
  PARAM_MIX,
  PARAM_OUTPUT,
  PARAM_RELEASE,
  PARAM_SWING,
  STEP_DRAG_LEVEL,
  STEP_DRAG_PAINT,
  STEP_DRAG_SELECT,
  VISIBLE_STEPS,
  formatOneDecimal,
  getChainModeLabel,
  getDivisionLabel,
  getFactoryPresetName,
  getShapeLabel,
  getShapeShortLabel,
  getStereoModeLabel,
  getStereoShortLabel,
} from '../core/MorseMiniState';
import {
  ABOUT_BTN_H, ABOUT_BTN_W, ABOUT_BTN_X, ABOUT_BTN_Y,
  ABOUT_MODAL_H, ABOUT_MODAL_W, ABOUT_MODAL_X, ABOUT_MODAL_Y,
  AMP_PANEL_H, AMP_PANEL_W, AMP_PANEL_X, AMP_PANEL_Y,
  BANK_A_H, BANK_A_W, BANK_A_X, BANK_A_Y,
  BANK_B_H, BANK_B_W, BANK_B_X, BANK_B_Y,
  BANK_TRACK_H, BANK_TRACK_W, BANK_TRACK_X, BANK_TRACK_Y,
  BPM_BOX_H, BPM_BOX_W, BPM_BOX_X, BPM_BOX_Y,
  BYPASS_BTN_H, BYPASS_BTN_W, BYPASS_BTN_X, BYPASS_BTN_Y,
  CHAIN_SEG_H, CHAIN_SEG_ITEM_W, CHAIN_SEG_W, CHAIN_SEG_X, CHAIN_SEG_Y,
  CH_L_H, CH_L_W, CH_L_X, CH_L_Y,
  CH_R_H, CH_R_W, CH_R_X, CH_R_Y,
  CH_SEG_H, CH_SEG_W, CH_SEG_X, CH_SEG_Y,
  CLOCK_PANEL_H, CLOCK_PANEL_W, CLOCK_PANEL_X, CLOCK_PANEL_Y,
  DIV_BOX_H, DIV_BOX_W, DIV_BOX_X, DIV_BOX_Y,
  DIV_NEXT_H, DIV_NEXT_W, DIV_NEXT_X, DIV_NEXT_Y,
  DIV_PREV_H, DIV_PREV_W, DIV_PREV_X, DIV_PREV_Y,
  EDITOR_BASE_HEIGHT, EDITOR_BASE_WIDTH,
  ENV_CTRL_PANEL_H, ENV_CTRL_PANEL_W, ENV_CTRL_PANEL_X, ENV_CTRL_PANEL_Y,
  ENV_PLOT_H, ENV_PLOT_W, ENV_PLOT_X, ENV_PLOT_Y,
  EUCLID_BTN_H, EUCLID_BTN_W, EUCLID_BTN_X, EUCLID_BTN_Y,
  EUCLID_POP_H, EUCLID_POP_W, EUCLID_POP_X, EUCLID_POP_Y,
  FOLLOW_BTN_H, FOLLOW_BTN_W, FOLLOW_BTN_X, FOLLOW_BTN_Y,
  FOOTER_H, FOOTER_W, FOOTER_X, FOOTER_Y,
  GRID_STEP_H, GRID_STEP_W, GRID_Y,
  GROOVE_PANEL_H, GROOVE_PANEL_W, GROOVE_PANEL_X, GROOVE_PANEL_Y,
  HIT_ABOUT, HIT_BANK_A, HIT_BANK_B, HIT_BPM, HIT_BYPASS,
  HIT_CHAIN_BASE, HIT_CH_L, HIT_CH_R, HIT_DIVISION, HIT_DIV_NEXT, HIT_DIV_PREV,
  HIT_ENV_PLOT, HIT_EUCLID_BTN, HIT_FOLLOW_BTN,
  HIT_KNOB_BASE, HIT_KNOB_VAL_BASE, HIT_LEN_DEC, HIT_LEN_INC, HIT_LEN_VAL,
  HIT_MUTATE_BTN, HIT_MUTATE_FLAG_BASE, HIT_NUM_KEY_BASE,
  HIT_OFFSET_DEC, HIT_OFFSET_INC, HIT_PAGE_1, HIT_PAGE_2,
  HIT_PRESET_ITEM_BASE, HIT_PRESET_MENU, HIT_PRESET_NEXT, HIT_PRESET_PREV,
  HIT_PRESET_REVERT, HIT_QUANTIZE, HIT_REDO, HIT_SEL_ACT_BTN, HIT_SEL_BTN,
  HIT_SEL_OP_BASE, HIT_SHAPE_BASE, HIT_STAC_BASE, HIT_STEP_BASE, HIT_STEREO_BASE,
  HIT_SYNC, HIT_TAP, HIT_TIE_BASE, HIT_TOOLS_BTN, HIT_TOOL_ITEM_BASE, HIT_UNDO,
  LAYOUT_HEADER_H,
  LEN_DEC_H, LEN_DEC_W, LEN_DEC_X, LEN_DEC_Y,
  LEN_INC_H, LEN_INC_W, LEN_INC_X, LEN_INC_Y,
  LEN_VAL_H, LEN_VAL_W, LEN_VAL_X, LEN_VAL_Y,
  METER_X, METER_Y,
  MUTATE_BTN_H, MUTATE_BTN_W, MUTATE_BTN_X, MUTATE_BTN_Y,
  MUTATE_POP_H, MUTATE_POP_W, MUTATE_POP_X, MUTATE_POP_Y,
  NUM_KNOBS,
  NUM_POP_H, NUM_POP_W, NUM_POP_X, NUM_POP_Y,
  OFFSET_DEC_H, OFFSET_DEC_W, OFFSET_DEC_X, OFFSET_DEC_Y,
  OFFSET_INC_H, OFFSET_INC_W, OFFSET_INC_X, OFFSET_INC_Y,
  OFFSET_VAL_H, OFFSET_VAL_W, OFFSET_VAL_X, OFFSET_VAL_Y,
  PAGE_1_H, PAGE_1_W, PAGE_1_X, PAGE_1_Y,
  PAGE_2_H, PAGE_2_W, PAGE_2_X, PAGE_2_Y,
  PAGE_SEG_H, PAGE_SEG_W, PAGE_SEG_X, PAGE_SEG_Y,
  PRESET_BOX_H, PRESET_BOX_W, PRESET_BOX_X, PRESET_BOX_Y,
  PRESET_MENU_H, PRESET_MENU_ITEM_H, PRESET_MENU_ITEM_W, PRESET_MENU_ROWS,
  PRESET_MENU_W, PRESET_MENU_X, PRESET_MENU_Y,
  PRESET_NEXT_H, PRESET_NEXT_W, PRESET_NEXT_X, PRESET_NEXT_Y,
  PRESET_PREV_H, PRESET_PREV_W, PRESET_PREV_X, PRESET_PREV_Y,
  PRESET_REVERT_H, PRESET_REVERT_W, PRESET_REVERT_X, PRESET_REVERT_Y,
  QUANTIZE_BTN_H, QUANTIZE_BTN_W, QUANTIZE_BTN_X, QUANTIZE_BTN_Y,
  REDO_BTN_H, REDO_BTN_W, REDO_BTN_X, REDO_BTN_Y,
  SEL_ACT_BTN_H, SEL_ACT_BTN_W, SEL_ACT_BTN_X, SEL_ACT_BTN_Y,
  SEL_BTN_H, SEL_BTN_W, SEL_BTN_X, SEL_BTN_Y,
  SEL_POP_H, SEL_POP_W, SEL_POP_X, SEL_POP_Y,
  SEQ_PANEL_H, SEQ_PANEL_W, SEQ_PANEL_X, SEQ_PANEL_Y,
  SHAPE_SEG_H, SHAPE_SEG_ITEM_W, SHAPE_SEG_W, SHAPE_SEG_X, SHAPE_SEG_Y,
  STEP_BAR_BOTTOM_OFFSET, STEP_BAR_TOP_OFFSET,
  STEP_POPOVER_H, STEP_POPOVER_W,
  STEP_STAC_STRIP_H, STEP_STAC_STRIP_Y_OFFSET,
  STEREO_SEG_H, STEREO_SEG_ITEM_W, STEREO_SEG_W, STEREO_SEG_X, STEREO_SEG_Y,
  SYNC_BTN_H, SYNC_BTN_W, SYNC_BTN_X, SYNC_BTN_Y,
  TAP_BTN_H, TAP_BTN_W, TAP_BTN_X, TAP_BTN_Y,
  TOOLS_BTN_H, TOOLS_BTN_W, TOOLS_BTN_X, TOOLS_BTN_Y,
  TOOLS_MENU_H, TOOLS_MENU_W, TOOLS_MENU_X, TOOLS_MENU_Y,
  UNDO_BTN_H, UNDO_BTN_W, UNDO_BTN_X, UNDO_BTN_Y,
  HIT_LOCK_BTN, HIT_MIDI_BTN, HIT_PERF_TOGGLE, HIT_USER_BTN,
  LOCK_BTN_H, LOCK_BTN_W, LOCK_BTN_X, LOCK_BTN_Y,
  MIDI_BTN_H, MIDI_BTN_W, MIDI_BTN_X, MIDI_BTN_Y,
  PERF_TOGGLE_H, PERF_TOGGLE_W, PERF_TOGGLE_X, PERF_TOGGLE_Y,
  USER_BTN_H, USER_BTN_W, USER_BTN_X, USER_BTN_Y,
  getKnobCx, getKnobCy, getKnobValueRectW, getKnobValueRectX, getKnobValueRectY,
  getKnobVisualRadius, getStepPopoverX, getStepPopoverY, getStepX, getTieGapWidth,
  isPrimaryKnob,
} from '../layout/MorseLayout';
import { clampRange } from '../geapanel/Geometry';
import { LEARN_ARMED } from '../midi/MorseMidiModel';
import { renderM32Overlays, renderPerformanceMode } from '../midi/MorseMidiOverlayRenderer';

function getNumericTargetTitle(target: number): string {
  if (target === DRAG_BPM_ID) return 'INTERNAL TEMPO (BPM)';
  if (target === NUM_EDIT_STEPS_ID) return 'PATTERN LENGTH (STEPS)';
  if (target === PARAM_DEPTH) return 'DEPTH (%)';
  if (target === PARAM_GATE) return 'GATE (%)';
  if (target === PARAM_MIX) return 'MIX (%)';
  if (target === PARAM_SWING) return 'SWING (%)';
  if (target === PARAM_ATTACK) return 'ATTACK (MS)';
  if (target === PARAM_RELEASE) return 'RELEASE (MS)';
  if (target === PARAM_OUTPUT) return 'OUTPUT GAIN (DB)';
  return 'VALUE';
}

function getNumericTargetRangeHint(target: number): string {
  if (target === DRAG_BPM_ID) return 'RANGE: 30.0 TO 300.0 BPM';
  if (target === NUM_EDIT_STEPS_ID) return 'RANGE: 1 TO 32 STEPS';
  if (target === PARAM_GATE) return 'RANGE: 1 TO 100 %';
  if (target === PARAM_DEPTH || target === PARAM_MIX || target === PARAM_SWING) return 'RANGE: 0 TO 100 %';
  if (target === PARAM_ATTACK) return 'RANGE: 0.1 TO 150.0 MS';
  if (target === PARAM_RELEASE) return 'RANGE: 0.1 TO 250.0 MS';
  if (target === PARAM_OUTPUT) return 'RANGE: -24.0 TO +12.0 DB (0.0 NOMINAL)';
  return '';
}

function getNumericKeyLabel(cell: number): string {
  if (cell === 0) return '7';
  if (cell === 1) return '8';
  if (cell === 2) return '9';
  if (cell === 3) return 'BKSP';
  if (cell === 4) return '4';
  if (cell === 5) return '5';
  if (cell === 6) return '6';
  if (cell === 7) return 'CLR';
  if (cell === 8) return '1';
  if (cell === 9) return '2';
  if (cell === 10) return '3';
  if (cell === 11) return '-';
  if (cell === 12) return '0';
  if (cell === 13) return '.';
  if (cell === 14) return 'DEF';
  return 'APPLY';
}

export class MorseMiniRenderer {
  private buildContextualHint(state: MorseMiniState): string {
    if (state.activeDragKnob === DRAG_BPM_ID) {
      const fine = state.dragFineActive !== 0 ? ' [FINE]' : '';
      return `TEMPO ${formatOneDecimal(state.internalBpm)} BPM${fine}  |  DBL-CLICK: 120.0 BPM`;
    }
    if (state.activeDragKnob >= 0 && state.activeDragKnob < NUM_KNOBS) {
      const k = state.activeDragKnob;
      const fine = state.dragFineActive !== 0 ? ' [FINE]' : '';
      const detentNote = k === PARAM_OUTPUT ? '  |  0.0 DB DETENT' : '';
      return `${state.getKnobLabel(k)} ${state.getKnobDisplayText(k)}${fine}${detentNote}  |  SHIFT: FINE`;
    }
    if (state.stepDragMode === STEP_DRAG_PAINT) {
      return state.stepDragPaintTarget !== 0
        ? 'PAINTING ACTIVE STEPS  |  RELEASE TO COMMIT'
        : 'ERASING STEPS  |  RELEASE TO COMMIT';
    }
    if (state.stepDragMode === STEP_DRAG_LEVEL && state.stepDragStartStep >= 0) {
      const pct = Math.round(state.getStepLevel(state.stepDragStartStep) * 100);
      return `STEP ${state.stepDragStartStep + 1} LEVEL ${pct}%  |  SHIFT: FINE`;
    }
    if (state.stepDragMode === STEP_DRAG_SELECT && state.hasSelection()) {
      return `SELECTED STEPS ${state.selStart + 1}-${state.selEnd + 1} (${state.getSelectionCount()})  |  CLICK SEL ACTIONS`;
    }

    const h = state.hoverTarget;
    if (h >= HIT_KNOB_BASE && h < HIT_KNOB_BASE + NUM_KNOBS) {
      const k = h - HIT_KNOB_BASE;
      return `${state.getKnobLabel(k)} ${state.getKnobDisplayText(k)}  |  DRAG | SHIFT: FINE | R-CLK: TYPE`;
    }
    if (h >= HIT_KNOB_VAL_BASE && h < HIT_KNOB_VAL_BASE + NUM_KNOBS) {
      const k = h - HIT_KNOB_VAL_BASE;
      return `CLICK TO TYPE EXACT ${state.getKnobLabel(k)} VALUE`;
    }
    if (h === HIT_LEN_VAL) {
      return 'CLICK TO TYPE EXACT PATTERN LENGTH (1-32 STEPS)';
    }
    if (h === HIT_ENV_PLOT) {
      return 'RHYTHM ENVELOPE  |  CLICK TO FOCUS STEP  |  R-CLICK: INSPECTOR';
    }
    if (h === HIT_FOLLOW_BTN) {
      return state.followPlayback !== 0
        ? 'FOLLOW PLAYBACK ON  |  VIEW TRACKS PLAYING BANK & PAGE'
        : 'FOLLOW PLAYBACK OFF  |  CLICK TO AUTO-TRACK PLAYING BANK';
    }
    if (h === HIT_SEL_BTN) {
      return state.selModeActive !== 0
        ? 'SELECT MODE ON  |  DRAG ACROSS STEPS FOR BATCH EDIT'
        : 'SELECT MODE  |  TOGGLE MULTI-STEP RANGE SELECTION';
    }
    if (h === HIT_SEL_ACT_BTN) {
      return `BATCH ACTIONS FOR STEPS ${state.selStart + 1}-${state.selEnd + 1}`;
    }
    if (h === HIT_EUCLID_BTN) {
      return 'EUCLIDEAN GENERATOR  |  STEPS, PULSES, ROTATION + LIVE PREVIEW';
    }
    if (h === HIT_MUTATE_BTN) {
      return 'CONTROLLED MUTATE  |  AMOUNT 0-100%, PRESERVE RULES + PREVIEW';
    }
    if (h >= HIT_STEP_BASE && h < HIT_STEP_BASE + VISIBLE_STEPS) {
      const absIdx = state.getVisibleStepOffset() + (h - HIT_STEP_BASE);
      const lvl = Math.round(state.getStepLevel(absIdx) * 100);
      const rat = state.getStepRatchet(absIdx);
      const en = state.getStepEnabled(absIdx) !== 0 ? `LVL ${lvl}%` : 'MUTED';
      const ratTag = rat > 1 ? ` x${rat}` : '';
      return `STEP ${absIdx + 1}: ${en}${ratTag} | DRAG: PAINT/LVL | R-CLICK: EDIT`;
    }
    if (h >= HIT_TIE_BASE && h < HIT_TIE_BASE + VISIBLE_STEPS) {
      const absIdx = state.getVisibleStepOffset() + (h - HIT_TIE_BASE);
      const next = (absIdx + 1) % state.activeLength;
      return `TIE BRIDGE ${absIdx + 1} -> ${next + 1} | CLICK TO LINK / UNLINK`;
    }
    if (h >= HIT_STAC_BASE && h < HIT_STAC_BASE + VISIBLE_STEPS) {
      const absIdx = state.getVisibleStepOffset() + (h - HIT_STAC_BASE);
      return `STEP ${absIdx + 1} STACCATO | CLICK OR ALT+CLICK SHORT GATE`;
    }
    if (h === HIT_BPM) {
      return state.hostSyncActive !== 0
        ? `HOST LOCKED (${formatOneDecimal(state.effectiveBpm)} BPM) | DISABLE SYNC TO EDIT`
        : `INTERNAL ${formatOneDecimal(state.internalBpm)} BPM | DRAG | R-CLK: TYPE | DBL: 120`;
    }
    if (h === HIT_TAP) {
      return state.syncEnabled !== 0
        ? 'TAP TEMPO: DISABLE SYNC FOR INTERNAL CLOCK'
        : 'CLICK REPEATEDLY TO TAP INTERNAL TEMPO';
    }
    if (h === HIT_PRESET_MENU) return 'CLICK TO BROWSE ALL 16 FACTORY PRESETS';
    if (h === HIT_PRESET_REVERT) return 'REVERT EDITS BACK TO SELECTED FACTORY PRESET';
    if (h === HIT_BANK_A || h === HIT_BANK_B) return 'SELECT EDITING BANK (PRESERVES CHAIN SEQUENCE)';
    if (h === HIT_TOOLS_BTN) return 'PATTERN TOOLS: CLEAR, FILL, SHIFT, COPY, SWAP';

    const editTag = state.selectedBank === 0 ? 'EDIT A' : 'EDIT B';
    const playTag = state.playingBank === 0 ? 'PLAY A' : 'PLAY B';
    const bankSummary = state.selectedBank === state.playingBank
      ? (state.selectedBank === 0 ? 'BANK A' : 'BANK B')
      : `${editTag} / ${playTag}`;
    const syncTag = state.hostSyncActive !== 0 ? 'HOST SYNC' : 'INT CLOCK';
    return `${bankSummary}  |  ${state.activeLength} STEPS  |  ${getDivisionLabel(state.divisionIndex)} @ ${formatOneDecimal(state.bpm)} BPM  |  ${syncTag}`;
  }

  private drawMorseBrandEmblem(cmd: RenderCommandBuffer, x: number, y: number): void {
    cmd.fillRoundedRect(x, y, 32, 32, 5, TOKEN_GRAPHITE_PANEL);
    cmd.strokeRoundedRect(x, y, 32, 32, 5, 1.0, TOKEN_DARK_BORDER);
    cmd.fillRoundedRect(x + 5, y + 7, 10, 4, 2, TOKEN_ORANGE);
    cmd.fillRoundedRect(x + 17, y + 7, 10, 4, 2, TOKEN_ORANGE);
    cmd.fillCircle(x + 7, y + 16, 2.2, TOKEN_TEXT_LIGHT);
    cmd.fillRoundedRect(x + 12, y + 14, 10, 4, 2, TOKEN_ORANGE_LIT);
    cmd.fillCircle(x + 25, y + 16, 2.2, TOKEN_TEXT_LIGHT);
    cmd.fillCircle(x + 8, y + 24, 2.1, TOKEN_TEXT_SECONDARY);
    cmd.fillCircle(x + 16, y + 24, 2.1, TOKEN_TEXT_SECONDARY);
    cmd.fillCircle(x + 24, y + 24, 2.1, TOKEN_ORANGE);
  }

  private renderOverlays(state: MorseMiniState, cmd: RenderCommandBuffer): void {
    if (state.openOverlay === OVERLAY_NONE) return;
    if (renderM32Overlays(state, cmd)) return;

    // 1. Preset Browser Dropdown Menu
    if (state.openOverlay === OVERLAY_PRESETS) {
      cmd.fillRoundedRect(PRESET_MENU_X + 3, PRESET_MENU_Y + 4, PRESET_MENU_W, PRESET_MENU_H, RADIUS_POPOVER, TOKEN_POPOVER_SHADOW);
      cmd.fillRoundedRect(PRESET_MENU_X, PRESET_MENU_Y, PRESET_MENU_W, PRESET_MENU_H, RADIUS_POPOVER, TOKEN_GRAPHITE_PANEL);
      cmd.strokeRoundedRect(PRESET_MENU_X, PRESET_MENU_Y, PRESET_MENU_W, PRESET_MENU_H, RADIUS_POPOVER, 1.2, TOKEN_DARK_BORDER);

      for (let i = 0; i < NUM_FACTORY_PRESETS; i++) {
        const col = i < PRESET_MENU_ROWS ? 0 : 1;
        const row = i % PRESET_MENU_ROWS;
        const ix = PRESET_MENU_X + 8 + col * (PRESET_MENU_ITEM_W + 4);
        const iy = PRESET_MENU_Y + 8 + row * (PRESET_MENU_ITEM_H + 2);
        const isSel = state.presetIndex === i;
        const isHov = state.hoverTarget === HIT_PRESET_ITEM_BASE + i;
        const bg = isSel ? TOKEN_ORANGE : isHov ? TOKEN_GRAPHITE_HOVER : TOKEN_DARK_PANEL;
        cmd.fillRoundedRect(ix, iy, PRESET_MENU_ITEM_W, PRESET_MENU_ITEM_H, 4, bg);
        if (isHov && !isSel) {
          cmd.strokeRoundedRect(ix, iy, PRESET_MENU_ITEM_W, PRESET_MENU_ITEM_H, 4, 1.0, TOKEN_ORANGE);
        }
        cmd.drawText(
          getFactoryPresetName(i),
          ix + 8,
          iy + 17.5,
          9.5,
          isSel ? TOKEN_TEXT_LIGHT : isHov ? TOKEN_TEXT_LIGHT : TOKEN_TEXT_SECONDARY,
          TEXT_ALIGN_LEFT,
          isSel ? 1 : 0
        );
      }
      return;
    }

    // 2. Pattern Tools Popover
    if (state.openOverlay === OVERLAY_PATTERN_TOOLS) {
      cmd.fillRoundedRect(TOOLS_MENU_X + 3, TOOLS_MENU_Y + 4, TOOLS_MENU_W, TOOLS_MENU_H, RADIUS_POPOVER, TOKEN_POPOVER_SHADOW);
      cmd.fillRoundedRect(TOOLS_MENU_X, TOOLS_MENU_Y, TOOLS_MENU_W, TOOLS_MENU_H, RADIUS_POPOVER, TOKEN_GRAPHITE_PANEL);
      cmd.strokeRoundedRect(TOOLS_MENU_X, TOOLS_MENU_Y, TOOLS_MENU_W, TOOLS_MENU_H, RADIUS_POPOVER, 1.2, TOKEN_DARK_BORDER);

      const bankLabel = state.selectedBank === 0 ? 'BANK A' : 'BANK B';
      cmd.drawText(`PATTERN TOOLS  (${bankLabel})`, TOOLS_MENU_X + 12, TOOLS_MENU_Y + 17, 9.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);

      const cols = 3;
      const btnW = 100;
      const btnH = 26;
      for (let i = 0; i < NUM_PATTERN_TOOLS; i++) {
        const col = i % cols;
        const row = Math.floor(i / cols);
        const bx = TOOLS_MENU_X + 10 + col * (btnW + 6);
        const by = TOOLS_MENU_Y + 26 + row * (btnH + 5);
        const hov = state.hoverTarget === HIT_TOOL_ITEM_BASE + i;
        drawHardwareButton(
          cmd, bx, by, btnW, btnH, getPatternToolLabel(i),
          false, hov, false, TOKEN_ORANGE, 9, 4, true, 0
        );
      }
      return;
    }

    // 3. Contextual Step Editor Popover
    if (state.openOverlay === OVERLAY_STEP_EDITOR && state.popoverStepIndex >= 0) {
      const absIdx = state.popoverStepIndex;
      const vis = clampRange(absIdx - state.getVisibleStepOffset(), 0, VISIBLE_STEPS - 1);
      const px = getStepPopoverX(vis);
      const py = getStepPopoverY();

      cmd.fillRoundedRect(px + 3, py + 4, STEP_POPOVER_W, STEP_POPOVER_H, RADIUS_POPOVER, TOKEN_POPOVER_SHADOW);
      cmd.fillRoundedRect(px, py, STEP_POPOVER_W, STEP_POPOVER_H, RADIUS_POPOVER, TOKEN_GRAPHITE_PANEL);
      cmd.strokeRoundedRect(px, py, STEP_POPOVER_W, STEP_POPOVER_H, RADIUS_POPOVER, 1.4, TOKEN_ORANGE);

      const en = state.getStepEnabled(absIdx) !== 0;
      const stac = state.getStepStaccato(absIdx) !== 0;
      const tie = state.getStepTie(absIdx) !== 0;
      const lvl = state.getStepLevel(absIdx);
      const gateOvr = state.getStepGateOverride(absIdx);
      const rat = state.getStepRatchet(absIdx);

      cmd.drawText(`STEP ${absIdx + 1} INSPECTOR`, px + 12, py + 20, 10, TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, 1);
      drawHardwareButton(cmd, px + STEP_POPOVER_W - 26, py + 6, 20, 20, 'X', false, false, false, TOKEN_RED, 9, 3, true, 0);

      drawHardwareButton(cmd, px + 10, py + 34, 72, 24, en ? 'ACTIVE' : 'MUTED', en, false, false, TOKEN_ORANGE, 9, 4, true, 0);
      drawHardwareButton(cmd, px + 88, py + 34, 76, 24, 'STACCATO', stac, false, false, TOKEN_RED, 9, 4, true, 0);
      drawHardwareButton(cmd, px + 170, py + 34, 72, 24, 'TIE NEXT', tie, false, false, TOKEN_AMBER, 9, 4, true, 0);

      cmd.drawText('LEVEL', px + 12, py + 89, 9, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      const lvlTrackX = px + 68;
      const lvlTrackW = STEP_POPOVER_W - 114;
      const lvlNorm = clampRange((lvl - 0.10) / 0.90, 0.0, 1.0);
      cmd.drawProgressBar(lvlTrackX, py + 80, lvlTrackW, 10, lvlNorm, 4, TOKEN_DARK_PANEL, TOKEN_ORANGE);
      cmd.fillCircle(lvlTrackX + lvlNorm * lvlTrackW, py + 85, 6, TOKEN_TEXT_LIGHT);
      cmd.drawText(`${Math.round(lvl * 100)}%`, px + STEP_POPOVER_W - 10, py + 89, 9, TOKEN_TEXT_LIGHT, TEXT_ALIGN_RIGHT, 1);

      cmd.drawText('GATE', px + 12, py + 126, 9, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      const gateTrackX = px + 68;
      const gateTrackW = STEP_POPOVER_W - 134;
      const gateDisp = gateOvr < 0.0 ? state.getGatePlain() : gateOvr;
      const gateNorm = clampRange((gateDisp - 0.05) / 0.95, 0.0, 1.0);
      cmd.drawProgressBar(
        gateTrackX, py + 118, gateTrackW, 10, gateNorm, 4, TOKEN_DARK_PANEL,
        gateOvr < 0.0 ? TOKEN_TEXT_SECONDARY : TOKEN_AMBER
      );
      cmd.fillCircle(gateTrackX + gateNorm * gateTrackW, py + 123, 5.5, gateOvr < 0.0 ? TOKEN_TEXT_SECONDARY : TOKEN_AMBER);
      drawHardwareButton(
        cmd, px + STEP_POPOVER_W - 56, py + 112, 46, 22,
        gateOvr < 0.0 ? 'GLOB' : `${Math.round(gateOvr * 100)}%`,
        gateOvr >= 0.0, false, false, TOKEN_AMBER, 8.5, 4, true, 0
      );

      cmd.drawText('RATCHET', px + 12, py + 168, 9, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      const rTrackX = px + 74;
      const rItemW = 42;
      drawSegmentedTrack(cmd, rTrackX, py + 152, rItemW * 4, 24, true, 4);
      for (let r = 0; r < 4; r++) {
        drawSegmentedItem(
          cmd, rTrackX + r * rItemW, py + 152, rItemW, 24,
          `${r + 1}x`, rat === r + 1, false, false, TOKEN_ORANGE, 9.5, true
        );
      }
      return;
    }

    // 4. Configurable Euclidean Pattern Popover (M3.1)
    if (state.openOverlay === OVERLAY_EUCLIDEAN) {
      const px = EUCLID_POP_X;
      const py = EUCLID_POP_Y;
      cmd.fillRoundedRect(px + 4, py + 5, EUCLID_POP_W, EUCLID_POP_H, RADIUS_POPOVER, TOKEN_POPOVER_SHADOW);
      cmd.fillRoundedRect(px, py, EUCLID_POP_W, EUCLID_POP_H, RADIUS_POPOVER, TOKEN_GRAPHITE_PANEL);
      cmd.strokeRoundedRect(px, py, EUCLID_POP_W, EUCLID_POP_H, RADIUS_POPOVER, 1.4, TOKEN_ORANGE);

      cmd.drawText('EUCLIDEAN PATTERN  [LIVE PREVIEW]', px + 14, py + 22, 10, TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, 1);
      drawHardwareButton(cmd, px + EUCLID_POP_W - 28, py + 8, 20, 20, 'X', false, false, false, TOKEN_RED, 9, 3, true, 0);

      // Row 1: Steps (1..32)
      cmd.drawText('STEPS (LENGTH)', px + 14, py + 57, 9.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      drawHardwareButton(cmd, px + 188, py + 40, 34, 26, '-', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);
      drawNumericDisplay(cmd, px + 226, py + 40, 68, 26, `${state.euclidSteps}`, '', TOKEN_TEXT_LIGHT, false, false, 13);
      drawHardwareButton(cmd, px + 298, py + 40, 34, 26, '+', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);

      // Row 2: Pulses (0..Steps)
      cmd.drawText('PULSES (HITS)', px + 14, py + 91, 9.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      drawHardwareButton(cmd, px + 188, py + 74, 34, 26, '-', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);
      drawNumericDisplay(cmd, px + 226, py + 74, 68, 26, `${state.euclidPulses}`, '', TOKEN_ORANGE_LIT, true, false, 13);
      drawHardwareButton(cmd, px + 298, py + 74, 34, 26, '+', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);

      // Row 3: Rotation (0..Steps-1)
      cmd.drawText('ROTATION (OFFSET)', px + 14, py + 125, 9.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      drawHardwareButton(cmd, px + 188, py + 108, 34, 26, '-', false, false, false, TOKEN_AMBER, 12, 4, true, 0);
      drawNumericDisplay(cmd, px + 226, py + 108, 68, 26, `${state.euclidRotation}`, '', TOKEN_AMBER, false, false, 13);
      drawHardwareButton(cmd, px + 298, py + 108, 34, 26, '+', false, false, false, TOKEN_AMBER, 12, 4, true, 0);

      // Row 4: Keep Existing Levels toggle + density summary
      drawHardwareButton(
        cmd, px + 14, py + 144, 196, 24,
        state.euclidKeepLevels !== 0 ? 'KEEP LEVELS: ON' : 'KEEP LEVELS: OFF',
        state.euclidKeepLevels !== 0, false, false, TOKEN_GREEN, 9, 4, true, 0
      );
      cmd.drawText(
        `E(${state.euclidPulses}, ${state.euclidSteps}) ROT ${state.euclidRotation}`,
        px + EUCLID_POP_W - 14,
        py + 160,
        9.5,
        TOKEN_AMBER,
        TEXT_ALIGN_RIGHT,
        1
      );

      // Footer: CANCEL | APPLY
      drawHardwareButton(cmd, px + EUCLID_POP_W - 180, py + 178, 78, 26, 'CANCEL', false, false, false, TOKEN_RED, 9.5, 4, true, 0);
      drawHardwareButton(cmd, px + EUCLID_POP_W - 94, py + 178, 80, 26, 'APPLY', true, false, false, TOKEN_ORANGE, 9.5, 4, true, 0);
      return;
    }

    // 5. Controlled Musical Mutate Popover (M3.1)
    if (state.openOverlay === OVERLAY_MUTATE) {
      const px = MUTATE_POP_X;
      const py = MUTATE_POP_Y;
      cmd.fillRoundedRect(px + 4, py + 5, MUTATE_POP_W, MUTATE_POP_H, RADIUS_POPOVER, TOKEN_POPOVER_SHADOW);
      cmd.fillRoundedRect(px, py, MUTATE_POP_W, MUTATE_POP_H, RADIUS_POPOVER, TOKEN_GRAPHITE_PANEL);
      cmd.strokeRoundedRect(px, py, MUTATE_POP_W, MUTATE_POP_H, RADIUS_POPOVER, 1.4, TOKEN_AMBER);

      cmd.drawText('CONTROLLED MUTATE  [LIVE PREVIEW]', px + 14, py + 22, 10, TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, 1);
      drawHardwareButton(cmd, px + MUTATE_POP_W - 28, py + 8, 20, 20, 'X', false, false, false, TOKEN_RED, 9, 3, true, 0);

      // Row 1: Amount 0..100%
      cmd.drawText('AMOUNT', px + 14, py + 56, 9.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      drawHardwareButton(cmd, px + 84, py + 40, 26, 24, '-', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);
      const amtNorm = clampRange(state.mutateAmount * 0.01, 0.0, 1.0);
      cmd.drawProgressBar(px + 116, py + 47, 208, 10, amtNorm, 4, TOKEN_DARK_PANEL, TOKEN_ORANGE);
      cmd.fillCircle(px + 116 + amtNorm * 208, py + 52, 6, TOKEN_TEXT_LIGHT);
      drawHardwareButton(cmd, px + 330, py + 40, 26, 24, '+', false, false, false, TOKEN_ORANGE, 12, 4, true, 0);
      cmd.drawText(`${state.mutateAmount}%`, px + MUTATE_POP_W - 14, py + 56, 11, TOKEN_ORANGE_LIT, TEXT_ALIGN_RIGHT, 1);

      // Row 2: Attributes to mutate
      cmd.drawText('MUTATE ATTRIBUTES', px + 14, py + 82, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      const attrLabels = ['ACTIVE', 'LEVELS', 'TIES', 'STAC', 'RATCHET'];
      const attrBits = [MUTATE_FLAG_ACTIVE, MUTATE_FLAG_LEVELS, MUTATE_FLAG_TIES, MUTATE_FLAG_STACCATO, MUTATE_FLAG_RATCHETS];
      for (let i = 0; i < 5; i++) {
        const on = (state.mutateFlags & attrBits[i]) !== 0;
        const hov = state.hoverTarget === HIT_MUTATE_FLAG_BASE + i;
        drawHardwareButton(cmd, px + 14 + i * 84, py + 90, 78, 24, attrLabels[i], on, hov, false, TOKEN_ORANGE, 8.5, 4, true, 0);
      }

      // Row 3: Preservation constraints
      cmd.drawText('MUSICAL PRESERVATION', px + 14, py + 132, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
      const presLabels = ['KEEP DOWNBEAT', 'KEEP TIE GROUPS', 'KEEP DENSITY'];
      const presBits = [MUTATE_FLAG_PRESERVE_DOWNBEAT, MUTATE_FLAG_PRESERVE_TIES, MUTATE_FLAG_PRESERVE_DENSITY];
      for (let i = 0; i < 3; i++) {
        const on = (state.mutateFlags & presBits[i]) !== 0;
        const hov = state.hoverTarget === HIT_MUTATE_FLAG_BASE + 5 + i;
        drawHardwareButton(cmd, px + 14 + i * 142, py + 140, 134, 24, presLabels[i], on, hov, false, TOKEN_GREEN, 8.5, 4, true, 0);
      }

      cmd.drawText(
        state.mutateAmount === 0
          ? '0% AMOUNT = EXACT ORIGINAL PATTERN (NO CHANGES)'
          : `SEED #${state.mutateSeed & 0xffff}  |  CLICK NEW VARIATION TO EXPLORE`,
        px + 14,
        py + 194,
        8.5,
        TOKEN_TEXT_SECONDARY,
        TEXT_ALIGN_LEFT,
        0
      );

      // Footer: NEW VARIATION | CANCEL | APPLY
      drawHardwareButton(cmd, px + 14, py + 214, 118, 26, 'NEW VARIATION', false, false, false, TOKEN_AMBER, 9, 4, true, 0);
      drawHardwareButton(cmd, px + MUTATE_POP_W - 180, py + 214, 78, 26, 'CANCEL', false, false, false, TOKEN_RED, 9.5, 4, true, 0);
      drawHardwareButton(cmd, px + MUTATE_POP_W - 94, py + 214, 80, 26, 'APPLY', true, false, false, TOKEN_ORANGE, 9.5, 4, true, 0);
      return;
    }

    // 6. Multi-Step Selection Batch Actions Popover (M3.1)
    if (state.openOverlay === OVERLAY_SELECTION_TOOLS) {
      const px = SEL_POP_X;
      const py = SEL_POP_Y;
      cmd.fillRoundedRect(px + 4, py + 5, SEL_POP_W, SEL_POP_H, RADIUS_POPOVER, TOKEN_POPOVER_SHADOW);
      cmd.fillRoundedRect(px, py, SEL_POP_W, SEL_POP_H, RADIUS_POPOVER, TOKEN_GRAPHITE_PANEL);
      cmd.strokeRoundedRect(px, py, SEL_POP_W, SEL_POP_H, RADIUS_POPOVER, 1.4, TOKEN_AMBER);

      cmd.drawText(
        `SELECTION: STEPS ${state.selStart + 1}-${state.selEnd + 1} (${state.getSelectionCount()})`,
        px + 12, py + 22, 10, TOKEN_AMBER, TEXT_ALIGN_LEFT, 1
      );
      drawHardwareButton(cmd, px + SEL_POP_W - 28, py + 8, 20, 20, 'X', false, false, false, TOKEN_RED, 9, 3, true, 0);

      const cols = 4;
      const btnW = 84;
      const btnH = 26;
      for (let i = 0; i < NUM_SEL_OPS; i++) {
        const col = i % cols;
        const row = Math.floor(i / cols);
        const bx = px + 12 + col * (btnW + 5);
        const by = py + 38 + row * (btnH + 6);
        const hov = state.hoverTarget === HIT_SEL_OP_BASE + i;
        const disabledPaste = i === 13 && state.clipLen <= 0;
        if (disabledPaste) {
          cmd.fillRoundedRect(bx, by, btnW, btnH, 4, 0x1c1e20ff);
          cmd.strokeRoundedRect(bx, by, btnW, btnH, 4, 1.0, TOKEN_DARK_BORDER);
          cmd.drawText(getSelectionOpLabel(i), bx + btnW * 0.5, by + btnH * 0.5 + 3.0, 8.5, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_CENTER, 0);
        } else {
          drawHardwareButton(cmd, bx, by, btnW, btnH, getSelectionOpLabel(i), false, hov, false, TOKEN_ORANGE, 8.5, 4, true, 0);
        }
      }

      drawHardwareButton(cmd, px + 12, py + SEL_POP_H - 36, 112, 24, 'CLEAR SELECT', false, false, false, TOKEN_RED, 8.5, 4, true, 0);
      drawHardwareButton(cmd, px + SEL_POP_W - 86, py + SEL_POP_H - 36, 74, 24, 'CLOSE', true, false, false, TOKEN_ORANGE, 9, 4, true, 0);
      return;
    }

    // 7. Direct Numeric Edit Popover (M3.1)
    if (state.openOverlay === OVERLAY_NUMERIC_EDIT) {
      const px = NUM_POP_X;
      const py = NUM_POP_Y;
      cmd.fillRoundedRect(px + 4, py + 5, NUM_POP_W, NUM_POP_H, RADIUS_POPOVER, TOKEN_POPOVER_SHADOW);
      cmd.fillRoundedRect(px, py, NUM_POP_W, NUM_POP_H, RADIUS_POPOVER, TOKEN_GRAPHITE_PANEL);
      cmd.strokeRoundedRect(px, py, NUM_POP_W, NUM_POP_H, RADIUS_POPOVER, 1.4, TOKEN_ORANGE);

      cmd.drawText(getNumericTargetTitle(state.numEditTarget), px + 14, py + 22, 10, TOKEN_TEXT_LIGHT, TEXT_ALIGN_LEFT, 1);
      drawHardwareButton(cmd, px + NUM_POP_W - 28, py + 8, 20, 20, 'X', false, false, false, TOKEN_RED, 9, 3, true, 0);

      // Input OLED display box
      const dispText = state.numEditText.length > 0 ? `${state.numEditText}_` : '_';
      drawNumericDisplay(
        cmd, px + 14, py + 32, NUM_POP_W - 28, 34,
        dispText,
        state.numEditError.length > 0 ? state.numEditError : getNumericTargetRangeHint(state.numEditTarget),
        state.numEditError.length > 0 ? TOKEN_RED : TOKEN_ORANGE_LIT,
        true,
        false,
        16
      );

      // 4x4 Tactile Keypad
      const kw = 68;
      const kh = 28;
      for (let r = 0; r < 4; r++) {
        for (let c = 0; c < 4; c++) {
          const cell = r * 4 + c;
          const kx = px + 14 + c * (kw + 4);
          const ky = py + 86 + r * (kh + 4);
          const isApply = cell === 15;
          const isDef = cell === 14;
          const isUtil = cell === 3 || cell === 7;
          const hov = state.hoverTarget === HIT_NUM_KEY_BASE + cell;
          drawHardwareButton(
            cmd, kx, ky, kw, kh, getNumericKeyLabel(cell),
            isApply, hov, false,
            isApply ? TOKEN_ORANGE : isDef ? TOKEN_GREEN : isUtil ? TOKEN_AMBER : TOKEN_ORANGE,
            isApply || isDef || isUtil ? 9 : 11,
            4, true, 0
          );
        }
      }

      cmd.drawText('ESC: CANCEL  |  ENTER: APPLY', px + NUM_POP_W - 14, py + NUM_POP_H - 12, 8, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_RIGHT, 1);
      cmd.drawText('CANCEL', px + 14, py + NUM_POP_H - 12, 8.5, TOKEN_RED, TEXT_ALIGN_LEFT, 1);
      return;
    }

    // 8. Info / Shortcuts Modal
    if (state.openOverlay === OVERLAY_ABOUT) {
      cmd.fillRect(0, 0, EDITOR_BASE_WIDTH, EDITOR_BASE_HEIGHT, TOKEN_SCRIM);
      cmd.fillRoundedRect(ABOUT_MODAL_X, ABOUT_MODAL_Y, ABOUT_MODAL_W, ABOUT_MODAL_H, RADIUS_POPOVER, TOKEN_SURFACE_LIGHT);
      cmd.strokeRoundedRect(ABOUT_MODAL_X, ABOUT_MODAL_Y, ABOUT_MODAL_W, ABOUT_MODAL_H, RADIUS_POPOVER, 1.4, TOKEN_BORDER_STRONG);

      this.drawMorseBrandEmblem(cmd, ABOUT_MODAL_X + 20, ABOUT_MODAL_Y + 18);
      cmd.drawText('MORSE', ABOUT_MODAL_X + 62, ABOUT_MODAL_Y + 34, 16, TOKEN_TEXT_DARK, TEXT_ALIGN_LEFT, 1);
      cmd.drawText('RHYTHMIC AMPLITUDE SEQUENCER  |  v0.3.2.1', ABOUT_MODAL_X + 62, ABOUT_MODAL_Y + 48, 9, TOKEN_TEXT_DARK_MUTED, TEXT_ALIGN_LEFT, 1);
      drawHardwareButton(cmd, ABOUT_MODAL_X + ABOUT_MODAL_W - 30, ABOUT_MODAL_Y + 10, 22, 22, 'X', false, false, false, TOKEN_ORANGE, 9, 4, false, 0);

      cmd.drawLine(ABOUT_MODAL_X + 20, ABOUT_MODAL_Y + 62, ABOUT_MODAL_X + ABOUT_MODAL_W - 20, ABOUT_MODAL_Y + 62, 1.0, TOKEN_BORDER_LIGHT);
      cmd.drawText('PERFORMANCE & SEQUENCER SHORTCUTS', ABOUT_MODAL_X + 20, ABOUT_MODAL_Y + 82, 9.5, TOKEN_ORANGE, TEXT_ALIGN_LEFT, 1);
      cmd.drawText('CLICK PAD             TOGGLE STEP ON / OFF', ABOUT_MODAL_X + 20, ABOUT_MODAL_Y + 102, 9, TOKEN_TEXT_DARK, TEXT_ALIGN_LEFT, 0);
      cmd.drawText('HORIZONTAL / VERT     PAINT STEPS  /  ADJUST STEP LEVEL', ABOUT_MODAL_X + 20, ABOUT_MODAL_Y + 118, 9, TOKEN_TEXT_DARK, TEXT_ALIGN_LEFT, 0);
      cmd.drawText('SHIFT / ALT + CLICK   ACCENT (100%)  /  STACCATO GATE', ABOUT_MODAL_X + 20, ABOUT_MODAL_Y + 134, 9, TOKEN_TEXT_DARK, TEXT_ALIGN_LEFT, 0);
      cmd.drawText('RIGHT-CLICK PAD       OPEN STEP INSPECTOR POPOVER', ABOUT_MODAL_X + 20, ABOUT_MODAL_Y + 150, 9, TOKEN_TEXT_DARK, TEXT_ALIGN_LEFT, 0);
      cmd.drawText('CLICK GAP BRIDGE      TIE / UNTIE ADJACENT OR WRAP STEPS', ABOUT_MODAL_X + 20, ABOUT_MODAL_Y + 166, 9, TOKEN_TEXT_DARK, TEXT_ALIGN_LEFT, 0);
      cmd.drawText('CLICK KNOB VALUE      DIRECT NUMERIC EDIT (TYPE EXACT VALUE)', ABOUT_MODAL_X + 20, ABOUT_MODAL_Y + 182, 9, TOKEN_TEXT_DARK, TEXT_ALIGN_LEFT, 0);
      cmd.drawText('SHIFT+DRAG / DBL-CLK  4x FINE PRECISION / RESET (0.0 DB)', ABOUT_MODAL_X + 20, ABOUT_MODAL_Y + 198, 9, TOKEN_TEXT_DARK, TEXT_ALIGN_LEFT, 0);
      cmd.drawText('PERF / MIDI / LOCK    STAGE MODE, MIDI CC/LEARN, PERF LOCK', ABOUT_MODAL_X + 20, ABOUT_MODAL_Y + 214, 9, TOKEN_TEXT_DARK, TEXT_ALIGN_LEFT, 0);
      cmd.drawText('USER PRESETS          SAVE, FAVORITE, DUPLICATE & IMPORT/EXPORT', ABOUT_MODAL_X + 20, ABOUT_MODAL_Y + 230, 9, TOKEN_TEXT_DARK, TEXT_ALIGN_LEFT, 0);

      drawHardwareButton(
        cmd, ABOUT_MODAL_X + ABOUT_MODAL_W - 86, ABOUT_MODAL_Y + ABOUT_MODAL_H - 38, 72, 26,
        'CLOSE', true, false, false, TOKEN_ORANGE, 9.5, 4, false, 0
      );
    }
  }

  public render(state: MorseMiniState, cmd: RenderCommandBuffer): void {
    state.ensureEnvelopePreviewUpToDate();

    cmd.reset();

    // M3.2 Performance Mode (Dedicated Stage UI — ZERO audio disruption on switch!)
    if (state.midi.performanceMode !== 0) {
      renderPerformanceMode(state, cmd);
      this.renderOverlays(state, cmd);
      state.dirty = 0;
      state.dirtyRegion.clear();
      return;
    }

    cmd.clear(TOKEN_CHASSIS_BG, EDITOR_BASE_WIDTH, EDITOR_BASE_HEIGHT);

    // =========================================================================
    // REGION A — HEADER (y = 0..64)
    // =========================================================================
    cmd.fillRect(0, 0, EDITOR_BASE_WIDTH, LAYOUT_HEADER_H, TOKEN_SURFACE_LIGHT);
    cmd.drawLine(0, LAYOUT_HEADER_H, EDITOR_BASE_WIDTH, LAYOUT_HEADER_H, 1.0, TOKEN_BORDER_LIGHT);

    this.drawMorseBrandEmblem(cmd, 16, 16);
    cmd.drawText('MORSE', 58, 32, 18.5, TOKEN_TEXT_DARK, TEXT_ALIGN_LEFT, 1);
    cmd.drawText('RHYTHMIC TREMOLO', 58, 46, 8.2, TOKEN_TEXT_DARK_MUTED, TEXT_ALIGN_LEFT, 1);

    // M3.2 PERF & MIDI Quick Access Buttons (non-overlapping x=166..280)
    drawHardwareButton(
      cmd, PERF_TOGGLE_X, PERF_TOGGLE_Y, PERF_TOGGLE_W, PERF_TOGGLE_H, 'PERF',
      false, state.hoverTarget === HIT_PERF_TOGGLE, false,
      TOKEN_ORANGE, 9, RADIUS_CONTROL, false, 0
    );
    const midiLearnArmed = state.midi.learnStatus === LEARN_ARMED;
    drawHardwareButton(
      cmd, MIDI_BTN_X, MIDI_BTN_Y, MIDI_BTN_W, MIDI_BTN_H,
      midiLearnArmed ? 'LRN' : 'MIDI',
      state.openOverlay === OVERLAY_MIDI_SETTINGS || midiLearnArmed,
      state.hoverTarget === HIT_MIDI_BTN, false,
      midiLearnArmed ? TOKEN_AMBER : TOKEN_GRAPHITE_PANEL, 9, RADIUS_CONTROL, false,
      midiLearnArmed ? TOKEN_RED : state.midi.midiEnabled !== 0 ? TOKEN_GREEN : 0
    );

    // Preset Selector
    drawHardwareButton(
      cmd, PRESET_PREV_X, PRESET_PREV_Y, PRESET_PREV_W, PRESET_PREV_H, '<',
      false, state.hoverTarget === HIT_PRESET_PREV, state.pressedTarget === HIT_PRESET_PREV,
      TOKEN_ORANGE, 12, RADIUS_CONTROL, false, 0
    );

    const presetMenuOpen = state.openOverlay === OVERLAY_PRESETS;
    const presetHov = state.hoverTarget === HIT_PRESET_MENU || presetMenuOpen;
    cmd.fillRoundedRect(PRESET_BOX_X, PRESET_BOX_Y, PRESET_BOX_W, PRESET_BOX_H, RADIUS_CONTROL, TOKEN_DARK_PANEL);
    cmd.strokeRoundedRect(
      PRESET_BOX_X, PRESET_BOX_Y, PRESET_BOX_W, PRESET_BOX_H, RADIUS_CONTROL,
      presetHov ? 1.3 : 1.0, presetHov ? TOKEN_ORANGE : TOKEN_DARK_BORDER
    );
    const presetTitle = state.presetModified !== 0
      ? `${getFactoryPresetName(state.presetIndex)} *`
      : getFactoryPresetName(state.presetIndex);
    cmd.drawText(
      presetTitle,
      PRESET_BOX_X + 12,
      PRESET_BOX_Y + 20.5,
      10,
      state.presetModified !== 0 ? TOKEN_AMBER : TOKEN_TEXT_LIGHT,
      TEXT_ALIGN_LEFT,
      1
    );
    cmd.drawText('v', PRESET_BOX_X + PRESET_BOX_W - 12, PRESET_BOX_Y + 20, 9, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_CENTER, 1);

    drawHardwareButton(
      cmd, PRESET_NEXT_X, PRESET_NEXT_Y, PRESET_NEXT_W, PRESET_NEXT_H, '>',
      false, state.hoverTarget === HIT_PRESET_NEXT, state.pressedTarget === HIT_PRESET_NEXT,
      TOKEN_ORANGE, 12, RADIUS_CONTROL, false, 0
    );

    if (state.presetModified !== 0) {
      drawHardwareButton(
        cmd, PRESET_REVERT_X, PRESET_REVERT_Y, PRESET_REVERT_W, PRESET_REVERT_H, 'REV',
        false, state.hoverTarget === HIT_PRESET_REVERT, false,
        TOKEN_AMBER, 9, RADIUS_CONTROL, false, 0
      );
    } else {
      drawMutedButton(cmd, PRESET_REVERT_X, PRESET_REVERT_Y, PRESET_REVERT_W, PRESET_REVERT_H, 'REV', false, 9, RADIUS_CONTROL);
    }

    // Bank A / B Segmented Control with unmistakable EDIT / PLAY / PEND indicators
    drawSegmentedTrack(cmd, BANK_TRACK_X, BANK_TRACK_Y, BANK_TRACK_W, BANK_TRACK_H, false, RADIUS_CONTROL);
    const bankASel = state.selectedBank === 0;
    const bankBSel = state.selectedBank === 1;
    const bankAPending = state.pendingBank === 0 && state.playingBank !== 0;
    const bankBPending = state.pendingBank === 1 && state.playingBank !== 1;

    drawSegmentedItem(
      cmd, BANK_A_X, BANK_A_Y, BANK_A_W, BANK_A_H, 'BANK A',
      bankASel, state.hoverTarget === HIT_BANK_A, false, TOKEN_ORANGE, 9.5, false
    );
    if (state.playingBank === 0) {
      cmd.fillCircle(BANK_A_X + 10, BANK_A_Y + 8.5, 3.0, TOKEN_GREEN);
      cmd.strokeCircle(BANK_A_X + 10, BANK_A_Y + 8.5, 3.0, 0.8, TOKEN_TEXT_LIGHT);
    } else if (bankAPending) {
      cmd.strokeCircle(BANK_A_X + 10, BANK_A_Y + 8.5, 3.0, 1.5, TOKEN_AMBER);
    }

    drawSegmentedItem(
      cmd, BANK_B_X, BANK_B_Y, BANK_B_W, BANK_B_H, 'BANK B',
      bankBSel, state.hoverTarget === HIT_BANK_B, false, TOKEN_AMBER, 9.5, false
    );
    if (state.playingBank === 1) {
      cmd.fillCircle(BANK_B_X + 10, BANK_B_Y + 8.5, 3.0, TOKEN_GREEN);
      cmd.strokeCircle(BANK_B_X + 10, BANK_B_Y + 8.5, 3.0, 0.8, TOKEN_TEXT_LIGHT);
    } else if (bankBPending) {
      cmd.strokeCircle(BANK_B_X + 10, BANK_B_Y + 8.5, 3.0, 1.5, TOKEN_ORANGE);
    }

    // Undo / Redo buttons
    if (state.canUndo()) {
      drawHardwareButton(cmd, UNDO_BTN_X, UNDO_BTN_Y, UNDO_BTN_W, UNDO_BTN_H, 'UNDO', false, state.hoverTarget === HIT_UNDO, false, TOKEN_ORANGE, 8.5, RADIUS_CONTROL, false, 0);
    } else {
      drawMutedButton(cmd, UNDO_BTN_X, UNDO_BTN_Y, UNDO_BTN_W, UNDO_BTN_H, 'UNDO', false, 8.5, RADIUS_CONTROL);
    }
    if (state.canRedo()) {
      drawHardwareButton(cmd, REDO_BTN_X, REDO_BTN_Y, REDO_BTN_W, REDO_BTN_H, 'REDO', false, state.hoverTarget === HIT_REDO, false, TOKEN_ORANGE, 8.5, RADIUS_CONTROL, false, 0);
    } else {
      drawMutedButton(cmd, REDO_BTN_X, REDO_BTN_Y, REDO_BTN_W, REDO_BTN_H, 'REDO', false, 8.5, RADIUS_CONTROL);
    }

    // Bypass hardware button
    const bypassed = state.bypass !== 0;
    drawHardwareButton(
      cmd, BYPASS_BTN_X, BYPASS_BTN_Y, BYPASS_BTN_W, BYPASS_BTN_H,
      bypassed ? 'BYPASS' : 'ACTIVE',
      bypassed, state.hoverTarget === HIT_BYPASS, state.pressedTarget === HIT_BYPASS,
      bypassed ? TOKEN_RED : TOKEN_GREEN, 9.5, RADIUS_CONTROL, false,
      bypassed ? TOKEN_TEXT_LIGHT : TOKEN_GREEN
    );

    drawHardwareButton(
      cmd, ABOUT_BTN_X, ABOUT_BTN_Y, ABOUT_BTN_W, ABOUT_BTN_H, 'INFO',
      state.openOverlay === OVERLAY_ABOUT, state.hoverTarget === HIT_ABOUT, false,
      TOKEN_GRAPHITE_PANEL, 9, RADIUS_CONTROL, false, 0
    );

    // =========================================================================
    // REGION B — PRIMARY CONTROLS (y = 74..258)
    // =========================================================================
    // --- Group 1: CLOCK & SYNC ---
    drawPanelCard(cmd, CLOCK_PANEL_X, CLOCK_PANEL_Y, CLOCK_PANEL_W, CLOCK_PANEL_H, RADIUS_CARD, TOKEN_SURFACE_LIGHT, TOKEN_BORDER_LIGHT);
    cmd.drawText('CLOCK & SYNC', CLOCK_PANEL_X + 12, CLOCK_PANEL_Y + 18, 9.5, TOKEN_TEXT_DARK_MUTED, TEXT_ALIGN_LEFT, 1);

    const playing = state.isPlaying !== 0;
    cmd.fillCircle(CLOCK_PANEL_X + CLOCK_PANEL_W - 44, CLOCK_PANEL_Y + 14.5, 3.0, playing ? TOKEN_GREEN : TOKEN_BORDER_STRONG);
    cmd.drawText(
      playing ? 'RUN' : 'IDLE',
      CLOCK_PANEL_X + CLOCK_PANEL_W - 12,
      CLOCK_PANEL_Y + 18,
      8.5,
      playing ? TOKEN_GREEN : TOKEN_TEXT_DARK_SUBTLE,
      TEXT_ALIGN_RIGHT,
      1
    );

    const syncOn = state.syncEnabled !== 0;
    const syncLocked = state.hostSyncActive !== 0;
    drawNumericDisplay(
      cmd, BPM_BOX_X, BPM_BOX_Y, BPM_BOX_W, BPM_BOX_H,
      formatOneDecimal(state.bpm),
      syncLocked ? 'HOST LOCKED' : 'INTERNAL BPM',
      syncLocked ? TOKEN_GREEN : TOKEN_ORANGE_LIT,
      state.hoverTarget === HIT_BPM || state.activeDragKnob === DRAG_BPM_ID,
      syncLocked,
      18
    );

    drawHardwareButton(
      cmd, SYNC_BTN_X, SYNC_BTN_Y, SYNC_BTN_W, SYNC_BTN_H,
      syncLocked ? 'DAW LOCK' : syncOn ? 'SYNC ON' : 'INT CLK',
      syncOn, state.hoverTarget === HIT_SYNC, false,
      syncLocked ? TOKEN_GREEN : TOKEN_ORANGE, 8.5, RADIUS_CONTROL, false,
      syncLocked ? TOKEN_TEXT_LIGHT : 0
    );

    if (syncOn) {
      drawMutedButton(cmd, TAP_BTN_X, TAP_BTN_Y, TAP_BTN_W, TAP_BTN_H, 'TAP TEMPO', false, 8.5, RADIUS_CONTROL);
    } else {
      drawHardwareButton(
        cmd, TAP_BTN_X, TAP_BTN_Y, TAP_BTN_W, TAP_BTN_H, 'TAP TEMPO',
        state.pressedTarget === HIT_TAP, state.hoverTarget === HIT_TAP, state.pressedTarget === HIT_TAP,
        TOKEN_ORANGE, 8.5, RADIUS_CONTROL, false, 0
      );
    }

    drawHardwareButton(cmd, DIV_PREV_X, DIV_PREV_Y, DIV_PREV_W, DIV_PREV_H, '<', false, state.hoverTarget === HIT_DIV_PREV, false, TOKEN_ORANGE, 12, RADIUS_CONTROL, false, 0);
    drawNumericDisplay(cmd, DIV_BOX_X, DIV_BOX_Y, DIV_BOX_W, DIV_BOX_H, getDivisionLabel(state.divisionIndex), 'DIVISION', TOKEN_TEXT_LIGHT, state.hoverTarget === HIT_DIVISION, false, 16);
    drawHardwareButton(cmd, DIV_NEXT_X, DIV_NEXT_Y, DIV_NEXT_W, DIV_NEXT_H, '>', false, state.hoverTarget === HIT_DIV_NEXT, false, TOKEN_ORANGE, 12, RADIUS_CONTROL, false, 0);

    const stepMs = computeCanonicalStepDurationSec(0, state.activeLength, state.bpm, state.divisionIndex, 0.5) * 1000.0;
    cmd.drawText(
      `STEP ${Math.round(stepMs)} ms  |  CYCLE ${formatOneDecimal((stepMs * state.activeLength) * 0.001)} s`,
      CLOCK_PANEL_X + CLOCK_PANEL_W * 0.5,
      CLOCK_PANEL_Y + 158,
      8.5,
      TOKEN_TEXT_DARK_MUTED,
      TEXT_ALIGN_CENTER,
      1
    );

    // --- Group 2: AMPLITUDE (Depth, Mix primary; Output secondary with 0.0 dB detent) ---
    drawPanelCard(cmd, AMP_PANEL_X, AMP_PANEL_Y, AMP_PANEL_W, AMP_PANEL_H, RADIUS_CARD, TOKEN_SURFACE_LIGHT, TOKEN_BORDER_LIGHT);
    cmd.drawText('AMPLITUDE', AMP_PANEL_X + 12, AMP_PANEL_Y + 18, 9.5, TOKEN_TEXT_DARK_MUTED, TEXT_ALIGN_LEFT, 1);

    const fineNow = state.dragFineActive !== 0;
    const outDb = state.getOutputDb();
    const outValColor = outDb > 6.0 ? TOKEN_RED : outDb > 0.15 ? TOKEN_ORANGE_PRESSED : 0;

    drawHardwareKnob(
      cmd, getKnobCx(PARAM_DEPTH), getKnobCy(PARAM_DEPTH), getKnobVisualRadius(PARAM_DEPTH),
      state.depth, 'DEPTH', state.getKnobDisplayText(PARAM_DEPTH),
      isPrimaryKnob(PARAM_DEPTH), state.hoverTarget === HIT_KNOB_BASE + PARAM_DEPTH,
      state.activeDragKnob === PARAM_DEPTH, false, false, -1.0, fineNow, 0
    );
    drawHardwareKnob(
      cmd, getKnobCx(PARAM_MIX), getKnobCy(PARAM_MIX), getKnobVisualRadius(PARAM_MIX),
      state.mix, 'MIX', state.getKnobDisplayText(PARAM_MIX),
      isPrimaryKnob(PARAM_MIX), state.hoverTarget === HIT_KNOB_BASE + PARAM_MIX,
      state.activeDragKnob === PARAM_MIX, false, false, -1.0, fineNow, 0
    );
    drawHardwareKnob(
      cmd, getKnobCx(PARAM_OUTPUT), getKnobCy(PARAM_OUTPUT), getKnobVisualRadius(PARAM_OUTPUT),
      state.outputNorm, 'OUTPUT', state.getKnobDisplayText(PARAM_OUTPUT),
      isPrimaryKnob(PARAM_OUTPUT), state.hoverTarget === HIT_KNOB_BASE + PARAM_OUTPUT,
      state.activeDragKnob === PARAM_OUTPUT, false, true,
      state.getKnobNominalNorm(PARAM_OUTPUT), fineNow, outValColor
    );

    // --- Group 3: ENVELOPE (Gate primary; Attack, Release secondary) ---
    drawPanelCard(cmd, ENV_CTRL_PANEL_X, ENV_CTRL_PANEL_Y, ENV_CTRL_PANEL_W, ENV_CTRL_PANEL_H, RADIUS_CARD, TOKEN_SURFACE_LIGHT, TOKEN_BORDER_LIGHT);
    cmd.drawText('ENVELOPE', ENV_CTRL_PANEL_X + 12, ENV_CTRL_PANEL_Y + 18, 9.5, TOKEN_TEXT_DARK_MUTED, TEXT_ALIGN_LEFT, 1);

    drawHardwareKnob(
      cmd, getKnobCx(PARAM_GATE), getKnobCy(PARAM_GATE), getKnobVisualRadius(PARAM_GATE),
      state.gate, 'GATE', state.getKnobDisplayText(PARAM_GATE),
      isPrimaryKnob(PARAM_GATE), state.hoverTarget === HIT_KNOB_BASE + PARAM_GATE,
      state.activeDragKnob === PARAM_GATE, false, false, -1.0, fineNow, 0
    );
    drawHardwareKnob(
      cmd, getKnobCx(PARAM_ATTACK), getKnobCy(PARAM_ATTACK), getKnobVisualRadius(PARAM_ATTACK),
      state.attackNorm, 'ATTACK', state.getKnobDisplayText(PARAM_ATTACK),
      isPrimaryKnob(PARAM_ATTACK), state.hoverTarget === HIT_KNOB_BASE + PARAM_ATTACK,
      state.activeDragKnob === PARAM_ATTACK, false, false, -1.0, fineNow, 0
    );
    drawHardwareKnob(
      cmd, getKnobCx(PARAM_RELEASE), getKnobCy(PARAM_RELEASE), getKnobVisualRadius(PARAM_RELEASE),
      state.releaseNorm, 'RELEASE', state.getKnobDisplayText(PARAM_RELEASE),
      isPrimaryKnob(PARAM_RELEASE), state.hoverTarget === HIT_KNOB_BASE + PARAM_RELEASE,
      state.activeDragKnob === PARAM_RELEASE, false, false, -1.0, fineNow, 0
    );

    drawSegmentedTrack(cmd, SHAPE_SEG_X, SHAPE_SEG_Y, SHAPE_SEG_W, SHAPE_SEG_H, false, RADIUS_CONTROL);
    for (let s = 0; s < NUM_SHAPES; s++) {
      drawSegmentedItem(
        cmd, SHAPE_SEG_X + s * SHAPE_SEG_ITEM_W, SHAPE_SEG_Y, SHAPE_SEG_ITEM_W, SHAPE_SEG_H,
        getShapeShortLabel(s), state.shapeId === s, state.hoverTarget === HIT_SHAPE_BASE + s,
        false, TOKEN_ORANGE, 9, false
      );
    }

    // --- Group 4: GROOVE & STEREO (Swing secondary, Steps, Stereo Offset, Stereo Mode) ---
    drawPanelCard(cmd, GROOVE_PANEL_X, GROOVE_PANEL_Y, GROOVE_PANEL_W, GROOVE_PANEL_H, RADIUS_CARD, TOKEN_SURFACE_LIGHT, TOKEN_BORDER_LIGHT);
    cmd.drawText('GROOVE & STEREO', GROOVE_PANEL_X + 12, GROOVE_PANEL_Y + 18, 9.5, TOKEN_TEXT_DARK_MUTED, TEXT_ALIGN_LEFT, 1);

    drawHardwareKnob(
      cmd, getKnobCx(PARAM_SWING), getKnobCy(PARAM_SWING), getKnobVisualRadius(PARAM_SWING),
      state.swing, 'SWING', state.getKnobDisplayText(PARAM_SWING),
      isPrimaryKnob(PARAM_SWING), state.hoverTarget === HIT_KNOB_BASE + PARAM_SWING,
      state.activeDragKnob === PARAM_SWING, false, false, -1.0, fineNow, 0
    );

    // Subtle hover underline on any knob numeric readout to signal click-to-type Direct Numeric Edit
    if (state.hoverTarget >= HIT_KNOB_VAL_BASE && state.hoverTarget < HIT_KNOB_VAL_BASE + NUM_KNOBS) {
      const k = state.hoverTarget - HIT_KNOB_VAL_BASE;
      const rx = getKnobValueRectX(k) + 8;
      const ry = getKnobValueRectY(k) + 15;
      cmd.drawLine(rx, ry, rx + getKnobValueRectW(k) - 16, ry, 1.3, TOKEN_ORANGE);
    }

    // Steps Length Stepper (1..32)
    cmd.drawText('STEPS', LEN_VAL_X + LEN_VAL_W * 0.5, LEN_VAL_Y - 6, 8.5, TOKEN_TEXT_DARK_MUTED, TEXT_ALIGN_CENTER, 1);
    drawHardwareButton(cmd, LEN_DEC_X, LEN_DEC_Y, LEN_DEC_W, LEN_DEC_H, '-', false, state.hoverTarget === HIT_LEN_DEC, false, TOKEN_ORANGE, 12, RADIUS_CONTROL, false, 0);
    drawNumericDisplay(cmd, LEN_VAL_X, LEN_VAL_Y, LEN_VAL_W, LEN_VAL_H, `${state.activeLength}`, '', TOKEN_TEXT_LIGHT, state.hoverTarget === HIT_LEN_VAL, false, 13);
    drawHardwareButton(cmd, LEN_INC_X, LEN_INC_Y, LEN_INC_W, LEN_INC_H, '+', false, state.hoverTarget === HIT_LEN_INC, false, TOKEN_ORANGE, 12, RADIUS_CONTROL, false, 0);

    // Stereo Offset Stepper
    const offsetActive = state.stereoMode === 1;
    cmd.drawText('OFFSET', OFFSET_VAL_X + OFFSET_VAL_W * 0.5, OFFSET_VAL_Y - 6, 8.5, offsetActive ? TOKEN_TEXT_DARK_MUTED : TOKEN_TEXT_DARK_SUBTLE, TEXT_ALIGN_CENTER, 1);
    if (offsetActive) {
      drawHardwareButton(cmd, OFFSET_DEC_X, OFFSET_DEC_Y, OFFSET_DEC_W, OFFSET_DEC_H, '-', false, state.hoverTarget === HIT_OFFSET_DEC, false, TOKEN_AMBER, 12, RADIUS_CONTROL, false, 0);
      drawNumericDisplay(cmd, OFFSET_VAL_X, OFFSET_VAL_Y, OFFSET_VAL_W, OFFSET_VAL_H, `+${state.stereoOffset}`, '', TOKEN_AMBER, true, false, 12);
      drawHardwareButton(cmd, OFFSET_INC_X, OFFSET_INC_Y, OFFSET_INC_W, OFFSET_INC_H, '+', false, state.hoverTarget === HIT_OFFSET_INC, false, TOKEN_AMBER, 12, RADIUS_CONTROL, false, 0);
    } else {
      drawMutedButton(cmd, OFFSET_DEC_X, OFFSET_DEC_Y, OFFSET_DEC_W, OFFSET_DEC_H, '-', false, 12, RADIUS_CONTROL);
      drawNumericDisplay(cmd, OFFSET_VAL_X, OFFSET_VAL_Y, OFFSET_VAL_W, OFFSET_VAL_H, '---', '', TOKEN_TEXT_SECONDARY, false, false, 11);
      drawMutedButton(cmd, OFFSET_INC_X, OFFSET_INC_Y, OFFSET_INC_W, OFFSET_INC_H, '+', false, 12, RADIUS_CONTROL);
    }

    drawSegmentedTrack(cmd, STEREO_SEG_X, STEREO_SEG_Y, STEREO_SEG_W, STEREO_SEG_H, false, RADIUS_CONTROL);
    for (let m = 0; m < NUM_STEREO_MODES; m++) {
      drawSegmentedItem(
        cmd, STEREO_SEG_X + m * STEREO_SEG_ITEM_W, STEREO_SEG_Y, STEREO_SEG_ITEM_W, STEREO_SEG_H,
        getStereoShortLabel(m), state.stereoMode === m, state.hoverTarget === HIT_STEREO_BASE + m,
        false, TOKEN_ORANGE, 8.5, false
      );
    }

    // =========================================================================
    // REGION C — RHYTHM ENVELOPE VISUALIZATION (y = 268..364, h = 96)
    // =========================================================================
    const showStereoR = state.stereoMode !== 0;
    const envBankLabel = state.selectedBank === 0 ? 'BANK A' : 'BANK B';
    const stereoSuffix = showStereoR ? `  |  ${getStereoModeLabel(state.stereoMode)} (L/R)` : '';
    const envBadge = `${envBankLabel}  |  ${getShapeLabel(state.shapeId)}  |  DEPTH ${Math.round(state.depth * 100)}%${stereoSuffix}`;
    const envSelStart = state.hasSelection() ? state.selStart : state.selectedStepIndex;
    const envSelEnd = state.hasSelection() ? state.selEnd : state.selectedStepIndex;
    drawEnvelopePlot(
      cmd,
      ENV_PLOT_X, ENV_PLOT_Y, ENV_PLOT_W, ENV_PLOT_H,
      state.envelopeCache.curveL,
      state.envelopeCache.curveR,
      ENVELOPE_CURVE_POINTS,
      showStereoR,
      state.envelopeCache.stepGridFractions,
      state.activeLength,
      state.cycleProgress,
      playing,
      'RHYTHM ENVELOPE',
      envBadge,
      bypassed,
      envSelStart,
      envSelEnd
    );

    // =========================================================================
    // REGION D — STEP SEQUENCER (y = 374..574, h = 200)
    // =========================================================================
    drawPanelCard(cmd, SEQ_PANEL_X, SEQ_PANEL_Y, SEQ_PANEL_W, SEQ_PANEL_H, RADIUS_CARD, TOKEN_SURFACE_LIGHT, TOKEN_BORDER_LIGHT);

    // Clear Bank EDIT / PLAY / PEND status in Sequencer header
    const chTag = state.stereoMode === 3 ? (state.editingChannel === 0 ? ' [L]' : ' [R]') : '';
    const playBankChar = state.playingBank === 0 ? 'A' : 'B';
    const pendSuffix = state.pendingBank >= 0 && state.pendingBank !== state.playingBank
      ? `  PEND ${state.pendingBank === 0 ? 'A' : 'B'}`
      : '';
    const bankStatusTag = state.selectedBank === state.playingBank
      ? `${envBankLabel}${chTag}  [PLAY${pendSuffix}]`
      : `EDIT ${envBankLabel}${chTag}  |  PLAY ${playBankChar}${pendSuffix}`;
    cmd.drawText(
      bankStatusTag,
      SEQ_PANEL_X + 14,
      SEQ_PANEL_Y + 23,
      9.5,
      state.selectedBank === 0 ? TOKEN_ORANGE_PRESSED : TOKEN_TEXT_DARK,
      TEXT_ALIGN_LEFT,
      1
    );

    // Page 1-16 / 17-32 Segmented Control
    const p2Enabled = state.activeLength > VISIBLE_STEPS;
    drawSegmentedTrack(cmd, PAGE_SEG_X, PAGE_SEG_Y, PAGE_SEG_W, PAGE_SEG_H, false, RADIUS_CONTROL);
    drawSegmentedItem(cmd, PAGE_1_X, PAGE_1_Y, PAGE_1_W, PAGE_1_H, '1-16', state.gridPage === 0, state.hoverTarget === HIT_PAGE_1, false, TOKEN_GRAPHITE_PANEL, 9, false);
    drawSegmentedItem(cmd, PAGE_2_X, PAGE_2_Y, PAGE_2_W, PAGE_2_H, '17-32', state.gridPage === 1 && p2Enabled, state.hoverTarget === HIT_PAGE_2, !p2Enabled, TOKEN_GRAPHITE_PANEL, 9, false);

    // Independent L / R Selector
    if (state.stereoMode === 3) {
      drawSegmentedTrack(cmd, CH_SEG_X, CH_SEG_Y, CH_SEG_W, CH_SEG_H, false, RADIUS_CONTROL);
      drawSegmentedItem(cmd, CH_L_X, CH_L_Y, CH_L_W, CH_L_H, 'L', state.editingChannel === 0, state.hoverTarget === HIT_CH_L, false, TOKEN_ORANGE, 9, false);
      drawSegmentedItem(cmd, CH_R_X, CH_R_Y, CH_R_W, CH_R_H, 'R', state.editingChannel === 1, state.hoverTarget === HIT_CH_R, false, TOKEN_AMBER, 9, false);
    }

    // M3.1 Musical Workflow Toolbar Buttons: FOLLOW | SELECT | [SEL N OPS] | EUCLIDEAN | MUTATE | PATTERN TOOLS
    drawHardwareButton(
      cmd, FOLLOW_BTN_X, FOLLOW_BTN_Y, FOLLOW_BTN_W, FOLLOW_BTN_H, 'FOLLOW',
      state.followPlayback !== 0, state.hoverTarget === HIT_FOLLOW_BTN, false,
      TOKEN_GREEN, 8.5, RADIUS_CONTROL, false, state.followPlayback !== 0 ? TOKEN_TEXT_LIGHT : 0
    );

    drawHardwareButton(
      cmd, SEL_BTN_X, SEL_BTN_Y, SEL_BTN_W, SEL_BTN_H, 'SELECT',
      state.selModeActive !== 0, state.hoverTarget === HIT_SEL_BTN, false,
      TOKEN_AMBER, 8.5, RADIUS_CONTROL, false, 0
    );

    if (state.hasSelection()) {
      drawHardwareButton(
        cmd, SEL_ACT_BTN_X, SEL_ACT_BTN_Y, SEL_ACT_BTN_W, SEL_ACT_BTN_H,
        `SEL ${state.getSelectionCount()} ACTIONS`,
        state.openOverlay === OVERLAY_SELECTION_TOOLS,
        state.hoverTarget === HIT_SEL_ACT_BTN,
        false, TOKEN_ORANGE, 8.5, RADIUS_CONTROL, false, 0
      );
    }

    drawHardwareButton(
      cmd, EUCLID_BTN_X, EUCLID_BTN_Y, EUCLID_BTN_W, EUCLID_BTN_H, 'EUCLIDEAN',
      state.openOverlay === OVERLAY_EUCLIDEAN, state.hoverTarget === HIT_EUCLID_BTN, false,
      TOKEN_ORANGE, 8.5, RADIUS_CONTROL, false, 0
    );

    drawHardwareButton(
      cmd, MUTATE_BTN_X, MUTATE_BTN_Y, MUTATE_BTN_W, MUTATE_BTN_H, 'MUTATE',
      state.openOverlay === OVERLAY_MUTATE, state.hoverTarget === HIT_MUTATE_BTN, false,
      TOKEN_AMBER, 8.5, RADIUS_CONTROL, false, 0
    );

    drawHardwareButton(
      cmd, TOOLS_BTN_X, TOOLS_BTN_Y, TOOLS_BTN_W, TOOLS_BTN_H, 'PATTERN TOOLS',
      state.openOverlay === OVERLAY_PATTERN_TOOLS, state.hoverTarget === HIT_TOOLS_BTN, false,
      TOKEN_GRAPHITE_PANEL, 8.5, RADIUS_CONTROL, false, 0
    );

    // Beat-group underlines (groups 1-4, 5-8, 9-12, 13-16)
    for (let g = 0; g < 4; g++) {
      const gx0 = getStepX(g * 4);
      const gx1 = getStepX(g * 4 + 3) + GRID_STEP_W;
      cmd.fillRoundedRect(gx0, GRID_Y + GRID_STEP_H + 5, gx1 - gx0, 3, 1.5, g % 2 === 0 ? TOKEN_BORDER_STRONG : TOKEN_BORDER_LIGHT);
    }

    // 16 Visible Step Pads
    const offset = state.getVisibleStepOffset();
    const activeLen = state.activeLength;
    const isPlayingBankViewed = state.playingBank === state.selectedBank;
    const maxBarH = STEP_BAR_BOTTOM_OFFSET - STEP_BAR_TOP_OFFSET; // 92px

    for (let vis = 0; vis < VISIBLE_STEPS; vis++) {
      const absIdx = offset + vis;
      const sx = getStepX(vis);
      const isInRange = absIdx < activeLen;
      const isPlayhead = isInRange && isPlayingBankViewed && state.playheadStep === absIdx;

      if (!isInRange) {
        cmd.fillRoundedRect(sx, GRID_Y, GRID_STEP_W, GRID_STEP_H, RADIUS_PAD, TOKEN_PAD_INACTIVE);
        cmd.strokeRoundedRect(sx, GRID_Y, GRID_STEP_W, GRID_STEP_H, RADIUS_PAD, 1.0, TOKEN_PAD_INACTIVE_BORDER);
        cmd.drawText(`${absIdx + 1}`, sx + GRID_STEP_W * 0.5, GRID_Y + 17, 9, TOKEN_TEXT_DARK_SUBTLE, TEXT_ALIGN_CENTER, 0);
        continue;
      }

      const en = state.getStepEnabled(absIdx) !== 0;
      const lvl = state.getStepLevel(absIdx);
      const isAccent = en && lvl >= ACCENT_LEVEL_THRESHOLD;
      const tie = state.getStepTie(absIdx) !== 0;
      const stac = state.getStepStaccato(absIdx) !== 0;
      const ratchet = state.getStepRatchet(absIdx);
      const isPadHover = state.hoverTarget === HIT_STEP_BASE + vis;
      const isStacHover = state.hoverTarget === HIT_STAC_BASE + vis;
      const isMultiSel = state.isStepSelected(absIdx);
      const isFocused = state.selectedStepIndex === absIdx && !isMultiSel;

      const padBg = isMultiSel
        ? (en ? 0x45311dff : TOKEN_AMBER_DARK_BG)
        : en
        ? (isPadHover ? 0x382820ff : TOKEN_ORANGE_DARK_BG)
        : (isPlayhead ? 0x2f3438ff : isPadHover ? TOKEN_GRAPHITE_HOVER : TOKEN_GRAPHITE_PANEL);

      const padBorder = isPlayhead
        ? (en ? TOKEN_ORANGE_LIT : TOKEN_TEXT_LIGHT)
        : isMultiSel
        ? TOKEN_AMBER
        : isFocused
        ? TOKEN_ORANGE_LIT
        : isPadHover
        ? TOKEN_ORANGE
        : en
        ? TOKEN_ORANGE_PRESSED
        : TOKEN_DARK_BORDER;

      cmd.fillRoundedRect(sx, GRID_Y, GRID_STEP_W, GRID_STEP_H, RADIUS_PAD, padBg);
      cmd.strokeRoundedRect(
        sx, GRID_Y, GRID_STEP_W, GRID_STEP_H, RADIUS_PAD,
        isPlayhead ? 2.4 : isMultiSel ? 2.0 : isFocused ? 1.5 : 1.0,
        padBorder
      );

      // Dedicated Top Playhead Beacon (high-contrast on BOTH active AND muted steps!)
      if (isPlayhead) {
        cmd.fillRoundedRect(sx + 3, GRID_Y + 2, GRID_STEP_W - 6, 4.5, 2, en ? TOKEN_ORANGE_LIT : TOKEN_TEXT_LIGHT);
        if (!en) {
          // Subtle inner glow bar on muted step so playhead never vanishes across rests
          cmd.fillRoundedRect(sx + 10, GRID_Y + 62, GRID_STEP_W - 20, 10, 3, 0xf1efe838);
        }
      } else if (isMultiSel) {
        cmd.fillRoundedRect(sx + 4, GRID_Y + 2, GRID_STEP_W - 8, 3, 1.5, TOKEN_AMBER);
      }

      // Step number (beat downbeats emphasized)
      const isBeat = (absIdx % 4) === 0;
      cmd.drawText(
        `${absIdx + 1}`,
        ratchet > 1 ? sx + 14 : sx + GRID_STEP_W * 0.5,
        GRID_Y + 18.5,
        9.5,
        isPlayhead ? TOKEN_TEXT_LIGHT : isMultiSel ? TOKEN_AMBER : isBeat ? TOKEN_TEXT_LIGHT : TOKEN_TEXT_SECONDARY,
        TEXT_ALIGN_CENTER,
        isBeat || isPlayhead || isMultiSel ? 1 : 0
      );

      // Ratchet badge top-right inside pad
      if (ratchet > 1 && en) {
        cmd.fillRoundedRect(sx + GRID_STEP_W - 21, GRID_Y + 8, 17, 13, 3, TOKEN_AMBER);
        cmd.drawText(`x${ratchet}`, sx + GRID_STEP_W - 12.5, GRID_Y + 17.5, 8, TOKEN_TEXT_DARK, TEXT_ALIGN_CENTER, 1);
      }

      // Proportional Amplitude / Level Bar
      if (en) {
        const barH = Math.max(10.0, clampRange(lvl, 0.05, 1.0) * maxBarH);
        const barY = GRID_Y + STEP_BAR_BOTTOM_OFFSET - barH;
        const barFullW = GRID_STEP_W - 12;
        const barColor = isAccent ? TOKEN_ORANGE_LIT : TOKEN_ORANGE;

        if (ratchet > 1) {
          // Distinct equal-width Ratchet micro-pulses
          const rGap = 2.0;
          const pulseW = (barFullW - rGap * (ratchet - 1)) / ratchet;
          for (let r = 0; r < ratchet; r++) {
            const pxR = sx + 6 + r * (pulseW + rGap);
            cmd.fillRoundedRect(pxR, barY, pulseW, barH, 2, barColor);
            if (isAccent) {
              cmd.fillRoundedRect(pxR, barY, pulseW, 3.0, 1, TOKEN_TEXT_LIGHT);
            }
          }
        } else {
          // Connected Tie bar extends flush to the right pad edge; Staccato narrows crisply
          const barW = stac ? barFullW * 0.48 : tie ? barFullW + 5 : barFullW;
          cmd.fillRoundedRect(sx + 6, barY, barW, barH, 3, barColor);
          if (isAccent) {
            cmd.fillRoundedRect(sx + 6, barY, barW, 3.5, 1.5, TOKEN_TEXT_LIGHT);
          }
          if (stac) {
            cmd.strokeRoundedRect(sx + 6 + barW + 3, barY, barFullW - barW - 3, barH, 2, 0.85, TOKEN_DARK_BORDER);
          }
        }
      } else {
        cmd.fillRoundedRect(sx + 14, GRID_Y + 67, GRID_STEP_W - 28, 3, 1.5, isPlayhead ? TOKEN_TEXT_SECONDARY : TOKEN_DARK_BORDER);
      }

      // Bottom Articulation Strip (clickable Staccato toggle)
      const stripY = GRID_Y + STEP_STAC_STRIP_Y_OFFSET;
      const stripBg = stac ? TOKEN_RED_DARK_BG : isStacHover ? TOKEN_GRAPHITE_HOVER : TOKEN_DARK_PANEL;
      cmd.fillRoundedRect(sx + 4, stripY, GRID_STEP_W - 8, STEP_STAC_STRIP_H, 3, stripBg);
      if (stac || isStacHover) {
        cmd.strokeRoundedRect(sx + 4, stripY, GRID_STEP_W - 8, STEP_STAC_STRIP_H, 3, 0.9, stac ? TOKEN_RED : TOKEN_ORANGE);
      }
      const stripLabel = stac ? 'STAC' : tie ? 'TIE' : isAccent ? 'ACC' : en ? `${Math.round(lvl * 100)}` : '---';
      const stripTextCol = stac ? TOKEN_RED : tie ? TOKEN_AMBER : isAccent ? TOKEN_ORANGE_LIT : en ? TOKEN_TEXT_SECONDARY : TOKEN_DARK_BORDER;
      cmd.drawText(stripLabel, sx + GRID_STEP_W * 0.5, stripY + 13.5, 8.2, stripTextCol, TEXT_ALIGN_CENTER, stac || isAccent || tie ? 1 : 0);

      // Continuous Tie Bridge Connectors
      const isInternalGap = vis < VISIBLE_STEPS - 1 && absIdx + 1 < activeLen;
      const isCrossPage16To17 = vis === VISIBLE_STEPS - 1 && offset === 0 && activeLen > VISIBLE_STEPS;
      const isCircularWrap = absIdx === activeLen - 1;
      const tieHovered = state.hoverTarget === HIT_TIE_BASE + vis;

      if (isInternalGap || isCrossPage16To17 || isCircularWrap) {
        const gapW = isInternalGap ? getTieGapWidth(vis) : 10;
        const bridgeX = sx + GRID_STEP_W - 3;
        const bridgeW = gapW + 6;
        if (tie) {
          cmd.fillRoundedRect(bridgeX, GRID_Y + 56, bridgeW, 22, 3, TOKEN_AMBER);
          cmd.drawLine(bridgeX + 2, GRID_Y + 67, bridgeX + bridgeW - 2, GRID_Y + 67, 2.2, TOKEN_TEXT_LIGHT);
        } else if (tieHovered) {
          cmd.fillRoundedRect(bridgeX + 1, GRID_Y + 60, bridgeW - 2, 14, 3, TOKEN_ORANGE);
        } else if (isInternalGap) {
          cmd.fillCircle(sx + GRID_STEP_W + gapW * 0.5, GRID_Y + 67, 1.8, TOKEN_BORDER_STRONG);
        }
      }
    }

    // =========================================================================
    // REGION E — FOOTER (y = 582..614, h = 32)
    // =========================================================================
    drawPanelCard(cmd, FOOTER_X, FOOTER_Y, FOOTER_W, FOOTER_H, 5, TOKEN_SURFACE_LIGHT, TOKEN_BORDER_LIGHT);

    const rawHint = this.buildContextualHint(state);
    const hintText = rawHint.length > 46 ? rawHint.slice(0, 46) : rawHint;
    cmd.drawText(
      hintText,
      FOOTER_X + 12,
      FOOTER_Y + 19.5,
      8.5,
      TOKEN_TEXT_DARK_MUTED,
      TEXT_ALIGN_LEFT,
      1
    );

    const lockCount = state.midi.countPerformanceLocks();
    drawHardwareButton(
      cmd, LOCK_BTN_X, LOCK_BTN_Y, LOCK_BTN_W, LOCK_BTN_H,
      lockCount > 0 ? `LCK:${lockCount}` : 'LOCK',
      lockCount > 0 || state.openOverlay === OVERLAY_PERF_LOCK,
      state.hoverTarget === HIT_LOCK_BTN, false,
      TOKEN_AMBER, 8.2, RADIUS_CONTROL, false, 0
    );
    drawHardwareButton(
      cmd, USER_BTN_X, USER_BTN_Y, USER_BTN_W, USER_BTN_H, 'USER',
      state.openOverlay === OVERLAY_USER_PRESETS,
      state.hoverTarget === HIT_USER_BTN, false,
      TOKEN_ORANGE, 8.2, RADIUS_CONTROL, false, 0
    );

    cmd.drawText('CHAIN', CHAIN_SEG_X - 8, FOOTER_Y + 19.5, 8.5, TOKEN_TEXT_DARK_MUTED, TEXT_ALIGN_RIGHT, 1);
    drawSegmentedTrack(cmd, CHAIN_SEG_X, CHAIN_SEG_Y, CHAIN_SEG_W, CHAIN_SEG_H, false, RADIUS_CONTROL);
    for (let c = 0; c < NUM_CHAIN_MODES; c++) {
      drawSegmentedItem(
        cmd, CHAIN_SEG_X + c * CHAIN_SEG_ITEM_W, CHAIN_SEG_Y, CHAIN_SEG_ITEM_W, CHAIN_SEG_H,
        getChainModeLabel(c), state.chainMode === c, state.hoverTarget === HIT_CHAIN_BASE + c,
        false, TOKEN_ORANGE, 8.5, false
      );
    }

    const qOn = state.quantize !== 0;
    drawHardwareButton(
      cmd, QUANTIZE_BTN_X, QUANTIZE_BTN_Y, QUANTIZE_BTN_W, QUANTIZE_BTN_H,
      qOn ? 'Q: BAR' : 'Q: IMM',
      qOn, state.hoverTarget === HIT_QUANTIZE, false,
      TOKEN_GREEN, 8.5, RADIUS_CONTROL, false, qOn ? TOKEN_TEXT_LIGHT : 0
    );

    cmd.drawText('L', METER_X - 6, METER_Y + 5, 8, TOKEN_TEXT_DARK_MUTED, TEXT_ALIGN_RIGHT, 1);
    drawSegmentedMeter(cmd, METER_X, METER_Y - 2, 108, 7, state.envL, 14);
    cmd.drawText('R', METER_X + 122, METER_Y + 5, 8, TOKEN_TEXT_DARK_MUTED, TEXT_ALIGN_RIGHT, 1);
    drawSegmentedMeter(cmd, METER_X + 128, METER_Y - 2, 108, 7, state.envR, 14);

    cmd.drawProgressBar(METER_X, METER_Y + 10, 236, 3, state.cycleProgress, 1.5, TOKEN_SURFACE_SECONDARY, TOKEN_ORANGE);

    // Draw open Popover / Overlay on top
    this.renderOverlays(state, cmd);

    state.dirty = 0;
    state.dirtyRegion.clear();
  }
}
