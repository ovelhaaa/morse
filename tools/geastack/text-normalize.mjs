/**
 * Canonical cross-platform text normalization helpers for generated files
 * (LF-only, no UTF-8 BOM, single trailing newline).
 */

export function normalizeText(input) {
  let out = String(input);
  if (out.charCodeAt(0) === 0xfeff) {
    out = out.slice(1);
  }
  out = out.replace(/\r\n/g, '\n').replace(/\r/g, '\n');
  if (out.length > 0 && !out.endsWith('\n')) {
    out += '\n';
  }
  return out;
}

export function textsEqualNormalized(a, b) {
  return normalizeText(a) === normalizeText(b);
}
