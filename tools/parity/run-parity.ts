#!/usr/bin/env tsx
/**
 * TS-vs-C++ Parity Harness for MORSE M1 (GeaStack Native DSP PoC).
 *
 * Executes every scenario in both:
 *   1. Canonical TypeScript `MorseProcessor` (Node.js V8)
 *   2. GeaStack-compiled native C++20 `morse_native_parity`
 *
 * Enforces strict tolerances (NEVER relaxed):
 *   - maxAbsError <= 1e-5
 *   - rmsError    <= 1e-6
 *   - Exact final clock step, cycle count, playing bank, pending bank, chain position, transport state
 *   - Zero NaN/Inf outputs
 *
 * Usage:
 *   tsx tools/parity/run-parity.ts [--suite quick|full] [--config release|o2|debug|san]
 */

import { execFileSync } from 'node:child_process';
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

const MAX_ABS_TOL = 1e-5;
const RMS_TOL = 1e-6;

function getArg(flag: string, fallback: string): string {
  const idx = process.argv.indexOf(flag);
  if (idx !== -1 && idx + 1 < process.argv.length) return process.argv[idx + 1];
  return fallback;
}

const suite = getArg('--suite', 'quick') as 'quick' | 'full';
const config = getArg('--config', 'release');
const parityBin = path.join(ROOT, 'native', 'build', config, 'bin', 'morse_native_parity');

if (!fs.existsSync(parityBin)) {
  console.error(`[parity] Missing native binary: ${parityBin}`);
  console.error(`[parity] Run \`node tools/geastack/build.mjs --config ${config}\` first.`);
  process.exit(1);
}

fs.mkdirSync(VECTORS_DIR, { recursive: true });
fs.mkdirSync(REPORTS_DIR, { recursive: true });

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
}

function runScenario(sc: ParityScenario): ScenarioReport {
  const { inL, inR } = generateTestSignal(sc.signal, sc.totalSamples, sc.sampleRate);
  const tsOutL = new Float32Array(sc.totalSamples);
  const tsOutR = new Float32Array(sc.totalSamples);

  const dsp = new MorseProcessor(sc.sampleRate);
  const scriptLines: string[] = [];
  scriptLines.push(`INIT ${sc.sampleRate} ${sc.totalSamples}`);

  // Apply initial parameters
  dsp.applyParameters(sc.params);
  emitParamLines(scriptLines, sc.params);

  // Set patterns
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

  while (cursor < sc.totalSamples) {
    while (evIdx < events.length && events[evIdx].atSample <= cursor) {
      applyEvent(events[evIdx++]);
    }
    const nextEventAt = evIdx < events.length ? events[evIdx].atSample : sc.totalSamples;
    const requested = sc.blockSizes[bsIdx % sc.blockSizes.length];
    bsIdx++;
    const n = Math.min(requested, nextEventAt - cursor, sc.totalSamples - cursor);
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

  // Write binary inputs & script, execute C++ parity binary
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
  const cppState = JSON.parse(fs.readFileSync(statePath, 'utf8'));

  // Compare sample-by-sample (including bitwise Uint32 comparison)
  const tsBitsL = new Uint32Array(tsOutL.buffer, tsOutL.byteOffset, tsOutL.length);
  const tsBitsR = new Uint32Array(tsOutR.buffer, tsOutR.byteOffset, tsOutR.length);
  const cppBitsL = new Uint32Array(cppOutL.buffer, cppOutL.byteOffset, cppOutL.length);
  const cppBitsR = new Uint32Array(cppOutR.buffer, cppOutR.byteOffset, cppOutR.length);

  let maxAbs = 0;
  let sumSq = 0;
  let bitDiffs = 0;
  let nonFinite = 0;

  for (let i = 0; i < sc.totalSamples; i++) {
    const tl = tsOutL[i];
    const tr = tsOutR[i];
    const cl = cppOutL[i];
    const cr = cppOutR[i];
    if (!Number.isFinite(tl) || !Number.isFinite(tr) || !Number.isFinite(cl) || !Number.isFinite(cr)) {
      nonFinite++;
    }
    const dl = Math.abs(tl - cl);
    const dr = Math.abs(tr - cr);
    if (dl > maxAbs) maxAbs = dl;
    if (dr > maxAbs) maxAbs = dr;
    sumSq += dl * dl + dr * dr;
    if (tsBitsL[i] !== cppBitsL[i] || tsBitsR[i] !== cppBitsR[i]) {
      bitDiffs++;
    }
  }
  const rms = Math.sqrt(sumSq / (sc.totalSamples * 2));

  // Verify final DSP state
  const tsTransport =
    dsp.getTransportState() === 'playing' ? 1 : dsp.getTransportState() === 'paused' ? 2 : 0;
  const tsPending =
    dsp.sequencer.getPendingBank() === null
      ? -1
      : dsp.sequencer.getPendingBank() === 'B'
        ? 1
        : 0;
  const tsPlaying = dsp.sequencer.getPlayingBank() === 'B' ? 1 : 0;

  const stateMismatches: string[] = [];
  if (dsp.sequencer.clock.getCurrentStep() !== cppState.currentStep) {
    stateMismatches.push(`step TS=${dsp.sequencer.clock.getCurrentStep()} CPP=${cppState.currentStep}`);
  }
  if (dsp.sequencer.clock.getCycleCount() !== cppState.cycleCount) {
    stateMismatches.push(`cycles TS=${dsp.sequencer.clock.getCycleCount()} CPP=${cppState.cycleCount}`);
  }
  if (Math.abs(dsp.sequencer.clock.getStepPhase() - cppState.stepPhase) > 1e-9) {
    stateMismatches.push(`phase TS=${dsp.sequencer.clock.getStepPhase()} CPP=${cppState.stepPhase}`);
  }
  if (tsPlaying !== cppState.playingBank) {
    stateMismatches.push(`playingBank TS=${tsPlaying} CPP=${cppState.playingBank}`);
  }
  if (tsPending !== cppState.pendingBank) {
    stateMismatches.push(`pendingBank TS=${tsPending} CPP=${cppState.pendingBank}`);
  }
  if (dsp.sequencer.getChainPosition() !== cppState.chainPosition) {
    stateMismatches.push(`chainPos TS=${dsp.sequencer.getChainPosition()} CPP=${cppState.chainPosition}`);
  }
  if (tsTransport !== cppState.transportState) {
    stateMismatches.push(`transport TS=${tsTransport} CPP=${cppState.transportState}`);
  }

  const stateMatch = stateMismatches.length === 0;
  let status: 'BIT_EXACT' | 'PASS_WITHIN_TOL' | 'FAIL' = 'FAIL';
  if (nonFinite === 0 && stateMatch && maxAbs <= MAX_ABS_TOL && rms <= RMS_TOL) {
    status = bitDiffs === 0 && maxAbs === 0 ? 'BIT_EXACT' : 'PASS_WITHIN_TOL';
  }

  // Clean up temporary per-scenario binary files to keep disk lean
  for (const p of [scriptPath, inLPath, inRPath, outLPath, outRPath, statePath]) {
    fs.rmSync(p, { force: true });
  }

  return {
    id: sc.id,
    name: sc.name,
    sampleRate: sc.sampleRate,
    totalSamples: sc.totalSamples,
    blockSizes: sc.blockSizes,
    status,
    maxAbsError: maxAbs,
    rmsError: rms,
    bitwiseDiffSamples: bitDiffs,
    nonFiniteCount: nonFinite,
    stateMatch,
    stateDiffDetail: stateMismatches.length ? stateMismatches.join('; ') : undefined,
  };
}

function runClockDriftAudit() {
  const sr = 48000;
  const bpm = 123.4;
  const division: DivisionId = '1/16T';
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

  const expectedCycles = totalSamples / clock.getCycleDurationSamples();
  const tsTotalCycles = clock.getCycleCount() + clock.getCycleProgress();
  const cppTotalCycles = cpp.cycleCount + cpp.cycleProgress;
  const tsVsCppPhaseDiff = Math.abs(clock.getStepPhase() - cpp.stepPhase);
  const cppVsAnalyticalCycles = Math.abs(cppTotalCycles - expectedCycles);

  const pass =
    clock.getCurrentStep() === cpp.currentStep &&
    clock.getCycleCount() === cpp.cycleCount &&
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
    tsCycleCount: clock.getCycleCount(),
    cppCycleCount: cpp.cycleCount,
    tsStepPhase: clock.getStepPhase(),
    cppStepPhase: cpp.stepPhase,
    tsVsCppPhaseDiff,
    expectedCycles,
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
  `[parity] Running ${selected.length} scenarios (suite=${suite}, config=${config}, maxAbs<=${MAX_ABS_TOL}, rms<=${RMS_TOL})`
);

const tStart = performance.now();
const results: ScenarioReport[] = [];
for (const sc of selected) {
  const rep = runScenario(sc);
  results.push(rep);
  const tag = rep.status === 'FAIL' ? 'FAIL' : rep.status;
  console.log(
    `  [${tag.padEnd(15)}] ${rep.id.padEnd(7)} maxAbs=${rep.maxAbsError.toExponential(2)} rms=${rep.rmsError.toExponential(2)} bitDiffs=${rep.bitwiseDiffSamples} | ${rep.name}`
  );
  if (rep.stateDiffDetail) {
    console.log(`      state diff: ${rep.stateDiffDetail}`);
  }
}

let clockDrift: ReturnType<typeof runClockDriftAudit> | null = null;
if (suite === 'full') {
  console.log('[parity] Running 10-minute (28,800,000 samples) long-run clock drift audit...');
  clockDrift = runClockDriftAudit();
  console.log(
    `  [${clockDrift.pass ? 'PASS' : 'FAIL'}] 10-min Clock Drift: step=${clockDrift.cppStep} cycles=${clockDrift.cppCycleCount} tsVsCppPhaseDiff=${clockDrift.tsVsCppPhaseDiff.toExponential(3)} vsAnalytical=${clockDrift.cppVsAnalyticalCycles.toExponential(3)} (C++ ${(clockDrift.cppRuntimeMs / 1000).toFixed(2)}s)`
  );
}

const totalSec = (performance.now() - tStart) / 1000;
const bitExactCount = results.filter((r) => r.status === 'BIT_EXACT').length;
const withinTolCount = results.filter((r) => r.status === 'PASS_WITHIN_TOL').length;
const failCount = results.filter((r) => r.status === 'FAIL').length;
const worstMaxAbs = results.reduce((m, r) => Math.max(m, r.maxAbsError), 0);
const worstRms = results.reduce((m, r) => Math.max(m, r.rmsError), 0);
const totalSamplesCompared = results.reduce((s, r) => s + r.totalSamples, 0);

const summary = {
  generatedAt: new Date().toISOString(),
  suite,
  config,
  tolerances: { maxAbsError: MAX_ABS_TOL, rmsError: RMS_TOL },
  totalScenarios: results.length,
  bitExactCount,
  withinTolCount,
  failCount,
  totalStereoSamplesCompared: totalSamplesCompared,
  worstMaxAbsError: worstMaxAbs,
  worstRmsError: worstRms,
  durationSec: Number(totalSec.toFixed(2)),
  clockDrift10Min: clockDrift,
  results,
};

const jsonOut = path.join(REPORTS_DIR, `parity-${suite}-${config}.json`);
fs.writeFileSync(jsonOut, JSON.stringify(summary, null, 2) + '\n', 'utf8');

const mdLines = [
  `# MORSE Parity Report (${suite.toUpperCase()} / ${config})`,
  '',
  `- Generated: ${summary.generatedAt}`,
  `- Scenarios: **${results.length}** (${bitExactCount} BIT_EXACT, ${withinTolCount} PASS_WITHIN_TOL, ${failCount} FAIL)`,
  `- Total stereo frames compared: **${totalSamplesCompared.toLocaleString('en-US')}**`,
  `- Worst maxAbsError: \`${worstMaxAbs.toExponential(3)}\` (limit \`${MAX_ABS_TOL}\`)`,
  `- Worst rmsError: \`${worstRms.toExponential(3)}\` (limit \`${RMS_TOL}\`)`,
  '',
  '| ID | Scenario | SR | Frames | Status | MaxAbs | RMS | BitDiffs |',
  '|---|---|---:|---:|---|---:|---:|---:|',
  ...results.map(
    (r) =>
      `| ${r.id} | ${r.name} | ${r.sampleRate} | ${r.totalSamples} | ${r.status} | ${r.maxAbsError.toExponential(2)} | ${r.rmsError.toExponential(2)} | ${r.bitwiseDiffSamples} |`
  ),
];
if (clockDrift) {
  mdLines.push(
    '',
    '## 10-Minute Clock Drift Audit (28,800,000 samples)',
    `- Status: **${clockDrift.pass ? 'PASS' : 'FAIL'}**`,
    `- Config: ${clockDrift.sampleRate} Hz, ${clockDrift.bpm} BPM, ${clockDrift.division}, length=${clockDrift.length}, swing=${clockDrift.swing}`,
    `- Final step: TS=${clockDrift.tsStep}, C++=${clockDrift.cppStep} | Cycles: TS=${clockDrift.tsCycleCount}, C++=${clockDrift.cppCycleCount}`,
    `- TS vs C++ stepPhase diff: \`${clockDrift.tsVsCppPhaseDiff.toExponential(3)}\``,
    `- C++ vs analytical cycles diff: \`${clockDrift.cppVsAnalyticalCycles.toExponential(3)}\``
  );
}

const mdOut = path.join(REPORTS_DIR, `parity-${suite}-${config}.md`);
fs.writeFileSync(mdOut, mdLines.join('\n') + '\n', 'utf8');

console.log(
  `[parity] Summary (${suite}/${config}): ${bitExactCount}/${results.length} BIT_EXACT, ${withinTolCount} WITHIN_TOL, ${failCount} FAIL | worstMaxAbs=${worstMaxAbs.toExponential(2)} | ${totalSec.toFixed(2)}s`
);
console.log(`[parity] Reports -> ${path.relative(ROOT, jsonOut)} & ${path.relative(ROOT, mdOut)}`);

if (failCount > 0 || (clockDrift && !clockDrift.pass)) {
  process.exit(1);
}
