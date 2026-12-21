#!/usr/bin/env node
/**
 * Runs M2 allocation tracer (`morse_native_alloc_trace`) with explicit RT regression
 * failure policies, run-scoped manifest provenance, and optional negative-fixture self-test.
 *
 * Usage:
 *   node tools/geastack/run-alloc-trace.mjs [--config release] [--run-id <id>]
 *     [--strict] [--fail-on-rt-allocation] [--fail-on-rt-deallocation]
 *     [--fail-on-trace-overflow] [--verify-negative-fixture] [--binary <path>] [--out <path>]
 */

import { execFileSync, spawnSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import {
  ROOT,
  buildRunMeta,
  getCliArg,
  resolveRunId,
  writeRunArtifact,
} from './run-context.mjs';

const config = getCliArg(process.argv, '--config', 'release');
const binPath = path.resolve(
  ROOT,
  getCliArg(process.argv, '--binary', path.join('native', 'build', config, 'bin', 'morse_native_alloc_trace'))
);
const customOut = getCliArg(process.argv, '--out', null);
const strict = process.argv.includes('--strict');
const failOnAlloc = process.argv.includes('--fail-on-rt-allocation');
const failOnDealloc = process.argv.includes('--fail-on-rt-deallocation');
const failOnOverflow = process.argv.includes('--fail-on-trace-overflow');
const verifyNegative = process.argv.includes('--verify-negative-fixture');

if (!fs.existsSync(binPath)) {
  console.error(`[alloc-trace] Missing binary: ${binPath}`);
  process.exit(1);
}

const runId = resolveRunId(process.argv);
const meta = buildRunMeta({ runId, buildConfig: config });

// Optional negative fixture self-verification (proves hooks & failure codes actually work!)
let negativeSelfTest = null;
if (verifyNegative) {
  const negBin = path.join(ROOT, 'native', 'build', config, 'bin', 'morse_alloc_negative_fixture');
  if (!fs.existsSync(negBin)) {
    console.error(`[alloc-trace] Missing negative fixture binary: ${negBin}`);
    process.exit(1);
  }
  const cases = [
    { name: 'detect_rt_allocation', args: ['--fail-on-rt-allocation'], expectExit: 2 },
    { name: 'detect_rt_deallocation', args: ['--dealloc-only', '--fail-on-rt-deallocation'], expectExit: 3 },
    { name: 'detect_trace_overflow', args: ['--simulate-overflow', '--fail-on-trace-overflow'], expectExit: 4 },
  ];
  const results = [];
  for (const c of cases) {
    const res = spawnSync(negBin, c.args, { cwd: ROOT, encoding: 'utf8' });
    const ok = res.status === c.expectExit;
    results.push({
      name: c.name,
      expectedExit: c.expectExit,
      actualExit: res.status,
      passed: ok,
      output: (res.stdout || '').trim(),
    });
    console.log(
      `[alloc-trace:negative] ${ok ? 'PASS' : 'FAIL'} ${c.name} (expected exit=${c.expectExit}, got=${res.status})`
    );
    if (!ok) {
      console.error('[alloc-trace:negative] Negative regression detector failed self-test!');
      process.exit(1);
    }
  }
  negativeSelfTest = { passed: true, cases: results };
}

const args = [];
if (strict) args.push('--strict');
if (failOnAlloc) args.push('--fail-on-rt-allocation');
if (failOnDealloc) args.push('--fail-on-rt-deallocation');
if (failOnOverflow) args.push('--fail-on-trace-overflow');

const proc = spawnSync(binPath, args, {
  cwd: ROOT,
  encoding: 'utf8',
  maxBuffer: 16 * 1024 * 1024,
});

if (!proc.stdout || !proc.stdout.trim().startsWith('{')) {
  console.error(`[alloc-trace] Tracer produced invalid output (exit=${proc.status}):\n${proc.stderr}`);
  process.exit(proc.status || 1);
}

const data = JSON.parse(proc.stdout);

let isPie = false;
try {
  const readelfOut = execFileSync('readelf', ['-h', binPath], { encoding: 'utf8' });
  isPie = /Type:\s+DYN/.test(readelfOut);
} catch {
  isPie = false;
}

data.binary = path.relative(ROOT, binPath);
data.binaryIsPie = isPie;
data.generatedAt = new Date().toISOString();
if (negativeSelfTest) data.negativeFixtureSelfTest = negativeSelfTest;

const runArtifactPath = writeRunArtifact(meta, 'allocTrace', `alloc-trace-${config}.json`, data);
if (customOut) {
  const outPath = path.resolve(ROOT, customOut);
  fs.mkdirSync(path.dirname(outPath), { recursive: true });
  fs.writeFileSync(outPath, JSON.stringify({ _runMeta: meta, ...data }, null, 2) + '\n', 'utf8');
}

console.log(
  `[alloc-trace] runId=${runId} binary=${path.relative(ROOT, binPath)} (strict=${strict}, failAlloc=${failOnAlloc}, failDealloc=${failOnDealloc}, failOverflow=${failOnOverflow})`
);
for (const p of data.phases) {
  const flag = p.allocs > 0 || p.deallocs > 0 ? ' [RT VIOLATION!]' : '';
  console.log(
    `  [RT] ${p.category.padEnd(13)} ${p.name.padEnd(46)} allocs=${String(p.allocs).padStart(3)} deallocs=${String(p.deallocs).padStart(3)} bytes=${String(p.bytes).padStart(8)}${flag}`
  );
}
if (data.lifecyclePhases) {
  for (const p of data.lifecyclePhases) {
    console.log(
      `  [LC] ${p.category.padEnd(13)} ${p.name.padEnd(46)} allocs=${String(p.allocs).padStart(3)} deallocs=${String(p.deallocs).padStart(3)} bytes=${String(p.bytes).padStart(8)}`
    );
  }
}
console.log(`[alloc-trace] Saved run artifact -> ${path.relative(ROOT, runArtifactPath)}`);

if (proc.status !== 0) {
  console.error(`[alloc-trace] FAILED policy check (exit=${proc.status}).`);
  process.exit(proc.status);
}
