/**
 * GeaPanel — Industrial Musical Instrument Design Tokens (M3.0)
 *
 * Centralized 32-bit RGBA (`0xRRGGBBAA`) color, radius, and spacing tokens
 * modeled on contemporary machined hardware sequencers (warm anodized aluminum
 * chassis, deep graphite display bays, high-contrast tactile orange accents).
 *
 * Strictly reusable across plugins and decoupled from MORSE/VST3/DOM.
 */

// Primary chassis & light tactile surfaces
export const TOKEN_CHASSIS_BG = 0xe8e5dcff;        // #E8E5DC Primary warm aluminum chassis
export const TOKEN_SURFACE_LIGHT = 0xf2f0e9ff;     // #F2F0E9 Elevated control bay / card
export const TOKEN_SURFACE_SECONDARY = 0xd8d5ccff; // #D8D5CC Recessed track / control slot
export const TOKEN_SURFACE_HOVER = 0xe3dfd4ff;     // Subtle warm press/hover tint
export const TOKEN_BORDER_LIGHT = 0xcac6bbff;      // Hairline card border on light chassis
export const TOKEN_BORDER_STRONG = 0xb1aca0ff;     // Machined bevel divider

// Deep graphite bays (Envelope Display, Digital Readouts, Knob Caps, Step Pads)
export const TOKEN_GRAPHITE_PANEL = 0x25282aff;    // #25282A Machined graphite pad/knob body
export const TOKEN_GRAPHITE_HOVER = 0x2f3336ff;    // Lifted graphite hover
export const TOKEN_DARK_PANEL = 0x1a1d1fff;        // #1A1D1F Recessed OLED/scope bay
export const TOKEN_DARK_BORDER = 0x363a3dff;       // #363A3D Dark anodized bevel
export const TOKEN_DARK_GRID = 0x2a2e31ff;         // Subtle scope grid line
export const TOKEN_DARK_BEAT_GRID = 0x3f4549ff;    // Quarter-note beat grid divider
export const TOKEN_PAD_INACTIVE = 0xdad7ceff;      // Out-of-length step pad on light chassis
export const TOKEN_PAD_INACTIVE_BORDER = 0xc5c1b6ff;

// Typography (WCAG AA/AAA verified pairings)
export const TOKEN_TEXT_DARK = 0x252729ff;         // #252729 Primary ink on light
export const TOKEN_TEXT_DARK_MUTED = 0x5c5f63ff;   // Secondary label on light (contrast > 5.2:1)
export const TOKEN_TEXT_DARK_SUBTLE = 0x7c7f82ff;  // Tertiary micro-caption on light
export const TOKEN_TEXT_LIGHT = 0xf1efe8ff;        // #F1EFE8 Primary ink on dark
export const TOKEN_TEXT_SECONDARY = 0xa4a6a5ff;    // #A4A6A5 Secondary ink on dark

// Functional Musical Accents (Zero neon cyan/purple!)
export const TOKEN_ORANGE = 0xf36a21ff;            // #F36A21 Primary active / envelope / step
export const TOKEN_ORANGE_LIT = 0xff8a3dff;        // #FF8A3D Lit accent / active drag
export const TOKEN_ORANGE_PRESSED = 0xcb4f12ff;    // #CB4F12 Pressed state / deep accent
export const TOKEN_ORANGE_TINT = 0xf36a2138;       // Translucent envelope area fill (~22%)
export const TOKEN_ORANGE_SUBTLE = 0xf36a211f;     // Soft highlight tint
export const TOKEN_ORANGE_DARK_BG = 0x3a2419ff;    // Dark pad lit tint

export const TOKEN_AMBER = 0xf2ad42ff;             // #F2AD42 Secondary indicator / Bank B / R-curve
export const TOKEN_AMBER_TINT = 0xf2ad4230;        // Translucent secondary envelope fill
export const TOKEN_AMBER_DARK_BG = 0x382c18ff;

export const TOKEN_GREEN = 0x72a875ff;             // #72A875 Sync lock / Active / Playing LED
export const TOKEN_GREEN_DARK_BG = 0x213023ff;

export const TOKEN_RED = 0xd65745ff;               // #D65745 Bypass / Staccato / Alert
export const TOKEN_RED_DARK_BG = 0x3b201dff;

// Shadow / Scrim for Popovers
export const TOKEN_SCRIM = 0x12141699;
export const TOKEN_POPOVER_SHADOW = 0x10121455;

// Geometry & Control Scale Tokens
export const RADIUS_CARD = 7;
export const RADIUS_CONTROL = 4;
export const RADIUS_PAD = 5;
export const RADIUS_POPOVER = 8;

export const KNOB_PRIMARY_RADIUS = 25;
export const KNOB_SECONDARY_RADIUS = 17;
