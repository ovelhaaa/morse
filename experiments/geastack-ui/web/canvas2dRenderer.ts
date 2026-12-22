/**
 * Web Backend (Canvas 2D) interpreting the canonical MORSE RenderCommandBuffer.
 * Uses the exact same state, layout, interaction, and command generator compiled to C++20.
 */

import {
  CMD_CLEAR,
  CMD_DRAW_ARC,
  CMD_DRAW_LINE,
  CMD_DRAW_PROGRESS_BAR,
  CMD_DRAW_TEXT,
  CMD_FILL_CIRCLE,
  CMD_FILL_RECT,
  CMD_FILL_ROUNDED_RECT,
  CMD_STROKE_CIRCLE,
  CMD_STROKE_RECT,
  CMD_STROKE_ROUNDED_RECT,
  RenderCommandBuffer,
  TEXT_ALIGN_CENTER,
  TEXT_ALIGN_RIGHT,
} from '../src/rendering/RenderCommandBuffer';

export interface Canvas2DLike {
  save(): void;
  restore(): void;
  scale(x: number, y: number): void;
  beginPath(): void;
  closePath(): void;
  rect(x: number, y: number, w: number, h: number): void;
  clip(): void;
  fillRect(x: number, y: number, w: number, h: number): void;
  strokeRect(x: number, y: number, w: number, h: number): void;
  moveTo(x: number, y: number): void;
  lineTo(x: number, y: number): void;
  quadraticCurveTo(cpx: number, cpy: number, x: number, y: number): void;
  arc(x: number, y: number, r: number, startAngle: number, endAngle: number): void;
  fill(): void;
  stroke(): void;
  fillText(text: string, x: number, y: number): void;
  fillStyle: string;
  strokeStyle: string;
  lineWidth: number;
  lineCap: string;
  font: string;
  textAlign: string;
  textBaseline: string;
}

export function unpackRgbaCss(packed: number): string {
  const u = packed >>> 0;
  const r = (u >>> 24) & 255;
  const g = (u >>> 16) & 255;
  const b = (u >>> 8) & 255;
  const a = (u & 255) / 255;
  return `rgba(${r},${g},${b},${a.toFixed(3)})`;
}

function traceRoundedRect(
  ctx: Canvas2DLike,
  x: number,
  y: number,
  w: number,
  h: number,
  r: number
): void {
  const rad = Math.min(r, w * 0.5, h * 0.5);
  ctx.beginPath();
  ctx.moveTo(x + rad, y);
  ctx.lineTo(x + w - rad, y);
  ctx.quadraticCurveTo(x + w, y, x + w, y + rad);
  ctx.lineTo(x + w, y + h - rad);
  ctx.quadraticCurveTo(x + w, y + h, x + w - rad, y + h);
  ctx.lineTo(x + rad, y + h);
  ctx.quadraticCurveTo(x, y + h, x, y + h - rad);
  ctx.lineTo(x, y + rad);
  ctx.quadraticCurveTo(x, y, x + rad, y);
  ctx.closePath();
}

export function renderCommandBufferToCanvas2D(
  ctx: Canvas2DLike,
  buf: RenderCommandBuffer,
  scale = 1
): void {
  ctx.save();
  if (scale !== 1) {
    ctx.scale(scale, scale);
  }
  const count = buf.count;
  for (let i = 0; i < count; i++) {
    const op = buf.opcodes[i];
    const color = unpackRgbaCss(buf.color[i]);
    const x = buf.x[i];
    const y = buf.y[i];
    const w = buf.w[i];
    const h = buf.h[i];
    const p0 = buf.p0[i];
    const p1 = buf.p1[i];

    if (op === CMD_CLEAR || op === CMD_FILL_RECT) {
      ctx.fillStyle = color;
      ctx.fillRect(x, y, w, h);
    } else if (op === CMD_STROKE_RECT) {
      ctx.strokeStyle = color;
      ctx.lineWidth = p0;
      ctx.strokeRect(x, y, w, h);
    } else if (op === CMD_FILL_ROUNDED_RECT) {
      ctx.fillStyle = color;
      traceRoundedRect(ctx, x, y, w, h, p0);
      ctx.fill();
    } else if (op === CMD_STROKE_ROUNDED_RECT) {
      ctx.strokeStyle = color;
      ctx.lineWidth = p1;
      traceRoundedRect(ctx, x, y, w, h, p0);
      ctx.stroke();
    } else if (op === CMD_DRAW_LINE) {
      ctx.strokeStyle = color;
      ctx.lineWidth = p0;
      ctx.lineCap = 'round';
      ctx.beginPath();
      ctx.moveTo(x, y);
      ctx.lineTo(w, h);
      ctx.stroke();
    } else if (op === CMD_FILL_CIRCLE) {
      ctx.fillStyle = color;
      ctx.beginPath();
      ctx.arc(x, y, w, 0, Math.PI * 2);
      ctx.fill();
    } else if (op === CMD_STROKE_CIRCLE) {
      ctx.strokeStyle = color;
      ctx.lineWidth = p1;
      ctx.beginPath();
      ctx.arc(x, y, w, 0, Math.PI * 2);
      ctx.stroke();
    } else if (op === CMD_DRAW_ARC) {
      ctx.strokeStyle = color;
      ctx.lineWidth = h;
      ctx.lineCap = 'round';
      ctx.beginPath();
      ctx.arc(x, y, w, p0, p1);
      ctx.stroke();
    } else if (op === CMD_DRAW_PROGRESS_BAR) {
      ctx.fillStyle = color;
      traceRoundedRect(ctx, x, y, w, h, p1);
      ctx.fill();
      const fillW = w * p0;
      if (fillW > 0.5) {
        ctx.fillStyle = unpackRgbaCss(buf.color2[i]);
        traceRoundedRect(ctx, x, y, fillW, h, p1);
        ctx.fill();
      }
    } else if (op === CMD_DRAW_TEXT) {
      const start = buf.textOffset[i];
      const len = buf.textLength[i];
      let text = '';
      for (let c = 0; c < len; c++) {
        text += String.fromCharCode(buf.textArena[start + c]);
      }
      ctx.fillStyle = color;
      ctx.font = `${p1 ? '700' : '500'} ${w}px ui-monospace, SFMono-Regular, Menlo, monospace`;
      ctx.textAlign = p0 === TEXT_ALIGN_CENTER ? 'center' : p0 === TEXT_ALIGN_RIGHT ? 'right' : 'left';
      ctx.textBaseline = 'top';
      ctx.fillText(text, x, y);
    }
  }
  ctx.restore();
}
