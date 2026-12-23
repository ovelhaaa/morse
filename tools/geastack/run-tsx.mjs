/**
 * Cross-platform helper for executing TypeScript scripts via Node.js + local `tsx`
 * loader without invoking `npx` or platform-specific `.cmd`/shell shims.
 *
 * Resolves the local `tsx` module to an absolute `file://` URL so `--import`
 * works regardless of `cwd`, OS (Windows/Linux/macOS), or spaces in paths.
 */

import { execFileSync } from 'node:child_process';
import { createRequire } from 'node:module';
import path from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
export const REPO_ROOT = path.resolve(__dirname, '../..');

const requireFromRepo = createRequire(path.join(REPO_ROOT, 'package.json'));
const TSX_IMPORT_URL = pathToFileURL(requireFromRepo.resolve('tsx')).href;

/**
 * Executes a TypeScript file using the current Node.js executable (`process.execPath`)
 * and the resolved local `tsx` loader URL (`--import file:///...`).
 */
export function runTsxScript(scriptPath, args = [], options = {}) {
  const absScript = path.isAbsolute(scriptPath)
    ? scriptPath
    : path.resolve(REPO_ROOT, scriptPath);

  const cwd = options.cwd ?? REPO_ROOT;
  const encoding = options.encoding ?? 'utf8';
  const stdio = options.stdio ?? ['ignore', 'pipe', 'pipe'];

  return execFileSync(process.execPath, ['--import', TSX_IMPORT_URL, absScript, ...args], {
    ...options,
    cwd,
    encoding,
    stdio,
  });
}
