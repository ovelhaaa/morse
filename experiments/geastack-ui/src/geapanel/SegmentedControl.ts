/**
 * GeaPanel — Segmented Control Component (M3.0)
 *
 * Recessed aluminum or graphite track housing crisp mutually-exclusive hardware
 * segments (Bank A/B, Chain modes, Page 1-16/17-32, Stereo L/R, Shape).
 */

import {
  RenderCommandBuffer,
  TEXT_ALIGN_CENTER,
} from './RenderCommandBuffer';
import {
  RADIUS_CONTROL,
  TOKEN_BORDER_LIGHT,
  TOKEN_DARK_BORDER,
  TOKEN_DARK_PANEL,
  TOKEN_GRAPHITE_PANEL,
  TOKEN_ORANGE,
  TOKEN_SURFACE_HOVER,
  TOKEN_SURFACE_SECONDARY,
  TOKEN_TEXT_DARK,
  TOKEN_TEXT_DARK_MUTED,
  TOKEN_TEXT_LIGHT,
  TOKEN_TEXT_SECONDARY,
} from './ThemeTokens';

export function drawSegmentedTrack(
  cmd: RenderCommandBuffer,
  x: number,
  y: number,
  w: number,
  h: number,
  darkVariant: boolean = false,
  radius: number = RADIUS_CONTROL
): void {
  cmd.fillRoundedRect(
    x,
    y,
    w,
    h,
    radius,
    darkVariant ? TOKEN_DARK_PANEL : TOKEN_SURFACE_SECONDARY
  );
  cmd.strokeRoundedRect(
    x,
    y,
    w,
    h,
    radius,
    1.0,
    darkVariant ? TOKEN_DARK_BORDER : TOKEN_BORDER_LIGHT
  );
}

export function drawSegmentedItem(
  cmd: RenderCommandBuffer,
  x: number,
  y: number,
  w: number,
  h: number,
  label: string,
  selected: boolean,
  hovered: boolean,
  disabled: boolean = false,
  activeColor: number = TOKEN_ORANGE,
  fontSize: number = 9.5,
  darkVariant: boolean = false
): void {
  const pad = 2;
  const rx = x + pad;
  const ry = y + pad;
  const rw = w - pad * 2;
  const rh = h - pad * 2;

  if (selected) {
    cmd.fillRoundedRect(rx, ry, rw, rh, 3, activeColor);
    cmd.drawText(
      label,
      x + w * 0.5,
      y + h * 0.5 + fontSize * 0.34,
      fontSize,
      TOKEN_TEXT_LIGHT,
      TEXT_ALIGN_CENTER,
      1
    );
    return;
  }

  if (hovered && !disabled) {
    cmd.fillRoundedRect(
      rx,
      ry,
      rw,
      rh,
      3,
      darkVariant ? TOKEN_GRAPHITE_PANEL : TOKEN_SURFACE_HOVER
    );
  }

  const txtCol = disabled
    ? TOKEN_BORDER_LIGHT
    : darkVariant
    ? hovered
      ? TOKEN_TEXT_LIGHT
      : TOKEN_TEXT_SECONDARY
    : hovered
    ? TOKEN_TEXT_DARK
    : TOKEN_TEXT_DARK_MUTED;

  cmd.drawText(
    label,
    x + w * 0.5,
    y + h * 0.5 + fontSize * 0.34,
    fontSize,
    txtCol,
    TEXT_ALIGN_CENTER,
    1
  );
}
