#!/usr/bin/env node
/**
 * M2 Strict Run-Scoped Consolidated Report Generator (`tools/geastack/run-m2-report.mjs`).
 *
 * Refuses:
 *   - Missing --run-id (or missing manifest)
 *   - Missing required artifacts (NEVER treats missing as passed!)
 *   - Stale artifacts from different dspSourceHash or buildConfig
 *   - Historical M1/M1.5 artifacts mixed in as current results
 *
 * Historical M1 / M1.5 files are ONLY read as explicitly labeled comparison baselines.
 */

import fs from 'node:fs';
import path from 'node:path';
import {
  REPORTS_ROOT,
  ROOT,
  getCliArg,
  getRunDir,
  readAndValidateRunArtifact,
} from './run-context.mjs';

const runId = getCliArg(process.argv, '--run-id', process.env.MORSE_RUN_ID || null);
const allowOptionalMissing = process.argv.includes('--allow-partial');

if (!runId) {
  console.error('[m2:report] ERROR: --run-id <id> (or MORSE_RUN_ID env var) is required.');
  console.error('[m2:report] Refusing to fall back to legacy global report files.');
  process.exit(1);
}

const runDir = getRunDir(runId);
const manifestPath = path.join(runDir, 'manifest.json');
if (!fs.existsSync(manifestPath)) {
  console.error(`[m2:report] ERROR: Run manifest not found: ${path.relative(ROOT, manifestPath)}`);
  process.exit(1);
}

const manifest = JSON.parse(fs.readFileSync(manifestPath, 'utf8'));

function loadRequired(key, required = true) {
  try {
    return readAndValidateRunArtifact(runId, key, { required });
  } catch (err) {
    console.error(`[m2:report] ARTIFACT VALIDATION FAILED (${key}): ${err.message}`);
    process.exit(2);
  }
}

const parity = loadRequired('parity', !allowOptionalMissing);
const allocTrace = loadRequired('allocTrace', !allowOptionalMissing);
const concurrency = loadRequired('concurrency', false);
const bufferSafety = loadRequired('bufferSafety', false);
const pluginHost = loadRequired('pluginHostTests', false) || loadRequired('pluginHost', false);
const benchmarks = loadRequired('m2Benchmarks', false) || loadRequired('benchmarks', false);

// Explicitly labeled historical comparison baselines (NEVER treated as current run evidence)
function readHistorical(filename) {
  const p = path.join(REPORTS_ROOT, filename);
  if (!fs.existsSync(p)) return null;
  return JSON.parse(fs.readFileSync(p, 'utf8'));
}

const histM15Bench = readHistorical('m15-comparative-benchmarks.json');

const report = {
  schemaVersion: 2,
  generatedAt: new Date().toISOString(),
  run: {
    runId: manifest.runId,
    timestamp: manifest.timestamp,
    commitSha: manifest.commitSha,
    dspSourceHash: manifest.dspSourceHash,
    geatscVersion: manifest.geatscVersion,
    cxxCompiler: manifest.cxxCompiler,
    flags: manifest.flags,
    os: manifest.os,
    arch: manifest.arch,
    nodeVersion: manifest.nodeVersion,
    buildConfig: manifest.buildConfig,
  },
  currentRunStatus: {
    parity: parity
      ? {
          status:
            parity.failCount === 0 &&
            (!parity.layerB || parity.layerB.failCount === 0) &&
            (!parity.clockDrift10Min || parity.clockDrift10Min.pass)
              ? 'PASS'
              : 'FAIL',
          suite: parity.suite,
          bitExact: parity.bitExactCount,
          total: parity.totalScenarios,
          failed: parity.failCount,
          layerBBitExact: parity.layerB?.bitExactCount ?? null,
          layerBChecked: parity.layerB?.checkedScenarios ?? null,
          framesCompared: parity.totalStereoSamplesCompared,
          driftPass: parity.clockDrift10Min?.pass ?? null,
        }
      : { status: 'MISSING' },
    allocTrace: allocTrace
      ? {
          status: allocTrace.rtSummary?.passed ? 'PASS' : 'FAIL',
          rtAllocs: allocTrace.rtSummary?.allocs ?? null,
          rtDeallocs: allocTrace.rtSummary?.deallocs ?? null,
          rtBytes: allocTrace.rtSummary?.bytes ?? null,
          traceOverflow: allocTrace.rtSummary?.traceOverflow ?? null,
          negativeFixturePassed: allocTrace.negativeFixtureSelfTest?.passed ?? null,
        }
      : { status: 'MISSING' },
    concurrency: concurrency
      ? {
          status: (concurrency.allPass ?? concurrency.allPassed ?? concurrency.passed) ? 'PASS' : 'FAIL',
          passedScenarios: concurrency.passedScenarios ?? concurrency.passedCount ?? concurrency.passed ?? null,
          totalScenarios: concurrency.totalScenarios ?? concurrency.totalCount ?? concurrency.total ?? null,
          rtAllocs: concurrency.totalRtAllocs ?? 0,
        }
      : { status: 'UNVERIFIED' },
    bufferSafety: bufferSafety
      ? {
          status: (bufferSafety.allPass ?? bufferSafety.allPassed ?? bufferSafety.passed) ? 'PASS' : 'FAIL',
          passedTests: bufferSafety.passedChecks ?? bufferSafety.passedCount ?? bufferSafety.passed ?? null,
          totalTests: bufferSafety.totalChecks ?? bufferSafety.totalCount ?? bufferSafety.total ?? null,
        }
      : { status: 'UNVERIFIED' },
    pluginHost: pluginHost
      ? {
          status: (pluginHost.allPass ?? pluginHost.allPassed ?? pluginHost.passed) ? 'PASS' : 'FAIL',
          passedTests: pluginHost.passed ?? pluginHost.passedCount ?? null,
          totalTests: pluginHost.total ?? pluginHost.totalCount ?? null,
        }
      : { status: 'UNVERIFIED' },
    benchmarks: benchmarks
      ? {
          status: 'MEASURED',
          tag: benchmarks.tag ?? null,
          rounds: benchmarks.rounds ?? null,
          scenariosMeasured: benchmarks.results?.length ?? null,
        }
      : { status: 'UNVERIFIED' },
  },
  historicalComparisonBaseline: histM15Bench
    ? {
        label: 'HISTORICAL_M1_AND_M1_5_SAME_HOST_ARCHIVE',
        sourceFile: 'tools/parity/reports/m15-comparative-benchmarks.json',
        generatedAt: histM15Bench.generatedAt,
        headline: histM15Bench.headline,
      }
    : null,
};

const outPath = path.join(runDir, 'consolidated-report.json');
fs.writeFileSync(outPath, JSON.stringify(report, null, 2) + '\n', 'utf8');

console.log('==============================================================');
console.log(` MORSE M2 Run-Scoped Consolidated Report | runId=${runId}`);
console.log('==============================================================');
console.log(` DSP Hash  : ${manifest.dspSourceHash.slice(0, 16)}... | Config: ${manifest.buildConfig}`);
console.log(` Compiler  : ${manifest.cxxCompiler} | geatsc@${manifest.geatscVersion}`);
console.log(` Parity    : ${report.currentRunStatus.parity.status} (${report.currentRunStatus.parity.bitExact ?? '-'}/${report.currentRunStatus.parity.total ?? '-'})`);
console.log(` AllocTrace: ${report.currentRunStatus.allocTrace.status} (rtAllocs=${report.currentRunStatus.allocTrace.rtAllocs ?? '-'}, rtDeallocs=${report.currentRunStatus.allocTrace.rtDeallocs ?? '-'})`);
console.log(` Concurr.  : ${report.currentRunStatus.concurrency.status}`);
console.log(` BufSafety : ${report.currentRunStatus.bufferSafety.status}`);
console.log(` PluginHost: ${report.currentRunStatus.pluginHost.status}`);
console.log(` Saved -> ${path.relative(ROOT, outPath)}`);

if (
  report.currentRunStatus.parity.status === 'FAIL' ||
  report.currentRunStatus.allocTrace.status === 'FAIL' ||
  report.currentRunStatus.concurrency.status === 'FAIL' ||
  report.currentRunStatus.bufferSafety.status === 'FAIL' ||
  report.currentRunStatus.pluginHost.status === 'FAIL'
) {
  process.exit(1);
}
