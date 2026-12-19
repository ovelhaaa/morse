import { DspParameters } from '../dsp/DspTypes';
import { generateEuclideanRhythm } from '../dsp/PatternEngine';
import { DEFAULT_DSP_PARAMETERS } from '../state/parameters';
import {
  DualPatternState,
  buildPattern,
  cloneSteps,
  patternFromNotation,
} from '../state/pattern';

export const PRESET_FORMAT_VERSION = 1;

export interface MorsePreset {
  id: string;
  name: string;
  category: string;
  description: string;
  isFactory: boolean;
  version: number;
  params: Omit<DspParameters, 'bypass'>;
  patterns: DualPatternState;
}

function makePreset(
  id: string,
  name: string,
  category: string,
  description: string,
  paramOverrides: Partial<Omit<DspParameters, 'bypass'>>,
  aL: readonly string[],
  bL?: readonly string[],
  aR?: readonly string[],
  bR?: readonly string[]
): MorsePreset {
  const { bypass: _b, ...baseParams } = DEFAULT_DSP_PARAMETERS;
  const params: Omit<DspParameters, 'bypass'> = {
    ...baseParams,
    ...paramOverrides,
  };

  const stepsAL = patternFromNotation(aL, params.length);
  const stepsAR = aR ? patternFromNotation(aR, params.length) : cloneSteps(stepsAL);
  const stepsBL = bL ? patternFromNotation(bL, params.length) : cloneSteps(stepsAL);
  const stepsBR = bR ? patternFromNotation(bR, params.length) : cloneSteps(stepsBL);

  return {
    id,
    name,
    category,
    description,
    isFactory: true,
    version: PRESET_FORMAT_VERSION,
    params,
    patterns: {
      A: { L: stepsAL, R: stepsAR },
      B: { L: stepsBL, R: stepsBR },
    },
  };
}

function buildEuclidFiveSteps() {
  const mask = generateEuclideanRhythm(16, 5, 0);
  return buildPattern(
    mask.map((on, idx) => ({
      enabled: on,
      tieToNext: false,
      level: idx === 0 ? 1.0 : on ? 0.86 : 0.8,
      ratchet: 1,
      gateOverride: null,
    })),
    16
  );
}

function buildEuclidSevenStepsB() {
  const mask = generateEuclideanRhythm(16, 7, 2);
  return buildPattern(
    mask.map((on, idx) => ({
      enabled: on,
      tieToNext: false,
      level: idx % 4 === 0 ? 1.0 : 0.8,
      ratchet: 1,
      gateOverride: null,
    })),
    16
  );
}

export const FACTORY_PRESETS: readonly MorsePreset[] = [
  // 01. CLASSIC CHOP
  makePreset(
    'factory-01',
    '01. CLASSIC CHOP',
    'Classic',
    'Symmetrical rhythmic chop with crisp gating and even subdivisions.',
    {
      bpm: 120,
      division: '1/16',
      length: 16,
      gate: 0.62,
      attackMs: 1.8,
      releaseMs: 3.5,
      depth: 1.0,
      shape: 'smooth',
      stereoMode: 'linked',
    },
    ['X', '.', 'x', '.', 'X', '.', 'x', '.', 'X', '.', 'x', '.', 'X', '.', 'x', '.'],
    ['X', 'm', 'x', '.', 'X', 'm', 'x', '.', 'X', 'm', 'x', '.', 'X', '.', 'x', 'g']
  ),

  // 02. EIGHTH PULSE
  makePreset(
    'factory-02',
    '02. EIGHTH PULSE',
    'Classic',
    'Driving eighth-note pulse with gentle downbeat accents.',
    {
      bpm: 118,
      division: '1/8',
      length: 8,
      gate: 0.72,
      attackMs: 2.5,
      releaseMs: 6.0,
      depth: 0.92,
      shape: 'smooth',
      stereoMode: 'linked',
    },
    ['X', 'm', 'x', 'm', 'X', 'm', 'x', 'g'],
    ['X~', 'x', 'm', 'x', 'X~', 'x', 'm', '.']
  ),

  // 03. MORSE CODE (Default initial showcase preset!)
  makePreset(
    'factory-03',
    '03. MORSE CODE',
    'Signature',
    'Long tied dashes paired with crisp staccato dots, rests, and dynamic accents.',
    {
      bpm: 122,
      division: '1/16',
      length: 16,
      gate: 0.72,
      attackMs: 2.0,
      releaseMs: 4.5,
      depth: 1.0,
      shape: 'smooth',
      stereoMode: 'linked',
      chainMode: 'A',
    },
    // Long dash (1-2-3), rest (4), dot-dot (5-6), rest (7), dash (8-9), rest (10), dot (11), rest (12), dot (13), dash (14-15), rest (16)
    ['X~', 'X~', 'x', '.', 'x!', 'm!', '.', 'X~', 'x', '.', 'X!', '.', 'm!', 'X~', 'x', '.'],
    ['X!', '.', 'x~', 'x~', 'm', '.', 'X!', 'm!', 'X~', 'x', '.', '2', 'X~', 'x', '.', 'g!']
  ),

  // 04. BROKEN FUNK
  makePreset(
    'factory-04',
    '04. BROKEN FUNK',
    'Groove',
    'Swung syncopated funk chops with ghost articulations and tied off-beat pushes.',
    {
      bpm: 106,
      division: '1/16',
      length: 16,
      swing: 0.58,
      gate: 0.65,
      attackMs: 1.5,
      releaseMs: 5.0,
      depth: 0.95,
      shape: 'exponential',
      stereoMode: 'linked',
    },
    ['X', '.', 'g', 'x~', 'x', '.', 'X', '.', 'g', 'x', '.', 'X~', 'm', '.', 'x', 'g'],
    ['X', 'g', '.', 'X~', 'x', '.', 'm', 'g', 'X', '.', 'x~', 'x', '.', 'X', '.', '2']
  ),

  // 05. SPACE ROCK
  makePreset(
    'factory-05',
    '05. SPACE ROCK',
    'Ambient',
    'Long tied harmonic phrases broken by dramatic breathing rests.',
    {
      bpm: 98,
      division: '1/16',
      length: 16,
      gate: 0.85,
      attackMs: 18.0,
      releaseMs: 42.0,
      depth: 0.88,
      shape: 'optical',
      stereoMode: 'linked',
    },
    ['X~', 'X~', 'x~', 'x~', 'm', '.', '.', 'X~', 'X~', 'x', '.', 'x~', 'x~', 'm', '.', '.'],
    ['X~', 'X~', 'X~', 'x', '.', '.', 'x~', 'x~', 'm~', 'm', '.', '.', 'X~', 'x', '.', '.']
  ),

  // 06. MOTORIK
  makePreset(
    'factory-06',
    '06. MOTORIK',
    'Groove',
    'Relentless Krautrock drive with subtle velocity breathing and turnaround tie.',
    {
      bpm: 132,
      division: '1/16',
      length: 16,
      gate: 0.8,
      attackMs: 1.4,
      releaseMs: 3.2,
      depth: 0.86,
      shape: 'linear',
      stereoMode: 'linked',
    },
    ['X', 'm', 'x', 'm', 'X', 'm', 'x', 'g', 'X', 'm', 'x', 'm', 'X', 'm', 'x~', 'x'],
    ['X', 'g', 'x', 'm', 'X', 'g', 'x', 'm', 'X', 'g', 'x', 'm', 'X~', 'x', 'x', 'm']
  ),

  // 07. TRIPLET RIDE
  makePreset(
    'factory-07',
    '07. TRIPLET RIDE',
    'Groove',
    'Rolling eighth-note triplet phrasing over a 12-step bar.',
    {
      bpm: 114,
      division: '1/8T',
      length: 12,
      gate: 0.72,
      attackMs: 2.2,
      releaseMs: 7.5,
      depth: 0.94,
      shape: 'smooth',
      stereoMode: 'linked',
    },
    ['X~', 'x', 'g', 'X', '.', 'x', 'X~', 'x', 'g', 'm', 'x', '.'],
    ['X', 'm', 'x', 'X~', 'x', '.', 'X', 'm', 'x', 'X', '.', '2']
  ),

  // 08. TAPE STUTTER
  makePreset(
    'factory-08',
    '08. TAPE STUTTER',
    'Glitch',
    'Spliced tape repeats mixing x2, x3, and x4 ratchets with tied sustains.',
    {
      bpm: 126,
      division: '1/16',
      length: 16,
      gate: 0.68,
      attackMs: 0.8,
      releaseMs: 2.5,
      depth: 1.0,
      shape: 'linear',
      stereoMode: 'linked',
    },
    ['X~', 'x', '.', '2', 'X', '.', '3', '.', 'X~', 'x~', 'm', '.', '2', '.', '4', '.'],
    ['X', '2', '.', 'X~', 'x', '.', '4', '.', 'm', '.', '3', 'X~', 'x', '.', '2', '4']
  ),

  // 09. SOFT OPTICAL
  makePreset(
    'factory-09',
    '09. SOFT OPTICAL',
    'Vintage',
    'Organic partial-depth optical tremolo inspired by classic studio amps.',
    {
      bpm: 92,
      division: '1/8',
      length: 8,
      gate: 0.88,
      attackMs: 28.0,
      releaseMs: 72.0,
      depth: 0.6,
      shape: 'optical',
      stereoMode: 'linked',
    },
    ['X', 'x', 'X', 'x', 'X', 'x', 'X', 'x'],
    ['X~', 'x', 'X', 'm', 'X~', 'x', 'X', 'm']
  ),

  // 10. SHOEGAZE
  makePreset(
    'factory-10',
    '10. SHOEGAZE',
    'Ambient',
    'Slow dotted-eighth wash with soft optical swells and circular loop continuity.',
    {
      bpm: 84,
      division: '1/8D',
      length: 8,
      gate: 0.9,
      attackMs: 45.0,
      releaseMs: 110.0,
      depth: 0.72,
      shape: 'optical',
      stereoMode: 'linked',
    },
    ['X~', 'm~', 'x', '.', 'X~', 'x', 'm', '.'],
    ['X~', 'X~', 'm', 'g', 'X~', 'x~', 'm~', 'x~']
  ),

  // 11. STEREO RUNNER
  makePreset(
    'factory-11',
    '11. STEREO RUNNER',
    'Stereo',
    'Circular 3-step stereo offset turning sustained chords into kinetic stereo motion.',
    {
      bpm: 124,
      division: '1/16',
      length: 16,
      gate: 0.66,
      attackMs: 2.0,
      releaseMs: 8.0,
      depth: 0.96,
      shape: 'smooth',
      stereoMode: 'offset',
      stereoOffset: 3,
    },
    ['X', '.', 'x', 'X~', 'x', '.', 'm', '.', 'X', 'g', '.', 'x', 'X~', 'x', '.', '.'],
    ['X', 'x', '.', 'X', '.', 'm', 'X~', 'x', '.', 'x', 'm', '.', 'X', '.', '2', '.']
  ),

  // 12. PING PONG
  makePreset(
    'factory-12',
    '12. PING PONG',
    'Stereo',
    'Complementary inverse stereo envelopes bouncing smoothly from left to right.',
    {
      bpm: 120,
      division: '1/8',
      length: 8,
      gate: 0.78,
      attackMs: 12.0,
      releaseMs: 24.0,
      depth: 0.95,
      shape: 'smooth',
      stereoMode: 'inverse',
    },
    ['X', '.', 'X', '.', 'X~', 'x', '.', '.'],
    ['X', '.', 'x', '.', 'X', '.', 'X', '.']
  ),

  // 13. EUCLID FIVE
  {
    id: 'factory-13',
    name: '13. EUCLID FIVE',
    category: 'Euclidean',
    description: 'Bjorklund E(5, 16) distribution with punchy exponential gating.',
    isFactory: true,
    version: PRESET_FORMAT_VERSION,
    params: {
      ...(() => {
        const { bypass: _b, ...rest } = DEFAULT_DSP_PARAMETERS;
        return rest;
      })(),
      bpm: 128,
      division: '1/16',
      length: 16,
      gate: 0.6,
      attackMs: 1.2,
      releaseMs: 5.5,
      depth: 1.0,
      shape: 'exponential',
      stereoMode: 'offset',
      stereoOffset: 2,
    },
    patterns: {
      A: { L: buildEuclidFiveSteps(), R: buildEuclidFiveSteps() },
      B: { L: buildEuclidSevenStepsB(), R: buildEuclidSevenStepsB() },
    },
  },

  // 14. ODD SEVEN
  makePreset(
    'factory-14',
    '14. ODD SEVEN',
    'Polymetric',
    'Asymmetric 7-step polymetric cycle that shifts across a 4/4 bar.',
    {
      bpm: 116,
      division: '1/16',
      length: 7,
      gate: 0.74,
      attackMs: 1.8,
      releaseMs: 4.0,
      depth: 1.0,
      shape: 'smooth',
      stereoMode: 'linked',
    },
    ['X~', 'x', 'm', '.', 'X', 'x~', 'm'],
    ['X', '.', 'x~', 'x', 'm', '2', '.']
  ),

  // 15. TECHNO GATE
  makePreset(
    'factory-15',
    '15. TECHNO GATE',
    'Electronic',
    'Surgical trance/techno trance-gate with razor edges and accented off-beats.',
    {
      bpm: 136,
      division: '1/16',
      length: 16,
      gate: 0.56,
      attackMs: 0.6,
      releaseMs: 2.2,
      depth: 1.0,
      shape: 'exponential',
      stereoMode: 'linked',
    },
    ['X', '.', 'X', 'g', '.', 'X', 'x', '.', 'X', '.', 'X', '.', 'x', 'X', '2', '.'],
    ['X', 'g', 'X', '.', 'X', '.', 'x', 'X', '.', 'X', 'g', 'x', 'X', '.', '3', '.']
  ),

  // 16. FRACTURED GLASS
  makePreset(
    'factory-16',
    '16. FRACTURED GLASS',
    'Stereo',
    'Independent left and right patterns interleaving ties, silences, and ratchets.',
    {
      bpm: 128,
      division: '1/16',
      length: 16,
      gate: 0.64,
      attackMs: 1.0,
      releaseMs: 3.5,
      depth: 1.0,
      shape: 'exponential',
      stereoMode: 'independent',
    },
    // Bank A Left
    ['X~', 'x', '.', '3', '.', 'X', 'g', '.', 'X~', 'x', '.', '.', '2', '.', 'X', '.'],
    // Bank B Left
    ['X', '.', '2', '.', 'X~', 'x', '.', '4', '.', 'm', 'X~', 'x', '.', '3', '.', '.'],
    // Bank A Right (complementary independent stereo weave)
    ['.', '.', 'X~', 'x', 'm', '.', '.', '4', '.', 'X', 'x~', 'm', '.', '3', '.', 'g'],
    // Bank B Right
    ['.', 'X~', 'x', '.', '.', '3', 'X', '.', 'X~', 'x', '.', '2', '.', '.', 'X', '.']
  ),
];

/** Default boot preset: 03. MORSE CODE immediately demonstrates ties, rests, and accents. */
export const DEFAULT_INITIAL_PRESET_INDEX = 2;
