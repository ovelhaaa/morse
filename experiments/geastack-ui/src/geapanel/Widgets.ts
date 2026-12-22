/**
 * GeaPanel — Reusable Studio Widget Drawing Primitives
 *
 * Portable, parameter-driven studio controls (panel card, tactile pill button,
 * rotary studio knob, segmented LED bar) that emit exclusively into
 * RenderCommandBuffer.
 */

import {
  RenderCommandBuffer,
  TEXT_ALIGN_CENTER,
} from './RenderCommandBuffer';

export const KNOB_START_ANGLE = 0.75 * Math.PI; // 135 deg
export const KNOB_SWEEP_ANGLE = 1.5 * Math.PI;  // 270 deg

export function drawPanelCard(
  cmd: RenderCommandBuffer,
  x: number,
  y: number,
  w: number,
  h: number,
  radius: number,
  fillColor: number,
  borderColor: number
): void {
  cmd.fillRoundedRect(x, y, w, h, radius, fillColor);
  cmd.strokeRoundedRect(x, y, w, h, radius, 1.0, borderColor);
}

export function drawTactileButton(
  cmd: RenderCommandBuffer,
  x: number,
  y: number,
  w: number,
  h: number,
  label: string,
  fillColor: number,
  borderColor: number,
  textColor: number,
  fontSize: number = 11,
  radius: number = 5,
  bold: number = 1
): void {
  cmd.fillRoundedRect(x, y, w, h, radius, fillColor);
  cmd.strokeRoundedRect(x, y, w, h, radius, 1.0, borderColor);
  cmd.drawText(label, x + w * 0.5, y + h * 0.5 + fontSize * 0.34, fontSize, textColor, TEXT_ALIGN_CENTER, bold);
}

export function drawRotaryKnob(
  cmd: RenderCommandBuffer,
  cx: number,
  cy: number,
  radius: number,
  normValue: number,
  label: string,
  valueText: string,
  accentColor: number,
  trackColor: number,
  bodyColor: number,
  rimColor: number,
  labelColor: number,
  valueColor: number,
  highlighted: boolean
): void {
  const v = normValue < 0 ? 0 : normValue > 1 ? 1 : normValue;
  const startA = KNOB_START_ANGLE;
  const endFull = KNOB_START_ANGLE + KNOB_SWEEP_ANGLE;
  const endVal = KNOB_START_ANGLE + v * KNOB_SWEEP_ANGLE;

  // Outer arc track
  const arcR = radius + 6;
  cmd.drawArc(cx, cy, arcR, startA, endFull, 3.5, trackColor);
  if (v > 0.004) {
    cmd.drawArc(cx, cy, arcR, startA, endVal, 3.8, accentColor);
  }

  // Machined metallic cap + inner bevel
  cmd.fillCircle(cx, cy, radius, bodyColor);
  cmd.strokeCircle(cx, cy, radius, highlighted ? 1.8 : 1.1, highlighted ? accentColor : rimColor);
  cmd.strokeCircle(cx, cy, radius - 4, 1.0, trackColor);

  // Pointer needle
  const pInner = radius * 0.28;
  const pOuter = radius - 3.5;
  const cosA = Math.cos(endVal);
  const sinA = Math.sin(endVal);
  cmd.drawLine(
    cx + cosA * pInner,
    cy + sinA * pInner,
    cx + cosA * pOuter,
    cy + sinA * pOuter,
    2.4,
    accentColor
  );

  // Label above & readout below
  cmd.drawText(label, cx, cy - radius - 14, 10, labelColor, TEXT_ALIGN_CENTER, 1);
  cmd.drawText(valueText, cx, cy + radius + 21, 11, valueColor, TEXT_ALIGN_CENTER, 1);
}
