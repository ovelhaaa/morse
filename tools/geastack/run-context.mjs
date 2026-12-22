#!/usr/bin/env node
/**
 * Shared execution-context & manifest manager for MORSE native runs (M2.0.2).
 *
 * Ensures every parity, allocation, memory, concurrency, and benchmark artifact is
 * bound to a specific `runId` under `tools/parity/reports/runs/<runId>/` and records:
 *   - runId, timestamp, commitSha
 *   - dspSourceHash (SHA-256 of canonical TS DSP + native entry + C ABI adapter)
 *   - geatscVersion, cxxCompiler, buildConfig, flags, os, arch, nodeVersion
 *
 * Consolidated reports MUST validate artifact membership & compatibility and refuse
 * stale, missing, or cross-configuration files.
 */

import { execFileSync } from 'node:child_process';
import crypto from 'node:crypto';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
export const ROOT = path.resolve(__dirname, '../..');
export const REPORTS_ROOT = path.join(ROOT, 'tools', 'parity', 'reports');
export const RUNS_ROOT = path.join(REPORTS_ROOT, 'runs');

export function getCliArg(argv, flag, fallback = null) {
  const idx = argv.indexOf(flag);
  if (idx !== -1 && idx + 1 < argv.length) return argv[idx + 1];
  return fallback;
}

export function computeDspSourceHash() {
  const hash = crypto.createHash('sha256');
  const dspDir = path.join(ROOT, 'src', 'dsp');
  const files = [];
  if (fs.existsSync(dspDir)) {
    for (const f of fs.readdirSync(dspDir).sort()) {
      if (f.endsWith('.ts')) files.push(path.join(dspDir, f));
    }
  }
  const extraFiles = [
    path.join(ROOT, 'tools', 'geastack', 'morse_native_entry.ts'),
    path.join(ROOT, 'native', 'adapter', 'morse_c_api.h'),
    path.join(ROOT, 'native', 'adapter', 'morse_c_api.cpp'),
  ];
  for (const f of extraFiles) {
    if (fs.existsSync(f)) files.push(f);
  }
  for (const f of files) {
    const rel = path.relative(ROOT, f).replace(/\\/g, '/');
    hash.update(rel);
    hash.update('\0');
    const normalized = fs.readFileSync(f, 'utf8').replace(/\r\n?/g, '\n');
    hash.update(normalized, 'utf8');
    hash.update('\0');
  }
  return hash.digest('hex');
}

export function detectCommitSha() {
  try {
    return execFileSync('git', ['rev-parse', 'HEAD'], {
      cwd: ROOT,
      encoding: 'utf8',
      stdio: ['ignore', 'pipe', 'ignore'],
    }).trim();
  } catch {
    return 'unavailable-no-git';
  }
}

export function detectGeatscVersion() {
  const pkg = path.join(ROOT, 'node_modules', '@geastack', 'compiler', 'package.json');
  if (!fs.existsSync(pkg)) return 'unknown';
  try {
    return JSON.parse(fs.readFileSync(pkg, 'utf8')).version || 'unknown';
  } catch {
    return 'unknown';
  }
}

export function detectCxxCompiler(cxx = 'g++') {
  try {
    return execFileSync(cxx, ['--version'], {
      cwd: ROOT,
      encoding: 'utf8',
      stdio: ['ignore', 'pipe', 'ignore'],
    })
      .split(/\r?\n/)[0]
      .trim();
  } catch {
    return `${cxx} (unavailable)`;
  }
}

export function defaultFlagsForConfig(buildConfig) {
  switch ((buildConfig || 'release').toLowerCase()) {
    case 'o2':
      return '-std=c++20 -O2 -DNDEBUG -fno-fast-math';
    case 'debug':
      return '-std=c++20 -O0 -g -fno-fast-math';
    case 'san':
    case 'asan':
      return '-std=c++20 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -fno-fast-math';
    case 'tsan':
      return '-std=c++20 -O1 -g -fsanitize=thread -fno-omit-frame-pointer -fno-fast-math';
    case 'lsan':
      return '-std=c++20 -O1 -g -fsanitize=leak -fno-omit-frame-pointer -fno-fast-math';
    default:
      return '-std=c++20 -O3 -DNDEBUG -fno-fast-math';
  }
}

export function generateRunId(dspSourceHash) {
  const now = new Date();
  const stamp = now
    .toISOString()
    .replace(/[-:]/g, '')
    .replace(/\.\d+Z$/, 'Z');
  return `${stamp}-${dspSourceHash.slice(0, 8)}`;
}

export function resolveRunId(argv = process.argv, dspSourceHash = computeDspSourceHash()) {
  const fromCli = getCliArg(argv, '--run-id', null);
  if (fromCli) return fromCli;
  if (process.env.MORSE_RUN_ID && process.env.MORSE_RUN_ID.trim()) {
    return process.env.MORSE_RUN_ID.trim();
  }
  return generateRunId(dspSourceHash);
}

export function getRunDir(runId) {
  return path.join(RUNS_ROOT, runId);
}

export function buildRunMeta({
  runId,
  buildConfig = 'release',
  flags = null,
  dspSourceHash = null,
  cxx = 'g++',
}) {
  const hash = dspSourceHash || computeDspSourceHash();
  return {
    runId,
    timestamp: new Date().toISOString(),
    commitSha: detectCommitSha(),
    dspSourceHash: hash,
    geatscVersion: detectGeatscVersion(),
    cxxCompiler: detectCxxCompiler(cxx),
    flags: flags || defaultFlagsForConfig(buildConfig),
    os: `${os.platform()} ${os.release()}`,
    arch: os.arch(),
    nodeVersion: process.version,
    buildConfig,
  };
}

export function ensureRunManifest(meta, { allowExistingCompatible = true } = {}) {
  const runDir = getRunDir(meta.runId);
  const manifestPath = path.join(runDir, 'manifest.json');
  fs.mkdirSync(runDir, { recursive: true });

  if (fs.existsSync(manifestPath)) {
    const existing = JSON.parse(fs.readFileSync(manifestPath, 'utf8'));
    if (!allowExistingCompatible) {
      throw new Error(`Run manifest already exists for runId=${meta.runId}`);
    }
    if (existing.dspSourceHash !== meta.dspSourceHash) {
      throw new Error(
        `Refusing to mix DSP source hashes in runId=${meta.runId}: manifest=${existing.dspSourceHash.slice(0, 12)} vs current=${meta.dspSourceHash.slice(0, 12)}`
      );
    }
    if (existing.buildConfig !== meta.buildConfig) {
      throw new Error(
        `Refusing to mix build configs in runId=${meta.runId}: manifest=${existing.buildConfig} vs current=${meta.buildConfig}`
      );
    }
    if (existing.geatscVersion !== meta.geatscVersion) {
      throw new Error(
        `Refusing to mix geatsc versions in runId=${meta.runId}: manifest=${existing.geatscVersion} vs current=${meta.geatscVersion}`
      );
    }
    return { manifestPath, manifest: existing };
  }

  const manifest = {
    schemaVersion: 2,
    ...meta,
    artifacts: {},
  };
  fs.writeFileSync(manifestPath, JSON.stringify(manifest, null, 2) + '\n', 'utf8');
  return { manifestPath, manifest };
}

export function writeRunArtifact(meta, artifactKey, filename, payload) {
  const { manifestPath, manifest } = ensureRunManifest(meta);
  const runDir = getRunDir(meta.runId);
  const artifactPath = path.join(runDir, filename);

  const wrapped = {
    _runMeta: {
      runId: meta.runId,
      timestamp: new Date().toISOString(),
      commitSha: meta.commitSha,
      dspSourceHash: meta.dspSourceHash,
      geatscVersion: meta.geatscVersion,
      cxxCompiler: meta.cxxCompiler,
      flags: meta.flags,
      buildConfig: meta.buildConfig,
    },
    ...payload,
  };

  fs.writeFileSync(artifactPath, JSON.stringify(wrapped, null, 2) + '\n', 'utf8');
  manifest.artifacts[artifactKey] = {
    filename,
    writtenAt: wrapped._runMeta.timestamp,
    dspSourceHash: meta.dspSourceHash,
    buildConfig: meta.buildConfig,
  };
  fs.writeFileSync(manifestPath, JSON.stringify(manifest, null, 2) + '\n', 'utf8');
  return artifactPath;
}

export function readAndValidateRunArtifact(runId, artifactKey, { required = true } = {}) {
  const runDir = getRunDir(runId);
  const manifestPath = path.join(runDir, 'manifest.json');
  if (!fs.existsSync(manifestPath)) {
    throw new Error(`Missing run manifest for runId=${runId}: ${manifestPath}`);
  }
  const manifest = JSON.parse(fs.readFileSync(manifestPath, 'utf8'));
  const entry = manifest.artifacts?.[artifactKey];
  if (!entry) {
    if (required) {
      throw new Error(`Missing required artifact "${artifactKey}" in runId=${runId}`);
    }
    return null;
  }
  const artifactPath = path.join(runDir, entry.filename);
  if (!fs.existsSync(artifactPath)) {
    throw new Error(`Artifact file missing on disk for "${artifactKey}": ${artifactPath}`);
  }
  const data = JSON.parse(fs.readFileSync(artifactPath, 'utf8'));
  const rm = data._runMeta;
  if (!rm) {
    throw new Error(`Artifact "${artifactKey}" lacks _runMeta provenance header: ${artifactPath}`);
  }
  if (rm.runId !== runId) {
    throw new Error(`RunId mismatch in "${artifactKey}": expected ${runId}, got ${rm.runId}`);
  }
  if (rm.dspSourceHash !== manifest.dspSourceHash) {
    throw new Error(
      `Stale/mismatched DSP hash in "${artifactKey}": expected ${manifest.dspSourceHash}, got ${rm.dspSourceHash}`
    );
  }
  if (rm.buildConfig !== manifest.buildConfig) {
    throw new Error(
      `Build config mismatch in "${artifactKey}": expected ${manifest.buildConfig}, got ${rm.buildConfig}`
    );
  }
  return data;
}
