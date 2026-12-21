#!/usr/bin/env node
/**
 * Builds MORSE native C++20 libraries & executables using either CMake (if configured)
 * or direct g++20 with GCC Precompiled Header (PCH) acceleration for gea_runtime.h.
 *
 * M2 Build Configurations:
 *   --config release|o2|debug|asan|tsan|lsan|san
 *   --compact            Enable GEA_RUNTIME_COMPACT_ALLOCATION=1 (multithreading preserved!)
 *   --jobs N
 *   --clean
 *   --lto
 *   --gc-sections
 *   --out-subdir <name>
 *   --with-symbols
 *   --targets <comma-separated>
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
const PLUGIN_DIR = path.join(ROOT, 'plugin');
const GEN_DIR = path.join(NATIVE_DIR, 'generated');
const BUILD_ROOT = path.join(NATIVE_DIR, 'build');

function getArg(flag, fallback = null) {
  const idx = process.argv.indexOf(flag);
  if (idx !== -1 && idx + 1 < process.argv.length) return process.argv[idx + 1];
  return fallback;
}

const rawConfig = (getArg('--config', 'release') || 'release').toLowerCase();
const config = rawConfig === 'san' ? 'asan' : rawConfig;
const clean = process.argv.includes('--clean');
const useLto = process.argv.includes('--lto');
const useGcSections = process.argv.includes('--gc-sections');
const useCompact = process.argv.includes('--compact');
const withSymbols = process.argv.includes('--with-symbols');
const emitLinkerMap = process.argv.includes('--linker-map');
const defaultSubdir = useCompact ? `${config}-compact` : config;
const outSubdir = getArg('--out-subdir', defaultSubdir);
const defineArg = getArg('--define', '');
const targetsArg = getArg('--targets', '');
const selectedTargets = targetsArg
  ? new Set(targetsArg.split(',').map((s) => s.trim()).filter(Boolean))
  : null;

const validConfigs = ['release', 'o2', 'debug', 'asan', 'tsan', 'lsan'];
if (!validConfigs.includes(config)) {
  console.error(`[native:build] Invalid --config "${rawConfig}". Expected one of: ${validConfigs.join(', ')}`);
  process.exit(1);
}

const isSanitizer = config === 'asan' || config === 'tsan' || config === 'lsan';

const cpuCount = Math.max(1, os.cpus().length);
const defaultJobs = isSanitizer || useLto ? 1 : Math.min(2, cpuCount);
const jobs = Math.max(1, Number(getArg('--jobs', String(defaultJobs))) || defaultJobs);

const sourcesFile = path.join(GEN_DIR, 'geatsc-sources.txt');
if (!fs.existsSync(sourcesFile)) {
  console.error('[native:build] Missing native/generated/geatsc-sources.txt. Run `npm run native:generate` first.');
  process.exit(1);
}

const outDir = path.join(BUILD_ROOT, outSubdir);
if (clean) {
  fs.rmSync(outDir, { recursive: true, force: true });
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
  asan: {
    compile: ['-O1', '-g1', '-fsanitize=address,undefined', '-fno-omit-frame-pointer'],
    link: ['-fsanitize=address,undefined'],
  },
  tsan: {
    compile: ['-O1', '-g1', '-fsanitize=thread', '-fno-omit-frame-pointer'],
    link: ['-fsanitize=thread'],
  },
  lsan: {
    compile: ['-O1', '-g1', '-fsanitize=leak', '-fno-omit-frame-pointer'],
    link: ['-fsanitize=leak'],
  },
}[config];

const extraCompileOpt = [];
const extraLinkOpt = [];
if (useLto) {
  extraCompileOpt.push('-flto=auto');
  extraLinkOpt.push('-flto=auto');
}
if (useGcSections) {
  extraCompileOpt.push('-ffunction-sections', '-fdata-sections');
  extraLinkOpt.push('-Wl,--gc-sections');
}
if (useCompact) {
  // Compact allocation WITHOUT GEA_RUNTIME_SINGLE_THREADED: preserves thread_local
  // DipCache/CycleState while returning allocations to OS immediately on destroy.
  extraCompileOpt.push('-DGEA_RUNTIME_COMPACT_ALLOCATION=1');
}
if (withSymbols && config !== 'debug' && !isSanitizer) {
  extraCompileOpt.push('-g1', '-fno-omit-frame-pointer');
}
if (defineArg) {
  for (const d of defineArg.split(',').map((s) => s.trim()).filter(Boolean)) {
    extraCompileOpt.push(`-D${d}`);
  }
}

const cxx = 'g++';
const commonCompileFlags = [
  '-std=c++20',
  ...configFlags.compile,
  ...extraCompileOpt,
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

const realHeaderPath = path.join(GEN_DIR, 'morse_native_entry.hpp');
const realRuntimePath = path.join(GEN_DIR, 'gea_runtime.h');
const isSingleTu = !fs.existsSync(realHeaderPath);

const pchTargetHeader = isSingleTu ? realRuntimePath : realHeaderPath;
const pchName = isSingleTu ? 'gea_runtime.h' : 'morse_native_entry.hpp';
const pchWrapperPath = path.join(pchDir, pchName);
const pchGchPath = path.join(pchDir, `${pchName}.gch`);
const pchDeps = isSingleTu
  ? [pchWrapperPath, realRuntimePath]
  : [pchWrapperPath, realHeaderPath, realRuntimePath];

const wrapperContent = `#pragma once\n#include "${pchTargetHeader.replace(/\\/g, '/')}"\n`;
if (!fs.existsSync(pchWrapperPath) || fs.readFileSync(pchWrapperPath, 'utf8') !== wrapperContent) {
  fs.writeFileSync(pchWrapperPath, wrapperContent, 'utf8');
}

const usePch = !useLto;
if (usePch) {
  if (!isUpToDate(pchGchPath, pchDeps)) {
    const tPch = performance.now();
    console.log(`[native:build:${outSubdir}] Precompiling GeaStack PCH (${pchName}.gch)...`);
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
      `[native:build:${outSubdir}] PCH ready in ${((performance.now() - tPch) / 1000).toFixed(2)}s`
    );
  } else {
    console.log(`[native:build:${outSubdir}] PCH up to date.`);
  }
}

const geaIncludeFlags = usePch
  ? ['-Winvalid-pch', '-include', pchWrapperPath, '-I', GEN_DIR, '-I', path.join(NATIVE_DIR, 'adapter')]
  : ['-I', GEN_DIR, '-I', path.join(NATIVE_DIR, 'adapter')];

const genObjects = [];
const compileTasks = [];

if (!isSingleTu) {
  for (const srcPath of generatedSources) {
    const base = path.basename(srcPath, path.extname(srcPath));
    const objPath = path.join(objDir, `${base}.o`);
    genObjects.push(objPath);
    const deps = usePch ? [srcPath, pchGchPath] : [srcPath, realRuntimePath];
    if (!isUpToDate(objPath, deps)) {
      compileTasks.push(async () => {
        const t0 = performance.now();
        await runAsync(cxx, [...commonCompileFlags, ...geaIncludeFlags, '-c', srcPath, '-o', objPath]);
        console.log(
          `[native:build:${outSubdir}] compiled ${path.basename(srcPath)} (${((performance.now() - t0) / 1000).toFixed(2)}s)`
        );
      });
    }
  }
}

const adapterSrc = path.join(NATIVE_DIR, 'adapter', 'morse_c_api.cpp');
const adapterHdr = path.join(NATIVE_DIR, 'adapter', 'morse_c_api.h');
const bindingHdr = path.join(NATIVE_DIR, 'adapter', 'morse_generated_binding.hpp');
const adapterObj = path.join(objDir, 'morse_c_api.o');

const adapterDeps = [
  adapterSrc,
  adapterHdr,
  bindingHdr,
  usePch ? pchGchPath : realRuntimePath,
  ...(isSingleTu ? generatedSources : []),
];
if (!isUpToDate(adapterObj, adapterDeps)) {
  compileTasks.push(async () => {
    const t0 = performance.now();
    await runAsync(cxx, [...commonCompileFlags, ...geaIncludeFlags, '-c', adapterSrc, '-o', adapterObj]);
    console.log(
      `[native:build:${outSubdir}] compiled morse_c_api.cpp (${((performance.now() - t0) / 1000).toFixed(2)}s)`
    );
  });
}

if (compileTasks.length > 0) {
  console.log(
    `[native:build:${outSubdir}] Compiling ${compileTasks.length} translation units (jobs=${jobs}, singleTU=${isSingleTu}, compact=${useCompact}, lto=${useLto})...`
  );
  await runPool(compileTasks, jobs);
}

const arTool = useLto ? 'gcc-ar' : 'ar';
const geaLib = path.join(libDir, 'libmorse_geastack.a');
const apiLib = path.join(libDir, 'libmorse_c_api.a');
if (!isSingleTu) {
  await runAsync(arTool, ['rcs', geaLib, ...genObjects]);
}
await runAsync(arTool, ['rcs', apiLib, adapterObj]);

const hostIncludeFlags = [
  '-I',
  path.join(NATIVE_DIR, 'adapter'),
  '-I',
  path.join(NATIVE_DIR, 'benchmarks'),
];

const wrapFlags = isSanitizer
  ? []
  : ['-Wl,--wrap=malloc', '-Wl,--wrap=calloc', '-Wl,--wrap=realloc', '-Wl,--wrap=free'];

const executables = [
  {
    name: 'morse_native_runner',
    sources: [path.join(NATIVE_DIR, 'runner', 'morse_native_runner.cpp')],
    extraCompile: [],
    extraLink: [],
    linkDsp: true,
  },
  {
    name: 'morse_native_parity',
    sources: [path.join(NATIVE_DIR, 'runner', 'morse_native_parity.cpp')],
    extraCompile: [],
    extraLink: [],
    linkDsp: true,
  },
  {
    name: 'morse_native_allocation_test',
    sources: [path.join(NATIVE_DIR, 'allocation', 'morse_native_allocation_test.cpp')],
    extraCompile: isSanitizer ? ['-DMORSE_ALLOC_NO_WRAP=1'] : [],
    extraLink: wrapFlags,
    linkDsp: true,
  },
  {
    name: 'morse_native_benchmark',
    sources: [path.join(NATIVE_DIR, 'benchmarks', 'morse_native_benchmark.cpp')],
    extraCompile: [],
    extraLink: [],
    linkDsp: true,
  },
  {
    name: 'morse_native_memory_profile',
    sources: [path.join(NATIVE_DIR, 'allocation', 'morse_native_memory_profile.cpp')],
    extraCompile: isSanitizer ? ['-DMORSE_ALLOC_NO_WRAP=1'] : [],
    extraLink: wrapFlags,
    linkDsp: true,
  },
  {
    name: 'morse_native_alloc_trace',
    sources: [path.join(NATIVE_DIR, 'allocation', 'morse_native_alloc_trace.cpp')],
    extraCompile: [
      ...(isSanitizer ? ['-DMORSE_ALLOC_NO_WRAP=1'] : []),
      '-g1',
      '-fno-omit-frame-pointer',
    ],
    extraLink: ['-rdynamic', ...wrapFlags],
    linkDsp: true,
  },
  {
    name: 'morse_alloc_negative_fixture',
    sources: [path.join(NATIVE_DIR, 'allocation', 'morse_alloc_negative_fixture.cpp')],
    extraCompile: isSanitizer ? ['-DMORSE_ALLOC_NO_WRAP=1'] : [],
    extraLink: wrapFlags,
    linkDsp: false,
  },
  {
    name: 'morse_native_concurrency_test',
    sources: [path.join(NATIVE_DIR, 'tests', 'morse_native_concurrency_test.cpp')],
    extraCompile: isSanitizer ? ['-DMORSE_ALLOC_NO_WRAP=1'] : [],
    extraLink: wrapFlags,
    linkDsp: true,
  },
  {
    name: 'morse_native_buffer_safety_test',
    sources: [path.join(NATIVE_DIR, 'tests', 'morse_native_buffer_safety_test.cpp')],
    extraCompile: [],
    extraLink: [],
    linkDsp: true,
  },
];

// Include plugin host test suite automatically once M2.2 plugin/ files exist
const pluginHostTestSrc = path.join(PLUGIN_DIR, 'tests', 'HostSimulation.cpp');
const pluginEngineSrc = path.join(PLUGIN_DIR, 'common', 'MorsePluginEngine.cpp');
if (fs.existsSync(pluginHostTestSrc) && fs.existsSync(pluginEngineSrc)) {
  const pluginSources = [
    pluginEngineSrc,
    pluginHostTestSrc,
    path.join(PLUGIN_DIR, 'tests', 'PluginParity.cpp'),
    path.join(PLUGIN_DIR, 'tests', 'PluginStateTests.cpp'),
    path.join(PLUGIN_DIR, 'tests', 'PluginM25CorrectnessTests.cpp'),
    path.join(PLUGIN_DIR, 'tests', 'PluginM26StabilizationTests.cpp'),
  ].filter((p) => fs.existsSync(p));
  executables.push({
    name: 'morse_plugin_host_tests',
    sources: pluginSources,
    extraCompile: [
      '-I',
      path.join(PLUGIN_DIR, 'common'),
      '-I',
      path.join(PLUGIN_DIR, 'vst3'),
      '-I',
      path.join(PLUGIN_DIR, 'tests'),
      ...(isSanitizer ? ['-DMORSE_ALLOC_NO_WRAP=1'] : []),
    ],
    extraLink: wrapFlags,
    linkDsp: true,
  });
}
const pluginBenchSrc = path.join(PLUGIN_DIR, 'tests', 'PluginBenchmarks.cpp');
if (fs.existsSync(pluginBenchSrc) && fs.existsSync(pluginEngineSrc)) {
  executables.push({
    name: 'morse_m2_benchmark',
    sources: [pluginEngineSrc, pluginBenchSrc],
    extraCompile: [
      '-I',
      path.join(PLUGIN_DIR, 'common'),
      '-I',
      path.join(PLUGIN_DIR, 'vst3'),
    ],
    extraLink: [],
    linkDsp: true,
  });
}

const filteredExes = selectedTargets
  ? executables.filter((e) => selectedTargets.has(e.name))
  : executables;

const exeTasks = filteredExes.map((exe) => async () => {
  const exeObjs = [];
  for (const src of exe.sources) {
    const base = path.basename(src, path.extname(src));
    const obj = path.join(objDir, `${exe.name}_${base}.o`);
    exeObjs.push(obj);
    await runAsync(cxx, [
      ...commonCompileFlags,
      ...hostIncludeFlags,
      ...exe.extraCompile,
      '-c',
      src,
      '-o',
      obj,
    ]);
  }
  const exeBin = path.join(binDir, exe.name);
  const mapFlags =
    emitLinkerMap && exe.name === 'morse_native_benchmark'
      ? [`-Wl,-Map=${path.join(outDir, 'morse_native_benchmark.map')}`]
      : [];
  await runAsync(cxx, [
    ...configFlags.link,
    ...extraLinkOpt,
    ...mapFlags,
    ...exeObjs,
    ...(exe.linkDsp ? [apiLib, ...(isSingleTu ? [] : [geaLib])] : []),
    ...exe.extraLink,
    '-lm',
    '-lpthread',
    '-o',
    exeBin,
  ]);
  console.log(`[native:build:${outSubdir}] linked ${exe.name}`);
});

await runPool(exeTasks, jobs);

const totalSec = ((performance.now() - tTotal) / 1000).toFixed(2);
const buildMeta = {
  builtAt: new Date().toISOString(),
  config,
  outSubdir,
  jobs,
  compiler: cxx,
  singleTu: isSingleTu,
  compactAllocation: useCompact,
  lto: useLto,
  gcSections: useGcSections,
  withSymbols,
  flags: commonCompileFlags,
  pchUsed: usePch,
  durationSec: Number(totalSec),
  libraries: { geaLib: path.relative(ROOT, geaLib), apiLib: path.relative(ROOT, apiLib) },
  binaries: filteredExes.map((e) => path.relative(ROOT, path.join(binDir, e.name))),
};
fs.writeFileSync(path.join(outDir, 'build_meta.json'), JSON.stringify(buildMeta, null, 2) + '\n');
console.log(`[native:build:${outSubdir}] Build complete in ${totalSec}s -> native/build/${outSubdir}/bin/`);
