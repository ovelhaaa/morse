#!/usr/bin/env node
/**
 * Configures the native C++20 build for MORSE DSP.
 *
 * Uses CMake when available on the host (e.g. GitHub Actions CI or local dev),
 * and falls back cleanly to a recorded direct g++20 toolchain configuration when
 * CMake is unavailable in minimal Linux containers.
 */

import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');
const NATIVE_DIR = path.join(ROOT, 'native');
const GEN_DIR = path.join(NATIVE_DIR, 'generated');
const BUILD_DIR = path.join(NATIVE_DIR, 'build');

function which(cmd) {
  try {
    const locator = process.platform === 'win32' ? 'where' : 'which';
    const out = execFileSync(locator, [cmd], { encoding: 'utf8' }).trim();
    return out.split(/\r?\n/)[0]?.trim() || null;
  } catch {
    return null;
  }
}

function versionOf(cmd, flag = '--version') {
  try {
    return execFileSync(cmd, [flag], { encoding: 'utf8' }).split(/\r?\n/)[0].trim();
  } catch {
    return null;
  }
}

if (!fs.existsSync(path.join(GEN_DIR, 'geatsc-sources.txt'))) {
  console.error(
    '[native:configure] Missing native/generated/geatsc-sources.txt. Run `npm run native:generate` first.'
  );
  process.exit(1);
}

const cmakePath = which('cmake');
const gxxPath = which('g++');
const clangxxPath = which('clang++');
const arPath = which('ar');

if (!gxxPath && !clangxxPath) {
  console.error('[native:configure] Neither g++ nor clang++ found on PATH.');
  process.exit(1);
}

const cxx = gxxPath || clangxxPath;
const configArg = process.argv.includes('--config')
  ? process.argv[process.argv.indexOf('--config') + 1]
  : 'release';

fs.mkdirSync(BUILD_DIR, { recursive: true });

const toolchain = {
  configuredAt: new Date().toISOString(),
  platform: process.platform,
  arch: process.arch,
  cpuCount: os.cpus().length,
  mode: cmakePath ? 'cmake' : 'direct-gxx-fallback',
  cmake: cmakePath ? { path: cmakePath, version: versionOf(cmakePath) } : null,
  cxx: { path: cxx, version: versionOf(cxx) },
  clangxx: clangxxPath ? { path: clangxxPath, version: versionOf(clangxxPath) } : null,
  ar: arPath ? { path: arPath, version: versionOf(arPath) } : null,
  defaultConfig: configArg,
};

if (cmakePath) {
  const buildTypeMap = {
    release: 'Release',
    o2: 'RelWithDebInfo',
    debug: 'Debug',
    san: 'Debug',
  };
  const cmakeBuildDir = path.join(BUILD_DIR, configArg);
  fs.mkdirSync(cmakeBuildDir, { recursive: true });
  const cmakeArgs = [
    '-S',
    NATIVE_DIR,
    '-B',
    cmakeBuildDir,
    `-DCMAKE_BUILD_TYPE=${buildTypeMap[configArg] || 'Release'}`,
    `-DMORSE_CONFIG=${configArg}`,
  ];
  console.log(`[native:configure] Running: cmake ${cmakeArgs.join(' ')}`);
  execFileSync(cmakePath, cmakeArgs, { cwd: ROOT, stdio: 'inherit' });
} else {
  console.log(
    `[native:configure] CMake not installed; configured direct C++20 fallback (${toolchain.cxx.version}).`
  );
}

fs.writeFileSync(
  path.join(BUILD_DIR, 'toolchain.json'),
  JSON.stringify(toolchain, null, 2) + '\n',
  'utf8'
);
console.log(`[native:configure] Toolchain recorded -> native/build/toolchain.json`);
