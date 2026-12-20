#!/usr/bin/env node
/**
 * Automated Static Codegen, Numerical Precision, Binary/Memory Footprint, and Sanitizer Audit
 * for MORSE M1 (GeaStack Native DSP PoC).
 */

import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');
const GEN_DIR = path.join(ROOT, 'native', 'generated');
const BUILD_DIR = path.join(ROOT, 'native', 'build');
const REPORTS_DIR = path.join(ROOT, 'tools', 'parity', 'reports');
fs.mkdirSync(REPORTS_DIR, { recursive: true });

function tryExec(cmd, args, env = process.env) {
  try {
    return {
      ok: true,
      stdout: execFileSync(cmd, args, { cwd: ROOT, encoding: 'utf8', env, stdio: ['ignore', 'pipe', 'pipe'] }),
    };
  } catch (err) {
    return {
      ok: false,
      stdout: err.stdout?.toString?.() || '',
      stderr: err.stderr?.toString?.() || err.message,
      status: err.status ?? 1,
    };
  }
}

// 1. Static Codegen Inspection & Numerical Precision Audit
const genFiles = fs.readdirSync(GEN_DIR).filter((f) => f.endsWith('.cpp') || f.endsWith('.hpp') || f.endsWith('.h'));
const dspFiles = genFiles.filter((f) => f.includes('src_dsp_') || f === 'morse_native_entry.hpp' || f === 'morse_native_entry.cpp');

function countRegex(text, re) {
  const m = text.match(re);
  return m ? m.length : 0;
}

const staticAudit = {
  totalGeneratedFiles: genFiles.length,
  runtimeHeader: {},
  dspUnits: {},
  totalsInDspUnits: {
    lines: 0,
    bytes: 0,
    doubleOccurrences: 0,
    floatOccurrences: 0,
    int32Occurrences: 0,
    geaRefOccurrences: 0,
    geaOptionalOccurrences: 0,
    geaStringOccurrences: 0,
    stdStringOccurrences: 0,
    stdMutexOccurrences: 0,
    throwOccurrences: 0,
    tryCatchOccurrences: 0,
    dynamicCastOccurrences: 0,
    mallocNewOccurrences: 0,
    mathCalls: { sin: 0, cos: 0, exp: 0, pow: 0, sqrt: 0, floor: 0, fabs: 0 },
  },
};

const rtPath = path.join(GEN_DIR, 'gea_runtime.h');
if (fs.existsSync(rtPath)) {
  const rtText = fs.readFileSync(rtPath, 'utf8');
  staticAudit.runtimeHeader = {
    bytes: Buffer.byteLength(rtText, 'utf8'),
    lines: rtText.split('\n').length,
    includes: [...new Set((rtText.match(/^#include\s+<[^>]+>/gm) || []).map((s) => s.trim()))].sort(),
    throwCount: countRegex(rtText, /\bthrow\b/g),
    mutexCount: countRegex(rtText, /\bstd::mutex\b|\bpthread_mutex/g),
    mallocNewCount: countRegex(rtText, /\b(?:std::)?(?:malloc|calloc|realloc|aligned_alloc)\b|\bnew\s+/g),
    hasCycleCollector: /cycle_collect|CycleCollector|rc_count|ref_count/i.test(rtText),
    hasSlabAllocator: /slab|Slab|pool|Pool|arena|Arena/i.test(rtText),
  };
}

for (const fname of dspFiles) {
  const text = fs.readFileSync(path.join(GEN_DIR, fname), 'utf8');
  const lines = text.split('\n').length;
  const bytes = Buffer.byteLength(text, 'utf8');
  const stats = {
    lines,
    bytes,
    doubleOccurrences: countRegex(text, /\bdouble\b/g),
    floatOccurrences: countRegex(text, /\bfloat\b/g),
    int32Occurrences: countRegex(text, /\bint32_t\b|\buint32_t\b|\bint64_t\b/g),
    geaRefOccurrences: countRegex(text, /\bgea::Ref\b/g),
    geaOptionalOccurrences: countRegex(text, /\bgea::Optional\b/g),
    geaStringOccurrences: countRegex(text, /\bgea::String\b/g),
    stdStringOccurrences: countRegex(text, /\bstd::string\b/g),
    stdMutexOccurrences: countRegex(text, /\bstd::mutex\b/g),
    throwOccurrences: countRegex(text, /\bthrow\b/g),
    tryCatchOccurrences: countRegex(text, /\btry\s*\{|\bcatch\s*\(/g),
    dynamicCastOccurrences: countRegex(text, /\bdynamic_cast\b/g),
    mallocNewOccurrences: countRegex(text, /\bmalloc\b|\bnew\s+/g),
    mathCalls: {
      sin: countRegex(text, /\b(?:std::)?sin\s*\(/g),
      cos: countRegex(text, /\b(?:std::)?cos\s*\(/g),
      exp: countRegex(text, /\b(?:std::)?exp\s*\(/g),
      pow: countRegex(text, /\b(?:std::)?pow\s*\(/g),
      sqrt: countRegex(text, /\b(?:std::)?sqrt\s*\(/g),
      floor: countRegex(text, /\b(?:std::)?floor\s*\(/g),
      fabs: countRegex(text, /\b(?:std::)?(?:fabs|abs)\s*\(/g),
    },
  };
  staticAudit.dspUnits[fname] = stats;
  for (const k of [
    'lines',
    'bytes',
    'doubleOccurrences',
    'floatOccurrences',
    'int32Occurrences',
    'geaRefOccurrences',
    'geaOptionalOccurrences',
    'geaStringOccurrences',
    'stdStringOccurrences',
    'stdMutexOccurrences',
    'throwOccurrences',
    'tryCatchOccurrences',
    'dynamicCastOccurrences',
    'mallocNewOccurrences',
  ]) {
    staticAudit.totalsInDspUnits[k] += stats[k];
  }
  for (const mk of Object.keys(stats.mathCalls)) {
    staticAudit.totalsInDspUnits.mathCalls[mk] += stats.mathCalls[mk];
  }
}

// 2. Binary & Section Footprint Audit (size, ldd, nm, readelf, strip)
function inspectBinary(binPath) {
  if (!fs.existsSync(binPath)) return null;
  const fileBytes = fs.statSync(binPath).size;
  const sizeRes = tryExec('size', [binPath]);
  let sections = null;
  if (sizeRes.ok) {
    const lines = sizeRes.stdout.trim().split(/\r?\n/);
    if (lines.length >= 2) {
      const parts = lines[1].trim().split(/\s+/);
      sections = {
        text: Number(parts[0]),
        data: Number(parts[1]),
        bss: Number(parts[2]),
        dec: Number(parts[3]),
      };
    }
  }
  const lddRes = tryExec('ldd', [binPath]);
  const sharedLibs = lddRes.ok
    ? lddRes.stdout
        .trim()
        .split(/\r?\n/)
        .map((l) => l.trim())
        .filter(Boolean)
    : [];
  const nmRes = tryExec('nm', ['--defined-only', '-C', binPath]);
  const symbolCount = nmRes.ok ? nmRes.stdout.trim().split(/\r?\n/).filter(Boolean).length : 0;

  return { path: path.relative(ROOT, binPath), fileBytes, sections, sharedLibs, definedSymbolCount: symbolCount };
}

const footprint = {
  release: {},
  debug: {},
  o2: {},
  strippedReleaseRunner: null,
  staticLibraries: {},
};

for (const cfg of ['release', 'o2', 'debug']) {
  for (const name of ['morse_native_runner', 'morse_native_parity', 'morse_native_allocation_test', 'morse_native_benchmark']) {
    const p = path.join(BUILD_DIR, cfg, 'bin', name);
    const info = inspectBinary(p);
    if (info) footprint[cfg][name] = info;
  }
  const geaLib = path.join(BUILD_DIR, cfg, 'lib', 'libmorse_geastack.a');
  const apiLib = path.join(BUILD_DIR, cfg, 'lib', 'libmorse_c_api.a');
  if (fs.existsSync(geaLib)) {
    footprint.staticLibraries[`${cfg}_libmorse_geastack`] = fs.statSync(geaLib).size;
  }
  if (fs.existsSync(apiLib)) {
    footprint.staticLibraries[`${cfg}_libmorse_c_api`] = fs.statSync(apiLib).size;
  }
}

// Create a temporary stripped copy of release morse_native_runner to measure stripped size
const relRunner = path.join(BUILD_DIR, 'release', 'bin', 'morse_native_runner');
if (fs.existsSync(relRunner)) {
  const strippedTmp = path.join(BUILD_DIR, 'release', 'bin', 'morse_native_runner.stripped');
  fs.copyFileSync(relRunner, strippedTmp);
  const stripRes = tryExec('strip', ['--strip-all', strippedTmp]);
  if (stripRes.ok) {
    footprint.strippedReleaseRunner = inspectBinary(strippedTmp);
  }
  fs.rmSync(strippedTmp, { force: true });
}

// Inspect readelf dynamic section on release runner
const readelfRes = fs.existsSync(relRunner) ? tryExec('readelf', ['-d', relRunner]) : { ok: false, stdout: '' };
const neededLibs = readelfRes.ok
  ? readelfRes.stdout
      .split(/\r?\n/)
      .filter((l) => l.includes('(NEEDED)'))
      .map((l) => l.trim())
  : [];

// 3. Sanitizer Audit (ASan + UBSan + honest LSan check)
const sanitizerAudit = {
  sanBuilt: false,
  asanUbsanRunnerPass: null,
  asanUbsanAllocTestPass: null,
  lsanSupportedInContainer: null,
  lsanNote: '',
};

const sanRunner = path.join(BUILD_DIR, 'san', 'bin', 'morse_native_runner');
const sanAlloc = path.join(BUILD_DIR, 'san', 'bin', 'morse_native_allocation_test');
if (fs.existsSync(sanRunner)) {
  sanitizerAudit.sanBuilt = true;
  // First test with detect_leaks=1 to honestly determine whether LSan ptrace works in this container
  const lsanProbe = tryExec(sanRunner, [], {
    ...process.env,
    ASAN_OPTIONS: 'detect_leaks=1:halt_on_error=1',
    UBSAN_OPTIONS: 'print_stacktrace=1:halt_on_error=1',
  });
  if (lsanProbe.ok) {
    sanitizerAudit.lsanSupportedInContainer = true;
    sanitizerAudit.lsanNote = 'LSan ran cleanly with detect_leaks=1 and reported 0 leaks.';
    sanitizerAudit.asanUbsanRunnerPass = true;
  } else {
    const combined = `${lsanProbe.stdout}\n${lsanProbe.stderr}`;
    if (combined.includes('ptrace') || combined.includes('LeakSanitizer has encountered a fatal error')) {
      sanitizerAudit.lsanSupportedInContainer = false;
      sanitizerAudit.lsanNote =
        'Container kernel/seccomp restricts ptrace required by LeakSanitizer; ASan+UBSan verified with detect_leaks=0.';
      const asanRun = tryExec(sanRunner, [], {
        ...process.env,
        ASAN_OPTIONS: 'detect_leaks=0:halt_on_error=1',
        UBSAN_OPTIONS: 'print_stacktrace=1:halt_on_error=1',
      });
      sanitizerAudit.asanUbsanRunnerPass = asanRun.ok;
    } else {
      sanitizerAudit.lsanSupportedInContainer = true;
      sanitizerAudit.lsanNote = `LSan/ASan reported findings: ${combined.slice(0, 600)}`;
      sanitizerAudit.asanUbsanRunnerPass = false;
    }
  }

  if (fs.existsSync(sanAlloc)) {
    const allocRun = tryExec(sanAlloc, [], {
      ...process.env,
      ASAN_OPTIONS: 'detect_leaks=0:halt_on_error=1',
      UBSAN_OPTIONS: 'print_stacktrace=1:halt_on_error=1',
    });
    sanitizerAudit.asanUbsanAllocTestPass = allocRun.ok;
  }
}

const report = {
  generatedAt: new Date().toISOString(),
  staticAudit,
  neededDynamicLibs: neededLibs,
  footprint,
  sanitizerAudit,
};

const outPath = path.join(REPORTS_DIR, 'audit-report.json');
fs.writeFileSync(outPath, JSON.stringify(report, null, 2) + '\n', 'utf8');

console.log('[native:audit] Static & Binary Footprint Audit Complete');
console.log(
  `  gea_runtime.h: ${(staticAudit.runtimeHeader.bytes / 1024).toFixed(1)} KB (${staticAudit.runtimeHeader.lines} lines)`
);
console.log(
  `  DSP units totals: ${staticAudit.totalsInDspUnits.lines} lines | double=${staticAudit.totalsInDspUnits.doubleOccurrences} float=${staticAudit.totalsInDspUnits.floatOccurrences} gea::Ref=${staticAudit.totalsInDspUnits.geaRefOccurrences} gea::Optional=${staticAudit.totalsInDspUnits.geaOptionalOccurrences}`
);
if (footprint.release.morse_native_runner) {
  const r = footprint.release.morse_native_runner;
  console.log(
    `  Release runner: ${(r.fileBytes / 1024).toFixed(1)} KB | .text=${r.sections?.text} .data=${r.sections?.data} .bss=${r.sections?.bss}`
  );
}
if (footprint.strippedReleaseRunner) {
  console.log(
    `  Stripped release runner: ${(footprint.strippedReleaseRunner.fileBytes / 1024).toFixed(1)} KB`
  );
}
console.log(
  `  Sanitizers: built=${sanitizerAudit.sanBuilt} asan+ubsan=${sanitizerAudit.asanUbsanRunnerPass} lsanSupported=${sanitizerAudit.lsanSupportedInContainer}`
);
console.log(`[native:audit] Saved -> ${path.relative(ROOT, outPath)}`);
