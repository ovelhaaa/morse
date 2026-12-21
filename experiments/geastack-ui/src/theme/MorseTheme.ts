/**
 * Canonical MORSE Mini Editor color & visual token palette (shared Web + Native + Embedded).
 * Colors are encoded as packed 0xRRGGBBAA uint32 (stored as safe JS integer numbers for GeaStack).
 */

export function packRgba(r: number, g: number, b: number, a: number): number {
  return (((r & 255) * 16777216) + ((g & 255) * 65536) + ((b & 255) * 256) + (a & 255));
}

export const MORSE_THEME = {
  // Chassis & Panels (Industrial Hardware: Off-White + Matte Charcoal + Orange Accent)
  bgCanvas: packRgba(243, 241, 236, 255),        // #F3F1EC off-white chassis
  bgHeader: packRgba(31, 34, 38, 255),           // #1F2226 dark charcoal header
  bgPanel: packRgba(39, 43, 48, 255),            // #272B30 dark panel surface
  bgPanelInset: packRgba(26, 29, 33, 255),       // #1A1D21 recessed panel well
  bgLightCard: packRgba(233, 230, 222, 255),     // #E9E6DE warm light sub-panel
  borderSubtle: packRgba(56, 61, 68, 255),       // #383D44 dark border
  borderLight: packRgba(209, 204, 194, 255),     // #D1CCC2 chassis groove

  // Accents
  accentOrange: packRgba(249, 115, 22, 255),     // #F97316 primary MORSE orange
  accentOrangeBright: packRgba(255, 148, 66, 255), // #FF9442 accent / highlight
  accentOrangeGlow: packRgba(249, 115, 22, 58),  // soft glow fill
  accentAmber: packRgba(245, 158, 11, 255),      // #F59E0B staccato / accent badge
  accentTeal: packRgba(20, 184, 166, 255),       // #14B8A6 playhead / Bank B cue
  accentRed: packRgba(220, 38, 38, 255),         // #DC2626 bypass active LED

  // Typography
  textOnDark: packRgba(243, 244, 246, 255),      // #F3F4F6 crisp light text
  textMutedOnDark: packRgba(156, 163, 175, 255), // #9CA3AF secondary label
  textOnLight: packRgba(28, 31, 35, 255),        // #1C1F23 ink on off-white
  textMutedOnLight: packRgba(102, 107, 115, 255),// #666B73 secondary on off-white

  // Knob surfaces
  knobBody: packRgba(48, 52, 59, 255),           // #30343B machined cap
  knobInner: packRgba(34, 37, 42, 255),          // #22252A inner cap
  knobTrack: packRgba(72, 77, 86, 255),          // #484D56 arc track

  // Sequencer Step Cells
  stepMutedFill: packRgba(36, 40, 46, 255),      // #24282E muted recessed well
  stepMutedBorder: packRgba(55, 60, 68, 255),    // #373C44
  stepActiveFill: packRgba(249, 115, 22, 255),   // #F97316 active bar
  stepAccentFill: packRgba(255, 166, 77, 255),   // #FFA64D accented bar
  stepStaccatoFill: packRgba(245, 158, 11, 255), // #F59E0B articulated staccato bar
  stepStaccatoGap: packRgba(20, 22, 26, 255),    // #14161A crisp staccato cut gap
  stepTieBridge: packRgba(251, 134, 48, 255),    // #FB8630 continuous tie bridge
  stepOutFill: packRgba(29, 32, 37, 255),        // #1D2025 dimmed beyond active length
  stepOutBorder: packRgba(42, 46, 52, 255),      // #2A2E34
  stepOutHatch: packRgba(54, 58, 65, 255),       // #363A41 diagonal out-of-length cue
  playheadLine: packRgba(255, 255, 255, 230),    // bright playhead vertical beam
  playheadRing: packRgba(255, 255, 255, 255),    // playhead step highlight border
  beatDivider: packRgba(82, 88, 98, 255),        // 4-step musical beat group divider
} as const;
