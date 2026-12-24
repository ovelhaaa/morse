/**
 * GeaPanel — Hardware Rotary Knob Component (M3.1)
 *
 * Machined graphite rotary encoder with subtle contact shadow, crisp bezel rim,
 * inner chamfer, 270-degree outer precision scale, optional nominal detent tick
 * (e.g., 0.0 dB on Output), high-contrast radial pointer needle, active orange
 * modulation arc, hover/drag/fine feedback, and crisp tabular typography.
 */

import {
  RenderCommandBuffer,
  TEXT_ALIGN_CENTER,
} from './RenderCommandBuffer';
import {
  TOKEN_AMBER,
  TOKEN_BORDER_LIGHT,
  TOKEN_BORDER_STRONG,
  TOKEN_DARK_BORDER,
  TOKEN_DARK_PANEL,
  TOKEN_GRAPHITE_HOVER,
  TOKEN_GRAPHITE_PANEL,
  TOKEN_ORANGE,
  TOKEN_ORANGE_LIT,
  TOKEN_ORANGE_PRESSED,
  TOKEN_RED,
  TOKEN_SURFACE_SECONDARY,
  TOKEN_TEXT_DARK,
  TOKEN_TEXT_DARK_MUTED,
  TOKEN_TEXT_LIGHT,
} from './ThemeTokens';

export const KNOB_START_ANGLE = 0.75 * Math.PI; // 135 deg
export const KNOB_SWEEP_ANGLE = 1.5 * Math.PI;  // 270 deg

export function drawHardwareKnob(
  cmd: RenderCommandBuffer,
  cx: number,
  cy: number,
  radius: number,
  normValue: number,
  label: string,
  valueText: string,
  isPrimary: boolean,
  isHovered: boolean,
  isDragging: boolean,
  isDisabled: boolean = false,
  bipolar: boolean = false,
  nominalNorm: number = -1.0,
  isFineDrag: boolean = false,
  valueColorOverride: number = 0
): void {
  const v = normValue < 0 ? 0 : normValue > 1 ? 1 : normValue;
  const startA = KNOB_START_ANGLE;
  const endFull = KNOB_START_ANGLE + KNOB_SWEEP_ANGLE;
  const endVal = KNOB_START_ANGLE + v * KNOB_SWEEP_ANGLE;

  const arcR = radius + (isPrimary ? 6.5 : 5.0);
  const arcWidth = isPrimary ? 3.5 : 2.7;

  // Determine bipolar/nominal anchor (default 0.5, or explicit nominalNorm e.g. 2/3 for Output 0 dB)
  const hasNominal = nominalNorm >= 0.0 && nominalNorm <= 1.0;
  const anchorNorm = hasNominal ? nominalNorm : 0.5;
  const isPositiveBoost = bipolar && hasNominal && v > anchorNorm + 0.004;

  const accent = isDisabled
    ? TOKEN_BORDER_STRONG
    : isDragging
    ? TOKEN_ORANGE_LIT
    : isPositiveBoost
    ? TOKEN_AMBER
    : TOKEN_ORANGE;

  // Precision outer tick marks (9 ticks for primary, 7 for secondary)
  const tickCount = isPrimary ? 9 : 7;
  const tickInner = arcR + 2.4;
  const tickOuter = arcR + (isPrimary ? 5.6 : 4.2);
  for (let i = 0; i < tickCount; i++) {
    const t = i / (tickCount - 1);
    const a = startA + t * KNOB_SWEEP_ANGLE;
    const ca = Math.cos(a);
    const sa = Math.sin(a);
    const isMajor = i === 0 || i === tickCount - 1 || i * 2 === tickCount - 1;
    cmd.drawLine(
      cx + ca * tickInner,
      cy + sa * tickInner,
      cx + ca * (isMajor ? tickOuter + 1.2 : tickOuter),
      cy + sa * (isMajor ? tickOuter + 1.2 : tickOuter),
      isMajor ? 1.25 : 0.9,
      isMajor ? TOKEN_TEXT_DARK_MUTED : TOKEN_BORDER_STRONG
    );
  }

  // Dedicated high-contrast nominal / 0 dB detent mark when specified
  if (hasNominal) {
    const nomA = startA + nominalNorm * KNOB_SWEEP_ANGLE;
    const cn = Math.cos(nomA);
    const sn = Math.sin(nomA);
    const atNominal = Math.abs(v - nominalNorm) < 0.008;
    cmd.drawLine(
      cx + cn * (arcR - 1.5),
      cy + sn * (arcR - 1.5),
      cx + cn * (tickOuter + 2.6),
      cy + sn * (tickOuter + 2.6),
      atNominal ? 2.0 : 1.5,
      atNominal ? TOKEN_ORANGE_PRESSED : TOKEN_TEXT_DARK
    );
  }

  // Recessed outer arc track
  cmd.drawArc(cx, cy, arcR, startA, endFull, arcWidth, TOKEN_SURFACE_SECONDARY);

  // Active arc (unipolar from min or bipolar from anchorNorm)
  if (!isDisabled) {
    if (bipolar) {
      const centerA = startA + anchorNorm * KNOB_SWEEP_ANGLE;
      if (v > anchorNorm + 0.004) {
        const boostCol = v > anchorNorm + 0.22 ? TOKEN_RED : accent;
        cmd.drawArc(cx, cy, arcR, centerA, endVal, arcWidth + 0.35, boostCol);
      } else if (v < anchorNorm - 0.004) {
        cmd.drawArc(cx, cy, arcR, endVal, centerA, arcWidth + 0.35, TOKEN_ORANGE);
      }
    } else if (v > 0.004) {
      cmd.drawArc(cx, cy, arcR, startA, endVal, arcWidth + 0.35, accent);
    }
  }

  // Subtle multi-layer contact shadow beneath knob cap
  cmd.fillCircle(cx, cy + 2.2, radius + 0.8, 0x1a1d1f26);
  cmd.fillCircle(cx, cy + 1.1, radius + 0.4, TOKEN_BORDER_LIGHT);

  // Active drag halo ring (clear tactile confirmation during drag/fine edit)
  if (isDragging && !isDisabled) {
    cmd.strokeCircle(cx, cy, radius + 2.4, 1.4, isFineDrag ? TOKEN_AMBER : TOKEN_ORANGE_LIT);
  }

  // Machined graphite cap body
  const capFill = isDisabled
    ? TOKEN_SURFACE_SECONDARY
    : isDragging || isHovered
    ? TOKEN_GRAPHITE_HOVER
    : TOKEN_GRAPHITE_PANEL;
  const rimCol = isDragging
    ? (isFineDrag ? TOKEN_AMBER : TOKEN_ORANGE_LIT)
    : isHovered
    ? TOKEN_ORANGE
    : TOKEN_DARK_BORDER;
  cmd.fillCircle(cx, cy, radius, capFill);
  cmd.strokeCircle(cx, cy, radius, isDragging ? 1.8 : isHovered ? 1.5 : 1.15, rimCol);

  // Subtle top bevel & recessed inner chamfer ring (clean industrial depth)
  if (!isDisabled) {
    cmd.strokeCircle(cx, cy, radius - 1.6, 0.8, 0x454a4f99);
  }
  cmd.strokeCircle(cx, cy, radius - (isPrimary ? 4.4 : 3.2), 1.0, TOKEN_DARK_PANEL);

  // Center spindle dot
  cmd.fillCircle(cx, cy, isPrimary ? 2.4 : 1.8, TOKEN_DARK_PANEL);

  // High-contrast radial indicator needle
  const pInner = radius * 0.26;
  const pOuter = radius - 2.8;
  const cosA = Math.cos(endVal);
  const sinA = Math.sin(endVal);
  cmd.drawLine(
    cx + cosA * pInner,
    cy + sinA * pInner,
    cx + cosA * pOuter,
    cy + sinA * pOuter,
    isPrimary ? 2.7 : 2.1,
    isDisabled ? TOKEN_TEXT_DARK_MUTED : isDragging ? (isFineDrag ? TOKEN_AMBER : TOKEN_ORANGE_LIT) : TOKEN_TEXT_LIGHT
  );
  // Crisp orange tip dot on primary knobs (or nominal highlight dot on Output)
  if (isPrimary && !isDisabled) {
    cmd.fillCircle(cx + cosA * (radius - 4.0), cy + sinA * (radius - 4.0), 1.8, accent);
  }

  // Upper label & lower value readout (improved M3.1 legibility)
  const labelY = cy - radius - (isPrimary ? 15 : 12);
  const valueY = cy + radius + (isPrimary ? 21 : 17);
  cmd.drawText(
    label,
    cx,
    labelY,
    isPrimary ? 10.5 : 9.5,
    isDragging ? TOKEN_ORANGE_PRESSED : TOKEN_TEXT_DARK_MUTED,
    TEXT_ALIGN_CENTER,
    1
  );

  const valCol = isDisabled
    ? TOKEN_TEXT_DARK_MUTED
    : valueColorOverride !== 0
    ? valueColorOverride
    : isDragging
    ? TOKEN_ORANGE_PRESSED
    : TOKEN_TEXT_DARK;
  cmd.drawText(
    valueText,
    cx,
    valueY,
    isPrimary ? 11.5 : 10.0,
    valCol,
    TEXT_ALIGN_CENTER,
    1
  );
}
