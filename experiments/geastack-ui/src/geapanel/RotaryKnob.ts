/**
 * GeaPanel — Hardware Rotary Knob Component (M3.0)
 *
 * Machined graphite rotary encoder with 270-degree outer precision scale,
 * subtle tick marks, crisp radial pointer needle, active orange modulation arc,
 * hover/drag emphasis, and tabular label/value typography.
 */

import {
  RenderCommandBuffer,
  TEXT_ALIGN_CENTER,
} from './RenderCommandBuffer';
import {
  TOKEN_BORDER_LIGHT,
  TOKEN_BORDER_STRONG,
  TOKEN_DARK_BORDER,
  TOKEN_DARK_PANEL,
  TOKEN_GRAPHITE_HOVER,
  TOKEN_GRAPHITE_PANEL,
  TOKEN_ORANGE,
  TOKEN_ORANGE_LIT,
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
  bipolar: boolean = false
): void {
  const v = normValue < 0 ? 0 : normValue > 1 ? 1 : normValue;
  const startA = KNOB_START_ANGLE;
  const endFull = KNOB_START_ANGLE + KNOB_SWEEP_ANGLE;
  const endVal = KNOB_START_ANGLE + v * KNOB_SWEEP_ANGLE;

  const arcR = radius + (isPrimary ? 6.5 : 5.0);
  const arcWidth = isPrimary ? 3.4 : 2.6;
  const accent = isDisabled
    ? TOKEN_BORDER_STRONG
    : isDragging
    ? TOKEN_ORANGE_LIT
    : TOKEN_ORANGE;

  // Precision outer tick marks (9 ticks for primary, 5 for secondary)
  const tickCount = isPrimary ? 9 : 5;
  const tickInner = arcR + 2.5;
  const tickOuter = arcR + (isPrimary ? 5.5 : 4.2);
  for (let i = 0; i < tickCount; i++) {
    const t = i / (tickCount - 1);
    const a = startA + t * KNOB_SWEEP_ANGLE;
    const ca = Math.cos(a);
    const sa = Math.sin(a);
    const isMajor = i === 0 || i === tickCount - 1 || i * 2 === tickCount - 1;
    cmd.drawLine(
      cx + ca * tickInner,
      cy + sa * tickInner,
      cx + ca * (isMajor ? tickOuter + 1.0 : tickOuter),
      cy + sa * (isMajor ? tickOuter + 1.0 : tickOuter),
      isMajor ? 1.2 : 0.9,
      TOKEN_BORDER_STRONG
    );
  }

  // Recessed outer arc track
  cmd.drawArc(cx, cy, arcR, startA, endFull, arcWidth, TOKEN_SURFACE_SECONDARY);

  // Active arc (unipolar from min or bipolar from center 0.5)
  if (!isDisabled) {
    if (bipolar) {
      const centerA = startA + 0.5 * KNOB_SWEEP_ANGLE;
      if (v > 0.504) {
        cmd.drawArc(cx, cy, arcR, centerA, endVal, arcWidth + 0.3, accent);
      } else if (v < 0.496) {
        cmd.drawArc(cx, cy, arcR, endVal, centerA, arcWidth + 0.3, accent);
      }
    } else if (v > 0.004) {
      cmd.drawArc(cx, cy, arcR, startA, endVal, arcWidth + 0.3, accent);
    }
  }

  // Subtle base ring shadow
  cmd.fillCircle(cx, cy + 1.5, radius + 0.5, TOKEN_BORDER_LIGHT);

  // Machined graphite cap body
  const capFill = isDisabled
    ? TOKEN_SURFACE_SECONDARY
    : isDragging || isHovered
    ? TOKEN_GRAPHITE_HOVER
    : TOKEN_GRAPHITE_PANEL;
  const rimCol = isDragging
    ? TOKEN_ORANGE_LIT
    : isHovered
    ? TOKEN_ORANGE
    : TOKEN_DARK_BORDER;
  cmd.fillCircle(cx, cy, radius, capFill);
  cmd.strokeCircle(cx, cy, radius, isDragging || isHovered ? 1.6 : 1.1, rimCol);

  // Inner chamfer ring
  cmd.strokeCircle(cx, cy, radius - (isPrimary ? 4.0 : 3.0), 1.0, TOKEN_DARK_PANEL);

  // Radial indicator pointer
  const pInner = radius * 0.25;
  const pOuter = radius - 3.0;
  const cosA = Math.cos(endVal);
  const sinA = Math.sin(endVal);
  cmd.drawLine(
    cx + cosA * pInner,
    cy + sinA * pInner,
    cx + cosA * pOuter,
    cy + sinA * pOuter,
    isPrimary ? 2.6 : 2.0,
    isDisabled ? TOKEN_TEXT_DARK_MUTED : isDragging ? TOKEN_ORANGE_LIT : TOKEN_TEXT_LIGHT
  );
  // Crisp orange tip dot on primary knobs
  if (isPrimary && !isDisabled) {
    cmd.fillCircle(cx + cosA * (radius - 4.2), cy + sinA * (radius - 4.2), 1.7, accent);
  }

  // Upper label & lower value readout
  const labelY = cy - radius - (isPrimary ? 15 : 12);
  const valueY = cy + radius + (isPrimary ? 20 : 17);
  cmd.drawText(
    label,
    cx,
    labelY,
    isPrimary ? 10 : 9,
    isDragging ? TOKEN_ORANGE_LIT : TOKEN_TEXT_DARK_MUTED,
    TEXT_ALIGN_CENTER,
    1
  );
  cmd.drawText(
    valueText,
    cx,
    valueY,
    isPrimary ? 11 : 9.5,
    isDisabled ? TOKEN_TEXT_DARK_MUTED : TOKEN_TEXT_DARK,
    TEXT_ALIGN_CENTER,
    1
  );
}
