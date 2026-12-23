#!/usr/bin/env node
/**
 * E09 — Compiler, Translation-Unit, Linker & GeaStack Runtime Macro Matrix Runner.
 *
 * Benchmarks all build configurations on the exact same M1.5 canonical TypeScript DSP
 * without modifying source code or using -ffast-math.
 *
 * Measures for each configuration:
 *   - Codegen time & generated lines/TUs
 *   - Native C++20 compile/link time
 *   - Binary file size + ELF section sizes (`size`: .text, .data, .bss)
 *   - Quick parity status (Layer A + Layer B vs M1 baseline)
 *   - Hot-path allocation count (morse_native_allocation_test)
 *   - B01 / B02 / B08 / B09 median, p95, p99, overhead vs Manual
 *
 * Also performs Section 18 Minimal Runtime & Dead-Code Audit using `size`, `readelf -S`,
 * `nm --size-sort`, and linker map (`-Wl,-Map=...`) on the `--gc-sections` build.
 */

import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');
const REPORT_DIR = path.join(ROOT, 'tools', 'parity', 'reports');
fs.mkdirSync(REPORT_DIR, { recursive: true });

function execText(cmd, args) {
  return execFileSync(cmd, args, {
    cwd: ROOT,
    encoding: 'utf8',
    maxBuffer: 64 * 1024 * 1024,
  });
}

function parseElfSize(binPath) {
  const out = execText('size', [binPath]);
  const lines = out.trim().split(/\r?\n/);
  if (lines.length < 2) return null;
  const cols = lines[1].trim().split(/\s+/);
  return {
    textBytes: Number(cols[0]),
    dataBytes: Number(cols[1]),
    bssBytes: Number(cols[2]),
    totalElfBytes: Number(cols[3]),
    fileBytes: fs.statSync(binPath).size,
  };
}

const MATRIX = [
  {
    id: 'gcc_perfile_O3',
    label: 'GCC 12.2 | per-file | -O3',
    tu: 'per-file',
    config: 'release',
    outSubdir: 'release',
    reuseExisting: true,
    buildArgs: ['--config', 'release', '--jobs', '2'],
  },
  {
    id: 'gcc_single_O2',
    label: 'GCC 12.2 | single TU | -O2',
    tu: 'single',
    config: 'o2',
    outSubdir: 'e09_single_o2',
    buildArgs: ['--config', 'o2', '--jobs', '2', '--out-subdir', 'e09_single_o2', '--clean', '--targets', 'morse_native_benchmark,morse_native_parity,morse_native_allocation_test'],
  },
  {
    id: 'gcc_single_O3',
    label: 'GCC 12.2 | single TU | -O3',
    tu: 'single',
    config: 'release',
    outSubdir: 'e09_single_o3',
    buildArgs: ['--config', 'release', '--jobs', '2', '--out-subdir', 'e09_single_o3', '--clean', '--targets', 'morse_native_benchmark,morse_native_parity,morse_native_allocation_test'],
  },
  {
    id: 'gcc_single_O3_gc',
    label: 'GCC 12.2 | single TU | -O3 + --gc-sections',
    tu: 'single',
    config: 'release',
    outSubdir: 'e09_single_o3_gc',
    auditRuntime: true,
    buildArgs: ['--config', 'release', '--jobs', '2', '--gc-sections', '--linker-map', '--out-subdir', 'e09_single_o3_gc', '--clean', '--targets', 'morse_native_benchmark,morse_native_parity,morse_native_allocation_test'],
  },
  {
    id: 'gcc_single_O3_lto',
    label: 'GCC 12.2 | single TU | -O3 + -flto',
    tu: 'single',
    config: 'release',
    outSubdir: 'e09_single_o3_lto',
    buildArgs: ['--config', 'release', '--jobs', '1', '--lto', '--out-subdir', 'e09_single_o3_lto', '--clean', '--targets', 'morse_native_benchmark,morse_native_parity,morse_native_allocation_test'],
  },
  {
    id: 'gcc_single_O3_st_compact',
    label: 'GCC 12.2 | single TU | -O3 + SINGLE_THREADED + COMPACT_ALLOC + --gc-sections',
    tu: 'single',
    config: 'release',
    outSubdir: 'e09_single_o3_st_compact',
    buildArgs: [
      '--config', 'release',
      '--jobs', '2',
      '--gc-sections',
      '--define', 'GEA_RUNTIME_SINGLE_THREADED=1,GEA_RUNTIME_COMPACT_ALLOCATION=1',
      '--out-subdir', 'e09_single_o3_st_compact',
      '--clean',
      '--targets', 'morse_native_benchmark,morse_native_parity,morse_native_allocation_test',
    ],
  },
];

const batchArgIdx = process.argv.indexOf('--batch');
const batchNum = batchArgIdx !== -1 ? Number(process.argv[batchArgIdx + 1]) : 0;
const outPath = path.join(REPORT_DIR, 'e09-compiler-matrix.json');
let existingResults = [];
let existingAudit = null;
if (batchNum > 0 && fs.existsSync(outPath)) {
  try {
    const prev = JSON.parse(fs.readFileSync(outPath, 'utf8'));
    existingResults = Array.isArray(prev.matrix) ? prev.matrix : [];
    existingAudit = prev.runtimeAudit || null;
  } catch {}
}

const activeMatrix =
  batchNum === 1
    ? MATRIX.slice(0, 3)
    : batchNum === 2
      ? MATRIX.slice(3)
      : MATRIX;

let currentTu = null;
const results = [...existingResults];
let runtimeAudit = existingAudit;

for (const row of activeMatrix) {
  console.log(`\n[E09] === ${row.id}: ${row.label} ===`);
  let codegenSec = 0;
  let generatedUnits = 0;

  const binDir = path.join(ROOT, 'native', 'build', row.outSubdir, 'bin');
  const benchBin = path.join(binDir, 'morse_native_benchmark');
  const allocBin = path.join(binDir, 'morse_native_allocation_test');
  const parityBin = path.join(binDir, 'morse_native_parity');
  const alreadyBuilt =
    !process.argv.includes('--force') &&
    fs.existsSync(benchBin) &&
    fs.existsSync(allocBin) &&
    fs.existsSync(parityBin);

  if (!row.reuseExisting && !alreadyBuilt && row.tu !== currentTu) {
    const t0 = performance.now();
    execFileSync(process.execPath, ['tools/geastack/generate.mjs', '--tu', row.tu], {
      cwd: ROOT,
      stdio: 'inherit',
    });
    codegenSec = (performance.now() - t0) / 1000;
    currentTu = row.tu;
  }

  const genReport = JSON.parse(
    fs.readFileSync(path.join(ROOT, 'native', 'generated', 'morse_generation_report.json'), 'utf8')
  );
  if (codegenSec === 0) codegenSec = (genReport.durationMs || 0) / 1000;
  generatedUnits = genReport.unitCount || 0;

  let buildSec = 0;
  if (!row.reuseExisting && !alreadyBuilt) {
    const t0 = performance.now();
    execFileSync(process.execPath, ['tools/geastack/build.mjs', ...row.buildArgs], {
      cwd: ROOT,
      stdio: 'inherit',
    });
    buildSec = (performance.now() - t0) / 1000;
  } else {
    const metaPath = path.join(ROOT, 'native', 'build', row.outSubdir, 'build_meta.json');
    if (fs.existsSync(metaPath)) {
      const m = JSON.parse(fs.readFileSync(metaPath, 'utf8'));
      buildSec = m.durationSec || 0;
    }
  }

  const elf = parseElfSize(benchBin);

  // Run quick benchmark
  const benchJson = JSON.parse(execText(benchBin, ['--quick']));
  const byId = Object.fromEntries(benchJson.benchmarks.map((b) => [b.id, b]));

  // Run allocation test
  const allocJson = JSON.parse(execText(allocBin, []));
  const hotAllocs = allocJson.phases
    .filter((p) => p.realtimeCritical)
    .reduce((acc, p) => acc + p.allocCount, 0);
  const runtimeInitBytes =
    allocJson.phases.find((p) => p.name === 'runtime_init')?.totalBytes ?? 0;
  const instanceCreateBytes =
    allocJson.phases.find((p) => p.name === 'instance_create')?.totalBytes ?? 0;

  // Run quick parity against this exact build's binary
  execText('node', [
    '--import', 'tsx',
    'tools/parity/run-parity.ts',
    '--suite', 'quick',
    '--config', row.config,
    '--binary', parityBin,
    '--out-tag', row.id,
  ]);
  const parityReportPath = path.join(REPORT_DIR, `parity-quick-${row.config}-${row.id}.json`);
  const parityJson = JSON.parse(fs.readFileSync(parityReportPath, 'utf8'));

  const b01 = byId.B01;
  const b02 = byId.B02;
  const b04 = byId.B04;
  const b05 = byId.B05;
  const b07 = byId.B07;
  const b08 = byId.B08;
  const b09 = byId.B09;

  const entry = {
    id: row.id,
    label: row.label,
    tu: row.tu,
    config: row.config,
    codegenSec: Number(codegenSec.toFixed(2)),
    buildSec: Number(buildSec.toFixed(2)),
    generatedUnits,
    elf,
    parityLayerA: `${parityJson.bitExactCount}/${parityJson.totalScenarios} BIT_EXACT (${parityJson.failCount} FAIL)`,
    parityLayerB: parityJson.layerB
      ? `${parityJson.layerB.bitExactCount}/${parityJson.layerB.checkedScenarios} BIT_EXACT (${parityJson.layerB.failCount} FAIL)`
      : 'N/A',
    manualRefParityMaxAbsErr: benchJson.manualRefParityMaxAbsErr,
    hotAllocs,
    runtimeInitBytes,
    instanceCreateBytes,
    B01_medianUs: b01.medianUs,
    B01_p95Us: b01.p95Us,
    B01_p99Us: b01.p99Us,
    B02_medianUs: b02.medianUs,
    B02_p95Us: b02.p95Us,
    B02_p99Us: b02.p99Us,
    B04_medianUs: b04.medianUs,
    B05_medianUs: b05.medianUs,
    B07_medianUs: b07.medianUs,
    B08_manualOnUs: b08.medianUs,
    B09_manualOffUs: b09.medianUs,
    overheadOnX: Number((b01.medianUs / b08.medianUs).toFixed(2)),
    overheadOffX: Number((b02.medianUs / b09.medianUs).toFixed(2)),
  };
  const prevIdx = results.findIndex((r) => r.id === entry.id);
  if (prevIdx !== -1) results[prevIdx] = entry;
  else results.push(entry);
  console.log(
    `[E09] ${row.id}: build=${entry.buildSec}s .text=${elf.textBytes}B B01=${b01.medianUs.toFixed(2)}us (${entry.overheadOnX}x) B02=${b02.medianUs.toFixed(2)}us (${entry.overheadOffX}x) hotAllocs=${hotAllocs} parity=${entry.parityLayerA}`
  );

  // Section 18: Minimal Runtime & Dead-Code Symbol Audit on --gc-sections build
  if (row.auditRuntime) {
    const nmOut = execText('nm', ['--size-sort', '--demangle', '-C', benchBin]);
    const lines = nmOut.trim().split(/\r?\n/);
    const buckets = {
      dsp_user_code: 0,
      gea_typed_array_and_array: 0,
      gea_alloc_and_ref: 0,
      gea_dynamic_string_record_misc: 0,
      gea_math_number_date_regex_json: 0,
      std_and_crt_other: 0,
    };
    const topSymbols = [];
    for (const line of lines) {
      const m = line.match(/^([0-9a-f]+)\s+([0-9a-f]+)\s+(\S)\s+(.*)$/);
      if (!m) continue;
      const sz = parseInt(m[2], 16);
      const sym = m[4];
      if (sym.includes('gea_program___gea_top_level') || sym.includes('morse_')) {
        buckets.dsp_user_code += sz;
      } else if (sym.includes('TypedArray') || sym.includes('ArrayObject')) {
        buckets.gea_typed_array_and_array += sz;
      } else if (sym.includes('AllocationPool') || sym.includes('gea::Ref') || sym.includes('gea::detail')) {
        buckets.gea_alloc_and_ref += sz;
      } else if (sym.includes('RegExp') || sym.includes('JSON') || sym.includes('Date') || sym.includes('Math') || sym.includes('Number')) {
        buckets.gea_math_number_date_regex_json += sz;
      } else if (sym.includes('gea::')) {
        buckets.gea_dynamic_string_record_misc += sz;
      } else {
        buckets.std_and_crt_other += sz;
      }
      topSymbols.push({ size: sz, type: m[3], symbol: sym.slice(0, 140) });
    }
    topSymbols.sort((a, b) => b.size - a.size);

    // Check linker map for discarded sections count
    const mapPath = path.join(ROOT, 'native', 'build', row.outSubdir, 'morse_native_benchmark.map');
    let discardedSections = 0;
    if (fs.existsSync(mapPath)) {
      const mapTxt = fs.readFileSync(mapPath, 'utf8');
      const idx = mapTxt.indexOf('Discarded input sections');
      const endIdx = mapTxt.indexOf('Memory Configuration', idx > 0 ? idx : 0);
      if (idx !== -1 && endIdx !== -1) {
        const block = mapTxt.slice(idx, endIdx);
        discardedSections = (block.match(/^\s+\.[a-zA-Z0-9_.$]+/gm) || []).length;
      }
    }

    runtimeAudit = {
      binary: benchBin,
      elf,
      discardedInputSectionsByGc: discardedSections,
      symbolBucketsBytes: buckets,
      top25LargestSymbols: topSymbols.slice(0, 25),
    };
  }

  const writeReport = () => {
    const outReport = {
      generatedAt: new Date().toISOString(),
      hostCompiler: execText('g++', ['--version']).split('\n')[0].trim(),
      clangStatus: 'UNVERIFIED (clang++ not installed in container)',
      balancedTuStatus:
        'ABORTED_CONTAINER_TIMEOUT (geatsc --translation-units balanced stalled/OOMed the 4 GB RAM / 0 swap container)',
      fastMathUsed: false,
      matrix: results,
      runtimeAudit,
    };
    fs.writeFileSync(outPath, JSON.stringify(outReport, null, 2));
  };
  writeReport();

  // Clean up temporary e09_* build artifacts after measuring to keep disk/RAM lean
  if (!row.reuseExisting && row.outSubdir.startsWith('e09_')) {
    fs.rmSync(path.join(ROOT, 'native', 'build', row.outSubdir), { recursive: true, force: true });
  }
}

// Restore per-file generated C++ so native/generated/ stays consistent with default npm run native:generate
if (batchNum !== 1 && currentTu !== 'per-file') {
  console.log('\n[E09] Restoring default per-file generation in native/generated/...');
  execFileSync(process.execPath, ['tools/geastack/generate.mjs', '--tu', 'per-file'], {
    cwd: ROOT,
    stdio: 'inherit',
  });
}

console.log(`\n[E09] Saved report -> ${outPath}`);
