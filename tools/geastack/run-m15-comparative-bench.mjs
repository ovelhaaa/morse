#!/usr/bin/env node
/**
 * Runs 5 independent alternating full benchmark runs comparing:
 *   - Untouched M1 Baseline (`native/m1-baseline/bin/morse_native_benchmark --json`)
 *   - Optimized M1.5 + Manual C++20 Reference (`native/build/release/bin/morse_native_benchmark --json`)
 *
 * Strictly same machine, same GCC 12.2.0, same flags (-std=c++20 -O3 -DNDEBUG -fno-fast-math).
 * Computes across-run medians, ranges, IQRs, exact M1->M1.5 speedups, and M1.5/Manual ratios.
 * Saves to tools/parity/reports/m15-comparative-benchmarks.json.
 */

import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');

const M1_BIN = path.join(ROOT, 'native', 'm1-baseline', 'bin', 'morse_native_benchmark');
const M15_BIN = path.join(ROOT, 'native', 'build', 'release', 'bin', 'morse_native_benchmark');
const OUT_JSON = path.join(ROOT, 'tools', 'parity', 'reports', 'm15-comparative-benchmarks.json');

const RUNS = process.argv.includes('--runs')
  ? Number(process.argv[process.argv.indexOf('--runs') + 1])
  : 5;
const QUICK = process.argv.includes('--quick');

if (!fs.existsSync(M1_BIN)) {
  console.error('[m15:comparative] Missing immutable M1 baseline binary:', M1_BIN);
  process.exit(1);
}
if (!fs.existsSync(M15_BIN)) {
  console.error('[m15:comparative] Missing M1.5 release binary:', M15_BIN);
  process.exit(1);
}

function quantile(arr, q) {
  const s = [...arr].sort((a, b) => a - b);
  if (s.length === 0) return 0;
  const pos = q * (s.length - 1);
  const lo = Math.floor(pos);
  const hi = Math.ceil(pos);
  if (lo === hi) return s[lo];
  return s[lo] + (s[hi] - s[lo]) * (pos - lo);
}

function summarize(values) {
  const s = [...values].sort((a, b) => a - b);
  const q25 = quantile(s, 0.25);
  const q75 = quantile(s, 0.75);
  return {
    median: Number(quantile(s, 0.5).toFixed(4)),
    min: Number(s[0].toFixed(4)),
    max: Number(s[s.length - 1].toFixed(4)),
    iqr: Number((q75 - q25).toFixed(4)),
    runs: values.map((v) => Number(v.toFixed(4))),
  };
}

const args = QUICK ? ['--quick', '--json'] : ['--json'];
const m1Runs = [];
const m15Runs = [];

console.log(
  `[m15:comparative] Executing ${RUNS} independent alternating pairs (${QUICK ? 'quick' : 'FULL 10k-block'}) on same host...`
);
const tAll = performance.now();

for (let i = 0; i < RUNS; i++) {
  const m1First = i % 2 === 0;
  const orderLabel = m1First ? 'M1 -> M1.5' : 'M1.5 -> M1';
  const t0 = performance.now();
  if (m1First) {
    const r1 = JSON.parse(execFileSync(M1_BIN, args, { cwd: ROOT, encoding: 'utf8', maxBuffer: 16 * 1024 * 1024 }));
    const r15 = JSON.parse(execFileSync(M15_BIN, args, { cwd: ROOT, encoding: 'utf8', maxBuffer: 16 * 1024 * 1024 }));
    m1Runs.push(r1);
    m15Runs.push(r15);
  } else {
    const r15 = JSON.parse(execFileSync(M15_BIN, args, { cwd: ROOT, encoding: 'utf8', maxBuffer: 16 * 1024 * 1024 }));
    const r1 = JSON.parse(execFileSync(M1_BIN, args, { cwd: ROOT, encoding: 'utf8', maxBuffer: 16 * 1024 * 1024 }));
    m1Runs.push(r1);
    m15Runs.push(r15);
  }
  const dt = ((performance.now() - t0) / 1000).toFixed(2);
  const b01M1 = m1Runs[i].benchmarks.find((b) => b.id === 'B01').medianUs;
  const b01M15 = m15Runs[i].benchmarks.find((b) => b.id === 'B01').medianUs;
  const b02M1 = m1Runs[i].benchmarks.find((b) => b.id === 'B02').medianUs;
  const b02M15 = m15Runs[i].benchmarks.find((b) => b.id === 'B02').medianUs;
  const b08Man = m15Runs[i].benchmarks.find((b) => b.id === 'B08').medianUs;
  const b09Man = m15Runs[i].benchmarks.find((b) => b.id === 'B09').medianUs;
  console.log(
    `  Run ${i + 1}/${RUNS} (${orderLabel}, ${dt}s): B01 M1=${b01M1.toFixed(2)}us -> M1.5=${b01M15.toFixed(2)}us (Man=${b08Man.toFixed(2)}us) | B02 M1=${b02M1.toFixed(2)}us -> M1.5=${b02M15.toFixed(2)}us (Man=${b09Man.toFixed(2)}us)`
  );
}

function aggregateSeries(runs, section, id) {
  const items = runs.map((r) => r[section].find((x) => x.id === id)).filter(Boolean);
  if (items.length === 0) return null;
  const sample = items[0];
  return {
    id,
    label: sample.label,
    sampleRate: sample.sampleRate,
    blockSize: sample.blockSize,
    measuredBlocks: sample.measuredBlocks,
    blockBudgetUs: sample.blockBudgetUs,
    medianUs: summarize(items.map((x) => x.medianUs)),
    p95Us: summarize(items.map((x) => x.p95Us)),
    p99Us: summarize(items.map((x) => x.p99Us)),
    p999Us: sample.p999Us !== undefined ? summarize(items.map((x) => x.p999Us)) : null,
    minUs: summarize(items.map((x) => x.minUs)),
    maxUs: summarize(items.map((x) => x.maxUs)),
    nsPerStereoFrame: summarize(items.map((x) => x.nsPerStereoFrame)),
    cpuBudgetPctMedian: summarize(items.map((x) => x.cpuBudgetPctMedian)),
    cpuBudgetPctP99: summarize(items.map((x) => x.cpuBudgetPctP99)),
    realtimeFactorMedian: summarize(items.map((x) => x.realtimeFactorMedian)),
    deadlineExceedancesTotal:
      sample.deadlineExceedances !== undefined
        ? items.reduce((a, x) => a + x.deadlineExceedances, 0)
        : null,
  };
}

const m15BenchIds = m15Runs[0].benchmarks.map((b) => b.id);
const benchmarksSummary = {};
for (const id of m15BenchIds) {
  const m1Agg = aggregateSeries(m1Runs, 'benchmarks', id);
  const m15Agg = aggregateSeries(m15Runs, 'benchmarks', id);
  benchmarksSummary[id] = {
    m1: m1Agg,
    m15: m15Agg,
    speedupM1OverM15:
      m1Agg && m15Agg ? Number((m1Agg.medianUs.median / m15Agg.medianUs.median).toFixed(2)) : null,
  };
}

const m15MatrixIds = m15Runs[0].matrix.map((m) => m.id);
const matrixSummary = {};
for (const id of m15MatrixIds) {
  const m1Agg = aggregateSeries(m1Runs, 'matrix', id);
  const m15Agg = aggregateSeries(m15Runs, 'matrix', id);
  matrixSummary[id] = {
    m1: m1Agg,
    m15: m15Agg,
    speedupM1OverM15:
      m1Agg && m15Agg ? Number((m1Agg.medianUs.median / m15Agg.medianUs.median).toFixed(2)) : null,
  };
}

const b01M1 = benchmarksSummary.B01.m1.medianUs.median;
const b01M15 = benchmarksSummary.B01.m15.medianUs.median;
const b02M1 = benchmarksSummary.B02.m1.medianUs.median;
const b02M15 = benchmarksSummary.B02.m15.medianUs.median;
const b08Man = benchmarksSummary.B08.m15.medianUs.median;
const b09Man = benchmarksSummary.B09.m15.medianUs.median;

const report = {
  generatedAt: new Date().toISOString(),
  host: {
    platform: os.platform(),
    arch: os.arch(),
    cpus: os.cpus().length,
    cpuModel: os.cpus()[0]?.model || 'unknown',
    totalMemMiB: Math.round(os.totalmem() / (1024 * 1024)),
    compiler: execFileSync('g++', ['--version'], { encoding: 'utf8' }).split('\n')[0].trim(),
    flags: '-std=c++20 -O3 -DNDEBUG -fno-fast-math',
  },
  protocol: {
    alternatingRuns: RUNS,
    quickMode: QUICK,
    measuredBlocksPerScenario: m15Runs[0].benchmarks[0].measuredBlocks,
    warmupBlocksPerScenario: m15Runs[0].benchmarks[0].warmupBlocks,
    totalElapsedSec: Number(((performance.now() - tAll) / 1000).toFixed(2)),
    manualRefParityMaxAbsErrM15: m15Runs[0].manualRefParityMaxAbsErr,
    manualRefParityMaxAbsErrM1: m1Runs[0].manualRefParityMaxAbsErr,
  },
  headline: {
    meteringOn_B01_us: {
      m1: b01M1,
      m15: b01M15,
      manual: b08Man,
      speedupM1ToM15: Number((b01M1 / b01M15).toFixed(2)),
      m1OverManual: Number((b01M1 / b08Man).toFixed(2)),
      m15OverManual: Number((b01M15 / b08Man).toFixed(2)),
    },
    meteringOff_B02_us: {
      m1: b02M1,
      m15: b02M15,
      manual: b09Man,
      speedupM1ToM15: Number((b02M1 / b02M15).toFixed(2)),
      m1OverManual: Number((b02M1 / b09Man).toFixed(2)),
      m15OverManual: Number((b02M15 / b09Man).toFixed(2)),
    },
  },
  benchmarks: benchmarksSummary,
  matrix: matrixSummary,
};

fs.mkdirSync(path.dirname(OUT_JSON), { recursive: true });
fs.writeFileSync(OUT_JSON, JSON.stringify(report, null, 2));

console.log('\n[m15:comparative] === Headline 5-Run Alternating Summary (48 kHz / 128 frames) ===');
console.log(
  `  Metering ON  (B01 vs B08): M1=${b01M1.toFixed(2)}us -> M1.5=${b01M15.toFixed(2)}us (${(b01M1 / b01M15).toFixed(2)}x speedup) | Manual=${b08Man.toFixed(2)}us | Ratio M1.5/Manual=${(b01M15 / b08Man).toFixed(2)}x (was ${(b01M1 / b08Man).toFixed(2)}x)`
);
console.log(
  `  Metering OFF (B02 vs B09): M1=${b02M1.toFixed(2)}us -> M1.5=${b02M15.toFixed(2)}us (${(b02M1 / b02M15).toFixed(2)}x speedup) | Manual=${b09Man.toFixed(2)}us | Ratio M1.5/Manual=${(b02M15 / b09Man).toFixed(2)}x (was ${(b02M1 / b09Man).toFixed(2)}x)`
);
console.log(`[m15:comparative] Saved -> ${OUT_JSON}`);
