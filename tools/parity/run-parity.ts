#!/usr/bin/env node
/**
 * Two-Layer Parity Harness for MORSE M1 / M1.5 (GeaStack DSP Optimization Lab).
 *
 * Layer A — Current TypeScript DSP vs Current GeaStack-compiled C++20 DSP.
 * Layer B — Current Optimized DSP vs Immutable M1 Baseline Reference
 *           (SHA-256 bitwise hashes + optional local binary float32 vectors for exact maxAbs/RMS).
 *
 * Enforces strict tolerances (NEVER relaxed):
 *   - maxAbsError <= 1e-5
 *   - rmsError    <= 1e-6
 *   - Exact final clock step, cycle count, playing bank, pending bank, chain position, transport state
 *   - Zero NaN/Inf outputs
 *
 * Usage:
 *   node --import tsx tools/parity/run-parity.ts [--suite quick|full] [--config release|o2|debug|san]
 *     [--capture-m1-baseline] [--out-tag <tag>] [--binary <path>]
 */

import { execFileSync } from 'node:child_process';
import crypto from 'node:crypto';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { Clock } from '../../src/dsp/Clock';
import {
  ChainMode,
  DIVISION_LIST,
  DivisionId,
  DspParameters,
  EnvelopeShape,
  StereoMode,
} from '../../src/dsp/DspTypes';
import { MorseProcessor } from '../../src/dsp/MorseProcessor';
import {
  PARAM_ATTACK_MS,
  PARAM_BPM,
  PARAM_BYPASS,
  PARAM_CHAIN_MODE,
  PARAM_DEPTH,
  PARAM_DIVISION,
  PARAM_GATE,
  PARAM_LENGTH,
  PARAM_MIX,
  PARAM_MONO_TO_STEREO,
  PARAM_OUTPUT_DB,
  PARAM_QUANTIZE_BANK_SWITCH,
  PARAM_RELEASE_MS,
  PARAM_SHAPE,
  PARAM_STEREO_MODE,
  PARAM_STEREO_OFFSET,
  PARAM_SWING,
} from '../geastack/morse_native_entry';
import { generateTestSignal } from '../fixtures/signals';
import { ParityEvent, ParityScenario, buildParityScenarios } from './scenarios';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');
const VECTORS_DIR = path.join(ROOT, 'tools', 'parity', 'vectors');
const REPORTS_DIR = path.join(ROOT, 'tools', 'parity', 'reports');
const BASELINE_MANIFEST = path.join(ROOT, 'tools', 'parity', 'm1-baseline-reference.json');
const BASELINE_VEC_DIR = path.join(ROOT, 'tools', 'parity', 'm1-baseline-vectors');

const MAX_ABS_TOL = 1e-5;
const RMS_TOL = 1e-6;

function getArg(flag: string, fallback: string): string {
  const idx = process.argv.indexOf(flag);
  if (idx !== -1 && idx + 1 < process.argv.length) return process.argv[idx + 1];
  return fallback;
}

const suite = getArg('--suite', 'quick') as 'quick' | 'full';
const config = getArg('--config', 'release');
const outTag = getArg('--out-tag', '');
const customBinary = getArg('--binary', '');
const captureBaseline = process.argv.includes('--capture-m1-baseline');
const forceOverwriteBaseline = process.argv.includes('--force-overwrite-baseline');

const parityBin = customBinary
  ? path.resolve(ROOT, customBinary)
  : path.join(ROOT, 'native', 'build', config, 'bin', 'morse_native_parity');

if (!captureBaseline && !fs.existsSync(parityBin)) {
  console.error(`[parity] Missing native binary: ${parityBin}`);
  console.error(`[parity] Run \`node tools/geastack/build.mjs --config ${config}\` first.`);
  process.exit(1);
}

if (captureBaseline && fs.existsSync(BASELINE_MANIFEST) && !forceOverwriteBaseline) {
  console.error(
    `[parity] Refusing to overwrite immutable M1 baseline ${path.relative(ROOT, BASELINE_MANIFEST)}.`
  );
  console.error('[parity] Pass --force-overwrite-baseline only if intentionally regenerating.');
  process.exit(1);
}

fs.mkdirSync(VECTORS_DIR, { recursive: true });
fs.mkdirSync(REPORTS_DIR, { recursive: true });
if (captureBaseline) {
  fs.mkdirSync(BASELINE_VEC_DIR, { recursive: true });
}

function divisionToIdx(d: DivisionId): number {
  const i = DIVISION_LIST.indexOf(d);
  return i >= 0 ? i : 4;
}

function shapeToIdx(s: EnvelopeShape): number {
  if (s === 'linear') return 0;
  if (s === 'smooth') return 1;
  if (s === 'exponential') return 2;
  if (s === 'optical') return 3;
  return 1;
}

function stereoModeToIdx(m: StereoMode): number {
  if (m === 'linked') return 0;
  if (m === 'offset') return 1;
  if (m === 'inverse') return 2;
  if (m === 'independent') return 3;
  return 0;
}

function chainModeToIdx(c: ChainMode): number {
  if (c === 'A') return 0;
  if (c === 'B') return 1;
  if (c === 'AB') return 2;
  if (c === 'AABB') return 3;
  if (c === 'AAAB') return 4;
  if (c === 'ABBA') return 5;
  return 0;
}

function emitParamLines(lines: string[], params: Partial<DspParameters>): void {
  if (params.bpm !== undefined) lines.push(`PARAM ${PARAM_BPM} ${params.bpm}`);
  if (params.division !== undefined) lines.push(`PARAM ${PARAM_DIVISION} ${divisionToIdx(params.division)}`);
  if (params.length !== undefined) lines.push(`PARAM ${PARAM_LENGTH} ${params.length}`);
  if (params.swing !== undefined) lines.push(`PARAM ${PARAM_SWING} ${params.swing}`);
  if (params.gate !== undefined) lines.push(`PARAM ${PARAM_GATE} ${params.gate}`);
  if (params.attackMs !== undefined) lines.push(`PARAM ${PARAM_ATTACK_MS} ${params.attackMs}`);
  if (params.releaseMs !== undefined) lines.push(`PARAM ${PARAM_RELEASE_MS} ${params.releaseMs}`);
  if (params.depth !== undefined) lines.push(`PARAM ${PARAM_DEPTH} ${params.depth}`);
  if (params.shape !== undefined) lines.push(`PARAM ${PARAM_SHAPE} ${shapeToIdx(params.shape)}`);
  if (params.outputDb !== undefined) lines.push(`PARAM ${PARAM_OUTPUT_DB} ${params.outputDb}`);
  if (params.mix !== undefined) lines.push(`PARAM ${PARAM_MIX} ${params.mix}`);
  if (params.stereoMode !== undefined) lines.push(`PARAM ${PARAM_STEREO_MODE} ${stereoModeToIdx(params.stereoMode)}`);
  if (params.stereoOffset !== undefined) lines.push(`PARAM ${PARAM_STEREO_OFFSET} ${params.stereoOffset}`);
  if (params.bypass !== undefined) lines.push(`PARAM ${PARAM_BYPASS} ${params.bypass ? 1 : 0}`);
  if (params.monoToStereo !== undefined) lines.push(`PARAM ${PARAM_MONO_TO_STEREO} ${params.monoToStereo ? 1 : 0}`);
  if (params.chainMode !== undefined) lines.push(`PARAM ${PARAM_CHAIN_MODE} ${chainModeToIdx(params.chainMode)}`);
  if (params.quantizeBankSwitch !== undefined) {
    lines.push(`PARAM ${PARAM_QUANTIZE_BANK_SWITCH} ${params.quantizeBankSwitch ? 1 : 0}`);
  }
}

function writeF32(filePath: string, arr: Float32Array): void {
  const buf = Buffer.from(arr.buffer, arr.byteOffset, arr.byteLength);
  fs.writeFileSync(filePath, buf);
}

function readF32(filePath: string): Float32Array {
  const buf = fs.readFileSync(filePath);
  const out = new Float32Array(buf.byteLength / 4);
  Buffer.from(out.buffer).set(buf);
  return out;
}

function sha256F32(arr: Float32Array): string {
  const buf = Buffer.from(arr.buffer, arr.byteOffset, arr.byteLength);
  return crypto.createHash('sha256').update(buf).digest('hex');
}

function compareStereoBuffers(
  aL: Float32Array,
  aR: Float32Array,
  bL: Float32Array,
  bR: Float32Array,
  n: number
) {
  const bitsAL = new Uint32Array(aL.buffer, aL.byteOffset, n);
  const bitsAR = new Uint32Array(aR.buffer, aR.byteOffset, n);
  const bitsBL = new Uint32Array(bL.buffer, bL.byteOffset, n);
  const bitsBR = new Uint32Array(bR.buffer, bR.byteOffset, n);

  let maxAbs = 0;
  let sumSq = 0;
  let bitDiffs = 0;
  let nonFinite = 0;

  for (let i = 0; i < n; i++) {
    const al = aL[i];
    const ar = aR[i];
    const bl = bL[i];
    const br = bR[i];
    if (!Number.isFinite(al) || !Number.isFinite(ar) || !Number.isFinite(bl) || !Number.isFinite(br)) {
      nonFinite++;
    }
    const dl = Math.abs(al - bl);
    const dr = Math.abs(ar - br);
    if (dl > maxAbs) maxAbs = dl;
    if (dr > maxAbs) maxAbs = dr;
    sumSq += dl * dl + dr * dr;
    if (bitsAL[i] !== bitsBL[i] || bitsAR[i] !== bitsBR[i]) {
      bitDiffs++;
    }
  }
  const rms = Math.sqrt(sumSq / (n * 2));
  return { maxAbs, rms, bitDiffs, nonFinite };
}

interface DspFinalState {
  currentStep: number;
  cycleCount: number;
  stepPhase: number;
  playingBank: number;
  pendingBank: number;
  chainPosition: number;
  transportState: number;
}

interface BaselineEntry {
  id: string;
  name: string;
  sampleRate: number;
  totalSamples: number;
  sha256L: string;
  sha256R: string;
  state: DspFinalState;
}

interface BaselineManifest {
  capturedAt: string;
  baselineLabel: string;
  totalScenarios: number;
  totalStereoSamples: number;
  entries: Record<string, BaselineEntry>;
}

interface LayerBResult {
  status: 'BIT_EXACT' | 'PASS_WITHIN_TOL' | 'FAIL' | 'NOT_IN_BASELINE' | 'PARTIAL_LENGTH';
  sha256Match: boolean;
  maxAbsError: number | null;
  rmsError: number | null;
  bitwiseDiffSamples: number | null;
  stateMatch: boolean;
  detail?: string;
}

interface ScenarioReport {
  id: string;
  name: string;
  sampleRate: number;
  totalSamples: number;
  blockSizes: number[];
  status: 'BIT_EXACT' | 'PASS_WITHIN_TOL' | 'FAIL';
  maxAbsError: number;
  rmsError: number;
  bitwiseDiffSamples: number;
  nonFiniteCount: number;
  stateMatch: boolean;
  stateDiffDetail?: string;
  layerB?: LayerBResult;
}

function executeTsScenario(sc: ParityScenario, totalSamples: number) {
  const { inL, inR } = generateTestSignal(sc.signal, totalSamples, sc.sampleRate);
  const tsOutL = new Float32Array(totalSamples);
  const tsOutR = new Float32Array(totalSamples);

  const dsp = new MorseProcessor(sc.sampleRate);
  const scriptLines: string[] = [];
  scriptLines.push(`INIT ${sc.sampleRate} ${totalSamples}`);

  dsp.applyParameters(sc.params);
  emitParamLines(scriptLines, sc.params);

  const loadPattern = (bank: 'A' | 'B', ch: 'L' | 'R', steps: typeof sc.patterns.A.L) => {
    const bankIdx = bank === 'B' ? 1 : 0;
    const chIdx = ch === 'R' ? 1 : 0;
    dsp.setPatternSteps(bank, ch, steps);
    scriptLines.push(`CLEAR ${bankIdx} ${chIdx}`);
    for (let i = 0; i < steps.length; i++) {
      const s = steps[i];
      scriptLines.push(
        `STEP ${bankIdx} ${chIdx} ${i} ${s.enabled ? 1 : 0} ${s.tieToNext ? 1 : 0} ${s.level} ${s.ratchet} ${s.gateOverride === null ? -1 : s.gateOverride}`
      );
    }
  };

  loadPattern('A', 'L', sc.patterns.A.L);
  if (sc.patterns.A.R) loadPattern('A', 'R', sc.patterns.A.R);
  if (sc.patterns.B?.L) loadPattern('B', 'L', sc.patterns.B.L);
  if (sc.patterns.B?.R) loadPattern('B', 'R', sc.patterns.B.R);

  if (sc.startPlaying !== false) {
    dsp.play();
    scriptLines.push('PLAY');
  }
  if (sc.snapSmoothers !== false) {
    dsp.snapSmoothers();
    scriptLines.push('SNAP');
  }

  const events = [...(sc.events ?? [])].sort((a, b) => a.atSample - b.atSample);
  let evIdx = 0;
  let cursor = 0;
  let bsIdx = 0;

  const applyEvent = (ev: ParityEvent) => {
    if (ev.type === 'param') {
      dsp.applyParameters(ev.params);
      emitParamLines(scriptLines, ev.params);
    } else if (ev.type === 'bank') {
      dsp.selectBank(ev.bank, ev.forceImmediate);
      scriptLines.push(`BANK ${ev.bank === 'B' ? 1 : 0} ${ev.forceImmediate ? 1 : 0}`);
    } else if (ev.type === 'play') {
      dsp.play();
      scriptLines.push('PLAY');
    } else if (ev.type === 'pause') {
      dsp.pause();
      scriptLines.push('PAUSE');
    } else if (ev.type === 'stop') {
      dsp.stop();
      scriptLines.push('STOP');
    } else if (ev.type === 'reset') {
      dsp.reset();
      scriptLines.push('RESET');
    } else if (ev.type === 'restart') {
      dsp.restartPattern();
      scriptLines.push('RESTART');
    } else if (ev.type === 'panic') {
      dsp.triggerPanic();
      scriptLines.push('PANIC');
    } else if (ev.type === 'releasePanic') {
      dsp.releasePanic();
      scriptLines.push('RELEASE_PANIC');
    } else if (ev.type === 'step') {
      const bankSteps = sc.patterns[ev.bank]?.[ev.channel] ?? sc.patterns.A.L;
      const cloned = bankSteps.map((s) => ({ ...s }));
      cloned[ev.stepIndex] = { ...ev.step };
      dsp.setPatternSteps(ev.bank, ev.channel, cloned);
      scriptLines.push(
        `STEP ${ev.bank === 'B' ? 1 : 0} ${ev.channel === 'R' ? 1 : 0} ${ev.stepIndex} ${ev.step.enabled ? 1 : 0} ${ev.step.tieToNext ? 1 : 0} ${ev.step.level} ${ev.step.ratchet} ${ev.step.gateOverride === null ? -1 : ev.step.gateOverride}`
      );
    }
  };

  while (cursor < totalSamples) {
    while (evIdx < events.length && events[evIdx].atSample <= cursor) {
      applyEvent(events[evIdx++]);
    }
    const nextEventAt = evIdx < events.length ? events[evIdx].atSample : totalSamples;
    const requested = sc.blockSizes[bsIdx % sc.blockSizes.length];
    bsIdx++;
    const n = Math.min(requested, nextEventAt - cursor, totalSamples - cursor);
    if (n <= 0) break;

    dsp.processBlock(
      inL.subarray(cursor, cursor + n),
      inR.subarray(cursor, cursor + n),
      tsOutL.subarray(cursor, cursor + n),
      tsOutR.subarray(cursor, cursor + n),
      n
    );
    scriptLines.push(`PROCESS ${n}`);
    cursor += n;
  }

  const tsTransport =
    dsp.getTransportState() === 'playing' ? 1 : dsp.getTransportState() === 'paused' ? 2 : 0;
  const tsPending =
    dsp.sequencer.getPendingBank() === null
      ? -1
      : dsp.sequencer.getPendingBank() === 'B'
        ? 1
        : 0;
  const tsPlaying = dsp.sequencer.getPlayingBank() === 'B' ? 1 : 0;

  const tsState: DspFinalState = {
    currentStep: dsp.sequencer.clock.getCurrentStep(),
    cycleCount: dsp.sequencer.clock.getCycleCount(),
    stepPhase: dsp.sequencer.clock.getStepPhase(),
    playingBank: tsPlaying,
    pendingBank: tsPending,
    chainPosition: dsp.sequencer.getChainPosition(),
    transportState: tsTransport,
  };

  return { inL, inR, tsOutL, tsOutR, tsState, scriptLines };
}

function diffStates(a: DspFinalState, b: DspFinalState, labelA: string, labelB: string): string[] {
  const mismatches: string[] = [];
  if (a.currentStep !== b.currentStep) {
    mismatches.push(`step ${labelA}=${a.currentStep} ${labelB}=${b.currentStep}`);
  }
  if (a.cycleCount !== b.cycleCount) {
    mismatches.push(`cycles ${labelA}=${a.cycleCount} ${labelB}=${b.cycleCount}`);
  }
  if (Math.abs(a.stepPhase - b.stepPhase) > 1e-9) {
    mismatches.push(`phase ${labelA}=${a.stepPhase} ${labelB}=${b.stepPhase}`);
  }
  if (a.playingBank !== b.playingBank) {
    mismatches.push(`playingBank ${labelA}=${a.playingBank} ${labelB}=${b.playingBank}`);
  }
  if (a.pendingBank !== b.pendingBank) {
    mismatches.push(`pendingBank ${labelA}=${a.pendingBank} ${labelB}=${b.pendingBank}`);
  }
  if (a.chainPosition !== b.chainPosition) {
    mismatches.push(`chainPos ${labelA}=${a.chainPosition} ${labelB}=${b.chainPosition}`);
  }
  if (a.transportState !== b.transportState) {
    mismatches.push(`transport ${labelA}=${a.transportState} ${labelB}=${b.transportState}`);
  }
  return mismatches;
}

// Mode 1: Capture Immutable M1 Baseline Reference
if (captureBaseline) {
  const allScenarios = buildParityScenarios();
  console.log(`[parity] Capturing immutable M1 baseline reference for ${allScenarios.length} scenarios...`);
  const entries: Record<string, BaselineEntry> = {};
  let totalFrames = 0;
  const t0 = performance.now();

  for (const sc of allScenarios) {
    const { tsOutL, tsOutR, tsState } = executeTsScenario(sc, sc.totalSamples);
    const sha256L = sha256F32(tsOutL);
    const sha256R = sha256F32(tsOutR);
    writeF32(path.join(BASELINE_VEC_DIR, `${sc.id}.outL.f32`), tsOutL);
    writeF32(path.join(BASELINE_VEC_DIR, `${sc.id}.outR.f32`), tsOutR);
    entries[sc.id] = {
      id: sc.id,
      name: sc.name,
      sampleRate: sc.sampleRate,
      totalSamples: sc.totalSamples,
      sha256L,
      sha256R,
      state: tsState,
    };
    totalFrames += sc.totalSamples;
  }

  const manifest: BaselineManifest = {
    capturedAt: new Date().toISOString(),
    baselineLabel: 'M1-canonical-pre-M1.5',
    totalScenarios: allScenarios.length,
    totalStereoSamples: totalFrames,
    entries,
  };
  fs.writeFileSync(BASELINE_MANIFEST, JSON.stringify(manifest, null, 2) + '\n', 'utf8');
  console.log(
    `[parity] Captured ${allScenarios.length} scenarios (${totalFrames.toLocaleString('en-US')} stereo frames) in ${((performance.now() - t0) / 1000).toFixed(2)}s -> ${path.relative(ROOT, BASELINE_MANIFEST)}`
  );
  process.exit(0);
}

// Load immutable M1 baseline manifest if available
let baselineManifest: BaselineManifest | null = null;
if (fs.existsSync(BASELINE_MANIFEST)) {
  baselineManifest = JSON.parse(fs.readFileSync(BASELINE_MANIFEST, 'utf8')) as BaselineManifest;
}

function runScenario(sc: ParityScenario): ScenarioReport {
  const totalSamples = suite === 'quick' && sc.quickTotalSamples ? sc.quickTotalSamples : sc.totalSamples;
  const { inL, inR, tsOutL, tsOutR, tsState, scriptLines } = executeTsScenario(sc, totalSamples);

  // Layer A: Run C++ parity binary
  const prefix = path.join(VECTORS_DIR, `${sc.id}_${config}`);
  const scriptPath = `${prefix}.script`;
  const inLPath = `${prefix}.inL.f32`;
  const inRPath = `${prefix}.inR.f32`;
  const outLPath = `${prefix}.outL.f32`;
  const outRPath = `${prefix}.outR.f32`;
  const statePath = `${prefix}.state.json`;

  fs.writeFileSync(scriptPath, scriptLines.join('\n') + '\n', 'utf8');
  writeF32(inLPath, inL);
  writeF32(inRPath, inR);

  execFileSync(
    parityBin,
    [
      '--script',
      scriptPath,
      '--in-l',
      inLPath,
      '--in-r',
      inRPath,
      '--out-l',
      outLPath,
      '--out-r',
      outRPath,
      '--state-out',
      statePath,
    ],
    { cwd: ROOT, stdio: ['ignore', 'pipe', 'pipe'] }
  );

  const cppOutL = readF32(outLPath);
  const cppOutR = readF32(outRPath);
  const cppState = JSON.parse(fs.readFileSync(statePath, 'utf8')) as DspFinalState;

  const cmpA = compareStereoBuffers(tsOutL, tsOutR, cppOutL, cppOutR, totalSamples);
  const stateMismatches = diffStates(tsState, cppState, 'TS', 'CPP');
  const stateMatch = stateMismatches.length === 0;

  let status: 'BIT_EXACT' | 'PASS_WITHIN_TOL' | 'FAIL' = 'FAIL';
  if (cmpA.nonFinite === 0 && stateMatch && cmpA.maxAbs <= MAX_ABS_TOL && cmpA.rms <= RMS_TOL) {
    status = cmpA.bitDiffs === 0 && cmpA.maxAbs === 0 ? 'BIT_EXACT' : 'PASS_WITHIN_TOL';
  }

  // Layer B: Compare current output against immutable M1 baseline reference
  let layerB: LayerBResult | undefined;
  if (baselineManifest) {
    const baseEntry = baselineManifest.entries[sc.id];
    if (!baseEntry) {
      layerB = {
        status: 'NOT_IN_BASELINE',
        sha256Match: false,
        maxAbsError: null,
        rmsError: null,
        bitwiseDiffSamples: null,
        stateMatch: true,
      };
    } else if (baseEntry.totalSamples !== totalSamples) {
      // Quick suite runs a prefix of the full baseline; compare prefix if binary vectors exist
      const vecLPath = path.join(BASELINE_VEC_DIR, `${sc.id}.outL.f32`);
      const vecRPath = path.join(BASELINE_VEC_DIR, `${sc.id}.outR.f32`);
      if (fs.existsSync(vecLPath) && fs.existsSync(vecRPath)) {
        const refL = readF32(vecLPath);
        const refR = readF32(vecRPath);
        const cmpB = compareStereoBuffers(cppOutL, cppOutR, refL, refR, totalSamples);
        const bStatus =
          cmpB.nonFinite === 0 && cmpB.maxAbs <= MAX_ABS_TOL && cmpB.rms <= RMS_TOL
            ? cmpB.bitDiffs === 0 && cmpB.maxAbs === 0
              ? 'BIT_EXACT'
              : 'PASS_WITHIN_TOL'
            : 'FAIL';
        layerB = {
          status: bStatus,
          sha256Match: cmpB.bitDiffs === 0,
          maxAbsError: cmpB.maxAbs,
          rmsError: cmpB.rms,
          bitwiseDiffSamples: cmpB.bitDiffs,
          stateMatch: true,
          detail: `prefix ${totalSamples}/${baseEntry.totalSamples}`,
        };
      } else {
        layerB = {
          status: 'PARTIAL_LENGTH',
          sha256Match: false,
          maxAbsError: null,
          rmsError: null,
          bitwiseDiffSamples: null,
          stateMatch: true,
          detail: `quick ${totalSamples} vs baseline ${baseEntry.totalSamples}`,
        };
      }
    } else {
      const curShaL = sha256F32(cppOutL);
      const curShaR = sha256F32(cppOutR);
      const shaMatch = curShaL === baseEntry.sha256L && curShaR === baseEntry.sha256R;
      const bStateMismatches = diffStates(cppState, baseEntry.state, 'CUR', 'M1');
      const bStateMatch = bStateMismatches.length === 0;

      if (shaMatch && bStateMatch) {
        layerB = {
          status: 'BIT_EXACT',
          sha256Match: true,
          maxAbsError: 0,
          rmsError: 0,
          bitwiseDiffSamples: 0,
          stateMatch: true,
        };
      } else {
        const vecLPath = path.join(BASELINE_VEC_DIR, `${sc.id}.outL.f32`);
        const vecRPath = path.join(BASELINE_VEC_DIR, `${sc.id}.outR.f32`);
        if (fs.existsSync(vecLPath) && fs.existsSync(vecRPath)) {
          const refL = readF32(vecLPath);
          const refR = readF32(vecRPath);
          const cmpB = compareStereoBuffers(cppOutL, cppOutR, refL, refR, totalSamples);
          const bStatus =
            cmpB.nonFinite === 0 && bStateMatch && cmpB.maxAbs <= MAX_ABS_TOL && cmpB.rms <= RMS_TOL
              ? cmpB.bitDiffs === 0 && cmpB.maxAbs === 0
                ? 'BIT_EXACT'
                : 'PASS_WITHIN_TOL'
              : 'FAIL';
          layerB = {
            status: bStatus,
            sha256Match: shaMatch,
            maxAbsError: cmpB.maxAbs,
            rmsError: cmpB.rms,
            bitwiseDiffSamples: cmpB.bitDiffs,
            stateMatch: bStateMatch,
            detail: bStateMismatches.length ? bStateMismatches.join('; ') : undefined,
          };
        } else {
          layerB = {
            status: 'FAIL',
            sha256Match: false,
            maxAbsError: null,
            rmsError: null,
            bitwiseDiffSamples: null,
            stateMatch: bStateMatch,
            detail: bStateMismatches.length ? bStateMismatches.join('; ') : 'SHA-256 mismatch (no local .f32 vectors)',
          };
        }
      }
    }
  }

  for (const p of [scriptPath, inLPath, inRPath, outLPath, outRPath, statePath]) {
    fs.rmSync(p, { force: true });
  }

  return {
    id: sc.id,
    name: sc.name,
    sampleRate: sc.sampleRate,
    totalSamples,
    blockSizes: sc.blockSizes,
    status,
    maxAbsError: cmpA.maxAbs,
    rmsError: cmpA.rms,
    bitwiseDiffSamples: cmpA.bitDiffs,
    nonFiniteCount: cmpA.nonFinite,
    stateMatch,
    stateDiffDetail: stateMismatches.length ? stateMismatches.join('; ') : undefined,
    layerB,
  };
}

/**
 * Independent analytical clock calculation (does NOT call Clock's duration methods).
 * Verifies 10-minute (28,800,000 samples) drift against pure mathematical ground truth.
 */
function analyticalClockState(
  sr: number,
  bpm: number,
  divMultiplier: number,
  length: number,
  swing: number,
  totalSamples: number
) {
  const nominalStepSamples = (60.0 / bpm) * divMultiplier * sr;
  const cycleDurationSamples = nominalStepSamples * length;
  const exactTotalCycles = totalSamples / cycleDurationSamples;
  const expectedCycleCount = Math.floor(exactTotalCycles);
  const remSamplesInCycle = totalSamples - expectedCycleCount * cycleDurationSamples;

  let acc = 0.0;
  let expectedStep = 0;
  let expectedLocalSample = 0.0;
  let expectedStepDur = nominalStepSamples;
  for (let s = 0; s < length; s++) {
    const dur =
      length % 2 === 1 && s === length - 1
        ? nominalStepSamples
        : (s & 1) === 0
          ? 2.0 * nominalStepSamples * swing
          : 2.0 * nominalStepSamples * (1.0 - swing);
    if (remSamplesInCycle < acc + dur || s === length - 1) {
      expectedStep = s;
      expectedLocalSample = remSamplesInCycle - acc;
      expectedStepDur = dur;
      break;
    }
    acc += dur;
  }
  const expectedStepPhase = expectedLocalSample / expectedStepDur;
  return {
    cycleDurationSamples,
    exactTotalCycles,
    expectedCycleCount,
    expectedStep,
    expectedStepPhase,
  };
}

function runClockDriftAudit() {
  const sr = 48000;
  const bpm = 123.4;
  const division: DivisionId = '1/16T';
  const divMult = 0.25 * (2.0 / 3.0);
  const divIdx = divisionToIdx(division);
  const length = 7;
  const swing = 0.57;
  const totalSamples = 48000 * 600; // 10 minutes = 28,800,000 samples
  const blockSize = 512;

  const t0 = performance.now();
  const stdout = execFileSync(
    parityBin,
    [
      '--clock-drift',
      String(sr),
      String(bpm),
      String(divIdx),
      String(length),
      String(swing),
      String(totalSamples),
      String(blockSize),
    ],
    { cwd: ROOT, encoding: 'utf8' }
  );
  const cppMs = performance.now() - t0;
  const cpp = JSON.parse(stdout.trim());

  const t1 = performance.now();
  const clock = new Clock(sr, bpm, '1/16T', length, swing);
  for (let i = 0; i < totalSamples; i++) {
    clock.advanceSample();
  }
  const tsMs = performance.now() - t1;

  // Independent analytical reference (does NOT invoke Clock.getCycleDurationSamples)
  const analytical = analyticalClockState(sr, bpm, divMult, length, swing, totalSamples);
  const cppTotalCycles = cpp.cycleCount + cpp.cycleProgress;
  const tsVsCppPhaseDiff = Math.abs(clock.getStepPhase() - cpp.stepPhase);
  const cppVsAnalyticalCycles = Math.abs(cppTotalCycles - analytical.exactTotalCycles);
  const cppVsAnalyticalPhase = Math.abs(cpp.stepPhase - analytical.expectedStepPhase);

  const pass =
    clock.getCurrentStep() === cpp.currentStep &&
    clock.getCycleCount() === cpp.cycleCount &&
    cpp.currentStep === analytical.expectedStep &&
    cpp.cycleCount === analytical.expectedCycleCount &&
    tsVsCppPhaseDiff < 1e-12 &&
    cppVsAnalyticalCycles < 1e-6;

  return {
    pass,
    sampleRate: sr,
    bpm,
    division: '1/16T',
    length,
    swing,
    durationSeconds: 600,
    totalSamples,
    tsStep: clock.getCurrentStep(),
    cppStep: cpp.currentStep,
    analyticalStep: analytical.expectedStep,
    tsCycleCount: clock.getCycleCount(),
    cppCycleCount: cpp.cycleCount,
    analyticalCycleCount: analytical.expectedCycleCount,
    tsStepPhase: clock.getStepPhase(),
    cppStepPhase: cpp.stepPhase,
    analyticalStepPhase: analytical.expectedStepPhase,
    tsVsCppPhaseDiff,
    cppVsAnalyticalPhase,
    expectedCycles: analytical.exactTotalCycles,
    cppTotalCycles,
    cppVsAnalyticalCycles,
    cppRuntimeMs: Number(cppMs.toFixed(2)),
    tsClockRuntimeMs: Number(tsMs.toFixed(2)),
  };
}

// Execute suite
const allScenarios = buildParityScenarios();
const selected = suite === 'full' ? allScenarios : allScenarios.filter((s) => s.suite === 'quick');

console.log(
  `[parity] Running ${selected.length} scenarios (suite=${suite}, config=${config}, layerB=${baselineManifest ? 'ON' : 'OFF'}, maxAbs<=${MAX_ABS_TOL}, rms<=${RMS_TOL})`
);

const tStart = performance.now();
const results: ScenarioReport[] = [];
for (const sc of selected) {
  const rep = runScenario(sc);
  results.push(rep);
  const tagB = rep.layerB ? ` | vsM1=${rep.layerB.status}` : '';
  console.log(
    `  [${rep.status.padEnd(15)}] ${rep.id.padEnd(7)} maxAbs=${rep.maxAbsError.toExponential(2)} rms=${rep.rmsError.toExponential(2)} bitDiffs=${rep.bitwiseDiffSamples}${tagB} | ${rep.name}`
  );
  if (rep.stateDiffDetail) {
    console.log(`      LayerA state diff: ${rep.stateDiffDetail}`);
  }
  if (rep.layerB?.status === 'FAIL' && rep.layerB.detail) {
    console.log(`      LayerB diff: ${rep.layerB.detail}`);
  }
}

let clockDrift: ReturnType<typeof runClockDriftAudit> | null = null;
if (suite === 'full') {
  console.log('[parity] Running 10-minute (28,800,000 samples) long-run clock drift audit...');
  clockDrift = runClockDriftAudit();
  console.log(
    `  [${clockDrift.pass ? 'PASS' : 'FAIL'}] 10-min Clock Drift: step=${clockDrift.cppStep} (analytical=${clockDrift.analyticalStep}) cycles=${clockDrift.cppCycleCount} (analytical=${clockDrift.analyticalCycleCount}) tsVsCppPhaseDiff=${clockDrift.tsVsCppPhaseDiff.toExponential(3)} vsAnalyticalCycles=${clockDrift.cppVsAnalyticalCycles.toExponential(3)} (C++ ${(clockDrift.cppRuntimeMs / 1000).toFixed(2)}s)`
  );
}

const totalSec = (performance.now() - tStart) / 1000;
const bitExactCount = results.filter((r) => r.status === 'BIT_EXACT').length;
const withinTolCount = results.filter((r) => r.status === 'PASS_WITHIN_TOL').length;
const failCount = results.filter((r) => r.status === 'FAIL').length;
const worstMaxAbs = results.reduce((m, r) => Math.max(m, r.maxAbsError), 0);
const worstRms = results.reduce((m, r) => Math.max(m, r.rmsError), 0);
const totalSamplesCompared = results.reduce((s, r) => s + r.totalSamples, 0);

const layerBChecked = results.filter((r) => r.layerB && r.layerB.status !== 'NOT_IN_BASELINE' && r.layerB.status !== 'PARTIAL_LENGTH');
const layerBBitExact = layerBChecked.filter((r) => r.layerB!.status === 'BIT_EXACT').length;
const layerBWithinTol = layerBChecked.filter((r) => r.layerB!.status === 'PASS_WITHIN_TOL').length;
const layerBFail = layerBChecked.filter((r) => r.layerB!.status === 'FAIL').length;
const layerBWorstMaxAbs = layerBChecked.reduce((m, r) => Math.max(m, r.layerB!.maxAbsError ?? 0), 0);
const layerBWorstRms = layerBChecked.reduce((m, r) => Math.max(m, r.layerB!.rmsError ?? 0), 0);

const summary = {
  generatedAt: new Date().toISOString(),
  suite,
  config,
  outTag: outTag || undefined,
  tolerances: { maxAbsError: MAX_ABS_TOL, rmsError: RMS_TOL },
  totalScenarios: results.length,
  bitExactCount,
  withinTolCount,
  failCount,
  totalStereoSamplesCompared: totalSamplesCompared,
  worstMaxAbsError: worstMaxAbs,
  worstRmsError: worstRms,
  layerB: baselineManifest
    ? {
        baselineLabel: baselineManifest.baselineLabel,
        baselineCapturedAt: baselineManifest.capturedAt,
        checkedScenarios: layerBChecked.length,
        bitExactCount: layerBBitExact,
        withinTolCount: layerBWithinTol,
        failCount: layerBFail,
        worstMaxAbsError: layerBWorstMaxAbs,
        worstRmsError: layerBWorstRms,
      }
    : null,
  durationSec: Number(totalSec.toFixed(2)),
  clockDrift10Min: clockDrift,
  results,
};

const tagSuffix = outTag ? `-${outTag}` : '';
const jsonOut = path.join(REPORTS_DIR, `parity-${suite}-${config}${tagSuffix}.json`);
fs.writeFileSync(jsonOut, JSON.stringify(summary, null, 2) + '\n', 'utf8');

// M2.0.2: Also record run-scoped manifest-backed artifact when --run-id or MORSE_RUN_ID is set
const runIdArg = getArg('--run-id', process.env.MORSE_RUN_ID || '');
if (runIdArg) {
  const { buildRunMeta, writeRunArtifact } = await import('../geastack/run-context.mjs');
  const meta = buildRunMeta({ runId: runIdArg, buildConfig: config });
  const runPath = writeRunArtifact(meta, 'parity', `parity-${suite}-${config}.json`, summary);
  console.log(`[parity] Run artifact -> ${path.relative(ROOT, runPath)}`);
}

const mdLines = [
  `# MORSE Parity Report (${suite.toUpperCase()} / ${config}${outTag ? ` / ${outTag}` : ''})`,
  '',
  `- Generated: ${summary.generatedAt}`,
  `- Layer A (Current TS vs Current C++): **${results.length}** scenarios (${bitExactCount} BIT_EXACT, ${withinTolCount} PASS_WITHIN_TOL, ${failCount} FAIL)`,
  `- Total stereo frames compared: **${totalSamplesCompared.toLocaleString('en-US')}** (${(totalSamplesCompared * 2).toLocaleString('en-US')} Float32 samples)`,
  `- Layer A worst maxAbsError: \`${worstMaxAbs.toExponential(3)}\` (limit \`${MAX_ABS_TOL}\`), worst rmsError: \`${worstRms.toExponential(3)}\` (limit \`${RMS_TOL}\`)`,
];
if (summary.layerB) {
  mdLines.push(
    `- Layer B (Current C++ vs Immutable M1 Baseline): **${layerBChecked.length}** checked (${layerBBitExact} BIT_EXACT, ${layerBWithinTol} PASS_WITHIN_TOL, ${layerBFail} FAIL) | worstMaxAbs=\`${layerBWorstMaxAbs.toExponential(3)}\` worstRms=\`${layerBWorstRms.toExponential(3)}\``
  );
}
mdLines.push(
  '',
  '| ID | Scenario | SR | Frames | Layer A | MaxAbs | RMS | Layer B (vs M1) |',
  '|---|---|---:|---:|---|---:|---:|---|',
  ...results.map(
    (r) =>
      `| ${r.id} | ${r.name} | ${r.sampleRate} | ${r.totalSamples} | ${r.status} | ${r.maxAbsError.toExponential(2)} | ${r.rmsError.toExponential(2)} | ${r.layerB?.status ?? 'N/A'} |`
  )
);
if (clockDrift) {
  mdLines.push(
    '',
    '## 10-Minute Clock Drift Audit (28,800,000 samples)',
    `- Status: **${clockDrift.pass ? 'PASS' : 'FAIL'}**`,
    `- Config: ${clockDrift.sampleRate} Hz, ${clockDrift.bpm} BPM, ${clockDrift.division}, length=${clockDrift.length}, swing=${clockDrift.swing}`,
    `- Final step: TS=${clockDrift.tsStep}, C++=${clockDrift.cppStep}, Analytical=${clockDrift.analyticalStep}`,
    `- Cycles: TS=${clockDrift.tsCycleCount}, C++=${clockDrift.cppCycleCount}, Analytical=${clockDrift.analyticalCycleCount}`,
    `- TS vs C++ stepPhase diff: \`${clockDrift.tsVsCppPhaseDiff.toExponential(3)}\``,
    `- C++ vs independent analytical cycles diff: \`${clockDrift.cppVsAnalyticalCycles.toExponential(3)}\``
  );
}

const mdOut = path.join(REPORTS_DIR, `parity-${suite}-${config}${tagSuffix}.md`);
fs.writeFileSync(mdOut, mdLines.join('\n') + '\n', 'utf8');

console.log(
  `[parity] Summary (${suite}/${config}): LayerA=${bitExactCount}/${results.length} BIT_EXACT (${failCount} FAIL) | LayerB=${layerBBitExact}/${layerBChecked.length} BIT_EXACT (${layerBFail} FAIL) | frames=${totalSamplesCompared.toLocaleString('en-US')} | ${totalSec.toFixed(2)}s`
);
console.log(`[parity] Reports -> ${path.relative(ROOT, jsonOut)} & ${path.relative(ROOT, mdOut)}`);

if (failCount > 0 || layerBFail > 0 || (clockDrift && !clockDrift.pass)) {
  process.exit(1);
}
