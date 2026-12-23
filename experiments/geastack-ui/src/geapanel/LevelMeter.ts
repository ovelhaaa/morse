/**
 * GeaPanel — Hardware Segmented Level Meter (M3.0)
 *
 * Crisp LED-segment stereo meter with dark recessed track and green -> amber ->
 * orange hardware energy ramp.
 */

import { RenderCommandBuffer } from './RenderCommandBuffer';
import {
  TOKEN_AMBER,
  TOKEN_DARK_BORDER,
  TOKEN_DARK_PANEL,
  TOKEN_GREEN,
  TOKEN_ORANGE,
} from './ThemeTokens';

export function drawSegmentedMeter(
  cmd: RenderCommandBuffer,
  x: number,
  y: number,
  w: number,
  h: number,
  level: number,
  segments: number = 16
): void {
  const v = level < 0 ? 0 : level > 1 ? 1 : level;
  cmd.fillRoundedRect(x, y, w, h, 2, TOKEN_DARK_PANEL);

  const innerPad = 1.5;
  const gap = 1.5;
  const availW = w - innerPad * 2;
  const segW = (availW - gap * (segments - 1)) / segments;
  const litCount = Math.round(v * segments);

  for (let i = 0; i < segments; i++) {
    const sx = x + innerPad + i * (segW + gap);
    const isLit = i < litCount;
    let col = TOKEN_DARK_BORDER;
    if (isLit) {
      const ratio = i / segments;
      if (ratio >= 0.82) col = TOKEN_ORANGE;
      else if (ratio >= 0.62) col = TOKEN_AMBER;
      else col = TOKEN_GREEN;
    }
    cmd.fillRect(sx, y + 1, segW, h - 2, col);
  }
}
