#!/usr/bin/env node
/**
 * Executes native C++20 runner tests across built configurations (release, plus debug/san if present).
 */

import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');

const requestedConfig = process.argv.includes('--config')
  ? process.argv[process.argv.indexOf('--config') + 1]
  : null;

const configs = requestedConfig ? [requestedConfig] : ['release', 'debug', 'san'];
let executed = 0;

for (const cfg of configs) {
  const bin = path.join(ROOT, 'native', 'build', cfg, 'bin', 'morse_native_runner');
  if (!fs.existsSync(bin)) {
    if (requestedConfig) {
      console.error(`[native:test] Binary not found: ${bin}`);
      process.exit(1);
    }
    continue;
  }
  console.log(`\n[native:test] Running morse_native_runner (${cfg})...`);
  const env = { ...process.env };
  if (cfg === 'san') {
    // Document LSan availability honestly without crashing if container forbids ptrace
    env.ASAN_OPTIONS = 'detect_leaks=0:halt_on_error=1:abort_on_error=0';
    env.UBSAN_OPTIONS = 'print_stacktrace=1:halt_on_error=1';
  }
  execFileSync(bin, [], { cwd: ROOT, stdio: 'inherit', env });
  executed++;
}

if (executed === 0) {
  console.error('[native:test] No built native runner binaries found. Run `npm run native:build` first.');
  process.exit(1);
}
