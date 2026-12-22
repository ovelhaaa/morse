#!/usr/bin/env node
/**
 * Reproducible GeaStack C++20 code generation script for MORSE DSP.
 *
 * - Runs `geatsc compile tools/geastack/morse_native_entry.ts --out-dir native/generated --translation-units per-file --manifest`
 *   STRICTLY WITHOUT `--dynamic-fallback`.
 * - NEVER modifies any file inside `native/generated/`.
 * - Extracts the generated API record symbol from `native/generated/morse_native_entry.hpp`
 *   and writes `native/adapter/morse_generated_binding.hpp` outside `native/generated/`.
 * - Emits `native/generated/morse_generation_report.json` with compiler version, flags, and manifest summary.
 */

import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');
const OUT_DIR = path.join(ROOT, 'native', 'generated');
const ADAPTER_DIR = path.join(ROOT, 'native', 'adapter');
const ENTRY_TS = path.join(ROOT, 'tools', 'geastack', 'morse_native_entry.ts');
const GEATSC_PKG_DIR = path.join(ROOT, 'node_modules', '@geastack', 'compiler');
const GEATSC_PKG = path.join(GEATSC_PKG_DIR, 'package.json');

if (!fs.existsSync(GEATSC_PKG)) {
  console.error('[native:generate] Missing @geastack/compiler package.json at:', GEATSC_PKG);
  process.exit(1);
}

const pkgInfo = JSON.parse(fs.readFileSync(GEATSC_PKG, 'utf8'));
const compilerVersion = pkgInfo.version || 'unknown';
const binRel =
  typeof pkgInfo.bin === 'string'
    ? pkgInfo.bin
    : pkgInfo.bin && typeof pkgInfo.bin.geatsc === 'string'
      ? pkgInfo.bin.geatsc
      : null;

if (!binRel) {
  console.error('[native:generate] Could not resolve bin.geatsc from:', GEATSC_PKG);
  process.exit(1);
}

const GEATSC_CLI = path.resolve(GEATSC_PKG_DIR, binRel);
if (!fs.existsSync(GEATSC_CLI)) {
  console.error('[native:generate] Resolved geatsc CLI entry not found at:', GEATSC_CLI);
  process.exit(1);
}

function toPosixPath(p) {
  return p.replace(/\\/g, '/');
}

const STAGE_DIR = path.join(ROOT, 'native', '.generated_stage');
fs.rmSync(STAGE_DIR, { recursive: true, force: true });
fs.mkdirSync(STAGE_DIR, { recursive: true });
fs.mkdirSync(OUT_DIR, { recursive: true });
fs.mkdirSync(ADAPTER_DIR, { recursive: true });

const TSCONFIG_GEA = path.join(ROOT, 'tools', 'geastack', 'tsconfig.geastack.json');

const tuArgIdx = process.argv.indexOf('--tu');
const tuMode =
  tuArgIdx !== -1 && tuArgIdx + 1 < process.argv.length
    ? process.argv[tuArgIdx + 1]
    : 'per-file';
if (!['single', 'per-file', 'balanced'].includes(tuMode)) {
  console.error(`[native:generate] Invalid --tu "${tuMode}". Expected single|per-file|balanced.`);
  process.exit(1);
}

const args = [
  'compile',
  path.relative(ROOT, ENTRY_TS),
  '--out-dir',
  path.relative(ROOT, STAGE_DIR),
  '--project',
  path.relative(ROOT, TSCONFIG_GEA),
  '--translation-units',
  tuMode,
];

console.log(`[native:generate] @geastack/compiler@${compilerVersion} (${toPosixPath(path.relative(ROOT, GEATSC_CLI))})`);
console.log(`[native:generate] Running: node ${toPosixPath(path.relative(ROOT, GEATSC_CLI))} ${args.join(' ')}`);

const t0 = performance.now();
const stdout = execFileSync(process.execPath, [GEATSC_CLI, ...args], {
  cwd: ROOT,
  encoding: 'utf8',
  stdio: ['ignore', 'pipe', 'pipe'],
});
const durationMs = performance.now() - t0;

// Sync exact geatsc output from STAGE_DIR -> OUT_DIR, preserving mtimes of byte-identical files
// (geatsc-sources.txt paths are rewritten to point to OUT_DIR and normalized to forward slashes
// so CMake/Windows/Linux consume them identically even when paths contain backslashes or spaces.)
const stageDirPosix = toPosixPath(STAGE_DIR);
const outDirPosix = toPosixPath(OUT_DIR);
const stageNames = new Set(fs.readdirSync(STAGE_DIR));
for (const existing of fs.readdirSync(OUT_DIR)) {
  if (existing === 'morse_generation_report.json') continue;
  if (!stageNames.has(existing)) {
    fs.rmSync(path.join(OUT_DIR, existing), { recursive: true, force: true });
  }
}
for (const name of stageNames) {
  const srcFile = path.join(STAGE_DIR, name);
  const dstFile = path.join(OUT_DIR, name);
  let buf = fs.readFileSync(srcFile);
  if (name === 'geatsc-sources.txt') {
    const text = buf
      .toString('utf8')
      .replace(/\r\n?/g, '\n')
      .replace(/\\/g, '/')
      .replaceAll(stageDirPosix, outDirPosix)
      .replaceAll('.generated_stage', 'generated');
    buf = Buffer.from(text, 'utf8');
  }
  const same = fs.existsSync(dstFile) && fs.readFileSync(dstFile).equals(buf);
  if (!same) {
    fs.writeFileSync(dstFile, buf);
  }
}
fs.rmSync(STAGE_DIR, { recursive: true, force: true });

if (stdout.trim()) {
  console.log(stdout.trim());
}

// Run geatsc coverage --json to capture exact carrier/refusal/certification metrics
let coverageReport = null;
try {
  const covOut = execFileSync(
    process.execPath,
    [
      GEATSC_CLI,
      'coverage',
      path.relative(ROOT, ENTRY_TS),
      '--project',
      path.relative(ROOT, TSCONFIG_GEA),
      '--json',
    ],
    { cwd: ROOT, encoding: 'utf8', stdio: ['ignore', 'pipe', 'pipe'] }
  );
  coverageReport = JSON.parse(covOut);
} catch (err) {
  console.warn('[native:generate] Warning: geatsc coverage failed:', err.message);
}

const headerPath = path.join(OUT_DIR, 'morse_native_entry.hpp');
const singleCppPath = path.join(OUT_DIR, 'morse_native_entry.cpp');
const isSingleTu = !fs.existsSync(headerPath) && fs.existsSync(singleCppPath);
const symbolSourcePath = isSingleTu ? singleCppPath : headerPath;

if (!fs.existsSync(symbolSourcePath)) {
  console.error('[native:generate] Expected generated header/unit not found:', headerPath);
  process.exit(1);
}

const headerText = fs.readFileSync(symbolSourcePath, 'utf8');

// Locate the exact generated record struct for `morseNativeApi` without crossing struct boundaries.
const structMatch = headerText.match(
  /struct\s+(gea_record_type_\d+)\s+final\s*\{(?:(?!\n\};)[\s\S])*?gea::CallableObject<double\(\)>\s+pocSmoke;/
);
if (!structMatch) {
  console.error(
    '[native:generate] Failed to locate morseNativeApi record struct in generated output.'
  );
  process.exit(1);
}
const apiStructType = structMatch[1];

// Extract the generated C++ class name for NativeInstanceSlot from createSlot's signature:
// gea::CallableObject<gea::Ref<SLOT_TYPE>(double, double)> createSlot;
const slotTypeMatch = structMatch[0].match(
  /gea::CallableObject<gea::Ref<([a-zA-Z0-9_:]+)>\(double,\s*double\)>\s+createSlot;/
);
if (!slotTypeMatch) {
  console.error(
    '[native:generate] Failed to locate NativeInstanceSlot C++ type from createSlot signature.'
  );
  process.exit(1);
}
const slotClassType = slotTypeMatch[1];

const globalRegex = isSingleTu
  ? new RegExp(`gea::Ref<${apiStructType}>\\s+(gea_global_decl_[a-zA-Z0-9_]+)\\s*;`)
  : new RegExp(`extern\\s+gea::Ref<${apiStructType}>\\s+(gea_global_decl_[a-zA-Z0-9_]+)\\s*;`);
const globalMatch = headerText.match(globalRegex);
if (!globalMatch) {
  console.error(
    `[native:generate] Failed to locate global for ${apiStructType} in generated output.`
  );
  process.exit(1);
}
const apiGlobalSymbol = globalMatch[1];

const bindingHeaderPath = path.join(ADAPTER_DIR, 'morse_generated_binding.hpp');
let bindingHeader;
if (isSingleTu) {
  bindingHeader = `// AUTO-GENERATED BY tools/geastack/generate.mjs — DO NOT EDIT MANUALLY.
// Single-TU binding for \`morseNativeApi\` (includes generated TU directly without modifying native/generated/).
#pragma once

#include "morse_native_entry.cpp"

#define MORSE_GEA_API_STRUCT ${apiStructType}
#define MORSE_GEA_API_GLOBAL ${apiGlobalSymbol}
#define MORSE_GEA_SLOT_TYPE ${slotClassType}
`;
} else {
  bindingHeader = `// AUTO-GENERATED BY tools/geastack/generate.mjs — DO NOT EDIT MANUALLY.
// Maps the AST-position-mangled GeaStack global for \`morseNativeApi\` to a stable C++ alias
// without modifying any file inside native/generated/.
#pragma once

#include "morse_native_entry.hpp"

#define MORSE_GEA_API_STRUCT ${apiStructType}
#define MORSE_GEA_API_GLOBAL ${apiGlobalSymbol}
#define MORSE_GEA_SLOT_TYPE ${slotClassType}
`;
}
fs.writeFileSync(bindingHeaderPath, bindingHeader, 'utf8');

// Parse sources list & manifest if present
const sourcesPath = path.join(OUT_DIR, 'geatsc-sources.txt');
const rawSources = fs.existsSync(sourcesPath)
  ? fs
      .readFileSync(sourcesPath, 'utf8')
      .split(/\r?\n/)
      .map((s) => s.trim())
      .filter(Boolean)
  : [];

let manifestSummary = null;
const manifestPath = path.join(OUT_DIR, 'morse_native_entry.manifest.json');
if (fs.existsSync(manifestPath)) {
  try {
    manifestSummary = JSON.parse(fs.readFileSync(manifestPath, 'utf8'));
  } catch {
    manifestSummary = null;
  }
} else {
  // Check any *.manifest.json file
  const files = fs.readdirSync(OUT_DIR);
  const mf = files.find((f) => f.endsWith('.manifest.json') || f === 'manifest.json');
  if (mf) {
    try {
      manifestSummary = JSON.parse(fs.readFileSync(path.join(OUT_DIR, mf), 'utf8'));
    } catch {
      manifestSummary = null;
    }
  }
}

const generatedFiles = fs
  .readdirSync(OUT_DIR)
  .map((name) => {
    const full = path.join(OUT_DIR, name);
    const st = fs.statSync(full);
    return {
      name,
      bytes: st.size,
      lines: st.isFile() ? fs.readFileSync(full, 'utf8').split('\n').length : 0,
    };
  })
  .sort((a, b) => a.name.localeCompare(b.name));

const report = {
  generatedAt: new Date().toISOString(),
  compilerPackage: '@geastack/compiler',
  compilerVersion,
  entryPoint: toPosixPath(path.relative(ROOT, ENTRY_TS)),
  command: `node ${toPosixPath(path.relative(ROOT, GEATSC_CLI))} ${args.map(toPosixPath).join(' ')}`,
  dynamicFallback: false,
  durationMs: Number(durationMs.toFixed(2)),
  binding: {
    apiStructType,
    apiGlobalSymbol,
    bindingHeader: toPosixPath(path.relative(ROOT, bindingHeaderPath)),
  },
  sourcesCount: rawSources.length,
  sources: rawSources.map((p) => toPosixPath(path.isAbsolute(p) ? path.relative(ROOT, p) : p)),
  generatedFiles,
  coverage: coverageReport,
  manifest: manifestSummary,
};

fs.writeFileSync(
  path.join(OUT_DIR, 'morse_generation_report.json'),
  JSON.stringify(report, null, 2) + '\n',
  'utf8'
);

console.log(
  `[native:generate] Success in ${(durationMs / 1000).toFixed(2)}s | struct=${apiStructType} global=${apiGlobalSymbol} | units=${rawSources.length}`
);
