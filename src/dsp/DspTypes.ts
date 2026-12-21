export const MAX_STEPS = 32;

export type DivisionId =
  | '1/1'
  | '1/2'
  | '1/4'
  | '1/8'
  | '1/16'
  | '1/32'
  | '1/64'
  | '1/4T'
  | '1/8T'
  | '1/16T'
  | '1/32T'
  | '1/4D'
  | '1/8D'
  | '1/16D';

export const DIVISION_LIST: readonly DivisionId[] = [
  '1/1',
  '1/2',
  '1/4',
  '1/8',
  '1/16',
  '1/32',
  '1/64',
  '1/4T',
  '1/8T',
  '1/16T',
  '1/32T',
  '1/4D',
  '1/8D',
  '1/16D',
] as const;

/**
 * Multiplier relative to one quarter note (1/4 = 1.0).
 * Triplets multiply regular duration by 2/3.
 * Dotted divisions multiply regular duration by 1.5.
 */
export const DIVISION_MULTIPLIERS: Record<DivisionId, number> = {
  '1/1': 4.0,
  '1/2': 2.0,
  '1/4': 1.0,
  '1/8': 0.5,
  '1/16': 0.25,
  '1/32': 0.125,
  '1/64': 0.0625,
  '1/4T': 1.0 * (2 / 3),
  '1/8T': 0.5 * (2 / 3),
  '1/16T': 0.25 * (2 / 3),
  '1/32T': 0.125 * (2 / 3),
  '1/4D': 1.0 * 1.5,
  '1/8D': 0.5 * 1.5,
  '1/16D': 0.25 * 1.5,
};

export const DIVISION_MULTIPLIERS_BY_INDEX: readonly number[] = [
  4.0,
  2.0,
  1.0,
  0.5,
  0.25,
  0.125,
  0.0625,
  1.0 * (2 / 3),
  0.5 * (2 / 3),
  0.25 * (2 / 3),
  0.125 * (2 / 3),
  1.0 * 1.5,
  0.5 * 1.5,
  0.25 * 1.5,
];

export function divisionToIndex(division: DivisionId): number {
  switch (division) {
    case '1/1': return 0;
    case '1/2': return 1;
    case '1/4': return 2;
    case '1/8': return 3;
    case '1/16': return 4;
    case '1/32': return 5;
    case '1/64': return 6;
    case '1/4T': return 7;
    case '1/8T': return 8;
    case '1/16T': return 9;
    case '1/32T': return 10;
    case '1/4D': return 11;
    case '1/8D': return 12;
    case '1/16D': return 13;
  }
}

export function indexToDivision(index: number): DivisionId {
  const i = index | 0;
  if (i >= 0 && i < DIVISION_LIST.length) {
    return DIVISION_LIST[i];
  }
  return '1/16';
}

export function divisionMultiplierFromIndex(index: number): number {
  switch (index | 0) {
    case 0: return 4.0;
    case 1: return 2.0;
    case 2: return 1.0;
    case 3: return 0.5;
    case 4: return 0.25;
    case 5: return 0.125;
    case 6: return 0.0625;
    case 7: return 1.0 * (2 / 3);
    case 8: return 0.5 * (2 / 3);
    case 9: return 0.25 * (2 / 3);
    case 10: return 0.125 * (2 / 3);
    case 11: return 1.0 * 1.5;
    case 12: return 0.5 * 1.5;
    case 13: return 0.25 * 1.5;
    default: return 0.25;
  }
}

export type EnvelopeShape = 'linear' | 'smooth' | 'exponential' | 'optical';

export enum EnvelopeShapeId {
  Linear = 0,
  Smooth = 1,
  Exponential = 2,
  Optical = 3,
}

export function shapeToId(shape: EnvelopeShape): EnvelopeShapeId {
  switch (shape) {
    case 'linear':
      return EnvelopeShapeId.Linear;
    case 'smooth':
      return EnvelopeShapeId.Smooth;
    case 'exponential':
      return EnvelopeShapeId.Exponential;
    case 'optical':
      return EnvelopeShapeId.Optical;
  }
}

export function idToShape(id: EnvelopeShapeId): EnvelopeShape {
  switch (id) {
    case EnvelopeShapeId.Linear:
      return 'linear';
    case EnvelopeShapeId.Smooth:
      return 'smooth';
    case EnvelopeShapeId.Exponential:
      return 'exponential';
    case EnvelopeShapeId.Optical:
      return 'optical';
  }
}

export type StereoMode = 'linked' | 'offset' | 'inverse' | 'independent';

export enum StereoModeId {
  Linked = 0,
  Offset = 1,
  Inverse = 2,
  Independent = 3,
}

export enum MeteringModeId {
  Off = 0,
  PeakOnly = 1,
  PeakAndRms = 2,
  FullWithScope = 3,
}

export function stereoModeToId(mode: StereoMode): StereoModeId {
  switch (mode) {
    case 'linked':
      return StereoModeId.Linked;
    case 'offset':
      return StereoModeId.Offset;
    case 'inverse':
      return StereoModeId.Inverse;
    case 'independent':
      return StereoModeId.Independent;
  }
}

export type PatternBankId = 'A' | 'B';

export type ChainMode = 'A' | 'B' | 'AB' | 'AABB' | 'AAAB' | 'ABBA';

export enum ChainModeId {
  A = 0,
  B = 1,
  AB = 2,
  AABB = 3,
  AAAB = 4,
  ABBA = 5,
}

export function chainModeToId(mode: ChainMode): ChainModeId {
  switch (mode) {
    case 'A': return ChainModeId.A;
    case 'B': return ChainModeId.B;
    case 'AB': return ChainModeId.AB;
    case 'AABB': return ChainModeId.AABB;
    case 'AAAB': return ChainModeId.AAAB;
    case 'ABBA': return ChainModeId.ABBA;
  }
}

export function idToChainMode(id: ChainModeId): ChainMode {
  switch (id) {
    case ChainModeId.A: return 'A';
    case ChainModeId.B: return 'B';
    case ChainModeId.AB: return 'AB';
    case ChainModeId.AABB: return 'AABB';
    case ChainModeId.AAAB: return 'AAAB';
    case ChainModeId.ABBA: return 'ABBA';
    default: return 'A';
  }
}

export const CHAIN_SEQUENCES: Record<ChainMode, readonly (0 | 1)[]> = {
  A: [0],
  B: [1],
  AB: [0, 1],
  AABB: [0, 0, 1, 1],
  AAAB: [0, 0, 0, 1],
  ABBA: [0, 1, 1, 0],
};

export type TransportState = 'stopped' | 'playing' | 'paused';

export enum TransportStateId {
  Stopped = 0,
  Playing = 1,
  Paused = 2,
}

export function idToTransportState(id: TransportStateId): TransportState {
  switch (id) {
    case TransportStateId.Playing: return 'playing';
    case TransportStateId.Paused: return 'paused';
    default: return 'stopped';
  }
}

export type ClockSourceMode = 'internal' | 'external';

export interface Step {
  enabled: boolean;
  tieToNext: boolean;
  level: number; // 0.0 .. 1.0
  ratchet: number; // 1 .. 4
  gateOverride: number | null; // null or 0.01 .. 1.0
}

/**
 * Fixed-size typed-array representation of a single channel pattern (32 steps).
 * C++/WASM friendly with zero allocations during audio processing.
 */
export interface PackedPattern {
  enabled: Uint8Array;
  tieToNext: Uint8Array;
  level: Float32Array;
  ratchet: Uint8Array;
  /** -1 indicates null (use global gate); otherwise 0.01..1.0 */
  gateOverride: Float32Array;
}

export interface DspParameters {
  bpm: number; // 30 .. 300
  division: DivisionId;
  length: number; // 1 .. 32
  swing: number; // 0.50 .. 0.75
  gate: number; // 0.01 .. 1.0
  attackMs: number; // 0.1 .. 150
  releaseMs: number; // 0.1 .. 250
  depth: number; // 0.0 .. 1.0
  shape: EnvelopeShape;
  outputDb: number; // -24 .. +12
  mix: number; // 0.0 .. 1.0
  stereoMode: StereoMode;
  stereoOffset: number; // 0 .. 31
  bypass: boolean;
  monoToStereo: boolean;
  chainMode: ChainMode;
  quantizeBankSwitch: boolean;
}

export interface TelemetrySnapshot {
  stepIndex: number;
  stepPhase: number;
  cycleProgress: number;
  playingBank: PatternBankId;
  pendingBank: PatternBankId | null;
  chainPosition: number;
  cycleCount: number;
  transportState: TransportState;
  inPeakL: number;
  inPeakR: number;
  inRmsL: number;
  inRmsR: number;
  outPeakL: number;
  outPeakR: number;
  outRmsL: number;
  outRmsR: number;
  envL: number;
  envR: number;
  scopeL: Float32Array;
  scopeR: Float32Array;
}

export function clamp(value: number, min: number, max: number): number {
  if (!Number.isFinite(value)) return min;
  if (value < min) return min;
  if (value > max) return max;
  return value;
}

export function sanitizeFloat(value: number, fallback = 0): number {
  return Number.isFinite(value) ? value : fallback;
}

export function dbToLinear(db: number): number {
  const safeDb = clamp(db, -60, 24);
  return Math.pow(10, safeDb / 20);
}

export function createPackedPattern(): PackedPattern {
  const enabled = new Uint8Array(MAX_STEPS);
  const tieToNext = new Uint8Array(MAX_STEPS);
  const level = new Float32Array(MAX_STEPS);
  const ratchet = new Uint8Array(MAX_STEPS);
  const gateOverride = new Float32Array(MAX_STEPS);

  for (let i = 0; i < MAX_STEPS; i++) {
    enabled[i] = 0;
    tieToNext[i] = 0;
    level[i] = 1.0;
    ratchet[i] = 1;
    gateOverride[i] = -1.0;
  }

  return { enabled, tieToNext, level, ratchet, gateOverride };
}

export function copyPackedPattern(src: PackedPattern, dst: PackedPattern): void {
  dst.enabled.set(src.enabled);
  dst.tieToNext.set(src.tieToNext);
  dst.level.set(src.level);
  dst.ratchet.set(src.ratchet);
  dst.gateOverride.set(src.gateOverride);
}

export function packStepsInto(steps: readonly Step[], dst: PackedPattern): void {
  const count = Math.min(steps.length, MAX_STEPS);
  for (let i = 0; i < count; i++) {
    const s = steps[i];
    dst.enabled[i] = s.enabled ? 1 : 0;
    dst.tieToNext[i] = s.tieToNext ? 1 : 0;
    dst.level[i] = clamp(s.level, 0.0, 1.0);
    dst.ratchet[i] = Math.round(clamp(s.ratchet, 1, 4));
    dst.gateOverride[i] =
      s.gateOverride === null || !Number.isFinite(s.gateOverride)
        ? -1.0
        : clamp(s.gateOverride, 0.01, 1.0);
  }
  for (let i = count; i < MAX_STEPS; i++) {
    dst.enabled[i] = 0;
    dst.tieToNext[i] = 0;
    dst.level[i] = 1.0;
    dst.ratchet[i] = 1;
    dst.gateOverride[i] = -1.0;
  }
}

export function unpackPatternToSteps(src: PackedPattern): Step[] {
  const steps: Step[] = new Array(MAX_STEPS);
  for (let i = 0; i < MAX_STEPS; i++) {
    steps[i] = {
      enabled: src.enabled[i] !== 0,
      tieToNext: src.tieToNext[i] !== 0,
      level: clamp(src.level[i], 0.0, 1.0),
      ratchet: Math.round(clamp(src.ratchet[i], 1, 4)),
      gateOverride: src.gateOverride[i] < 0 ? null : clamp(src.gateOverride[i], 0.01, 1.0),
    };
  }
  return steps;
}
