/**
 * GeaPanel — Pointer & Gesture Modifier Constants (M3.0)
 *
 * Shared cross-platform pointer modifier flags and continuous drag scaling
 * helpers (decoupled from DOM/VSTGUI/X11/Win32).
 */

export const POINTER_MOD_NONE = 0;
export const POINTER_MOD_SHIFT = 1;
export const POINTER_MOD_ALT = 2;
export const POINTER_MOD_DOUBLE_CLICK = 4;
export const POINTER_MOD_RIGHT_OR_CTRL = 8;

export function hasModifier(modifiers: number, flag: number): boolean {
  return (modifiers & flag) !== 0;
}

export function computeDragDeltaNorm(
  dyPixels: number,
  baseSensitivityPx: number,
  isFine: boolean
): number {
  const sens = isFine ? baseSensitivityPx * 4.0 : baseSensitivityPx;
  return sens > 0 ? dyPixels / sens : 0.0;
}
