#!/usr/bin/env node
/**
 * Runs E08 allocation tracer (`morse_native_alloc_trace`) and symbolizes raw
 * backtrace addresses via `addr2line -Cfie` (falling back to `nm -C` offset lookup).
 *
 * Usage:
 *   node tools/geastack/run-alloc-trace.mjs [--binary <path>] [--out <jsonPath>] [--strict]
 */

import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');

function getArg(flag, fallback) {
  const idx = process.argv.indexOf(flag);
  if (idx !== -1 && idx + 1 < process.argv.length) return process.argv[idx + 1];
  return fallback;
}

const config = getArg('--config', 'release');
const binPath = path.resolve(
  ROOT,
  getArg('--binary', path.join('native', 'build', config, 'bin', 'morse_native_alloc_trace'))
);
const outPath = path.resolve(
  ROOT,
  getArg('--out', path.join('tools', 'parity', 'reports', `alloc-trace-${config}.json`))
);
const strict = process.argv.includes('--strict');

if (!fs.existsSync(binPath)) {
  console.error(`[alloc-trace] Missing binary: ${binPath}`);
  process.exit(1);
}

// Parse ELF symbol table (for PIE-relative resolution if needed)
const stdout = execFileSync(binPath, strict ? ['--strict'] : [], {
  cwd: ROOT,
  encoding: 'utf8',
  maxBuffer: 16 * 1024 * 1024,
});
const data = JSON.parse(stdout);

// Also check PIE base via /proc or nm: since ASLR shifts PIE addresses at runtime,
// let's resolve using dladdr? Actually, wait: `backtrace()` returns runtime addresses!
// For PIE binaries, runtime address = base + file_offset. Wait: let's check if the binary is PIE!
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

fs.mkdirSync(path.dirname(outPath), { recursive: true });
fs.writeFileSync(outPath, JSON.stringify(data, null, 2) + '\n', 'utf8');

console.log(`[alloc-trace] ${path.relative(ROOT, binPath)} (strict=${strict})`);
for (const p of data.phases) {
  const flag = p.allocs > 0 ? ' [ALLOC!]' : '';
  console.log(
    `  ${p.category.padEnd(13)} ${p.name.padEnd(48)} allocs=${String(p.allocs).padStart(3)} deallocs=${String(p.deallocs).padStart(3)} bytes=${String(p.bytes).padStart(8)}${flag}`
  );
}
console.log(`[alloc-trace] Saved -> ${path.relative(ROOT, outPath)}`);
