/**
 * GeaPanel — Tactile Hardware Button & Toggle Component (M3.0)
 *
 * Reusable hardware push-button with recessed/lit states, optional LED
 * indicator dot, and clean typography on both light aluminum and dark bays.
 */

import {
  RenderCommandBuffer,
  TEXT_ALIGN_CENTER,
} from './RenderCommandBuffer';
import {
  RADIUS_CONTROL,
  TOKEN_BORDER_LIGHT,
  TOKEN_DARK_BORDER,
  TOKEN_GRAPHITE_HOVER,
  TOKEN_GRAPHITE_PANEL,
  TOKEN_ORANGE,
  TOKEN_ORANGE_PRESSED,
  TOKEN_SURFACE_HOVER,
  TOKEN_SURFACE_LIGHT,
  TOKEN_SURFACE_SECONDARY,
  TOKEN_TEXT_DARK,
  TOKEN_TEXT_DARK_MUTED,
  TOKEN_TEXT_LIGHT,
} from './ThemeTokens';

export function drawHardwareButton(
  cmd: RenderCommandBuffer,
  x: number,
  y: number,
  w: number,
  h: number,
  label: string,
  active: boolean,
  hovered: boolean,
  pressed: boolean,
  accentColor: number = TOKEN_ORANGE,
  fontSize: number = 10,
  radius: number = RADIUS_CONTROL,
  darkVariant: boolean = false,
  ledColor: number = 0
): void {
  let fill = darkVariant ? TOKEN_GRAPHITE_PANEL : TOKEN_SURFACE_LIGHT;
  let border = darkVariant ? TOKEN_DARK_BORDER : TOKEN_BORDER_LIGHT;
  let textCol = darkVariant ? TOKEN_TEXT_LIGHT : TOKEN_TEXT_DARK;

  if (active) {
    fill = pressed ? TOKEN_ORANGE_PRESSED : accentColor;
    border = accentColor;
    textCol = TOKEN_TEXT_LIGHT;
  } else if (pressed) {
    fill = darkVariant ? TOKEN_DARK_BORDER : TOKEN_SURFACE_SECONDARY;
    border = accentColor;
  } else if (hovered) {
    fill = darkVariant ? TOKEN_GRAPHITE_HOVER : TOKEN_SURFACE_HOVER;
    border = accentColor;
  }

  cmd.fillRoundedRect(x, y, w, h, radius, fill);
  cmd.strokeRoundedRect(x, y, w, h, radius, 1.0, border);

  const hasLed = ledColor !== 0;
  if (hasLed) {
    cmd.fillCircle(x + 9, y + h * 0.5, 2.8, ledColor);
  }

  const textX = hasLed ? x + w * 0.5 + 4 : x + w * 0.5;
  cmd.drawText(
    label,
    textX,
    y + h * 0.5 + fontSize * 0.34,
    fontSize,
    textCol,
    TEXT_ALIGN_CENTER,
    1
  );
}

export function drawMutedButton(
  cmd: RenderCommandBuffer,
  x: number,
  y: number,
  w: number,
  h: number,
  label: string,
  hovered: boolean,
  fontSize: number = 10,
  radius: number = RADIUS_CONTROL
): void {
  cmd.fillRoundedRect(x, y, w, h, radius, hovered ? TOKEN_SURFACE_HOVER : TOKEN_SURFACE_SECONDARY);
  cmd.strokeRoundedRect(x, y, w, h, radius, 1.0, hovered ? TOKEN_ORANGE : TOKEN_BORDER_LIGHT);
  cmd.drawText(
    label,
    x + w * 0.5,
    y + h * 0.5 + fontSize * 0.34,
    fontSize,
    hovered ? TOKEN_TEXT_DARK : TOKEN_TEXT_DARK_MUTED,
    TEXT_ALIGN_CENTER,
    1
  );
}
