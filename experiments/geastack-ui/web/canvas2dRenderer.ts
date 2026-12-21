/**
 * Web Backend (Canvas 2D) interpreting the canonical MORSE RenderCommandBuffer.
 * Uses the exact same state, layout, interaction, and command generator compiled to C++20.
 */

import {
  CMD_DRAW_ARC,
  CMD_DRAW_LINE,
  CMD_DRAW_TEXT,
  CMD_FILL_CIRCLE,
  CMD_FILL_RECT,
  CMD_FILL_RRECT,
  CMD_POP_CLIP,
  CMD_PUSH_CLIP,
  CMD_STRIDE,
  CMD_STROKE_RECT,
  CMD_STROKE_RRECT,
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
    const color = unpackRgbaCss(buf.colors[i]);
    const base = i * CMD_STRIDE;
    const p0 = buf.params[base];
    const p1 = buf.params[base + 1];
    const p2 = buf.params[base + 2];
    const p3 = buf.params[base + 3];
    const p4 = buf.params[base + 4];
    const p5 = buf.params[base + 5];
    const p6 = buf.params[base + 6];

    if (op === CMD_FILL_RECT) {
      ctx.fillStyle = color;
      ctx.fillRect(p0, p1, p2, p3);
    } else if (op === CMD_STROKE_RECT) {
      ctx.strokeStyle = color;
      ctx.lineWidth = p4;
      ctx.strokeRect(p0, p1, p2, p3);
    } else if (op === CMD_FILL_RRECT) {
      ctx.fillStyle = color;
      traceRoundedRect(ctx, p0, p1, p2, p3, p4);
      ctx.fill();
    } else if (op === CMD_STROKE_RRECT) {
      ctx.strokeStyle = color;
      ctx.lineWidth = p5;
      traceRoundedRect(ctx, p0, p1, p2, p3, p4);
      ctx.stroke();
    } else if (op === CMD_DRAW_LINE) {
      ctx.strokeStyle = color;
      ctx.lineWidth = p4;
      ctx.lineCap = 'round';
      ctx.beginPath();
      ctx.moveTo(p0, p1);
      ctx.lineTo(p2, p3);
      ctx.stroke();
    } else if (op === CMD_FILL_CIRCLE) {
      ctx.fillStyle = color;
      ctx.beginPath();
      ctx.arc(p0, p1, p2, 0, Math.PI * 2);
      ctx.fill();
    } else if (op === CMD_DRAW_ARC) {
      ctx.strokeStyle = color;
      ctx.lineWidth = p5;
      ctx.lineCap = 'round';
      ctx.beginPath();
      ctx.arc(p0, p1, p2, p3, p4);
      ctx.stroke();
    } else if (op === CMD_DRAW_TEXT) {
      const start = p5 | 0;
      const len = p6 | 0;
      let text = '';
      for (let c = 0; c < len; c++) {
        text += String.fromCharCode(buf.textArena[start + c]);
      }
      ctx.fillStyle = color;
      ctx.font = `${p4 ? '700' : '500'} ${p2}px ui-monospace, SFMono-Regular, Menlo, monospace`;
      ctx.textAlign = p3 === TEXT_ALIGN_CENTER ? 'center' : p3 === TEXT_ALIGN_RIGHT ? 'right' : 'left';
      ctx.textBaseline = 'top';
      ctx.fillText(text, p0, p1);
    } else if (op === CMD_PUSH_CLIP) {
      ctx.save();
      ctx.beginPath();
      ctx.rect(p0, p1, p2, p3);
      ctx.clip();
    } else if (op === CMD_POP_CLIP) {
      ctx.restore();
    }
  }
  ctx.restore();
}
