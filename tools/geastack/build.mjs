#!/usr/bin/env node
/**
 * Builds MORSE native C++20 libraries & executables using either CMake (if configured)
 * or direct g++20 with GCC Precompiled Header (PCH) acceleration for the 2.75 MB gea_runtime.h.
 *
 * Usage:
 *   node tools/geastack/build.mjs [--config release|o2|debug|san] [--jobs N] [--clean]
 */

import { execFile, execFileSync } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');
const NATIVE_DIR = path.join(ROOT, 'native');
const GEN_DIR = path.join(NATIVE_DIR, 'generated');
const BUILD_ROOT = path.join(NATIVE_DIR, 'build');

function getArg(flag, fallback = null) {
  const idx = process.argv.indexOf(flag);
  if (idx !== -1 && idx + 1 < process.argv.length) return process.argv[idx + 1];
  return fallback;
}

const config = (getArg('--config', 'release') || 'release').toLowerCase();
const clean = process.argv.includes('--clean');
const validConfigs = ['release', 'o2', 'debug', 'san'];
if (!validConfigs.includes(config)) {
  console.error(`[native:build] Invalid --config "${config}". Expected one of: ${validConfigs.join(', ')}`);
  process.exit(1);
}

const cpuCount = Math.max(1, os.cpus().length);
const defaultJobs = config === 'san' ? 1 : Math.min(4, cpuCount);
const jobs = Math.max(1, Number(getArg('--jobs', String(defaultJobs))) || defaultJobs);

const sourcesFile = path.join(GEN_DIR, 'geatsc-sources.txt');
if (!fs.existsSync(sourcesFile)) {
  console.error('[native:build] Missing native/generated/geatsc-sources.txt. Run `npm run native:generate` first.');
  process.exit(1);
}

const outDir = path.join(BUILD_ROOT, config);
if (clean) {
  fs.rmSync(outDir, { recursive: true, force: true });
}

// If CMake is present and configured this build dir, delegate to cmake --build.
const cmakeCache = path.join(outDir, 'CMakeCache.txt');
let hasCmake = false;
try {
  execFileSync('which', ['cmake'], { stdio: 'ignore' });
  hasCmake = fs.existsSync(cmakeCache);
} catch {
  hasCmake = false;
}

if (hasCmake) {
  console.log(`[native:build] Building via CMake (${config}, jobs=${jobs})...`);
  execFileSync('cmake', ['--build', outDir, '--parallel', String(jobs)], {
    cwd: ROOT,
    stdio: 'inherit',
  });
  process.exit(0);
}

const objDir = path.join(outDir, 'obj');
const pchDir = path.join(outDir, 'pch');
const binDir = path.join(outDir, 'bin');
const libDir = path.join(outDir, 'lib');
fs.mkdirSync(objDir, { recursive: true });
fs.mkdirSync(pchDir, { recursive: true });
fs.mkdirSync(binDir, { recursive: true });
fs.mkdirSync(libDir, { recursive: true });

// Optimization & sanitizer flags (NEVER -ffast-math in parity builds!)
const configFlags = {
  release: {
    compile: ['-O3', '-DNDEBUG'],
    link: [],
  },
  o2: {
    compile: ['-O2', '-DNDEBUG'],
    link: [],
  },
  debug: {
    compile: ['-O0', '-g'],
    link: [],
  },
  san: {
    compile: ['-O1', '-g', '-fsanitize=address,undefined', '-fno-omit-frame-pointer'],
    link: ['-fsanitize=address,undefined'],
  },
}[config];

const cxx = 'g++';
const commonCompileFlags = [
  '-std=c++20',
  ...configFlags.compile,
  '-fno-fast-math',
  '-fPIC',
  '-Wall',
  '-Wextra',
  '-Wno-unused-parameter',
  '-Wno-unused-variable',
  '-Wno-unused-but-set-variable',
  '-Wno-sign-compare',
  '-Wno-missing-field-initializers',
];

const generatedSources = fs
  .readFileSync(sourcesFile, 'utf8')
  .split(/\r?\n/)
  .map((line) => line.trim())
  .filter(Boolean)
  .map((p) => (path.isAbsolute(p) ? p : path.resolve(GEN_DIR, p)));

function runAsync(cmd, args) {
  return new Promise((resolve, reject) => {
    execFile(cmd, args, { cwd: ROOT, maxBuffer: 16 * 1024 * 1024 }, (err, stdout, stderr) => {
      if (err) {
        const msg = [stdout, stderr, err.message].filter(Boolean).join('\n');
        reject(new Error(`${cmd} ${args.join(' ')}\n${msg}`));
      } else {
        resolve({ stdout, stderr });
      }
    });
  });
}

async function runPool(tasks, concurrency) {
  let nextIdx = 0;
  const workers = Array.from({ length: Math.min(concurrency, tasks.length) }, async () => {
    while (nextIdx < tasks.length) {
      const i = nextIdx++;
      await tasks[i]();
    }
  });
  await Promise.all(workers);
}

function isUpToDate(outputPath, inputPaths) {
  if (!fs.existsSync(outputPath)) return false;
  const outMtime = fs.statSync(outputPath).mtimeMs;
  for (const inp of inputPaths) {
    if (!fs.existsSync(inp)) return false;
    if (fs.statSync(inp).mtimeMs > outMtime) return false;
  }
  return true;
}

const tTotal = performance.now();

// Step 1: Precompile morse_native_entry.hpp (which pulls in the 2.75 MB gea_runtime.h)
// into outDir/pch/morse_native_entry.hpp.gch so every TU parses it ONCE instead of 11x!
const pchWrapperPath = path.join(pchDir, 'morse_native_entry.hpp');
const pchGchPath = path.join(pchDir, 'morse_native_entry.hpp.gch');
const realHeaderPath = path.join(GEN_DIR, 'morse_native_entry.hpp');
const realRuntimePath = path.join(GEN_DIR, 'gea_runtime.h');

const wrapperContent = `#pragma once\n#include "${realHeaderPath.replace(/\\/g, '/')}"\n`;
if (!fs.existsSync(pchWrapperPath) || fs.readFileSync(pchWrapperPath, 'utf8') !== wrapperContent) {
  fs.writeFileSync(pchWrapperPath, wrapperContent, 'utf8');
}

if (!isUpToDate(pchGchPath, [pchWrapperPath, realHeaderPath, realRuntimePath])) {
  const tPch = performance.now();
  console.log(`[native:build:${config}] Precompiling GeaStack PCH (morse_native_entry.hpp.gch)...`);
  await runAsync(cxx, [
    ...commonCompileFlags,
    '-x',
    'c++-header',
    '-I',
    GEN_DIR,
    pchWrapperPath,
    '-o',
    pchGchPath,
  ]);
  console.log(
    `[native:build:${config}] PCH ready in ${((performance.now() - tPch) / 1000).toFixed(2)}s`
  );
} else {
  console.log(`[native:build:${config}] PCH up to date.`);
}

// Step 2: Compile all GeaStack generated units + adapter using PCH via -include
// (GCC checks the source file's own directory before -I for quoted #include, so -include guarantees PCH hit!)
const geaIncludeFlags = [
  '-Winvalid-pch',
  '-include',
  pchWrapperPath,
  '-I',
  GEN_DIR,
  '-I',
  path.join(NATIVE_DIR, 'adapter'),
];

const genObjects = [];
const compileTasks = [];

for (const srcPath of generatedSources) {
  const base = path.basename(srcPath, path.extname(srcPath));
  const objPath = path.join(objDir, `${base}.o`);
  genObjects.push(objPath);
  if (!isUpToDate(objPath, [srcPath, pchGchPath])) {
    compileTasks.push(async () => {
      const t0 = performance.now();
      await runAsync(cxx, [...commonCompileFlags, ...geaIncludeFlags, '-c', srcPath, '-o', objPath]);
      console.log(
        `[native:build:${config}] compiled ${path.basename(srcPath)} (${((performance.now() - t0) / 1000).toFixed(2)}s)`
      );
    });
  }
}

const adapterSrc = path.join(NATIVE_DIR, 'adapter', 'morse_c_api.cpp');
const adapterHdr = path.join(NATIVE_DIR, 'adapter', 'morse_c_api.h');
const bindingHdr = path.join(NATIVE_DIR, 'adapter', 'morse_generated_binding.hpp');
const adapterObj = path.join(objDir, 'morse_c_api.o');

if (!isUpToDate(adapterObj, [adapterSrc, adapterHdr, bindingHdr, pchGchPath])) {
  compileTasks.push(async () => {
    const t0 = performance.now();
    await runAsync(cxx, [...commonCompileFlags, ...geaIncludeFlags, '-c', adapterSrc, '-o', adapterObj]);
    console.log(
      `[native:build:${config}] compiled morse_c_api.cpp (${((performance.now() - t0) / 1000).toFixed(2)}s)`
    );
  });
}

if (compileTasks.length > 0) {
  console.log(`[native:build:${config}] Compiling ${compileTasks.length} translation units (jobs=${jobs})...`);
  await runPool(compileTasks, jobs);
}

// Step 3: Archive static libraries
const geaLib = path.join(libDir, 'libmorse_geastack.a');
const apiLib = path.join(libDir, 'libmorse_c_api.a');
await runAsync('ar', ['rcs', geaLib, ...genObjects]);
await runAsync('ar', ['rcs', apiLib, adapterObj]);

// Step 4: Compile & link the 4 native executables
const hostIncludeFlags = [
  '-I',
  path.join(NATIVE_DIR, 'adapter'),
  '-I',
  path.join(NATIVE_DIR, 'benchmarks'),
];

const executables = [
  {
    name: 'morse_native_runner',
    src: path.join(NATIVE_DIR, 'runner', 'morse_native_runner.cpp'),
    extraCompile: [],
    extraLink: [],
  },
  {
    name: 'morse_native_parity',
    src: path.join(NATIVE_DIR, 'runner', 'morse_native_parity.cpp'),
    extraCompile: [],
    extraLink: [],
  },
  {
    name: 'morse_native_allocation_test',
    src: path.join(NATIVE_DIR, 'allocation', 'morse_native_allocation_test.cpp'),
    extraCompile: config === 'san' ? ['-DMORSE_ALLOC_NO_WRAP=1'] : [],
    extraLink:
      config === 'san'
        ? []
        : [
            '-Wl,--wrap=malloc',
            '-Wl,--wrap=calloc',
            '-Wl,--wrap=realloc',
            '-Wl,--wrap=free',
          ],
  },
  {
    name: 'morse_native_benchmark',
    src: path.join(NATIVE_DIR, 'benchmarks', 'morse_native_benchmark.cpp'),
    extraCompile: [],
    extraLink: [],
  },
];

const exeTasks = executables.map((exe) => async () => {
  const exeObj = path.join(objDir, `${exe.name}.o`);
  const exeBin = path.join(binDir, exe.name);
  await runAsync(cxx, [
    ...commonCompileFlags,
    ...hostIncludeFlags,
    ...exe.extraCompile,
    '-c',
    exe.src,
    '-o',
    exeObj,
  ]);
  await runAsync(cxx, [
    ...configFlags.link,
    exeObj,
    apiLib,
    geaLib,
    ...exe.extraLink,
    '-lm',
    '-lpthread',
    '-o',
    exeBin,
  ]);
  console.log(`[native:build:${config}] linked ${exe.name}`);
});

await runPool(exeTasks, jobs);

const totalSec = ((performance.now() - tTotal) / 1000).toFixed(2);
const buildMeta = {
  builtAt: new Date().toISOString(),
  config,
  jobs,
  compiler: cxx,
  flags: commonCompileFlags,
  pchUsed: true,
  durationSec: Number(totalSec),
  libraries: { geaLib: path.relative(ROOT, geaLib), apiLib: path.relative(ROOT, apiLib) },
  binaries: executables.map((e) => path.relative(ROOT, path.join(binDir, e.name))),
};
fs.writeFileSync(path.join(outDir, 'build_meta.json'), JSON.stringify(buildMeta, null, 2) + '\n');
console.log(`[native:build:${config}] Build complete in ${totalSec}s -> native/build/${config}/bin/`);
