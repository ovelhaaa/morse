/**
 * GeaPanel — Pointer, Capture & Gesture Helpers (M3.1)
 *
 * Shared cross-platform pointer modifier flags, coordinate validation guards,
 * keyboard key constants (for numeric direct edit), and continuous drag scaling
 * helpers (decoupled from DOM/VSTGUI/X11/Win32).
 */

export const POINTER_MOD_NONE = 0;
export const POINTER_MOD_SHIFT = 1;
export const POINTER_MOD_ALT = 2;
export const POINTER_MOD_DOUBLE_CLICK = 4;
export const POINTER_MOD_RIGHT_OR_CTRL = 8;

// Semantic key codes for GeaPanel inline numeric edit (UI-thread only)
export const KEY_NONE = 0;
export const KEY_ENTER = 13;
export const KEY_ESCAPE = 27;
export const KEY_BACKSPACE = 8;

// Guard against sentinel / out-of-range coordinates (never treat fake coords as drag)
export const MAX_VALID_POINTER_ABS = 8192.0;

export function hasModifier(modifiers: number, flag: number): boolean {
  return (modifiers & flag) !== 0;
}

export function isValidPointerCoord(x: number, y: number): boolean {
  if (!Number.isFinite(x) || !Number.isFinite(y)) return false;
  if (Math.abs(x) > MAX_VALID_POINTER_ABS || Math.abs(y) > MAX_VALID_POINTER_ABS) return false;
  // Explicitly reject legacy offscreen sentinel coordinates such as (-1000, -1000)
  if (x <= -999.0 && y <= -999.0) return false;
  return true;
}

export function computeDragDeltaNorm(
  dyPixels: number,
  baseSensitivityPx: number,
  isFine: boolean
): number {
  if (!Number.isFinite(dyPixels) || baseSensitivityPx <= 0.0) return 0.0;
  // Clamp single-event delta to prevent rogue OS spikes from teleporting gain
  const clampedDy = dyPixels < -400.0 ? -400.0 : dyPixels > 400.0 ? 400.0 : dyPixels;
  const sens = isFine ? baseSensitivityPx * 4.0 : baseSensitivityPx;
  return clampedDy / sens;
}

/**
 * Smooth precision-zone drag scaling around a nominal detent (e.g., 0.0 dB on Output).
 * Gently slows UI drag velocity to 0.4x inside `zoneHalfWidth` without creating
 * any jump, discontinuity, or change to DAW host parameter mapping.
 */
export function computeDetentDragDeltaNorm(
  currentNorm: number,
  dyPixels: number,
  baseSensitivityPx: number,
  isFine: boolean,
  detentNorm: number,
  zoneHalfWidth: number
): number {
  const raw = computeDragDeltaNorm(dyPixels, baseSensitivityPx, isFine);
  if (zoneHalfWidth <= 0.0) return raw;
  const dist = Math.abs(currentNorm - detentNorm);
  if (dist < zoneHalfWidth) {
    // Smooth cosine blend from 0.40 at detent center to 1.00 at zone boundary (C1 continuous)
    const u = dist / zoneHalfWidth;
    const ease = 0.40 + 0.60 * (0.5 - 0.5 * Math.cos(Math.PI * u));
    return raw * ease;
  }
  return raw;
}
