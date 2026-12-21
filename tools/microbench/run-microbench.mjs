#!/usr/bin/env node
/**
 * E10 — Compiles and runs all 20 isolated GeaDSP microbenchmark kernels (K01..K20)
 * via GeaStack (`--translation-units single`) vs Minimal Manual C++20 on GCC -O3 -fno-fast-math.
 * Saves results to tools/parity/reports/e10-microbench.json.
 */

import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');
const MB_DIR = __dirname;
const GEN_DIR = path.join(ROOT, 'native', 'build', 'e10_microbench_gen');
const BIN_PATH = path.join(GEN_DIR, 'e10_microbench');
const OUT_JSON = path.join(ROOT, 'tools', 'parity', 'reports', 'e10-microbench.json');
const GEATSC_PKG_DIR = path.join(ROOT, 'node_modules', '@geastack', 'compiler');
const GEATSC_PKG = JSON.parse(fs.readFileSync(path.join(GEATSC_PKG_DIR, 'package.json'), 'utf8'));
const GEATSC_CLI = path.resolve(
  GEATSC_PKG_DIR,
  typeof GEATSC_PKG.bin === 'string' ? GEATSC_PKG.bin : GEATSC_PKG.bin.geatsc
);

fs.rmSync(GEN_DIR, { recursive: true, force: true });
fs.mkdirSync(GEN_DIR, { recursive: true });

const TSCONFIG_MB = path.join(MB_DIR, 'tsconfig.microbench.json');

console.log('[E10] Generating C++20 for 20 isolated DSP kernels (geatsc --translation-units single)...');
const tGen = performance.now();
execFileSync(
  process.execPath,
  [
    GEATSC_CLI,
    'compile',
    path.relative(ROOT, path.join(MB_DIR, 'kernels.ts')),
    '--out-dir',
    path.relative(ROOT, GEN_DIR),
    '--project',
    path.relative(ROOT, TSCONFIG_MB),
    '--translation-units',
    'single',
  ],
  { cwd: ROOT, stdio: 'inherit' }
);
const genSec = ((performance.now() - tGen) / 1000).toFixed(2);

const genCppPath = path.join(GEN_DIR, 'kernels.cpp');
const genText = fs.readFileSync(genCppPath, 'utf8');
const structMatch = genText.match(/struct\s+(gea_record_type_\d+)\s+final\s*\{[\s\S]*?k01;[\s\S]*?k20;/);
if (!structMatch) {
  console.error('[E10] Failed to locate microbenchApi struct in generated kernels.cpp');
  process.exit(1);
}
const structType = structMatch[1];
const globalMatch = genText.match(
  new RegExp(`gea::Ref<${structType}>\\s+(gea_global_decl_[a-zA-Z0-9_]+)\\s*;`)
);
if (!globalMatch) {
  console.error(`[E10] Failed to locate global for ${structType}`);
  process.exit(1);
}
const globalSym = globalMatch[1];

const bindingPath = path.join(GEN_DIR, 'kernels_binding.hpp');
fs.writeFileSync(
  bindingPath,
  `#pragma once\n#include "kernels.cpp"\n#define MICROBENCH_API_GLOBAL ${globalSym}\n`,
  'utf8'
);

console.log(`[E10] Compiling single-TU microbenchmark binary (-std=c++20 -O3 -fno-fast-math)...`);
const tCmp = performance.now();
execFileSync(
  'g++',
  [
    '-std=c++20',
    '-O3',
    '-DNDEBUG',
    '-fno-fast-math',
    '-I',
    GEN_DIR,
    path.join(MB_DIR, 'bench_harness.cpp'),
    '-Wl,--wrap=malloc',
    '-Wl,--wrap=calloc',
    '-Wl,--wrap=realloc',
    '-Wl,--wrap=free',
    '-lm',
    '-lpthread',
    '-o',
    BIN_PATH,
  ],
  { cwd: ROOT, stdio: 'inherit' }
);
const cmpSec = ((performance.now() - tCmp) / 1000).toFixed(2);
console.log(`[E10] Built in ${cmpSec}s (codegen ${genSec}s). Running 20 kernels...`);

const rawJson = execFileSync(BIN_PATH, [], { cwd: ROOT, encoding: 'utf8' });
const parsed = JSON.parse(rawJson);
const report = {
  generatedAt: new Date().toISOString(),
  codegenSec: Number(genSec),
  compileSec: Number(cmpSec),
  compiler: execFileSync('g++', ['--version'], { encoding: 'utf8' }).split('\n')[0].trim(),
  flags: '-std=c++20 -O3 -DNDEBUG -fno-fast-math',
  ...parsed,
};

fs.mkdirSync(path.dirname(OUT_JSON), { recursive: true });
fs.writeFileSync(OUT_JSON, JSON.stringify(report, null, 2));

console.log('\n[E10] === 20 GeaDSP Microbenchmark Summary ===');
for (const k of report.kernels) {
  console.log(
    `  ${k.id} | Gea=${k.geaNsPerSample.toFixed(2).padStart(7)} ns/op | Man=${k.manualNsPerSample.toFixed(2).padStart(6)} ns/op | Ratio=${k.ratioGeaOverManual.toFixed(2).padStart(6)}x | Err=${k.maxAbsErr.toExponential(1)} | Allocs=${k.geaAllocsInMeasured}/${k.geaAllocBytesInMeasured}B | ${k.name}`
  );
}
console.log(`\n[E10] Saved -> ${OUT_JSON}`);

// Clean up temporary build dir
fs.rmSync(GEN_DIR, { recursive: true, force: true });
