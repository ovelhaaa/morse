/**
 * GeaPanel — Geometry & Dirty-Region Tracking Primitives
 *
 * Portable, allocation-free, GeaStack-compilable 2D geometry helpers shared
 * across MORSE (VSTGUI / Canvas 2D / Offscreen) and future GeaPanel plugins.
 */

export interface Rect {
  x: number;
  y: number;
  w: number;
  h: number;
}

export function clamp01(v: number): number {
  if (v < 0) return 0;
  if (v > 1) return 1;
  return v;
}

export function clampRange(v: number, lo: number, hi: number): number {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

export function pointInRect(
  px: number,
  py: number,
  x: number,
  y: number,
  w: number,
  h: number
): boolean {
  return px >= x && px <= x + w && py >= y && py <= y + h;
}

export function pointInCircle(
  px: number,
  py: number,
  cx: number,
  cy: number,
  r: number
): boolean {
  const dx = px - cx;
  const dy = py - cy;
  return dx * dx + dy * dy <= r * r;
}

/**
 * Tracks a conservative bounding dirty rectangle (or full-frame invalidation)
 * in logical editor coordinates so native backends (VSTGUI CView::invalidRect)
 * only repaint modified panels instead of the entire window.
 */
export class DirtyRegionTracker {
  public hasDirty: number = 1;
  public isFull: number = 1;
  public x0: number = 0;
  public y0: number = 0;
  public x1: number = 1080;
  public y1: number = 620;

  public markFull(width: number, height: number): void {
    this.hasDirty = 1;
    this.isFull = 1;
    this.x0 = 0;
    this.y0 = 0;
    this.x1 = width;
    this.y1 = height;
  }

  public markRect(x: number, y: number, w: number, h: number): void {
    if (w <= 0 || h <= 0) return;
    if (this.hasDirty === 0) {
      this.hasDirty = 1;
      this.isFull = 0;
      this.x0 = x;
      this.y0 = y;
      this.x1 = x + w;
      this.y1 = y + h;
      return;
    }
    if (this.isFull !== 0) return;
    const rx1 = x + w;
    const ry1 = y + h;
    if (x < this.x0) this.x0 = x;
    if (y < this.y0) this.y0 = y;
    if (rx1 > this.x1) this.x1 = rx1;
    if (ry1 > this.y1) this.y1 = ry1;
  }

  public clear(): void {
    this.hasDirty = 0;
    this.isFull = 0;
    this.x0 = 0;
    this.y0 = 0;
    this.x1 = 0;
    this.y1 = 0;
  }

  public getWidth(): number {
    return this.hasDirty !== 0 ? this.x1 - this.x0 : 0;
  }

  public getHeight(): number {
    return this.hasDirty !== 0 ? this.y1 - this.y0 : 0;
  }
}
