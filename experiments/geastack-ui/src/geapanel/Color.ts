/**
 * GeaPanel — Packed 0xRRGGBBAA Color Helpers
 *
 * All colors are 32-bit unsigned integers (0xRRGGBBAA) stored directly in
 * TypedArrays for zero-allocation cross-backend transport (VSTGUI, Canvas 2D,
 * Offscreen C++ rasterizer).
 */

export function rgbaHex(r: number, g: number, b: number, a: number = 255): number {
  const cr = r < 0 ? 0 : r > 255 ? 255 : r | 0;
  const cg = g < 0 ? 0 : g > 255 ? 255 : g | 0;
  const cb = b < 0 ? 0 : b > 255 ? 255 : b | 0;
  const ca = a < 0 ? 0 : a > 255 ? 255 : a | 0;
  return (((cr << 24) | (cg << 16) | (cb << 8) | ca) >>> 0);
}

export function withAlpha(color: number, alpha: number): number {
  const ca = alpha < 0 ? 0 : alpha > 255 ? 255 : alpha | 0;
  return (((color & 0xffffff00) | ca) >>> 0);
}
