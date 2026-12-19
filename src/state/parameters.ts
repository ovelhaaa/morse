import {
  CHAIN_SEQUENCES,
  ChainMode,
  DIVISION_LIST,
  DivisionId,
  DspParameters,
  EnvelopeShape,
  MAX_STEPS,
  StereoMode,
  clamp,
} from '../dsp/DspTypes';

export const DEFAULT_DSP_PARAMETERS: DspParameters = {
  bpm: 122.0,
  division: '1/16',
  length: 16,
  swing: 0.5,
  gate: 0.75,
  attackMs: 2.0,
  releaseMs: 4.0,
  depth: 1.0,
  shape: 'smooth',
  outputDb: 0.0,
  mix: 1.0,
  stereoMode: 'linked',
  stereoOffset: 0,
  bypass: false,
  monoToStereo: false,
  chainMode: 'A',
  quantizeBankSwitch: true,
};

export const VALID_SHAPES: readonly EnvelopeShape[] = [
  'linear',
  'smooth',
  'exponential',
  'optical',
];

export const VALID_STEREO_MODES: readonly StereoMode[] = [
  'linked',
  'offset',
  'inverse',
  'independent',
];

export const VALID_CHAIN_MODES: readonly ChainMode[] = [
  'A',
  'B',
  'AB',
  'AABB',
  'AAAB',
  'ABBA',
];

/**
 * Logarithmic mapping for time-domain controls (Attack 0.1..150ms, Release 0.1..250ms).
 */
export function logNormalizedToValue(norm: number, min: number, max: number): number {
  const n = clamp(norm, 0, 1);
  return min * Math.pow(max / min, n);
}

export function logValueToNormalized(value: number, min: number, max: number): number {
  const v = clamp(value, min, max);
  return Math.log(v / min) / Math.log(max / min);
}

/**
 * Validates and clamps any untrusted/imported parameter object strictly into safe ranges.
 */
export function sanitizeDspParameters(
  raw: Partial<Record<keyof DspParameters, unknown>>,
  fallback: DspParameters = DEFAULT_DSP_PARAMETERS
): DspParameters {
  const bpm =
    typeof raw.bpm === 'number' && Number.isFinite(raw.bpm)
      ? Math.round(clamp(raw.bpm, 30, 300) * 10) / 10
      : fallback.bpm;

  const division: DivisionId =
    typeof raw.division === 'string' &&
    (DIVISION_LIST as readonly string[]).includes(raw.division)
      ? (raw.division as DivisionId)
      : fallback.division;

  const length =
    typeof raw.length === 'number' && Number.isFinite(raw.length)
      ? Math.round(clamp(raw.length, 1, MAX_STEPS))
      : fallback.length;

  const swing =
    typeof raw.swing === 'number' && Number.isFinite(raw.swing)
      ? clamp(raw.swing, 0.5, 0.75)
      : fallback.swing;

  const gate =
    typeof raw.gate === 'number' && Number.isFinite(raw.gate)
      ? clamp(raw.gate, 0.01, 1.0)
      : fallback.gate;

  const attackMs =
    typeof raw.attackMs === 'number' && Number.isFinite(raw.attackMs)
      ? clamp(raw.attackMs, 0.1, 150)
      : fallback.attackMs;

  const releaseMs =
    typeof raw.releaseMs === 'number' && Number.isFinite(raw.releaseMs)
      ? clamp(raw.releaseMs, 0.1, 250)
      : fallback.releaseMs;

  const depth =
    typeof raw.depth === 'number' && Number.isFinite(raw.depth)
      ? clamp(raw.depth, 0.0, 1.0)
      : fallback.depth;

  const shape: EnvelopeShape =
    typeof raw.shape === 'string' &&
    (VALID_SHAPES as readonly string[]).includes(raw.shape)
      ? (raw.shape as EnvelopeShape)
      : fallback.shape;

  const outputDb =
    typeof raw.outputDb === 'number' && Number.isFinite(raw.outputDb)
      ? clamp(raw.outputDb, -24, 12)
      : fallback.outputDb;

  const mix =
    typeof raw.mix === 'number' && Number.isFinite(raw.mix)
      ? clamp(raw.mix, 0.0, 1.0)
      : fallback.mix;

  const stereoMode: StereoMode =
    typeof raw.stereoMode === 'string' &&
    (VALID_STEREO_MODES as readonly string[]).includes(raw.stereoMode)
      ? (raw.stereoMode as StereoMode)
      : fallback.stereoMode;

  const stereoOffset =
    typeof raw.stereoOffset === 'number' && Number.isFinite(raw.stereoOffset)
      ? Math.round(clamp(raw.stereoOffset, 0, MAX_STEPS - 1))
      : fallback.stereoOffset;

  const bypass = typeof raw.bypass === 'boolean' ? raw.bypass : fallback.bypass;

  const monoToStereo =
    typeof raw.monoToStereo === 'boolean'
      ? raw.monoToStereo
      : fallback.monoToStereo;

  const chainMode: ChainMode =
    typeof raw.chainMode === 'string' && raw.chainMode in CHAIN_SEQUENCES
      ? (raw.chainMode as ChainMode)
      : fallback.chainMode;

  const quantizeBankSwitch =
    typeof raw.quantizeBankSwitch === 'boolean'
      ? raw.quantizeBankSwitch
      : fallback.quantizeBankSwitch;

  return {
    bpm,
    division,
    length,
    swing,
    gate,
    attackMs,
    releaseMs,
    depth,
    shape,
    outputDb,
    mix,
    stereoMode,
    stereoOffset,
    bypass,
    monoToStereo,
    chainMode,
    quantizeBankSwitch,
  };
}
