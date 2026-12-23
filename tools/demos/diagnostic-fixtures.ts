import { DspParameters, Step } from '../../src/dsp/DspTypes';
import {
  ACCENT_LEVEL_VALUE,
  NORMAL_LEVEL_VALUE,
  STACCATO_GATE_OVERRIDE,
} from '../../src/dsp/PatternEngine';
import { DEFAULT_DSP_PARAMETERS } from '../../src/state/parameters';
import {
  DualPatternState,
  buildPattern,
  cloneSteps,
} from '../../src/state/pattern';
import { MorsePreset, PRESET_FORMAT_VERSION } from '../../src/presets/factoryPresets';

/**
 * MORSE M2.7.1 Musical Diagnostic Fixtures (TEST 01 - TEST 06).
 * Kept strictly separate from FACTORY_PRESETS (16 presets remain 100% unchanged).
 */
function hit(level = NORMAL_LEVEL_VALUE): Partial<Step> {
  return { enabled: true, tieToNext: false, level, ratchet: 1, gateOverride: null };
}
function accent(): Partial<Step> {
  return { enabled: true, tieToNext: false, level: ACCENT_LEVEL_VALUE, ratchet: 1, gateOverride: null };
}
function tie(level = ACCENT_LEVEL_VALUE): Partial<Step> {
  return { enabled: true, tieToNext: true, level, ratchet: 1, gateOverride: null };
}
function staccato(level = NORMAL_LEVEL_VALUE): Partial<Step> {
  return { enabled: true, tieToNext: false, level, ratchet: 1, gateOverride: STACCATO_GATE_OVERRIDE };
}
function ratch(count: 2 | 3 | 4, level = 0.9): Partial<Step> {
  return { enabled: true, tieToNext: false, level, ratchet: count, gateOverride: null };
}
function rest(): Partial<Step> {
  return { enabled: false, tieToNext: false, level: NORMAL_LEVEL_VALUE, ratchet: 1, gateOverride: null };
}

function makeDiagnosticFixture(
  id: string,
  name: string,
  description: string,
  paramOverrides: Partial<Omit<DspParameters, 'bypass'>>,
  aL: readonly Partial<Step>[],
  bL?: readonly Partial<Step>[],
  aR?: readonly Partial<Step>[],
  bR?: readonly Partial<Step>[]
): MorsePreset {
  const { bypass: _b, ...baseParams } = DEFAULT_DSP_PARAMETERS;
  const params: Omit<DspParameters, 'bypass'> = {
    ...baseParams,
    bpm: 120,
    division: '1/16',
    length: 16,
    gate: 0.72,
    attackMs: 2.0,
    releaseMs: 5.0,
    depth: 1.0,
    mix: 1.0,
    outputDb: 0.0,
    swing: 0.5,
    shape: 'smooth',
    stereoMode: 'linked',
    stereoOffset: 0,
    chainMode: 'A',
    quantizeBankSwitch: true,
    ...paramOverrides,
  };

  const stepsAL = buildPattern([...aL], params.length);
  const stepsAR = aR ? buildPattern([...aR], params.length) : cloneSteps(stepsAL);
  const stepsBL = bL ? buildPattern([...bL], params.length) : cloneSteps(stepsAL);
  const stepsBR = bR ? buildPattern([...bR], params.length) : cloneSteps(stepsBL);

  return {
    id,
    name,
    category: 'Diagnostic',
    description,
    isFactory: false,
    version: PRESET_FORMAT_VERSION,
    params,
    patterns: {
      A: { L: stepsAL, R: stepsAR },
      B: { L: stepsBL, R: stepsBR },
    } as DualPatternState,
  };
}

export const DIAGNOSTIC_FIXTURES: readonly MorsePreset[] = [
  // TEST 01 — CONTINUOUS: All 16 steps active with 100% gate (continuous reference envelope)
  makeDiagnosticFixture(
    'test-01-continuous',
    'TEST 01 — CONTINUOUS',
    'All 16 steps enabled, Gate 100%, Depth 100%: verifies continuous sustain without dropouts.',
    { gate: 1.0, attackMs: 1.0, releaseMs: 1.0 },
    Array.from({ length: 16 }, () => accent())
  ),

  // TEST 02 — STACCATO: Sharp 25% gate override pulses on the exact same 12 active beat positions as TEST 03
  makeDiagnosticFixture(
    'test-02-staccato',
    'TEST 02 — STACCATO',
    'Canonical Staccato (gateOverride=0.25) pulses: ultra-tight percussive bursts.',
    { gate: 0.72, attackMs: 1.0, releaseMs: 3.0 },
    [
      staccato(1.0), staccato(1.0), staccato(1.0), staccato(1.0),
      rest(), rest(),
      staccato(1.0), staccato(1.0),
      staccato(1.0), staccato(1.0), staccato(1.0), staccato(1.0),
      rest(), rest(),
      staccato(1.0), rest(),
    ]
  ),

  // TEST 03 — TIE PHRASE: 4-step continuous legato phrases (0-3 and 8-11) + 2-step tie (6-7)
  makeDiagnosticFixture(
    'test-03-tie-phrase',
    'TEST 03 — TIE PHRASE',
    'Multi-step tied legato phrases (0-3, 6-7, 8-11) with zero internal re-attack or silence gaps.',
    { gate: 0.72, attackMs: 2.0, releaseMs: 6.0 },
    [
      tie(), tie(), tie(), accent(),
      rest(), rest(),
      tie(), accent(),
      tie(), tie(), tie(), accent(),
      rest(), rest(),
      accent(), rest(),
    ]
  ),

  // TEST 04 — RATCHET: 1x, 2x, 3x, and 4x step subdivisions on clean 1/8 grid
  makeDiagnosticFixture(
    'test-04-ratchet',
    'TEST 04 — RATCHET',
    'Progressive 1x, 2x, 3x, and 4x ratchets on 1/8 steps for unambiguous rhythmic subdivision checks.',
    { division: '1/8', length: 8, gate: 0.65, attackMs: 1.0, releaseMs: 2.5 },
    [accent(), ratch(2), accent(), ratch(3), accent(), ratch(4), ratch(2), ratch(3)]
  ),

  // TEST 05 — BANK A/B: Alternating Bank A (sustained legato) and Bank B (staccato chop) via AB chain
  makeDiagnosticFixture(
    'test-05-bank-ab',
    'TEST 05 — BANK A/B',
    'AB Chain mode alternating sustained Bank A legato phrase with staccato Bank B chop on bar boundary.',
    { chainMode: 'AB', gate: 0.72, attackMs: 1.5, releaseMs: 4.0 },
    [
      tie(), tie(), tie(), accent(),
      rest(), rest(), rest(), rest(),
      tie(), tie(), tie(), accent(),
      rest(), rest(), rest(), rest(),
    ],
    Array.from({ length: 16 }, () => staccato())
  ),

  // TEST 06 — AUTOMATION: Clean 16-step grid designed for sweeping Depth/Gate/Mix automation lanes
  makeDiagnosticFixture(
    'test-06-automation',
    'TEST 06 — AUTOMATION',
    'Consistent 1/16 rhythmic grid built for testing smooth DAW Depth, Gate, and Mix automation sweeps.',
    { gate: 0.6, attackMs: 1.5, releaseMs: 4.0 },
    [
      accent(), hit(), hit(), hit(),
      accent(), hit(), hit(), hit(),
      accent(), hit(), hit(), hit(),
      accent(), hit(), hit(), hit(),
    ]
  ),
];
