/**
 * GeaPanel — HTML5 Canvas 2D Vector Backend (M3.0)
 *
 * Executes the exact same `RenderCommandBuffer` (opcodes 1..13, ASCII text
 * arena, and 2D polyline/polygon vertex arena) rendered natively by VSTGUI
 * (`MorseVstguiRenderer.cpp`) and the C++20 offscreen rasterizer.
 */

import {
  CMD_CLEAR,
  CMD_DRAW_ARC,
  CMD_DRAW_LINE,
  CMD_DRAW_PROGRESS_BAR,
  CMD_DRAW_TEXT,
  CMD_FILL_CIRCLE,
  CMD_FILL_POLYGON,
  CMD_FILL_RECT,
  CMD_FILL_ROUNDED_RECT,
  CMD_STROKE_CIRCLE,
  CMD_STROKE_POLYLINE,
  CMD_STROKE_RECT,
  CMD_STROKE_ROUNDED_RECT,
  RenderCommandBuffer,
  TEXT_ALIGN_CENTER,
  TEXT_ALIGN_RIGHT,
} from '../geapanel/RenderCommandBuffer';

function unpackRgbaCss(rgba: number): string {
  const r = (rgba >>> 24) & 0xff;
  const g = (rgba >>> 16) & 0xff;
  const b = (rgba >>> 8) & 0xff;
  const a = (rgba & 0xff) / 255;
  if (a >= 0.999) {
    return `rgb(${r},${g},${b})`;
  }
  return `rgba(${r},${g},${b},${a.toFixed(4)})`;
}

function traceRoundedRect(
  ctx: CanvasRenderingContext2D,
  x: number,
  y: number,
  w: number,
  h: number,
  radius: number
): void {
  const r = Math.max(0, Math.min(radius, w * 0.5, h * 0.5));
  ctx.beginPath();
  if (r <= 0.01) {
    ctx.rect(x, y, w, h);
    return;
  }
  ctx.moveTo(x + r, y);
  ctx.lineTo(x + w - r, y);
  ctx.arcTo(x + w, y, x + w, y + r, r);
  ctx.lineTo(x + w, y + h - r);
  ctx.arcTo(x + w, y + h, x + w - r, y + h, r);
  ctx.lineTo(x + r, y + h);
  ctx.arcTo(x, y + h, x, y + h - r, r);
  ctx.lineTo(x, y + r);
  ctx.arcTo(x, y, x + r, y, r);
  ctx.closePath();
}

export function renderCommandBufferToCanvas2D(
  ctx: CanvasRenderingContext2D,
  buf: RenderCommandBuffer,
  scale: number = 1.0
): void {
  ctx.save();
  ctx.scale(scale, scale);
  ctx.lineCap = 'round';
  ctx.lineJoin = 'round';
  ctx.textBaseline = 'alphabetic';

  const n = buf.count;
  for (let i = 0; i < n; i++) {
    const op = buf.opcodes[i];
    const x = buf.x[i];
    const y = buf.y[i];
    const w = buf.w[i];
    const h = buf.h[i];
    const p0 = buf.p0[i];
    const p1 = buf.p1[i];
    const color = buf.color[i];

    switch (op) {
      case CMD_CLEAR: {
        ctx.fillStyle = unpackRgbaCss(color);
        ctx.fillRect(0, 0, w, h);
        break;
      }
      case CMD_FILL_RECT: {
        ctx.fillStyle = unpackRgbaCss(color);
        ctx.fillRect(x, y, w, h);
        break;
      }
      case CMD_STROKE_RECT: {
        ctx.strokeStyle = unpackRgbaCss(color);
        ctx.lineWidth = Math.max(0.5, p0);
        ctx.strokeRect(x, y, w, h);
        break;
      }
      case CMD_FILL_ROUNDED_RECT: {
        traceRoundedRect(ctx, x, y, w, h, p0);
        ctx.fillStyle = unpackRgbaCss(color);
        ctx.fill();
        break;
      }
      case CMD_STROKE_ROUNDED_RECT: {
        traceRoundedRect(ctx, x, y, w, h, p0);
        ctx.strokeStyle = unpackRgbaCss(color);
        ctx.lineWidth = Math.max(0.5, p1);
        ctx.stroke();
        break;
      }
      case CMD_FILL_CIRCLE: {
        ctx.beginPath();
        ctx.arc(x, y, p0, 0, Math.PI * 2);
        ctx.fillStyle = unpackRgbaCss(color);
        ctx.fill();
        break;
      }
      case CMD_STROKE_CIRCLE: {
        ctx.beginPath();
        ctx.arc(x, y, p0, 0, Math.PI * 2);
        ctx.strokeStyle = unpackRgbaCss(color);
        ctx.lineWidth = Math.max(0.5, p1);
        ctx.stroke();
        break;
      }
      case CMD_DRAW_ARC: {
        ctx.beginPath();
        ctx.arc(x, y, w, p0, p1, false);
        ctx.strokeStyle = unpackRgbaCss(color);
        ctx.lineWidth = Math.max(0.5, h);
        ctx.stroke();
        break;
      }
      case CMD_DRAW_LINE: {
        ctx.beginPath();
        ctx.moveTo(x, y);
        ctx.lineTo(w, h);
        ctx.strokeStyle = unpackRgbaCss(color);
        ctx.lineWidth = Math.max(0.5, p0);
        ctx.stroke();
        break;
      }
      case CMD_DRAW_PROGRESS_BAR: {
        traceRoundedRect(ctx, x, y, w, h, p1);
        ctx.fillStyle = unpackRgbaCss(color);
        ctx.fill();
        const frac = Math.max(0, Math.min(1, p0));
        if (frac > 0.002) {
          const fw = w * frac;
          traceRoundedRect(ctx, x, y, fw, h, Math.min(p1, fw * 0.5));
          ctx.fillStyle = unpackRgbaCss(buf.color2[i]);
          ctx.fill();
        }
        break;
      }
      case CMD_DRAW_TEXT: {
        const off = buf.textOffset[i];
        const len = buf.textLength[i];
        if (len <= 0 || off < 0 || off + len > buf.textArenaUsed) break;
        let text = '';
        for (let k = 0; k < len; k++) {
          text += String.fromCharCode(buf.textArena[off + k]);
        }
        const fontSize = Math.max(7, w);
        const bold = p1 >= 0.5 ? '700 ' : '500 ';
        ctx.font = `${bold}${fontSize}px Inter, "Segoe UI", system-ui, -apple-system, sans-serif`;
        ctx.fillStyle = unpackRgbaCss(color);
        if (p0 === TEXT_ALIGN_CENTER) {
          ctx.textAlign = 'center';
        } else if (p0 === TEXT_ALIGN_RIGHT) {
          ctx.textAlign = 'right';
        } else {
          ctx.textAlign = 'left';
        }
        ctx.fillText(text, x, y);
        break;
      }
      case CMD_STROKE_POLYLINE: {
        const start = Math.round(x);
        const count = Math.round(y);
        if (count < 2 || start < 0 || start + count > buf.polyUsed) break;
        ctx.beginPath();
        ctx.moveTo(buf.polyX[start], buf.polyY[start]);
        for (let k = 1; k < count; k++) {
          ctx.lineTo(buf.polyX[start + k], buf.polyY[start + k]);
        }
        ctx.strokeStyle = unpackRgbaCss(color);
        ctx.lineWidth = Math.max(0.5, w);
        ctx.stroke();
        break;
      }
      case CMD_FILL_POLYGON: {
        const start = Math.round(x);
        const count = Math.round(y);
        if (count < 3 || start < 0 || start + count > buf.polyUsed) break;
        ctx.beginPath();
        ctx.moveTo(buf.polyX[start], buf.polyY[start]);
        for (let k = 1; k < count; k++) {
          ctx.lineTo(buf.polyX[start + k], buf.polyY[start + k]);
        }
        ctx.closePath();
        ctx.fillStyle = unpackRgbaCss(color);
        ctx.fill();
        break;
      }
      default:
        break;
    }
  }

  ctx.restore();
}
