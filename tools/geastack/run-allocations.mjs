#!/usr/bin/env node
/**
 * Runs the linker-wrapped dynamic memory allocation audit and saves a structured JSON report.
 */

import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');

const config = process.argv.includes('--config')
  ? process.argv[process.argv.indexOf('--config') + 1]
  : 'release';

const bin = path.join(ROOT, 'native', 'build', config, 'bin', 'morse_native_allocation_test');
if (!fs.existsSync(bin)) {
  console.error(`[native:allocations] Missing binary: ${bin}`);
  process.exit(1);
}

console.log(`[native:allocations] Running ${path.relative(ROOT, bin)}...`);
const stdout = execFileSync(bin, [], { cwd: ROOT, encoding: 'utf8' });
const report = JSON.parse(stdout);
report.generatedAt = new Date().toISOString();
report.config = config;

const reportsDir = path.join(ROOT, 'tools', 'parity', 'reports');
fs.mkdirSync(reportsDir, { recursive: true });
const outPath = path.join(reportsDir, `allocations-${config}.json`);
fs.writeFileSync(outPath, JSON.stringify(report, null, 2) + '\n', 'utf8');

console.log(
  `[native:allocations] linkerWrap=${report.linkerWrapEnabled} | allRealtimeCriticalZeroAlloc=${report.allRealtimeCriticalZeroAlloc} | postWarmupSteadyStateZeroAlloc=${report.postWarmupSteadyStateZeroAlloc}`
);
for (const p of report.phases) {
  const flag = p.realtimeCritical && p.allocCount > 0 ? ' [RT-ALLOC!]' : '';
  console.log(
    `  ${p.name.padEnd(48)} allocs=${String(p.allocCount).padStart(4)} deallocs=${String(p.deallocCount).padStart(4)} bytes=${String(p.totalBytes).padStart(9)} maxSingle=${String(p.maxSingleBytes).padStart(9)}${flag}`
  );
}
console.log(`[native:allocations] Saved -> ${path.relative(ROOT, outPath)}`);

if (!report.postWarmupSteadyStateZeroAlloc) {
  process.exit(1);
}
