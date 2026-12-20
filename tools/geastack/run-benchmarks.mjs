#!/usr/bin/env node
/**
 * Executes MORSE native C++20 benchmarks (GeaStack vs Manual C++20 reference + SR/blockSize matrix).
 *
 * Usage:
 *   node tools/geastack/run-benchmarks.mjs [--config release|o2|debug] [--all-opt] [--quick]
 */

import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');
const REPORTS_DIR = path.join(ROOT, 'tools', 'parity', 'reports');
fs.mkdirSync(REPORTS_DIR, { recursive: true });

const allOpt = process.argv.includes('--all-opt');
const quickGlobal = process.argv.includes('--quick');
const singleConfig = process.argv.includes('--config')
  ? process.argv[process.argv.indexOf('--config') + 1]
  : 'release';

const configs = allOpt ? ['release', 'o2', 'debug'] : [singleConfig];
const runs = {};

for (const cfg of configs) {
  const bin = path.join(ROOT, 'native', 'build', cfg, 'bin', 'morse_native_benchmark');
  if (!fs.existsSync(bin)) {
    console.log(`[native:benchmark] Skipping ${cfg} (binary not built).`);
    continue;
  }
  const useQuick = quickGlobal || cfg !== 'release';
  const args = useQuick ? ['--quick'] : [];
  console.log(`\n[native:benchmark] Running ${cfg} (${useQuick ? 'quick' : 'full'})...`);
  const stdout = execFileSync(bin, args, { cwd: ROOT, encoding: 'utf8' });
  const data = JSON.parse(stdout);
  runs[cfg] = data;

  console.log(`  Manual Ref Parity Pre-Check maxAbsErr = ${data.manualRefParityMaxAbsErr.toExponential(3)}`);
  for (const b of data.benchmarks) {
    console.log(
      `  ${b.id} | med=${b.medianUs.toFixed(2)}us p95=${b.p95Us.toFixed(2)}us p99=${b.p99Us.toFixed(2)}us | ${b.nsPerStereoFrame.toFixed(1)} ns/frame | ${b.cpuBudgetPctMedian.toFixed(3)}% CPU | ${b.realtimeFactorMedian.toFixed(1)}x RT | ${b.label}`
    );
  }
}

const fullReport = {
  generatedAt: new Date().toISOString(),
  host: {
    platform: process.platform,
    arch: process.arch,
    cpus: os.cpus().length,
    cpuModel: os.cpus()[0]?.model || 'unknown',
    totalMemMB: Math.round(os.totalmem() / (1024 * 1024)),
  },
  runs,
};

const outPath = path.join(REPORTS_DIR, 'benchmarks-report.json');
fs.writeFileSync(outPath, JSON.stringify(fullReport, null, 2) + '\n', 'utf8');
console.log(`\n[native:benchmark] Saved -> ${path.relative(ROOT, outPath)}`);
