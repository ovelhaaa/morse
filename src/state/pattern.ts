import { MAX_STEPS, Step, clamp } from '../dsp/DspTypes';
import { normalizeSteps } from '../dsp/PatternEngine';

export type SequencerEditMode = 'gate' | 'tie' | 'level' | 'ratchet' | 'length';
export type StereoEditChannel = 'L' | 'R' | 'BOTH';

export interface PatternBank {
  L: Step[];
  R: Step[];
}

export interface DualPatternState {
  A: PatternBank;
  B: PatternBank;
}

export function createEmptySteps(defaultEnabled = false): Step[] {
  return Array.from({ length: MAX_STEPS }, () => ({
    enabled: defaultEnabled,
    tieToNext: false,
    level: 1.0,
    ratchet: 1,
    gateOverride: null,
  }));
}

export function cloneSteps(steps: readonly Step[]): Step[] {
  return steps.map((s) => ({ ...s }));
}

export function cloneDualPatterns(patterns: DualPatternState): DualPatternState {
  return {
    A: { L: cloneSteps(patterns.A.L), R: cloneSteps(patterns.A.R) },
    B: { L: cloneSteps(patterns.B.L), R: cloneSteps(patterns.B.R) },
  };
}

export function sanitizeStepsArray(raw: unknown, length: number): Step[] {
  const arr = Array.isArray(raw) ? raw : [];
  const out: Step[] = new Array(MAX_STEPS);

  for (let i = 0; i < MAX_STEPS; i++) {
    const item = arr[i] as Partial<Step> | undefined;
    if (item && typeof item === 'object') {
      out[i] = {
        enabled: Boolean(item.enabled),
        tieToNext: Boolean(item.tieToNext),
        level:
          typeof item.level === 'number' && Number.isFinite(item.level)
            ? clamp(item.level, 0, 1)
            : 1.0,
        ratchet:
          typeof item.ratchet === 'number' && Number.isFinite(item.ratchet)
            ? Math.round(clamp(item.ratchet, 1, 4))
            : 1,
        gateOverride:
          typeof item.gateOverride === 'number' && Number.isFinite(item.gateOverride)
            ? clamp(item.gateOverride, 0.01, 1.0)
            : null,
      };
    } else {
      out[i] = {
        enabled: false,
        tieToNext: false,
        level: 1.0,
        ratchet: 1,
        gateOverride: null,
      };
    }
  }

  return normalizeSteps(out, length);
}

/**
 * Helper to construct a 32-step pattern from concise pattern definitions.
 */
export function buildPattern(
  activeSteps: Partial<Step>[],
  length: number
): Step[] {
  const base = createEmptySteps(false);
  for (let i = 0; i < Math.min(activeSteps.length, MAX_STEPS); i++) {
    const s = activeSteps[i];
    base[i] = {
      enabled: s.enabled ?? false,
      tieToNext: s.tieToNext ?? false,
      level: s.level ?? 1.0,
      ratchet: s.ratchet ?? 1,
      gateOverride: s.gateOverride ?? null,
    };
  }
  return normalizeSteps(base, length);
}

/**
 * Concise DSL builder for presets:
 *   '.' = rest
 *   'x' = normal hit (0.82)
 *   'X' = accented hit (1.0)
 *   'g' = ghost hit (0.52)
 *   '-' = tied to next (suffix or separate map)
 *   '2','3','4' = ratcheted hit
 */
export function patternFromNotation(
  tokens: readonly string[],
  length: number
): Step[] {
  const list: Partial<Step>[] = [];
  for (let i = 0; i < MAX_STEPS; i++) {
    const tok = tokens[i] ?? '.';
    if (tok === '.' || tok === '_') {
      list.push({ enabled: false });
      continue;
    }
    const tieToNext = tok.includes('~');
    const clean = tok.replace('~', '');
    let level = 0.85;
    let ratchet = 1;
    let gateOverride: number | null = null;

    if (clean.startsWith('X')) level = 1.0;
    else if (clean.startsWith('x')) level = 0.82;
    else if (clean.startsWith('m')) level = 0.68;
    else if (clean.startsWith('g')) level = 0.48;
    else if (clean.startsWith('2')) {
      level = 0.9;
      ratchet = 2;
    } else if (clean.startsWith('3')) {
      level = 0.88;
      ratchet = 3;
    } else if (clean.startsWith('4')) {
      level = 0.92;
      ratchet = 4;
    }

    if (clean.includes('!')) {
      gateOverride = 0.35;
    } else if (clean.includes('+')) {
      gateOverride = 0.92;
    }

    list.push({
      enabled: true,
      tieToNext: ratchet === 1 ? tieToNext : false,
      level,
      ratchet,
      gateOverride,
    });
  }
  return buildPattern(list, length);
}
