/**
 * Comprehensive TS-vs-C++ parity scenarios for MORSE M1 (P00 + P01..P40).
 * Covers Section 1 12,000-sample PoC, all 16 factory presets, all 9 divisions,
 * all 4 envelope shapes, all 4 stereo modes, all 6 A/B chain modes, all 5 non-integer BPMs,
 * multi-sample-rate (44.1k/48k/96k), fixed & irregular/variable block sizes,
 * live automation, transport/panic/bypass events, and NaN/Inf resilience.
 */

import {
  CHAIN_SEQUENCES,
  ChainMode,
  DIVISION_LIST,
  DIVISION_MULTIPLIERS,
  DivisionId,
  DspParameters,
  EnvelopeShape,
  PatternBankId,
  Step,
  StereoMode,
} from '../../src/dsp/DspTypes';
import { FACTORY_PRESETS } from '../../src/presets/factoryPresets';
import { createEmptySteps } from '../../src/state/pattern';
import { SignalKind } from '../fixtures/signals';

export type ParityEvent =
  | { atSample: number; type: 'param'; params: Partial<DspParameters> }
  | { atSample: number; type: 'bank'; bank: PatternBankId; forceImmediate: boolean }
  | { atSample: number; type: 'play' }
  | { atSample: number; type: 'pause' }
  | { atSample: number; type: 'stop' }
  | { atSample: number; type: 'reset' }
  | { atSample: number; type: 'restart' }
  | { atSample: number; type: 'panic' }
  | { atSample: number; type: 'releasePanic' }
  | {
      atSample: number;
      type: 'step';
      bank: PatternBankId;
      channel: 'L' | 'R';
      stepIndex: number;
      step: Step;
    };

export interface ParityScenario {
  id: string;
  name: string;
  suite: 'quick' | 'full';
  sampleRate: number;
  totalSamples: number;
  /** Optional shorter duration used only when running `--suite quick`. */
  quickTotalSamples?: number;
  blockSizes: number[];
  signal: SignalKind;
  params: Partial<DspParameters>;
  patterns: {
    A: { L: Step[]; R?: Step[] };
    B?: { L: Step[]; R?: Step[] };
  };
  snapSmoothers?: boolean;
  startPlaying?: boolean;
  events?: ParityEvent[];
}

function makeSteps(
  setup: Array<{
    i: number;
    en?: boolean;
    tie?: boolean;
    lvl?: number;
    rat?: number;
    gate?: number | null;
  }>
): Step[] {
  const s = createEmptySteps(false);
  for (const item of setup) {
    s[item.i] = {
      enabled: item.en ?? true,
      tieToNext: item.tie ?? false,
      level: item.lvl ?? 1.0,
      ratchet: (item.rat ?? 1) as 1 | 2 | 3 | 4,
      gateOverride: item.gate ?? null,
    };
  }
  return s;
}

export function buildParityScenarios(): ParityScenario[] {
  const scenarios: ParityScenario[] = [];

  // P00: Exact Section 1 PoC reproduction (48kHz, 120 BPM, 1/16, len=4, gate=75%, att/rel=1ms, steps 0->1 tied, 12000 samples DC=1)
  scenarios.push({
    id: 'P00',
    name: 'Section 1 PoC (120 BPM, 1/16, len=4, gate=75%, att/rel=1ms, tie 0->1, DC=1, 12000 samples)',
    suite: 'quick',
    sampleRate: 48000,
    totalSamples: 12000,
    blockSizes: [128],
    signal: 'dc',
    params: {
      bpm: 120,
      division: '1/16',
      length: 4,
      gate: 0.75,
      attackMs: 1.0,
      releaseMs: 1.0,
      depth: 1.0,
      mix: 1.0,
      outputDb: 0,
      shape: 'smooth',
      stereoMode: 'linked',
    },
    patterns: {
      A: {
        L: makeSteps([
          { i: 0, en: true, tie: true },
          { i: 1, en: true, tie: false },
        ]),
      },
    },
    snapSmoothers: true,
    startPlaying: true,
  });

  // P01: Untied adjacent steps with silence gap
  scenarios.push({
    id: 'P01',
    name: 'Adjacent untied steps (Gate 75%, silence gap)',
    suite: 'quick',
    sampleRate: 48000,
    totalSamples: 12000,
    blockSizes: [128],
    signal: 'dc',
    params: { bpm: 120, division: '1/16', length: 4, gate: 0.75, attackMs: 1.0, releaseMs: 1.0, depth: 1, mix: 1 },
    patterns: { A: { L: makeSteps([{ i: 0 }, { i: 1 }]) } },
  });

  // P02: Circular all-steps tied across multiple loop boundaries
  scenarios.push({
    id: 'P02',
    name: 'Circular all-tied 4-step pattern across 3 loops',
    suite: 'quick',
    sampleRate: 48000,
    totalSamples: 36000,
    blockSizes: [128],
    signal: 'sine_stereo',
    params: { bpm: 120, division: '1/16', length: 4, gate: 0.5, attackMs: 10, releaseMs: 10, depth: 1, mix: 1 },
    patterns: {
      A: {
        L: makeSteps([
          { i: 0, tie: true, lvl: 0.8 },
          { i: 1, tie: true, lvl: 0.8 },
          { i: 2, tie: true, lvl: 0.8 },
          { i: 3, tie: true, lvl: 0.8 },
        ]),
      },
    },
  });

  // P03: All steps muted -> strict silence
  scenarios.push({
    id: 'P03',
    name: 'All steps muted (Depth 100%, Mix 100%)',
    suite: 'quick',
    sampleRate: 48000,
    totalSamples: 8192,
    blockSizes: [128],
    signal: 'noise_prng',
    params: { bpm: 120, division: '1/16', length: 16, depth: 1, mix: 1, outputDb: 0 },
    patterns: { A: { L: createEmptySteps(false) } },
  });

  // P04: Depth 0% unity passthrough
  scenarios.push({
    id: 'P04',
    name: 'Depth 0% unity passthrough with output gain 0 dB',
    suite: 'quick',
    sampleRate: 48000,
    totalSamples: 8192,
    blockSizes: [128],
    signal: 'asymmetric_stereo',
    params: { bpm: 120, division: '1/16', length: 16, depth: 0, mix: 1, outputDb: 0 },
    patterns: { A: { L: createEmptySteps(false) } },
  });

  // P05..P08: All 4 envelope shapes (linear, smooth, exponential, optical)
  const shapes: EnvelopeShape[] = ['linear', 'smooth', 'exponential', 'optical'];
  shapes.forEach((shape, idx) => {
    scenarios.push({
      id: `P0${5 + idx}`,
      name: `Envelope shape: ${shape} (long attack/release + accents)`,
      suite: idx === 0 || idx === 3 ? 'quick' : 'full',
      sampleRate: 48000,
      totalSamples: 24000,
      blockSizes: [128],
      signal: 'sine_stereo',
      params: {
        bpm: 120,
        division: '1/16',
        length: 8,
        gate: 0.72,
        attackMs: 12,
        releaseMs: 28,
        shape,
        depth: 0.92,
        mix: 0.88,
        outputDb: 1.5,
      },
      patterns: {
        A: {
          L: makeSteps([
            { i: 0, lvl: 1.0 },
            { i: 2, lvl: 0.5, tie: true },
            { i: 3, lvl: 0.9 },
            { i: 5, lvl: 0.75, gate: 0.35 },
            { i: 7, lvl: 1.0, rat: 3 },
          ]),
        },
      },
    });
  });

  // P09: Ratchets x2, x3, x4 + step gate overrides
  scenarios.push({
    id: 'P09',
    name: 'Ratchets x2/x3/x4 with per-step gateOverride',
    suite: 'quick',
    sampleRate: 48000,
    totalSamples: 24000,
    blockSizes: [128],
    signal: 'chirp',
    params: { bpm: 120, division: '1/8', length: 4, gate: 0.5, attackMs: 0.8, releaseMs: 1.2, depth: 1, mix: 1 },
    patterns: {
      A: {
        L: makeSteps([
          { i: 0, rat: 2, gate: 0.6 },
          { i: 1, rat: 3, gate: 0.45 },
          { i: 2, rat: 4, gate: 0.7 },
          { i: 3, rat: 1, gate: 0.9 },
        ]),
      },
    },
  });

  // P10..P12: Stereo modes (offset, inverse, independent)
  const stereoCases: Array<{ id: string; mode: StereoMode; offset: number }> = [
    { id: 'P10', mode: 'offset', offset: 3 },
    { id: 'P11', mode: 'inverse', offset: 0 },
    { id: 'P12', mode: 'independent', offset: 0 },
  ];
  for (const sc of stereoCases) {
    scenarios.push({
      id: sc.id,
      name: `Stereo mode: ${sc.mode}${sc.offset ? ` (offset=${sc.offset})` : ''}`,
      suite: 'quick',
      sampleRate: 48000,
      totalSamples: 24000,
      blockSizes: [128],
      signal: 'asymmetric_stereo',
      params: {
        bpm: 128,
        division: '1/16',
        length: 8,
        gate: 0.68,
        attackMs: 3.0,
        releaseMs: 8.0,
        depth: 0.95,
        mix: 0.9,
        stereoMode: sc.mode,
        stereoOffset: sc.offset,
      },
      patterns: {
        A: {
          L: makeSteps([
            { i: 0, tie: true },
            { i: 1 },
            { i: 4, rat: 2 },
            { i: 6, lvl: 0.6 },
          ]),
          R: makeSteps([
            { i: 1, lvl: 0.9 },
            { i: 3, tie: true },
            { i: 4 },
            { i: 7, rat: 3 },
          ]),
        },
      },
    });
  }

  // P13: Mono-to-Stereo input fold + Offset stereo
  scenarios.push({
    id: 'P13',
    name: 'Mono-to-Stereo fold with Offset stereo modulation',
    suite: 'full',
    sampleRate: 48000,
    totalSamples: 16384,
    blockSizes: [128],
    signal: 'asymmetric_stereo',
    params: {
      bpm: 118,
      division: '1/16',
      length: 6,
      stereoMode: 'offset',
      stereoOffset: 2,
      monoToStereo: true,
      depth: 1,
      mix: 1,
    },
    patterns: { A: { L: makeSteps([{ i: 0 }, { i: 2 }, { i: 4 }]) } },
  });

  // P14: Odd pattern lengths (7 steps) + heavy Swing 66.67%
  scenarios.push({
    id: 'P14',
    name: 'Odd 7-step pattern with 66.67% triplet swing',
    suite: 'quick',
    sampleRate: 48000,
    totalSamples: 32000,
    blockSizes: [128],
    signal: 'sine_stereo',
    params: { bpm: 120, division: '1/16', length: 7, swing: 2 / 3, gate: 0.65, depth: 1, mix: 1 },
    patterns: {
      A: {
        L: makeSteps([
          { i: 0 },
          { i: 1, lvl: 0.6 },
          { i: 3, tie: true },
          { i: 4 },
          { i: 6, rat: 2 },
        ]),
      },
    },
  });

  // P15..P20: All 6 A/B Chain Modes (A, B, AB, AABB, AAAB, ABBA) with mid-chain param updates!
  const chainModes: ChainMode[] = ['A', 'B', 'AB', 'AABB', 'AAAB', 'ABBA'];
  chainModes.forEach((mode, idx) => {
    scenarios.push({
      id: `P${15 + idx}`,
      name: `Chain mode ${mode} with mid-chain parameter automation`,
      suite: mode === 'AB' || mode === 'ABBA' ? 'quick' : 'full',
      sampleRate: 48000,
      totalSamples: 48000, // 4 cycles of len=2 @ 120 BPM 1/16 (12000 samples/cycle)
      blockSizes: [128],
      signal: 'sine_stereo',
      params: { bpm: 120, division: '1/16', length: 2, chainMode: mode, gate: 0.7, depth: 1, mix: 1 },
      patterns: {
        A: { L: makeSteps([{ i: 0, lvl: 1.0 }]) },
        B: { L: makeSteps([{ i: 1, lvl: 0.55 }]) },
      },
      events: [
        { atSample: 6000, type: 'param', params: { chainMode: mode, depth: 0.85 } },
        { atSample: 18000, type: 'param', params: { chainMode: mode, gate: 0.55 } },
        { atSample: 30000, type: 'param', params: { chainMode: mode, depth: 1.0 } },
      ],
    });
  });

  // P21: Quantized vs Immediate manual bank switch
  scenarios.push({
    id: 'P21',
    name: 'Quantized bank switch at cycle boundary + immediate bank switch',
    suite: 'quick',
    sampleRate: 48000,
    totalSamples: 48000,
    blockSizes: [128],
    signal: 'dc',
    params: { bpm: 120, division: '1/16', length: 2, chainMode: 'A', quantizeBankSwitch: true, depth: 1, mix: 1 },
    patterns: {
      A: { L: makeSteps([{ i: 0, lvl: 1.0 }]) },
      B: { L: makeSteps([{ i: 0, lvl: 0.4 }, { i: 1, lvl: 0.7 }]) },
    },
    events: [
      { atSample: 4000, type: 'bank', bank: 'B', forceImmediate: false }, // waits for sample 12000
      { atSample: 8000, type: 'param', params: { chainMode: 'A', depth: 0.9 } }, // must NOT clobber pending B
      { atSample: 28000, type: 'bank', bank: 'A', forceImmediate: true }, // switches immediately
    ],
  });

  // P22: Transport events (Play -> Pause -> Play -> Restart -> Stop -> Play -> Panic -> ReleasePanic)
  scenarios.push({
    id: 'P22',
    name: 'Transport lifecycle (Play/Pause/Restart/Stop/Panic/ReleasePanic)',
    suite: 'quick',
    sampleRate: 48000,
    totalSamples: 32000,
    blockSizes: [128],
    signal: 'sine_stereo',
    params: { bpm: 120, division: '1/16', length: 4, gate: 0.8, depth: 1, mix: 1 },
    patterns: { A: { L: makeSteps([{ i: 0 }, { i: 2 }]) } },
    events: [
      { atSample: 4096, type: 'pause' },
      { atSample: 8192, type: 'play' },
      { atSample: 12288, type: 'restart' },
      { atSample: 16384, type: 'stop' },
      { atSample: 20480, type: 'play' },
      { atSample: 24576, type: 'panic' },
      { atSample: 28672, type: 'releasePanic' },
    ],
  });

  // P23: Bypass smooth crossfade ON -> OFF + live step edit + live BPM shift
  scenarios.push({
    id: 'P23',
    name: 'Live BPM change, live step edit, and smooth Bypass toggle',
    suite: 'quick',
    sampleRate: 48000,
    totalSamples: 32000,
    blockSizes: [128],
    signal: 'chirp',
    params: { bpm: 110, division: '1/16', length: 8, depth: 0.95, mix: 0.9, outputDb: -2.0 },
    patterns: { A: { L: makeSteps([{ i: 0 }, { i: 2 }, { i: 4 }, { i: 6 }]) } },
    events: [
      { atSample: 6000, type: 'param', params: { bpm: 147.5, outputDb: 3.0 } },
      { atSample: 12000, type: 'param', params: { bypass: true } },
      {
        atSample: 16000,
        type: 'step',
        bank: 'A',
        channel: 'L',
        stepIndex: 1,
        step: { enabled: true, tieToNext: false, level: 0.85, ratchet: 3, gateOverride: 0.5 },
      },
      { atSample: 20000, type: 'param', params: { bypass: false } },
    ],
  });

  // P24: All 9 musical divisions (in full, subset in quick)
  DIVISION_LIST.forEach((div: DivisionId, idx: number) => {
    scenarios.push({
      id: `P24_${idx}`,
      name: `Division ${div} @ 123.4 BPM`,
      suite: div === '1/16T' || div === '1/8D' ? 'quick' : 'full',
      sampleRate: 48000,
      totalSamples: 16384,
      blockSizes: [128],
      signal: 'sine_stereo',
      params: { bpm: 123.4, division: div, length: 5, swing: 0.54, gate: 0.62, depth: 1, mix: 1 },
      patterns: { A: { L: makeSteps([{ i: 0 }, { i: 2, tie: true }, { i: 3 }, { i: 4 }]) } },
    });
  });

  // P25..P29: All 5 non-integer BPMs (73.7, 91.3, 123.4, 137.9, 179.5)
  const nonIntBpms = [73.7, 91.3, 123.4, 137.9, 179.5];
  nonIntBpms.forEach((bpm, idx) => {
    scenarios.push({
      id: `P${25 + idx}`,
      name: `Non-integer BPM ${bpm} (1/16T, 7-step, swing 57%)`,
      suite: idx === 2 ? 'quick' : 'full',
      sampleRate: 48000,
      totalSamples: 24000,
      blockSizes: [128],
      signal: 'noise_prng',
      params: { bpm, division: '1/16T', length: 7, swing: 0.57, gate: 0.65, depth: 0.9, mix: 0.95 },
      patterns: { A: { L: makeSteps([{ i: 0 }, { i: 2 }, { i: 4, tie: true }, { i: 5 }]) } },
    });
  });

  // P30..P32: Multi-sample-rate (44.1k, 48k, 96k)
  const srs = [44100, 48000, 96000];
  srs.forEach((sr, idx) => {
    scenarios.push({
      id: `P${30 + idx}`,
      name: `Sample rate ${sr} Hz (123.4 BPM, 1/16T, independent stereo)`,
      suite: sr === 44100 || sr === 96000 ? 'quick' : 'full',
      sampleRate: sr,
      totalSamples: Math.floor(sr * 0.5),
      blockSizes: [128],
      signal: 'sine_stereo',
      params: {
        bpm: 123.4,
        division: '1/16T',
        length: 12,
        swing: 0.55,
        stereoMode: 'independent',
        depth: 0.9,
        mix: 0.85,
      },
      patterns: {
        A: {
          L: FACTORY_PRESETS[15].patterns.A.L,
          R: FACTORY_PRESETS[15].patterns.A.R,
        },
      },
    });
  });

  // P33..P36: Block-size invariance matrix (1, 16, 32, 64, 127, 256, 257, 512, 1024 + variable)
  const blockSizeGroups: Array<{ id: string; name: string; sizes: number[]; suite: 'quick' | 'full' }> = [
    { id: 'P33', name: 'Block size = 1 sample (per-sample invocation)', sizes: [1], suite: 'full' },
    { id: 'P34', name: 'Irregular prime block sizes (16, 127, 257)', sizes: [16, 127, 257], suite: 'quick' },
    { id: 'P35', name: 'Power-of-two block sizes (32, 64, 256, 512, 1024)', sizes: [32, 64, 256, 512, 1024], suite: 'full' },
    { id: 'P36', name: 'Variable mixed block sizes (1, 7, 32, 127, 64, 257, 512, 13)', sizes: [1, 7, 32, 127, 64, 257, 512, 13], suite: 'quick' },
  ];
  for (const bg of blockSizeGroups) {
    scenarios.push({
      id: bg.id,
      name: bg.name,
      suite: bg.suite,
      sampleRate: 48000,
      totalSamples: 12000,
      blockSizes: bg.sizes,
      signal: 'asymmetric_stereo',
      params: FACTORY_PRESETS[15].params,
      patterns: {
        A: { L: FACTORY_PRESETS[15].patterns.A.L, R: FACTORY_PRESETS[15].patterns.A.R },
        B: { L: FACTORY_PRESETS[15].patterns.B.L, R: FACTORY_PRESETS[15].patterns.B.R },
      },
    });
  }

  // P37: NaN / Infinity audio input resilience
  scenarios.push({
    id: 'P37',
    name: 'NaN / +Inf / -Inf input sanitization parity',
    suite: 'quick',
    sampleRate: 48000,
    totalSamples: 4096,
    blockSizes: [128],
    signal: 'nan_inf_stress',
    params: { bpm: 120, division: '1/16', length: 4, depth: 1, mix: 1, outputDb: 0 },
    patterns: { A: { L: makeSteps([{ i: 0 }, { i: 1 }, { i: 2 }, { i: 3 }]) } },
  });

  // P38_01..P38_16: ALL 16 Factory Presets — FULL suite covers >= 2 full cycles
  // (and >= chainLength + 1 cycles when chained so full sequence + wrap-back are tested).
  FACTORY_PRESETS.forEach((preset, idx) => {
    const tag = String(idx + 1).padStart(2, '0');
    const sr = 48000;
    const mult = DIVISION_MULTIPLIERS[preset.params.division] ?? 0.25;
    const cycleSamples = (60.0 / preset.params.bpm) * mult * preset.params.length * sr;
    const chainLen = CHAIN_SEQUENCES[preset.params.chainMode]?.length ?? 1;
    const requiredCycles = chainLen > 1 ? Math.max(2, chainLen + 1) : 2;
    const fullSamples = Math.ceil(cycleSamples * requiredCycles);
    scenarios.push({
      id: `P38_${tag}`,
      name: `Factory Preset ${tag}: ${preset.name} (${requiredCycles} cycles)`,
      suite: idx === 0 || idx === 2 || idx === 15 ? 'quick' : 'full',
      sampleRate: sr,
      totalSamples: fullSamples,
      quickTotalSamples: 24000,
      blockSizes: [128],
      signal: idx % 2 === 0 ? 'sine_stereo' : 'noise_prng',
      params: preset.params,
      patterns: {
        A: { L: preset.patterns.A.L, R: preset.patterns.A.R },
        B: { L: preset.patterns.B.L, R: preset.patterns.B.R },
      },
    });
  });

  // P39: Smoothers NOT snapped (verify exact exponential attack of depth/mix/output/bypass smoothers from startup)
  scenarios.push({
    id: 'P39',
    name: 'Unsnapped parameter smoothers ramp parity from sample 0',
    suite: 'quick',
    sampleRate: 48000,
    totalSamples: 8192,
    blockSizes: [128],
    signal: 'dc',
    params: { bpm: 120, division: '1/16', length: 4, depth: 0.75, mix: 0.65, outputDb: 4.5, gate: 0.8 },
    patterns: { A: { L: makeSteps([{ i: 0 }, { i: 1 }]) } },
    snapSmoothers: false,
    startPlaying: true,
  });

  // P40: Impulse train + extreme short attack/release (0.1 ms) + extreme gate (1% and 100%)
  scenarios.push({
    id: 'P40',
    name: 'Extreme envelope bounds (0.1 ms att/rel, 1% & 100% gate, impulse train)',
    suite: 'full',
    sampleRate: 48000,
    totalSamples: 16384,
    blockSizes: [128],
    signal: 'impulse_train',
    params: { bpm: 240, division: '1/32', length: 4, gate: 0.01, attackMs: 0.1, releaseMs: 0.1, depth: 1, mix: 1 },
    patterns: {
      A: {
        L: makeSteps([
          { i: 0, gate: 0.01 },
          { i: 1, gate: 1.0 },
          { i: 2, rat: 4, gate: 0.05 },
          { i: 3, tie: false, lvl: 0.25 },
        ]),
      },
    },
  });

  return scenarios;
}
