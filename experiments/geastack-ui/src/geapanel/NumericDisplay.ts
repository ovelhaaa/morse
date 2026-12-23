/**
 * GeaPanel — Recessed Digital Numeric / Value Display (M3.0)
 *
 * Deep graphite OLED-style readout bay for BPM, Division, Steps, and Stereo
 * Offset with clear editable vs host-locked framing.
 */

import {
  RenderCommandBuffer,
  TEXT_ALIGN_CENTER,
} from './RenderCommandBuffer';
import {
  RADIUS_CONTROL,
  TOKEN_DARK_BORDER,
  TOKEN_DARK_PANEL,
  TOKEN_GREEN,
  TOKEN_ORANGE,
  TOKEN_TEXT_LIGHT,
  TOKEN_TEXT_SECONDARY,
} from './ThemeTokens';

export function drawNumericDisplay(
  cmd: RenderCommandBuffer,
  x: number,
  y: number,
  w: number,
  h: number,
  valueText: string,
  subLabel: string,
  valueColor: number = TOKEN_TEXT_LIGHT,
  highlighted: boolean = false,
  locked: boolean = false,
  valueFontSize: number = 17
): void {
  const borderCol = locked
    ? TOKEN_GREEN
    : highlighted
    ? TOKEN_ORANGE
    : TOKEN_DARK_BORDER;

  cmd.fillRoundedRect(x, y, w, h, RADIUS_CONTROL, TOKEN_DARK_PANEL);
  cmd.strokeRoundedRect(x, y, w, h, RADIUS_CONTROL, highlighted || locked ? 1.3 : 1.0, borderCol);

  const hasSub = subLabel.length > 0;
  const valY = hasSub ? y + h * 0.52 + valueFontSize * 0.14 : y + h * 0.5 + valueFontSize * 0.34;
  cmd.drawText(valueText, x + w * 0.5, valY, valueFontSize, valueColor, TEXT_ALIGN_CENTER, 1);

  if (hasSub) {
    cmd.drawText(
      subLabel,
      x + w * 0.5,
      y + h - 5,
      7.5,
      TOKEN_TEXT_SECONDARY,
      TEXT_ALIGN_CENTER,
      1
    );
  }
}
