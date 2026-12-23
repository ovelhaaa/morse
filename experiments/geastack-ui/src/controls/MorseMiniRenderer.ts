/**
 * MORSE Studio Native UI Renderer (M2.7)
 *
 * Emits a clean, zero-allocation sequence of vector primitives into
 * RenderCommandBuffer. Shared identically across VSTGUI CDrawContext,
 * Web Canvas 2D, and C++ offscreen test rasterizer.
 *
 * Zero PoC/debug placeholder text ("M2.6", "POC", "GEASTACK").
 */

import {
  RenderCommandBuffer,
  TEXT_ALIGN_CENTER,
  TEXT_ALIGN_LEFT,
  TEXT_ALIGN_RIGHT,
} from '../geapanel/RenderCommandBuffer';
import {
  drawPanelCard,
  drawRotaryKnob,
  drawTactileButton,
} from '../geapanel/Widgets';
import {
  MorseMiniState,
  PARAM_DEPTH,
  PARAM_GATE,
  PARAM_MIX,
  PARAM_SWING,
  VISIBLE_STEPS,
  getChainModeLabel,
  getDivisionLabel,
  getFactoryPresetName,
  getShapeLabel,
  getStereoModeLabel,
} from '../core/MorseMiniState';
import {
  BANK_A_H, BANK_A_W, BANK_A_X, BANK_A_Y,
  BANK_B_H, BANK_B_W, BANK_B_X, BANK_B_Y,
  BPM_BOX_H, BPM_BOX_W, BPM_BOX_X, BPM_BOX_Y,
  BYPASS_BTN_H, BYPASS_BTN_W, BYPASS_BTN_X, BYPASS_BTN_Y,
  CHAIN_BTN_H, CHAIN_BTN_W, CHAIN_BTN_X, CHAIN_BTN_Y,
  CH_L_H, CH_L_W, CH_L_X, CH_L_Y,
  CH_R_H, CH_R_W, CH_R_X, CH_R_Y,
  DIV_BOX_H, DIV_BOX_W, DIV_BOX_X, DIV_BOX_Y,
  EDITOR_BASE_HEIGHT, EDITOR_BASE_WIDTH,
  GRID_STEP_GAP, GRID_STEP_H, GRID_STEP_W, GRID_Y,
  HIT_KNOB_BASE, HIT_TIE_BASE,
  KNOB_PANEL_H, KNOB_PANEL_W, KNOB_PANEL_X, KNOB_PANEL_Y,
  KNOB_RADIUS, KNOB_Y,
  LAYOUT_HEADER_H,
  LEN_DEC_H, LEN_DEC_W, LEN_DEC_X, LEN_DEC_Y,
  LEN_INC_H, LEN_INC_W, LEN_INC_X, LEN_INC_Y,
  LEN_VAL_H, LEN_VAL_W, LEN_VAL_X, LEN_VAL_Y,
  METER_H, METER_W, METER_X, METER_Y,
  PAGE_1_H, PAGE_1_W, PAGE_1_X, PAGE_1_Y,
  PAGE_2_H, PAGE_2_W, PAGE_2_X, PAGE_2_Y,
  PRESET_BOX_H, PRESET_BOX_W, PRESET_BOX_X, PRESET_BOX_Y,
  PRESET_NEXT_H, PRESET_NEXT_W, PRESET_NEXT_X, PRESET_NEXT_Y,
  PRESET_PREV_H, PRESET_PREV_W, PRESET_PREV_X, PRESET_PREV_Y,
  PROGRESS_BAR_H, PROGRESS_BAR_W, PROGRESS_BAR_X, PROGRESS_BAR_Y,
  QUANTIZE_BTN_H, QUANTIZE_BTN_W, QUANTIZE_BTN_X, QUANTIZE_BTN_Y,
  SEQ_PANEL_H, SEQ_PANEL_W, SEQ_PANEL_X, SEQ_PANEL_Y,
  SHAPE_BTN_H, SHAPE_BTN_W, SHAPE_BTN_X, SHAPE_BTN_Y,
  STEREO_BTN_H, STEREO_BTN_W, STEREO_BTN_X, STEREO_BTN_Y,
  SYNC_PILL_H, SYNC_PILL_W, SYNC_PILL_X, SYNC_PILL_Y,
  TIMING_PANEL_H, TIMING_PANEL_W, TIMING_PANEL_X, TIMING_PANEL_Y,
  getKnobCx, getStepX,
} from '../layout/MorseLayout';
import {
  COLOR_AMBER, COLOR_AMBER_DIM, COLOR_BG, COLOR_CYAN, COLOR_CYAN_DIM,
  COLOR_DIVIDER, COLOR_EMERALD, COLOR_HEADER_BG, COLOR_KNOB_BODY,
  COLOR_KNOB_RIM, COLOR_KNOB_TRACK, COLOR_PANEL, COLOR_PANEL_ALT,
  COLOR_PANEL_BORDER, COLOR_PILL_BG, COLOR_PLAYHEAD_GLOW, COLOR_ROSE,
  COLOR_STEP_ACCENT_FILL, COLOR_STEP_INACTIVE, COLOR_STEP_INACTIVE_BORDER,
  COLOR_STEP_OFF, COLOR_STEP_OFF_BORDER, COLOR_STEP_ON, COLOR_STEP_ON_FILL,
  COLOR_TEXT_MUTED, COLOR_TEXT_PRIMARY, COLOR_TEXT_SECONDARY, COLOR_VIOLET,
} from '../theme/MorseTheme';

function formatBpmText(bpm: number): string {
  const rounded = Math.round(bpm * 10);
  const whole = Math.floor(rounded / 10);
  const frac = rounded - whole * 10;
  return `${whole}.${frac}`;
}

export class MorseMiniRenderer {
  public render(state: MorseMiniState, cmd: RenderCommandBuffer): void {
    cmd.reset();
    cmd.clear(COLOR_BG, EDITOR_BASE_WIDTH, EDITOR_BASE_HEIGHT);

    // =========================================================================
    // 1. HEADER BAR
    // =========================================================================
    cmd.fillRect(0, 0, EDITOR_BASE_WIDTH, LAYOUT_HEADER_H, COLOR_HEADER_BG);
    cmd.drawLine(0, LAYOUT_HEADER_H, EDITOR_BASE_WIDTH, LAYOUT_HEADER_H, 1.0, COLOR_DIVIDER);

    // Brand mark
    cmd.fillRoundedRect(20, 14, 6, 26, 3, COLOR_AMBER);
    cmd.drawText('MORSE', 34, 30, 17, COLOR_TEXT_PRIMARY, TEXT_ALIGN_LEFT, 1);
    cmd.drawText('RHYTHMIC TREMOLO', 34, 44, 9, COLOR_TEXT_MUTED, TEXT_ALIGN_LEFT, 0);

    // Preset Selector (< [NAME] >)
    drawTactileButton(cmd, PRESET_PREV_X, PRESET_PREV_Y, PRESET_PREV_W, PRESET_PREV_H, '<',
      COLOR_PILL_BG, COLOR_PANEL_BORDER, COLOR_TEXT_PRIMARY, 12, 4, 1);
    cmd.fillRoundedRect(PRESET_BOX_X, PRESET_BOX_Y, PRESET_BOX_W, PRESET_BOX_H, 4, COLOR_PANEL_ALT);
    cmd.strokeRoundedRect(PRESET_BOX_X, PRESET_BOX_Y, PRESET_BOX_W, PRESET_BOX_H, 4, 1.0, COLOR_PANEL_BORDER);
    cmd.drawText(
      getFactoryPresetName(state.presetIndex),
      PRESET_BOX_X + PRESET_BOX_W * 0.5,
      PRESET_BOX_Y + 19,
      10,
      COLOR_TEXT_PRIMARY,
      TEXT_ALIGN_CENTER,
      1
    );
    drawTactileButton(cmd, PRESET_NEXT_X, PRESET_NEXT_Y, PRESET_NEXT_W, PRESET_NEXT_H, '>',
      COLOR_PILL_BG, COLOR_PANEL_BORDER, COLOR_TEXT_PRIMARY, 12, 4, 1);

    // Bank A / Bank B selector (shows editing bank + playing dot + quantized pending dot)
    const bankASelected = state.selectedBank === 0;
    const bankAPending = state.pendingBank === 0 && state.playingBank !== 0;
    drawTactileButton(
      cmd, BANK_A_X, BANK_A_Y, BANK_A_W, BANK_A_H, 'BANK A',
      bankASelected ? COLOR_AMBER_DIM : COLOR_PILL_BG,
      bankASelected ? COLOR_AMBER : bankAPending ? COLOR_EMERALD : COLOR_PANEL_BORDER,
      bankASelected ? COLOR_AMBER : COLOR_TEXT_SECONDARY,
      10, 4, 1
    );
    if (state.playingBank === 0) {
      cmd.fillCircle(BANK_A_X + 8, BANK_A_Y + 7, 2.8, COLOR_EMERALD);
    } else if (bankAPending) {
      cmd.strokeCircle(BANK_A_X + 8, BANK_A_Y + 7, 3.0, 1.5, COLOR_AMBER);
    }

    const bankBSelected = state.selectedBank === 1;
    const bankBPending = state.pendingBank === 1 && state.playingBank !== 1;
    drawTactileButton(
      cmd, BANK_B_X, BANK_B_Y, BANK_B_W, BANK_B_H, 'BANK B',
      bankBSelected ? COLOR_CYAN_DIM : COLOR_PILL_BG,
      bankBSelected ? COLOR_CYAN : bankBPending ? COLOR_EMERALD : COLOR_PANEL_BORDER,
      bankBSelected ? COLOR_CYAN : COLOR_TEXT_SECONDARY,
      10, 4, 1
    );
    if (state.playingBank === 1) {
      cmd.fillCircle(BANK_B_X + 8, BANK_B_Y + 7, 2.8, COLOR_EMERALD);
    } else if (bankBPending) {
      cmd.strokeCircle(BANK_B_X + 8, BANK_B_Y + 7, 3.0, 1.5, COLOR_CYAN);
    }

    // Chain mode button
    const chainMulti = state.chainMode >= 2;
    drawTactileButton(
      cmd, CHAIN_BTN_X, CHAIN_BTN_Y, CHAIN_BTN_W, CHAIN_BTN_H,
      `CHAIN ${getChainModeLabel(state.chainMode)}`,
      COLOR_PILL_BG,
      chainMulti ? COLOR_VIOLET : COLOR_PANEL_BORDER,
      chainMulti ? COLOR_VIOLET : COLOR_TEXT_SECONDARY,
      10, 4, 1
    );

    // Quantize button
    const qOn = state.quantize !== 0;
    drawTactileButton(
      cmd, QUANTIZE_BTN_X, QUANTIZE_BTN_Y, QUANTIZE_BTN_W, QUANTIZE_BTN_H,
      qOn ? 'Q ON' : 'Q OFF',
      COLOR_PILL_BG,
      qOn ? COLOR_EMERALD : COLOR_PANEL_BORDER,
      qOn ? COLOR_EMERALD : COLOR_TEXT_MUTED,
      10, 4, 1
    );

    // Bypass toggle
    const bypassed = state.bypass !== 0;
    drawTactileButton(
      cmd, BYPASS_BTN_X, BYPASS_BTN_Y, BYPASS_BTN_W, BYPASS_BTN_H,
      bypassed ? 'BYPASSED' : 'ACTIVE',
      bypassed ? 0x3b151eff : 0x132b24ff,
      bypassed ? COLOR_ROSE : COLOR_EMERALD,
      bypassed ? COLOR_ROSE : COLOR_EMERALD,
      10, 4, 1
    );

    // =========================================================================
    // 2. CLOCK & TIMING PANEL (Left Upper Card)
    // =========================================================================
    drawPanelCard(cmd, TIMING_PANEL_X, TIMING_PANEL_Y, TIMING_PANEL_W, TIMING_PANEL_H, 8, COLOR_PANEL, COLOR_PANEL_BORDER);
    cmd.drawText('CLOCK & TIMING', TIMING_PANEL_X + 14, TIMING_PANEL_Y + 21, 10, COLOR_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);

    const syncOn = state.syncEnabled !== 0;
    const syncLocked = state.hostSyncActive !== 0;
    drawTactileButton(
      cmd, SYNC_PILL_X, SYNC_PILL_Y, SYNC_PILL_W, SYNC_PILL_H,
      syncLocked ? 'DAW LOCK' : syncOn ? 'SYNC ON' : 'INT CLK',
      syncLocked ? COLOR_CYAN_DIM : syncOn ? COLOR_AMBER_DIM : COLOR_PILL_BG,
      syncLocked ? COLOR_CYAN : syncOn ? COLOR_AMBER : COLOR_PANEL_BORDER,
      syncLocked ? COLOR_CYAN : syncOn ? COLOR_AMBER : COLOR_TEXT_SECONDARY,
      9, 4, 1
    );

    // BPM digital readout
    cmd.fillRoundedRect(BPM_BOX_X, BPM_BOX_Y, BPM_BOX_W, BPM_BOX_H, 5, COLOR_PANEL_ALT);
    cmd.strokeRoundedRect(BPM_BOX_X, BPM_BOX_Y, BPM_BOX_W, BPM_BOX_H, 5, 1.0, syncLocked ? COLOR_CYAN : COLOR_PANEL_BORDER);
    cmd.drawText(
      formatBpmText(state.bpm),
      BPM_BOX_X + BPM_BOX_W * 0.5,
      BPM_BOX_Y + 24,
      16,
      syncLocked ? COLOR_CYAN : COLOR_AMBER,
      TEXT_ALIGN_CENTER,
      1
    );
    cmd.drawText(
      syncLocked ? 'HOST BPM' : 'INT BPM',
      BPM_BOX_X + BPM_BOX_W * 0.5,
      BPM_BOX_Y + 35,
      8,
      COLOR_TEXT_MUTED,
      TEXT_ALIGN_CENTER,
      0
    );

    // Division selector
    cmd.fillRoundedRect(DIV_BOX_X, DIV_BOX_Y, DIV_BOX_W, DIV_BOX_H, 5, COLOR_PANEL_ALT);
    cmd.strokeRoundedRect(DIV_BOX_X, DIV_BOX_Y, DIV_BOX_W, DIV_BOX_H, 5, 1.0, COLOR_PANEL_BORDER);
    cmd.drawText(
      getDivisionLabel(state.divisionIndex),
      DIV_BOX_X + DIV_BOX_W * 0.5,
      DIV_BOX_Y + 24,
      15,
      COLOR_TEXT_PRIMARY,
      TEXT_ALIGN_CENTER,
      1
    );
    cmd.drawText('DIVISION', DIV_BOX_X + DIV_BOX_W * 0.5, DIV_BOX_Y + 35, 8, COLOR_TEXT_MUTED, TEXT_ALIGN_CENTER, 0);

    // Step Length (1..32)
    cmd.drawText('PATTERN LENGTH', TIMING_PANEL_X + 14, LEN_VAL_Y + 18, 9, COLOR_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
    drawTactileButton(cmd, LEN_DEC_X, LEN_DEC_Y, LEN_DEC_W, LEN_DEC_H, '-',
      COLOR_PILL_BG, COLOR_PANEL_BORDER, COLOR_TEXT_PRIMARY, 13, 4, 1);
    cmd.fillRoundedRect(LEN_VAL_X, LEN_VAL_Y, LEN_VAL_W, LEN_VAL_H, 4, COLOR_PANEL_ALT);
    cmd.strokeRoundedRect(LEN_VAL_X, LEN_VAL_Y, LEN_VAL_W, LEN_VAL_H, 4, 1.0, COLOR_PANEL_BORDER);
    cmd.drawText(`${state.activeLength}`, LEN_VAL_X + LEN_VAL_W * 0.5, LEN_VAL_Y + 18, 12, COLOR_TEXT_PRIMARY, TEXT_ALIGN_CENTER, 1);
    drawTactileButton(cmd, LEN_INC_X, LEN_INC_Y, LEN_INC_W, LEN_INC_H, '+',
      COLOR_PILL_BG, COLOR_PANEL_BORDER, COLOR_TEXT_PRIMARY, 13, 4, 1);

    // =========================================================================
    // 3. MODULATION & DYNAMICS PANEL (4 Rotary Knobs)
    // =========================================================================
    drawPanelCard(cmd, KNOB_PANEL_X, KNOB_PANEL_Y, KNOB_PANEL_W, KNOB_PANEL_H, 8, COLOR_PANEL, COLOR_PANEL_BORDER);
    cmd.drawText('MODULATION & ENVELOPE', KNOB_PANEL_X + 16, KNOB_PANEL_Y + 21, 10, COLOR_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
    cmd.drawText(
      state.isPlaying !== 0 ? 'TRANSPORT RUN' : 'STANDBY',
      KNOB_PANEL_X + KNOB_PANEL_W - 16,
      KNOB_PANEL_Y + 21,
      9,
      state.isPlaying !== 0 ? COLOR_EMERALD : COLOR_TEXT_MUTED,
      TEXT_ALIGN_RIGHT,
      1
    );

    const knobLabels = ['DEPTH', 'GATE', 'MIX', 'SWING'];
    const knobAccents = [COLOR_AMBER, COLOR_CYAN, COLOR_EMERALD, COLOR_VIOLET];

    // Live drag readout badge when dragging any rotary knob
    if (state.activeDragKnob >= 0 && state.activeDragKnob < 4) {
      const dk = state.activeDragKnob;
      const pct = state.getKnobDisplayPercent(dk);
      const fineTag = state.dragFineActive !== 0 ? ' FINE' : '';
      const badgeW = 156;
      const badgeX = KNOB_PANEL_X + KNOB_PANEL_W * 0.5 - badgeW * 0.5;
      const badgeY = KNOB_PANEL_Y + 7;
      cmd.fillRoundedRect(badgeX, badgeY, badgeW, 18, 4, COLOR_PANEL_ALT);
      cmd.strokeRoundedRect(badgeX, badgeY, badgeW, 18, 4, 1.0, knobAccents[dk]);
      cmd.drawText(
        `${knobLabels[dk]} ${pct}%${fineTag}`,
        badgeX + badgeW * 0.5,
        badgeY + 13,
        9,
        knobAccents[dk],
        TEXT_ALIGN_CENTER,
        1
      );
    }

    for (let k = 0; k < 4; k++) {
      const val = state.getKnobValue(k);
      const pct = state.getKnobDisplayPercent(k);
      const isHi = state.activeDragKnob === k || state.hoverTarget === HIT_KNOB_BASE + k;
      drawRotaryKnob(
        cmd,
        getKnobCx(k),
        KNOB_Y,
        KNOB_RADIUS,
        val,
        knobLabels[k],
        `${pct}%`,
        knobAccents[k],
        COLOR_KNOB_TRACK,
        COLOR_KNOB_BODY,
        COLOR_KNOB_RIM,
        COLOR_TEXT_SECONDARY,
        COLOR_TEXT_PRIMARY,
        isHi
      );
    }

    // =========================================================================
    // 4. RHYTHMIC STEP SEQUENCER PANEL (1..32 steps via Page 1-16 / 17-32)
    // =========================================================================
    drawPanelCard(cmd, SEQ_PANEL_X, SEQ_PANEL_Y, SEQ_PANEL_W, SEQ_PANEL_H, 8, COLOR_PANEL, COLOR_PANEL_BORDER);
    const bankLabel = state.selectedBank === 0 ? 'BANK A' : 'BANK B';
    const chTag = state.stereoMode === 3 ? (state.editingChannel === 0 ? ' [L]' : ' [R]') : '';
    cmd.drawText(
      `STEP SEQUENCER - ${bankLabel}${chTag}`,
      SEQ_PANEL_X + 14,
      SEQ_PANEL_Y + 20,
      10,
      state.selectedBank === 0 ? COLOR_AMBER : COLOR_CYAN,
      TEXT_ALIGN_LEFT,
      1
    );

    // Page 1-16 / 17-32 tabs
    const p1Active = state.gridPage === 0;
    const p2Enabled = state.activeLength > VISIBLE_STEPS;
    const p2Active = state.gridPage === 1 && p2Enabled;
    drawTactileButton(cmd, PAGE_1_X, PAGE_1_Y, PAGE_1_W, PAGE_1_H, '1-16',
      p1Active ? COLOR_AMBER_DIM : COLOR_PILL_BG,
      p1Active ? COLOR_AMBER : COLOR_PANEL_BORDER,
      p1Active ? COLOR_AMBER : COLOR_TEXT_SECONDARY, 9, 4, 1);
    drawTactileButton(cmd, PAGE_2_X, PAGE_2_Y, PAGE_2_W, PAGE_2_H, '17-32',
      p2Active ? COLOR_CYAN_DIM : COLOR_PILL_BG,
      p2Active ? COLOR_CYAN : p2Enabled ? COLOR_PANEL_BORDER : COLOR_STEP_INACTIVE_BORDER,
      p2Active ? COLOR_CYAN : p2Enabled ? COLOR_TEXT_SECONDARY : COLOR_TEXT_MUTED, 9, 4, 1);

    // Independent L / R channel buttons (only visible in Independent stereo mode)
    if (state.stereoMode === 3) {
      const lAct = state.editingChannel === 0;
      drawTactileButton(cmd, CH_L_X, CH_L_Y, CH_L_W, CH_L_H, 'L',
        lAct ? COLOR_AMBER_DIM : COLOR_PILL_BG, lAct ? COLOR_AMBER : COLOR_PANEL_BORDER,
        lAct ? COLOR_AMBER : COLOR_TEXT_SECONDARY, 9, 4, 1);
      drawTactileButton(cmd, CH_R_X, CH_R_Y, CH_R_W, CH_R_H, 'R',
        !lAct ? COLOR_CYAN_DIM : COLOR_PILL_BG, !lAct ? COLOR_CYAN : COLOR_PANEL_BORDER,
        !lAct ? COLOR_CYAN : COLOR_TEXT_SECONDARY, 9, 4, 1);
    }

    // Stereo Mode & Envelope Shape buttons
    drawTactileButton(cmd, STEREO_BTN_X, STEREO_BTN_Y, STEREO_BTN_W, STEREO_BTN_H,
      `STEREO: ${getStereoModeLabel(state.stereoMode)}`,
      COLOR_PILL_BG, COLOR_PANEL_BORDER, COLOR_TEXT_SECONDARY, 9, 4, 1);
    drawTactileButton(cmd, SHAPE_BTN_X, SHAPE_BTN_Y, SHAPE_BTN_W, SHAPE_BTN_H,
      getShapeLabel(state.shapeId),
      COLOR_PILL_BG, COLOR_PANEL_BORDER, COLOR_TEXT_SECONDARY, 9, 4, 1);

    // 16 Visible Step Pads
    const offset = state.getVisibleStepOffset();
    const activeLen = state.activeLength;
    const isPlayingBankViewed = state.playingBank === state.selectedBank;

    for (let vis = 0; vis < VISIBLE_STEPS; vis++) {
      const absIdx = offset + vis;
      const sx = getStepX(vis);
      const isInRange = absIdx < activeLen;
      const isPlayhead = isInRange && isPlayingBankViewed && state.playheadStep === absIdx;

      if (!isInRange) {
        cmd.fillRoundedRect(sx, GRID_Y, GRID_STEP_W, GRID_STEP_H, 5, COLOR_STEP_INACTIVE);
        cmd.strokeRoundedRect(sx, GRID_Y, GRID_STEP_W, GRID_STEP_H, 5, 1.0, COLOR_STEP_INACTIVE_BORDER);
        cmd.drawText(`${absIdx + 1}`, sx + GRID_STEP_W * 0.5, GRID_Y + 15, 9, COLOR_TEXT_MUTED, TEXT_ALIGN_CENTER, 0);
        continue;
      }

      const mode = state.getStepMode(absIdx);       // 0=OFF, 1=ON, 2=ACCENT
      const tie = state.getStepTie(absIdx);         // 0/1
      const stac = state.getStepStaccato(absIdx);   // 0/1
      const ratchet = state.getStepRatchet(absIdx); // 1..4

      const padBg = mode === 0 ? COLOR_STEP_OFF : COLOR_STEP_ON;
      const padBorder = isPlayhead
        ? COLOR_PLAYHEAD_GLOW
        : mode === 2
        ? COLOR_AMBER
        : mode === 1
        ? COLOR_STEP_ON_FILL
        : COLOR_STEP_OFF_BORDER;

      cmd.fillRoundedRect(sx, GRID_Y, GRID_STEP_W, GRID_STEP_H, 5, padBg);
      cmd.strokeRoundedRect(sx, GRID_Y, GRID_STEP_W, GRID_STEP_H, 5, isPlayhead ? 2.5 : 1.0, padBorder);

      // High-contrast top playhead beacon bar
      if (isPlayhead) {
        cmd.fillRoundedRect(sx + 3, GRID_Y + 2, GRID_STEP_W - 6, 4, 2, COLOR_PLAYHEAD_GLOW);
      }

      // Step number (highlight quarter-note beat boundaries 1, 5, 9, 13...)
      const isBeat = (absIdx % 4) === 0;
      cmd.drawText(
        `${absIdx + 1}`,
        ratchet > 1 ? sx + 12 : sx + GRID_STEP_W * 0.5,
        GRID_Y + 16,
        9,
        isPlayhead ? COLOR_PLAYHEAD_GLOW : isBeat ? COLOR_TEXT_PRIMARY : COLOR_TEXT_MUTED,
        TEXT_ALIGN_CENTER,
        isBeat || isPlayhead ? 1 : 0
      );

      // Ratchet x2/x3/x4 badge (top-right inside pad)
      if (ratchet > 1 && mode > 0) {
        cmd.fillRoundedRect(sx + GRID_STEP_W - 19, GRID_Y + 6, 16, 12, 2, 0x2e1f47ff);
        cmd.drawText(
          `x${ratchet}`,
          sx + GRID_STEP_W - 11,
          GRID_Y + 15,
          8,
          COLOR_VIOLET,
          TEXT_ALIGN_CENTER,
          1
        );
      }

      // Level / amplitude bar inside pad
      if (mode > 0) {
        const barH = mode === 2 ? 44 : 29;
        const barY = GRID_Y + 69 - barH;
        const barColor = mode === 2 ? COLOR_STEP_ACCENT_FILL : COLOR_STEP_ON_FILL;
        cmd.fillRoundedRect(sx + 6, barY, GRID_STEP_W - 12, barH, 3, barColor);
      } else {
        cmd.fillRoundedRect(sx + 10, GRID_Y + 46, GRID_STEP_W - 20, 4, 2, COLOR_STEP_OFF_BORDER);
      }

      // Staccato pill indicator at bottom of pad
      cmd.fillRoundedRect(sx + 4, GRID_Y + GRID_STEP_H - 20, GRID_STEP_W - 8, 15, 3,
        stac !== 0 ? 0x3b151eff : COLOR_PANEL_ALT);
      cmd.drawText(
        stac !== 0 ? 'STAC' : mode === 2 ? 'ACC' : mode === 1 ? 'ON' : '---',
        sx + GRID_STEP_W * 0.5,
        GRID_Y + GRID_STEP_H - 9,
        8,
        stac !== 0 ? COLOR_ROSE : mode === 2 ? COLOR_AMBER : mode === 1 ? COLOR_TEXT_SECONDARY : COLOR_TEXT_MUTED,
        TEXT_ALIGN_CENTER,
        stac !== 0 || mode === 2 ? 1 : 0
      );

      // Tie bridge bar connecting to next step (adjacent, cross-page 16->17, or circular wrap)
      const isInternalGap = vis < VISIBLE_STEPS - 1 && absIdx + 1 < activeLen;
      const isCrossPage16To17 = vis === VISIBLE_STEPS - 1 && offset === 0 && activeLen > VISIBLE_STEPS;
      const isCircularWrap = absIdx === activeLen - 1;
      const tieHovered = state.hoverTarget === HIT_TIE_BASE + vis;

      if (tie !== 0 && isInternalGap) {
        cmd.fillRoundedRect(
          sx + GRID_STEP_W - 2,
          GRID_Y + 38,
          GRID_STEP_GAP + 4,
          14,
          3,
          COLOR_EMERALD
        );
      } else if (tie !== 0 && (isCrossPage16To17 || isCircularWrap)) {
        cmd.fillRoundedRect(
          sx + GRID_STEP_W - 2,
          GRID_Y + 38,
          10,
          14,
          3,
          COLOR_EMERALD
        );
      } else if (tieHovered && (isInternalGap || isCrossPage16To17 || isCircularWrap)) {
        cmd.fillRoundedRect(
          sx + GRID_STEP_W - 1,
          GRID_Y + 40,
          isInternalGap ? GRID_STEP_GAP + 2 : 8,
          10,
          2,
          COLOR_PANEL_BORDER
        );
      }
    }

    // Sequencer footer: Cycle Progress + Live Envelope L/R Meter
    cmd.drawProgressBar(
      PROGRESS_BAR_X,
      PROGRESS_BAR_Y,
      PROGRESS_BAR_W,
      PROGRESS_BAR_H,
      state.cycleProgress,
      4,
      COLOR_PANEL_ALT,
      state.selectedBank === 0 ? COLOR_AMBER : COLOR_CYAN
    );

    cmd.drawText('ENV L/R', METER_X - 4, METER_Y + 11, 8, COLOR_TEXT_MUTED, TEXT_ALIGN_RIGHT, 1);
    cmd.drawProgressBar(METER_X, METER_Y, METER_W, 5, state.envL, 2, COLOR_PANEL_ALT, COLOR_EMERALD);
    cmd.drawProgressBar(METER_X, METER_Y + 8, METER_W, 5, state.envR, 2, COLOR_PANEL_ALT, COLOR_CYAN);

    // Clear dirty flags after producing complete frame commands
    state.dirty = 0;
    state.dirtyRegion.clear();
  }
}
