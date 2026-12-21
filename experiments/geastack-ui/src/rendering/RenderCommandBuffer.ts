/**
 * Fixed-capacity, zero-allocation-per-frame 2D Render Command Buffer.
 * Shared identically by:
 *   - Web Canvas 2D backend (TypeScript)
 *   - Native C++20 software RGBA8888 / GPU rasterizer (compiled via GeaStack)
 *   - Future embedded display drivers (ESP32 / RP2350)
 *
 * Each command occupies a fixed stride of 8 Float64 slots in `params` + 1 Int32 opcode + 1 Float64 packed RGBA color.
 * Text strings are written into a fixed pre-allocated Int32Array char-code arena (`textArena`) so even text
 * drawing performs ZERO heap allocations during renderFrame().
 */

export const CMD_FILL_RECT = 1;
export const CMD_STROKE_RECT = 2;
export const CMD_FILL_RRECT = 3;
export const CMD_STROKE_RRECT = 4;
export const CMD_DRAW_LINE = 5;
export const CMD_FILL_CIRCLE = 6;
export const CMD_DRAW_ARC = 7;
export const CMD_DRAW_TEXT = 8;
export const CMD_PUSH_CLIP = 9;
export const CMD_POP_CLIP = 10;

export const MAX_COMMANDS = 1024;
export const CMD_STRIDE = 8;
export const MAX_TEXT_CHARS = 4096;

export const TEXT_ALIGN_LEFT = 0;
export const TEXT_ALIGN_CENTER = 1;
export const TEXT_ALIGN_RIGHT = 2;

export class RenderCommandBuffer {
  public count: number = 0;
  public textLen: number = 0;

  public opcodes: Int32Array = new Int32Array(MAX_COMMANDS);
  public colors: Float64Array = new Float64Array(MAX_COMMANDS);
  public params: Float64Array = new Float64Array(MAX_COMMANDS * CMD_STRIDE);
  public textArena: Int32Array = new Int32Array(MAX_TEXT_CHARS);

  public reset(): void {
    this.count = 0;
    this.textLen = 0;
  }

  private push(
    opcode: number,
    color: number,
    p0: number,
    p1: number,
    p2: number,
    p3: number,
    p4: number,
    p5: number,
    p6: number,
    p7: number
  ): void {
    const idx = this.count;
    if (idx >= MAX_COMMANDS) return;
    this.opcodes[idx] = opcode;
    this.colors[idx] = color;
    const base = idx * CMD_STRIDE;
    this.params[base] = p0;
    this.params[base + 1] = p1;
    this.params[base + 2] = p2;
    this.params[base + 3] = p3;
    this.params[base + 4] = p4;
    this.params[base + 5] = p5;
    this.params[base + 6] = p6;
    this.params[base + 7] = p7;
    this.count = idx + 1;
  }

  public fillRect(x: number, y: number, w: number, h: number, color: number): void {
    this.push(CMD_FILL_RECT, color, x, y, w, h, 0, 0, 0, 0);
  }

  public strokeRect(x: number, y: number, w: number, h: number, lineWidth: number, color: number): void {
    this.push(CMD_STROKE_RECT, color, x, y, w, h, lineWidth, 0, 0, 0);
  }

  public fillRoundedRect(x: number, y: number, w: number, h: number, radius: number, color: number): void {
    this.push(CMD_FILL_RRECT, color, x, y, w, h, radius, 0, 0, 0);
  }

  public strokeRoundedRect(
    x: number,
    y: number,
    w: number,
    h: number,
    radius: number,
    lineWidth: number,
    color: number
  ): void {
    this.push(CMD_STROKE_RRECT, color, x, y, w, h, radius, lineWidth, 0, 0);
  }

  public drawLine(
    x1: number,
    y1: number,
    x2: number,
    y2: number,
    lineWidth: number,
    color: number
  ): void {
    this.push(CMD_DRAW_LINE, color, x1, y1, x2, y2, lineWidth, 0, 0, 0);
  }

  public fillCircle(cx: number, cy: number, radius: number, color: number): void {
    this.push(CMD_FILL_CIRCLE, color, cx, cy, radius, 0, 0, 0, 0, 0);
  }

  public drawArc(
    cx: number,
    cy: number,
    radius: number,
    startAngle: number,
    endAngle: number,
    lineWidth: number,
    color: number
  ): void {
    this.push(CMD_DRAW_ARC, color, cx, cy, radius, startAngle, endAngle, lineWidth, 0, 0);
  }

  public pushClip(x: number, y: number, w: number, h: number): void {
    this.push(CMD_PUSH_CLIP, 0, x, y, w, h, 0, 0, 0, 0);
  }

  public popClip(): void {
    this.push(CMD_POP_CLIP, 0, 0, 0, 0, 0, 0, 0, 0, 0);
  }

  /**
   * Emits a text command by copying ASCII character codes into the pre-allocated textArena.
   */
  public drawText(
    x: number,
    y: number,
    sizePx: number,
    align: number,
    bold: number,
    color: number,
    text: string
  ): void {
    const start = this.textLen;
    const len = text.length;
    if (start + len > MAX_TEXT_CHARS) return;
    for (let i = 0; i < len; i++) {
      this.textArena[start + i] = text.charCodeAt(i);
    }
    this.textLen = start + len;
    this.push(CMD_DRAW_TEXT, color, x, y, sizePx, align, bold, start, len, 0);
  }

  /**
   * Zero-allocation integer formatter into textArena (avoids temporary string allocations on hot paths).
   */
  public drawIntWithSuffix(
    x: number,
    y: number,
    sizePx: number,
    align: number,
    bold: number,
    color: number,
    value: number,
    suffixCharCode: number
  ): void {
    const start = this.textLen;
    let n = Math.round(value);
    if (n < 0) {
      if (this.textLen < MAX_TEXT_CHARS) {
        this.textArena[this.textLen] = 45; // '-'
        this.textLen += 1;
      }
      n = -n;
    }
    const digitStart = this.textLen;
    if (n === 0) {
      if (this.textLen < MAX_TEXT_CHARS) {
        this.textArena[this.textLen] = 48; // '0'
        this.textLen += 1;
      }
    } else {
      while (n > 0 && this.textLen < MAX_TEXT_CHARS) {
        const d = n % 10;
        this.textArena[this.textLen] = 48 + d;
        this.textLen += 1;
        n = (n - d) / 10;
      }
      // Reverse digits in place
      let l = digitStart;
      let r = this.textLen - 1;
      while (l < r) {
        const tmp = this.textArena[l];
        this.textArena[l] = this.textArena[r];
        this.textArena[r] = tmp;
        l += 1;
        r -= 1;
      }
    }
    if (suffixCharCode > 0 && this.textLen < MAX_TEXT_CHARS) {
      this.textArena[this.textLen] = suffixCharCode;
      this.textLen += 1;
    }
    const len = this.textLen - start;
    this.push(CMD_DRAW_TEXT, color, x, y, sizePx, align, bold, start, len, 0);
  }
}
