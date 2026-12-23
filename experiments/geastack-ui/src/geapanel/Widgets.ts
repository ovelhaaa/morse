/**
 * GeaPanel — Reusable Studio Widget Drawing Primitives (M3.0)
 *
 * Re-exports core GeaPanel widgets and keeps `drawPanelCard` / `drawTactileButton`
 * compatibility helpers for clean composition.
 */

import {
  RenderCommandBuffer,
  TEXT_ALIGN_CENTER,
} from './RenderCommandBuffer';

export { KNOB_START_ANGLE, KNOB_SWEEP_ANGLE, drawHardwareKnob } from './RotaryKnob';
export { drawHardwareButton, drawMutedButton } from './ToggleButton';
export { drawSegmentedTrack, drawSegmentedItem } from './SegmentedControl';
export { drawNumericDisplay } from './NumericDisplay';
export { drawSegmentedMeter } from './LevelMeter';
export { drawEnvelopePlot } from './EnvelopePlot';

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
