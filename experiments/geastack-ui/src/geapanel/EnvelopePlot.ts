/**
 * GeaPanel — Rhythm Envelope Visualization Plot (M3.1)
 *
 * Reusable dark-bay time-domain envelope plot built on RenderCommandBuffer
 * polylines (`CMD_FILL_POLYGON` + `CMD_STROKE_POLYLINE`), emitting the entire
 * 512-sample peak-preserving curve + translucent fill in just 2 render commands.
 */

import {
  RenderCommandBuffer,
  TEXT_ALIGN_LEFT,
  TEXT_ALIGN_RIGHT,
} from './RenderCommandBuffer';
import {
  RADIUS_CONTROL,
  TOKEN_AMBER,
  TOKEN_AMBER_TINT,
  TOKEN_DARK_BEAT_GRID,
  TOKEN_DARK_BORDER,
  TOKEN_DARK_GRID,
  TOKEN_DARK_PANEL,
  TOKEN_ORANGE,
  TOKEN_ORANGE_LIT,
  TOKEN_ORANGE_TINT,
  TOKEN_TEXT_LIGHT,
  TOKEN_TEXT_SECONDARY,
} from './ThemeTokens';

export function drawEnvelopePlot(
  cmd: RenderCommandBuffer,
  x: number,
  y: number,
  w: number,
  h: number,
  curvePrimary: Float64Array,
  curveSecondary: Float64Array,
  curvePointCount: number,
  showSecondary: boolean,
  stepGridFractions: Float64Array,
  stepCount: number,
  playheadFraction: number,
  isPlaying: boolean,
  title: string,
  rightBadge: string,
  bypassed: boolean,
  selectedStepStart: number = -1,
  selectedStepEnd: number = -1
): void {
  // Recessed dark scope screen
  cmd.fillRoundedRect(x, y, w, h, RADIUS_CONTROL, TOKEN_DARK_PANEL);
  cmd.strokeRoundedRect(x, y, w, h, RADIUS_CONTROL, 1.0, TOKEN_DARK_BORDER);

  const padX = 10;
  const plotX = x + padX;
  const plotW = w - padX * 2;
  const plotTop = y + 20;
  const plotBottom = y + h - 8;
  const plotH = plotBottom - plotTop;

  // Optional selected step range highlight (from Envelope click or Multi-Select)
  if (selectedStepStart >= 0 && selectedStepStart < stepCount) {
    const endIdx = selectedStepEnd >= selectedStepStart && selectedStepEnd < stepCount
      ? selectedStepEnd
      : selectedStepStart;
    const f0 = stepGridFractions[selectedStepStart];
    const f1 = stepGridFractions[endIdx + 1];
    const sx0 = plotX + f0 * plotW;
    const sx1 = plotX + f1 * plotW;
    if (sx1 > sx0 + 1.0) {
      cmd.fillRect(sx0, plotTop, sx1 - sx0, plotH, 0xf2ad421e);
      cmd.drawLine(sx0, plotTop, sx0, plotBottom, 1.0, 0xf2ad4277);
      cmd.drawLine(sx1, plotTop, sx1, plotBottom, 1.0, 0xf2ad4277);
    }
  }

  cmd.drawText(title, x + 10, y + 13.5, 9.0, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_LEFT, 1);
  if (rightBadge.length > 0) {
    cmd.drawText(rightBadge, x + w - 10, y + 13.5, 9.0, TOKEN_TEXT_SECONDARY, TEXT_ALIGN_RIGHT, 1);
  }

  // Horizontal amplitude guide lines (100%, 50%, 0%)
  const midY = plotTop + plotH * 0.5;
  cmd.drawLine(plotX, plotTop, plotX + plotW, plotTop, 0.75, TOKEN_DARK_GRID);
  cmd.drawLine(plotX, midY, plotX + plotW, midY, 0.75, TOKEN_DARK_GRID);
  cmd.drawLine(plotX, plotBottom, plotX + plotW, plotBottom, 1.0, TOKEN_DARK_BORDER);

  // Vertical swing-warped step grid lines (emphasize 4-step beat bars)
  for (let i = 1; i < stepCount; i++) {
    const frac = stepGridFractions[i];
    const gx = plotX + frac * plotW;
    const isBeat = (i % 4) === 0;
    cmd.drawLine(
      gx,
      plotTop,
      gx,
      plotBottom,
      isBeat ? 1.15 : 0.7,
      isBeat ? TOKEN_DARK_BEAT_GRID : TOKEN_DARK_GRID
    );
  }

  // Secondary curve (Right channel in Independent / Offset / Inverse stereo modes)
  if (showSecondary && curvePointCount >= 2) {
    const startSec = cmd.beginPoly();
    const denom = curvePointCount - 1;
    for (let i = 0; i < curvePointCount; i++) {
      const px = plotX + (i / denom) * plotW;
      const v = curveSecondary[i];
      const clamped = v < 0 ? 0 : v > 1 ? 1 : v;
      const py = plotBottom - clamped * plotH;
      cmd.pushPolyPoint(px, py);
    }
    cmd.pushPolyPoint(plotX + plotW, plotBottom);
    cmd.pushPolyPoint(plotX, plotBottom);
    cmd.fillPolygonRange(startSec, curvePointCount + 2, TOKEN_AMBER_TINT);
    cmd.strokePolylineRange(
      startSec,
      curvePointCount,
      1.5,
      bypassed ? TOKEN_DARK_BEAT_GRID : TOKEN_AMBER
    );
  }

  // Primary curve (Left / Linked channel)
  if (curvePointCount >= 2) {
    const startPri = cmd.beginPoly();
    const denom = curvePointCount - 1;
    for (let i = 0; i < curvePointCount; i++) {
      const px = plotX + (i / denom) * plotW;
      const v = curvePrimary[i];
      const clamped = v < 0 ? 0 : v > 1 ? 1 : v;
      const py = plotBottom - clamped * plotH;
      cmd.pushPolyPoint(px, py);
    }
    cmd.pushPolyPoint(plotX + plotW, plotBottom);
    cmd.pushPolyPoint(plotX, plotBottom);
    cmd.fillPolygonRange(
      startPri,
      curvePointCount + 2,
      bypassed ? 0x5c5f6326 : TOKEN_ORANGE_TINT
    );
    cmd.strokePolylineRange(
      startPri,
      curvePointCount,
      2.2,
      bypassed ? TOKEN_TEXT_SECONDARY : TOKEN_ORANGE
    );
  }

  // Live playhead hairline + top beacon
  const phFrac = playheadFraction < 0 ? 0 : playheadFraction > 1 ? 1 : playheadFraction;
  const phX = plotX + phFrac * plotW;
  const phColor = isPlaying ? TOKEN_TEXT_LIGHT : TOKEN_ORANGE_LIT;
  cmd.drawLine(phX, plotTop - 2, phX, plotBottom, isPlaying ? 1.7 : 1.1, phColor);
  cmd.fillCircle(phX, plotTop - 2, isPlaying ? 2.8 : 2.1, isPlaying ? TOKEN_ORANGE_LIT : TOKEN_ORANGE);
}
