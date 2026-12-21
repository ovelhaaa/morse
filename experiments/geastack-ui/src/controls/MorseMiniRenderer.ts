/**
 * Canonical MORSE Mini Editor UI Command Generator.
 * Translates MorseMiniState -> RenderCommandBuffer (zero allocations per frame).
 * Compiles identically to Web (Canvas 2D) and Native C++20 via GeaStack.
 */

import {
  BANK_A_X,
  BANK_A_Y,
  BANK_B_X,
  BANK_B_Y,
  BANK_BTN_H,
  BANK_BTN_W,
  BPM_BOX_H,
  BPM_BOX_W,
  BPM_BOX_X,
  BPM_BOX_Y,
  BYPASS_H,
  BYPASS_W,
  BYPASS_X,
  BYPASS_Y,
  DIV_BOX_H,
  DIV_BOX_W,
  DIV_BOX_X,
  DIV_BOX_Y,
  EDITOR_BASE_HEIGHT,
  EDITOR_BASE_WIDTH,
  GRID_H,
  GRID_W,
  GRID_X,
  GRID_Y,
  KNOB_CENTER_Y,
  KNOB_COUNT,
  KNOB_PANEL_H,
  KNOB_PANEL_W,
  KNOB_PANEL_X,
  KNOB_PANEL_Y,
  KNOB_RADIUS,
  LAYOUT_HEADER_H,
  LEN_BTN_H,
  LEN_BTN_W,
  LEN_DEC_X,
  LEN_DEC_Y,
  LEN_INC_X,
  LEN_INC_Y,
  SEQ_PANEL_H,
  SEQ_PANEL_W,
  SEQ_PANEL_X,
  SEQ_PANEL_Y,
  STEP_CELL_H,
  STEP_CELL_W,
  STEP_COUNT,
  STEP_GAP,
  TIMING_PANEL_H,
  TIMING_PANEL_W,
  TIMING_PANEL_X,
  TIMING_PANEL_Y,
  getKnobCenterX,
  getStepX,
} from '../layout/MorseLayout';
import {
  HIT_BANK_A,
  HIT_BANK_B,
  HIT_BYPASS,
  HIT_DIVISION,
  HIT_KNOB_BASE,
  MorseMiniState,
} from '../core/MorseMiniState';
import {
  RenderCommandBuffer,
  TEXT_ALIGN_CENTER,
  TEXT_ALIGN_LEFT,
  TEXT_ALIGN_RIGHT,
} from '../rendering/RenderCommandBuffer';
import { MORSE_THEME } from '../theme/MorseTheme';

const PI = 3.141592653589793;
const KNOB_START_ANGLE = 0.75 * PI; // 135 deg (7:30 o'clock)
const KNOB_SWEEP_ANGLE = 1.5 * PI;  // 270 deg clockwise sweep

function drawDivisionLabel(
  buf: RenderCommandBuffer,
  divIdx: number,
  x: number,
  y: number,
  color: number
): void {
  if (divIdx === 0) buf.drawText(x, y, 16, TEXT_ALIGN_CENTER, 1, color, '1/4');
  else if (divIdx === 1) buf.drawText(x, y, 16, TEXT_ALIGN_CENTER, 1, color, '1/8');
  else if (divIdx === 2) buf.drawText(x, y, 16, TEXT_ALIGN_CENTER, 1, color, '1/8T');
  else if (divIdx === 3) buf.drawText(x, y, 16, TEXT_ALIGN_CENTER, 1, color, '1/16');
  else if (divIdx === 4) buf.drawText(x, y, 16, TEXT_ALIGN_CENTER, 1, color, '1/16T');
  else buf.drawText(x, y, 16, TEXT_ALIGN_CENTER, 1, color, '1/32');
}

function drawKnobLabel(
  buf: RenderCommandBuffer,
  idx: number,
  x: number,
  y: number,
  color: number
): void {
  if (idx === 0) buf.drawText(x, y, 11, TEXT_ALIGN_CENTER, 1, color, 'DEPTH');
  else if (idx === 1) buf.drawText(x, y, 11, TEXT_ALIGN_CENTER, 1, color, 'GATE');
  else if (idx === 2) buf.drawText(x, y, 11, TEXT_ALIGN_CENTER, 1, color, 'MIX');
  else buf.drawText(x, y, 11, TEXT_ALIGN_CENTER, 1, color, 'SWING');
}

export function renderMorseMiniEditor(state: MorseMiniState, buf: RenderCommandBuffer): void {
  buf.reset();

  // 1. Off-white industrial chassis background + subtle frame border
  buf.fillRect(0, 0, EDITOR_BASE_WIDTH, EDITOR_BASE_HEIGHT, MORSE_THEME.bgCanvas);
  buf.strokeRect(0.5, 0.5, EDITOR_BASE_WIDTH - 1, EDITOR_BASE_HEIGHT - 1, 1, MORSE_THEME.borderLight);

  // 2. Dark header bar (Logo, Subtitle, Bank A/B selector, Bypass switch)
  buf.fillRect(0, 0, EDITOR_BASE_WIDTH, LAYOUT_HEADER_H, MORSE_THEME.bgHeader);
  buf.fillRect(0, LAYOUT_HEADER_H - 2, EDITOR_BASE_WIDTH, 2, MORSE_THEME.accentOrange);

  // Morse code graphic emblem: dot - dash - dot
  buf.fillCircle(28, 29, 5, MORSE_THEME.accentOrange);
  buf.fillRoundedRect(40, 24, 22, 10, 5, MORSE_THEME.accentOrange);
  buf.fillCircle(72, 29, 5, MORSE_THEME.accentOrangeBright);

  buf.drawText(90, 17, 20, TEXT_ALIGN_LEFT, 1, MORSE_THEME.textOnDark, 'MORSE');
  buf.drawText(180, 22, 11, TEXT_ALIGN_LEFT, 0, MORSE_THEME.textMutedOnDark, 'RHYTHMIC TREMOLO  //  GEASTACK UI POC');

  // Bank A/B Segmented Switch
  buf.fillRoundedRect(BANK_A_X - 4, BANK_A_Y - 3, BANK_BTN_W * 2 + 14, BANK_BTN_H + 6, 7, MORSE_THEME.bgPanelInset);

  const bankAActive = state.selectedBank === 0;
  const bankBActive = state.selectedBank === 1;
  buf.fillRoundedRect(
    BANK_A_X,
    BANK_A_Y,
    BANK_BTN_W,
    BANK_BTN_H,
    5,
    bankAActive
      ? MORSE_THEME.accentOrange
      : state.hoverTarget === HIT_BANK_A
        ? MORSE_THEME.knobBody
        : MORSE_THEME.bgPanel
  );
  buf.drawText(
    BANK_A_X + BANK_BTN_W * 0.5,
    BANK_A_Y + 9,
    12,
    TEXT_ALIGN_CENTER,
    1,
    bankAActive ? MORSE_THEME.bgHeader : MORSE_THEME.textOnDark,
    'BANK A'
  );

  buf.fillRoundedRect(
    BANK_B_X,
    BANK_B_Y,
    BANK_BTN_W,
    BANK_BTN_H,
    5,
    bankBActive
      ? MORSE_THEME.accentTeal
      : state.hoverTarget === HIT_BANK_B
        ? MORSE_THEME.knobBody
        : MORSE_THEME.bgPanel
  );
  buf.drawText(
    BANK_B_X + BANK_BTN_W * 0.5,
    BANK_B_Y + 9,
    12,
    TEXT_ALIGN_CENTER,
    1,
    bankBActive ? MORSE_THEME.bgHeader : MORSE_THEME.textOnDark,
    'BANK B'
  );

  // Bypass Toggle Button
  const bypassed = state.bypass !== 0;
  buf.fillRoundedRect(
    BYPASS_X,
    BYPASS_Y,
    BYPASS_W,
    BYPASS_H,
    6,
    bypassed
      ? MORSE_THEME.accentRed
      : state.hoverTarget === HIT_BYPASS
        ? MORSE_THEME.knobBody
        : MORSE_THEME.bgPanel
  );
  buf.strokeRoundedRect(
    BYPASS_X,
    BYPASS_Y,
    BYPASS_W,
    BYPASS_H,
    6,
    1.25,
    bypassed ? MORSE_THEME.accentOrangeBright : MORSE_THEME.borderSubtle
  );
  buf.fillCircle(
    BYPASS_X + 16,
    BYPASS_Y + BYPASS_H * 0.5,
    4.5,
    bypassed ? MORSE_THEME.textOnDark : MORSE_THEME.accentOrange
  );
  buf.drawText(
    BYPASS_X + 66,
    BYPASS_Y + 9,
    12,
    TEXT_ALIGN_CENTER,
    1,
    MORSE_THEME.textOnDark,
    bypassed ? 'BYPASSED' : 'ACTIVE'
  );

  // 3. Left Timing & Sync Panel (BPM, Division, Active Step Length)
  buf.fillRoundedRect(
    TIMING_PANEL_X,
    TIMING_PANEL_Y,
    TIMING_PANEL_W,
    TIMING_PANEL_H,
    10,
    MORSE_THEME.bgPanel
  );
  buf.strokeRoundedRect(
    TIMING_PANEL_X,
    TIMING_PANEL_Y,
    TIMING_PANEL_W,
    TIMING_PANEL_H,
    10,
    1,
    MORSE_THEME.borderSubtle
  );
  buf.drawText(
    TIMING_PANEL_X + 14,
    TIMING_PANEL_Y + 11,
    10,
    TEXT_ALIGN_LEFT,
    1,
    MORSE_THEME.textMutedOnDark,
    'CLOCK & RATE'
  );

  // BPM Box
  buf.fillRoundedRect(BPM_BOX_X, BPM_BOX_Y, BPM_BOX_W, BPM_BOX_H, 6, MORSE_THEME.bgPanelInset);
  buf.strokeRoundedRect(BPM_BOX_X, BPM_BOX_Y, BPM_BOX_W, BPM_BOX_H, 6, 1, MORSE_THEME.borderSubtle);
  buf.drawText(BPM_BOX_X + 8, BPM_BOX_Y + 5, 9, TEXT_ALIGN_LEFT, 0, MORSE_THEME.textMutedOnDark, 'BPM');
  buf.drawIntWithSuffix(
    BPM_BOX_X + BPM_BOX_W * 0.5,
    BPM_BOX_Y + 18,
    17,
    TEXT_ALIGN_CENTER,
    1,
    MORSE_THEME.textOnDark,
    state.bpm,
    0
  );

  // Division Selector Box
  buf.fillRoundedRect(
    DIV_BOX_X,
    DIV_BOX_Y,
    DIV_BOX_W,
    DIV_BOX_H,
    6,
    state.hoverTarget === HIT_DIVISION ? MORSE_THEME.knobBody : MORSE_THEME.bgPanelInset
  );
  buf.strokeRoundedRect(
    DIV_BOX_X,
    DIV_BOX_Y,
    DIV_BOX_W,
    DIV_BOX_H,
    6,
    1.2,
    state.hoverTarget === HIT_DIVISION ? MORSE_THEME.accentOrange : MORSE_THEME.borderSubtle
  );
  buf.drawText(DIV_BOX_X + 8, DIV_BOX_Y + 5, 9, TEXT_ALIGN_LEFT, 0, MORSE_THEME.textMutedOnDark, 'DIVISION');
  drawDivisionLabel(buf, state.divisionIndex, DIV_BOX_X + DIV_BOX_W * 0.5, DIV_BOX_Y + 19, MORSE_THEME.accentOrangeBright);

  // Length Stepper (shows activeLength vs 16 total)
  buf.drawText(TIMING_PANEL_X + 16, LEN_DEC_Y + 7, 10, TEXT_ALIGN_LEFT, 1, MORSE_THEME.textMutedOnDark, 'STEPS');
  buf.fillRoundedRect(LEN_DEC_X, LEN_DEC_Y, LEN_BTN_W, LEN_BTN_H, 5, MORSE_THEME.bgPanelInset);
  buf.strokeRoundedRect(LEN_DEC_X, LEN_DEC_Y, LEN_BTN_W, LEN_BTN_H, 5, 1, MORSE_THEME.borderSubtle);
  buf.drawText(LEN_DEC_X + LEN_BTN_W * 0.5, LEN_DEC_Y + 6, 14, TEXT_ALIGN_CENTER, 1, MORSE_THEME.textOnDark, '-');

  buf.drawIntWithSuffix(
    LEN_DEC_X + LEN_BTN_W + 22,
    LEN_DEC_Y + 6,
    14,
    TEXT_ALIGN_CENTER,
    1,
    MORSE_THEME.accentOrangeBright,
    state.getActiveLength(),
    0
  );

  buf.fillRoundedRect(LEN_INC_X, LEN_INC_Y, LEN_BTN_W, LEN_BTN_H, 5, MORSE_THEME.bgPanelInset);
  buf.strokeRoundedRect(LEN_INC_X, LEN_INC_Y, LEN_BTN_W, LEN_BTN_H, 5, 1, MORSE_THEME.borderSubtle);
  buf.drawText(LEN_INC_X + LEN_BTN_W * 0.5, LEN_INC_Y + 6, 14, TEXT_ALIGN_CENTER, 1, MORSE_THEME.textOnDark, '+');

  // 4. Right Rotary Knobs Panel (Depth, Gate, Mix, Swing)
  buf.fillRoundedRect(
    KNOB_PANEL_X,
    KNOB_PANEL_Y,
    KNOB_PANEL_W,
    KNOB_PANEL_H,
    10,
    MORSE_THEME.bgPanel
  );
  buf.strokeRoundedRect(
    KNOB_PANEL_X,
    KNOB_PANEL_Y,
    KNOB_PANEL_W,
    KNOB_PANEL_H,
    10,
    1,
    MORSE_THEME.borderSubtle
  );
  buf.drawText(
    KNOB_PANEL_X + 16,
    KNOB_PANEL_Y + 11,
    10,
    TEXT_ALIGN_LEFT,
    1,
    MORSE_THEME.textMutedOnDark,
    'MODULATION & DYNAMICS'
  );

  for (let k = 0; k < KNOB_COUNT; k++) {
    const cx = getKnobCenterX(k);
    const cy = KNOB_CENTER_Y;
    const val = state.getKnobValue(k);
    const isActive = state.activeDragKnob === k || state.hoverTarget === HIT_KNOB_BASE + k;

    // Background track arc
    buf.drawArc(
      cx,
      cy,
      KNOB_RADIUS + 6,
      KNOB_START_ANGLE,
      KNOB_START_ANGLE + KNOB_SWEEP_ANGLE,
      4.5,
      MORSE_THEME.knobTrack
    );

    // Value arc
    const endAngle = KNOB_START_ANGLE + KNOB_SWEEP_ANGLE * val;
    if (val > 0.005) {
      buf.drawArc(
        cx,
        cy,
        KNOB_RADIUS + 6,
        KNOB_START_ANGLE,
        endAngle,
        4.5,
        bypassed
          ? MORSE_THEME.textMutedOnDark
          : isActive
            ? MORSE_THEME.accentOrangeBright
            : MORSE_THEME.accentOrange
      );
    }

    // Machined knob body
    buf.fillCircle(cx, cy, KNOB_RADIUS, MORSE_THEME.knobBody);
    buf.fillCircle(cx, cy, KNOB_RADIUS - 4, MORSE_THEME.knobInner);

    // Indicator pointer needle
    const ix1 = cx + Math.cos(endAngle) * 8;
    const iy1 = cy + Math.sin(endAngle) * 8;
    const ix2 = cx + Math.cos(endAngle) * (KNOB_RADIUS - 5);
    const iy2 = cy + Math.sin(endAngle) * (KNOB_RADIUS - 5);
    buf.drawLine(
      ix1,
      iy1,
      ix2,
      iy2,
      2.8,
      bypassed ? MORSE_THEME.textMutedOnDark : MORSE_THEME.accentOrangeBright
    );

    // Label & Percentage readout
    drawKnobLabel(buf, k, cx, KNOB_PANEL_Y + 26, MORSE_THEME.textMutedOnDark);
    buf.drawIntWithSuffix(
      cx,
      cy + KNOB_RADIUS + 13,
      12,
      TEXT_ALIGN_CENTER,
      1,
      MORSE_THEME.textOnDark,
      val * 100,
      37 // '%'
    );
  }

  // 5. 16-Step Musical Sequencer Panel
  buf.fillRoundedRect(
    SEQ_PANEL_X,
    SEQ_PANEL_Y,
    SEQ_PANEL_W,
    SEQ_PANEL_H,
    10,
    MORSE_THEME.bgPanel
  );
  buf.strokeRoundedRect(
    SEQ_PANEL_X,
    SEQ_PANEL_Y,
    SEQ_PANEL_W,
    SEQ_PANEL_H,
    10,
    1,
    MORSE_THEME.borderSubtle
  );

  buf.drawText(
    SEQ_PANEL_X + 16,
    SEQ_PANEL_Y + 12,
    11,
    TEXT_ALIGN_LEFT,
    1,
    MORSE_THEME.textOnDark,
    state.selectedBank === 0 ? 'STEP SEQUENCER  //  BANK A' : 'STEP SEQUENCER  //  BANK B'
  );
  buf.drawText(
    SEQ_PANEL_X + SEQ_PANEL_W - 16,
    SEQ_PANEL_Y + 13,
    10,
    TEXT_ALIGN_RIGHT,
    0,
    MORSE_THEME.textMutedOnDark,
    'CLICK STEP: MUTE / ACTIVE / STACCATO  |  CLICK GAP: TIE BRIDGE'
  );

  // Sequencer recessed well
  buf.fillRoundedRect(GRID_X - 8, GRID_Y - 8, GRID_W + 16, GRID_H + 8, 8, MORSE_THEME.bgPanelInset);

  // Beat group dividers (every 4 steps)
  for (let b = 4; b < STEP_COUNT; b += 4) {
    const gx = getStepX(b) - STEP_GAP * 0.5;
    buf.drawLine(gx, GRID_Y - 4, gx, GRID_Y + STEP_CELL_H + 14, 1, MORSE_THEME.beatDivider);
  }

  const activeLen = state.getActiveLength();
  buf.pushClip(GRID_X - 8, GRID_Y - 8, GRID_W + 16, GRID_H + 18);

  // First pass: draw recessed cell slots & out-of-length cues
  for (let i = 0; i < STEP_COUNT; i++) {
    const sx = getStepX(i);
    const inLength = i < activeLen;
    if (!inLength) {
      // Out-of-length step: visibly dimmed with diagonal hatch
      buf.fillRoundedRect(sx, GRID_Y, STEP_CELL_W, STEP_CELL_H, 5, MORSE_THEME.stepOutFill);
      buf.strokeRoundedRect(sx, GRID_Y, STEP_CELL_W, STEP_CELL_H, 5, 1, MORSE_THEME.stepOutBorder);
      buf.drawLine(sx + 6, GRID_Y + STEP_CELL_H - 6, sx + STEP_CELL_W - 6, GRID_Y + 6, 1.2, MORSE_THEME.stepOutHatch);
      buf.drawLine(sx + 16, GRID_Y + STEP_CELL_H - 6, sx + STEP_CELL_W - 6, GRID_Y + 18, 1.0, MORSE_THEME.stepOutHatch);
    } else {
      // Active length recessed slot
      buf.fillRoundedRect(sx, GRID_Y, STEP_CELL_W, STEP_CELL_H, 5, MORSE_THEME.stepMutedFill);
      buf.strokeRoundedRect(sx, GRID_Y, STEP_CELL_W, STEP_CELL_H, 5, 1, MORSE_THEME.stepMutedBorder);
    }
  }

  // Second pass: draw active bars, staccato articulated gaps, and continuous tied bridges!
  for (let i = 0; i < STEP_COUNT; i++) {
    const sx = getStepX(i);
    const inLength = i < activeLen;
    const mode = state.getStepMode(i);
    if (!inLength || mode === 0) continue;

    const isAccent = mode === 2;
    const isStaccato = state.getStepStaccato(i) !== 0;
    const hasTieToNext =
      i + 1 < activeLen &&
      state.getStepTie(i) !== 0 &&
      state.getStepMode(i + 1) !== 0;
    const hasTieFromPrev =
      i > 0 &&
      state.getStepTie(i - 1) !== 0 &&
      state.getStepMode(i - 1) !== 0;

    const barTop = isAccent ? GRID_Y + 6 : GRID_Y + 16;
    const barH = GRID_Y + STEP_CELL_H - 6 - barTop;

    const barColor = bypassed
      ? MORSE_THEME.textMutedOnDark
      : isStaccato
        ? MORSE_THEME.stepStaccatoFill
        : isAccent
          ? MORSE_THEME.stepAccentFill
          : MORSE_THEME.stepActiveFill;

    if (isStaccato && !hasTieToNext && !hasTieFromPrev) {
      // Staccato: visibly shortened bar + crisp articulated cut-off gap on the right + dot marker
      const stacW = STEP_CELL_W * 0.56;
      buf.fillRoundedRect(sx + 4, barTop + 6, stacW, barH - 6, 4, barColor);
      // Explicit cut gap cue
      buf.fillRect(sx + 4 + stacW + 2, GRID_Y + 10, STEP_CELL_W - stacW - 10, STEP_CELL_H - 20, MORSE_THEME.stepStaccatoGap);
      buf.fillCircle(sx + 4 + stacW * 0.5, GRID_Y + 11, 2.5, MORSE_THEME.accentAmber);
    } else {
      // Active or continuously tied bar
      const leftPad = hasTieFromPrev ? 0 : 4;
      const rightPad = hasTieToNext ? 0 : 4;
      const drawX = sx + leftPad;
      const drawW = STEP_CELL_W - leftPad - rightPad;
      buf.fillRoundedRect(drawX, barTop, drawW, barH, hasTieToNext || hasTieFromPrev ? 2 : 4, barColor);

      // Draw unbroken continuous tie bridge spanning the gap to step i+1!
      if (hasTieToNext) {
        const nextAccent = state.getStepMode(i + 1) === 2;
        const nextTop = nextAccent ? GRID_Y + 6 : GRID_Y + 16;
        const bridgeTop = barTop > nextTop ? barTop : nextTop;
        const bridgeH = GRID_Y + STEP_CELL_H - 6 - bridgeTop;
        buf.fillRect(
          sx + STEP_CELL_W - 2,
          bridgeTop,
          STEP_GAP + 4,
          bridgeH,
          bypassed ? MORSE_THEME.textMutedOnDark : MORSE_THEME.stepTieBridge
        );
        // Subtle inner tie beam stripe
        buf.drawLine(
          sx + STEP_CELL_W * 0.5,
          bridgeTop + bridgeH * 0.5,
          sx + STEP_CELL_W + STEP_GAP + STEP_CELL_W * 0.5,
          bridgeTop + bridgeH * 0.5,
          2.0,
          MORSE_THEME.textOnDark
        );
      }
    }
  }

  // Third pass: playhead highlight & step indices
  for (let i = 0; i < STEP_COUNT; i++) {
    const sx = getStepX(i);
    const inLength = i < activeLen;
    const isPlayhead = i === state.playheadStep && inLength;

    if (isPlayhead) {
      buf.strokeRoundedRect(sx - 1, GRID_Y - 1, STEP_CELL_W + 2, STEP_CELL_H + 2, 6, 2.2, MORSE_THEME.playheadRing);
      buf.drawLine(sx + STEP_CELL_W * 0.5, GRID_Y - 6, sx + STEP_CELL_W * 0.5, GRID_Y + STEP_CELL_H + 4, 2.0, MORSE_THEME.playheadLine);
    }

    // Step number label (1..16)
    buf.drawIntWithSuffix(
      sx + STEP_CELL_W * 0.5,
      GRID_Y + STEP_CELL_H + 5,
      9,
      TEXT_ALIGN_CENTER,
      isPlayhead ? 1 : 0,
      isPlayhead
        ? MORSE_THEME.accentOrangeBright
        : inLength
          ? MORSE_THEME.textMutedOnDark
          : MORSE_THEME.stepOutHatch,
      i + 1,
      0
    );
  }

  buf.popClip();

  // 6. Footer Legend inside Sequencer Panel (shows visual key for all 6 grid states)
  const legY = SEQ_PANEL_Y + SEQ_PANEL_H - 22;
  buf.fillRoundedRect(34, legY + 1, 14, 10, 2, MORSE_THEME.stepMutedFill);
  buf.strokeRoundedRect(34, legY + 1, 14, 10, 2, 1, MORSE_THEME.stepMutedBorder);
  buf.drawText(54, legY + 1, 10, TEXT_ALIGN_LEFT, 0, MORSE_THEME.textMutedOnDark, 'MUTED');

  buf.fillRoundedRect(118, legY + 1, 14, 10, 2, MORSE_THEME.stepActiveFill);
  buf.drawText(138, legY + 1, 10, TEXT_ALIGN_LEFT, 0, MORSE_THEME.textMutedOnDark, 'ACTIVE');

  buf.fillRoundedRect(208, legY + 1, 24, 10, 2, MORSE_THEME.stepTieBridge);
  buf.drawLine(212, legY + 6, 228, legY + 6, 1.5, MORSE_THEME.textOnDark);
  buf.drawText(238, legY + 1, 10, TEXT_ALIGN_LEFT, 0, MORSE_THEME.textMutedOnDark, 'TIED PHRASE');

  buf.fillRoundedRect(346, legY + 1, 9, 10, 2, MORSE_THEME.stepStaccatoFill);
  buf.fillRect(356, legY + 1, 6, 10, MORSE_THEME.stepStaccatoGap);
  buf.drawText(368, legY + 1, 10, TEXT_ALIGN_LEFT, 0, MORSE_THEME.textMutedOnDark, 'STACCATO CUT');

  buf.strokeRoundedRect(486, legY + 1, 14, 10, 2, 1.5, MORSE_THEME.playheadRing);
  buf.drawText(506, legY + 1, 10, TEXT_ALIGN_LEFT, 0, MORSE_THEME.textMutedOnDark, 'PLAYHEAD');

  buf.fillRoundedRect(596, legY + 1, 14, 10, 2, MORSE_THEME.stepOutFill);
  buf.drawLine(597, legY + 10, 609, legY + 2, 1.0, MORSE_THEME.stepOutHatch);
  buf.drawText(616, legY + 1, 10, TEXT_ALIGN_LEFT, 0, MORSE_THEME.textMutedOnDark, 'OUT OF LENGTH');
}
