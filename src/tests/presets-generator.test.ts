import { describe, expect, it } from 'vitest';
import crypto from 'node:crypto';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { normalizeText, textsEqualNormalized } from '../../tools/geastack/text-normalize.mjs';
import { runTsxScript } from '../../tools/geastack/run-tsx.mjs';

const ROOT = path.resolve(__dirname, '../..');
const PRESETS_TS = path.join(ROOT, 'src/presets/factoryPresets.ts');
const PRESETS_H = path.join(ROOT, 'plugin/common/MorseFactoryPresets.h');
const GEN_SCRIPT = path.join(ROOT, 'tools/geastack/generate-presets-header.ts');

function withTempDir<T>(prefix: string, fn: (dir: string) => T): T {
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), prefix));
  try {
    return fn(dir);
  } finally {
    fs.rmSync(dir, { recursive: true, force: true });
  }
}

describe('M2.7.1 Cross-Platform & Windows LF/CRLF Preset Generator Determinism', () => {
  it('normalizeText strips UTF-8 BOM, converts CRLF/CR to LF, and ensures trailing LF', () => {
    expect(normalizeText('\uFEFFline1\r\nline2\rline3')).toBe('line1\nline2\nline3\n');
    expect(textsEqualNormalized('a\nb\n', '\uFEFFa\r\nb\r\n')).toBe(true);
    expect(textsEqualNormalized('a\nb\n', 'a\nc\n')).toBe(false);
  });

  it('produces identical SHA-256 hash for LF vs CRLF versions of src/presets/factoryPresets.ts', () => {
    const lf = fs.readFileSync(PRESETS_TS, 'utf8').replace(/\r\n/g, '\n');
    const crlf = lf.replace(/\n/g, '\r\n');
    const hashLf = crypto.createHash('sha256').update(normalizeText(lf), 'utf8').digest('hex');
    const hashCrlf = crypto.createHash('sha256').update(normalizeText(crlf), 'utf8').digest('hex');
    expect(hashLf).toBe(hashCrlf);
  });

  it('generates MorseFactoryPresets.h with pure LF line endings and zero CR bytes', () => {
    const raw = fs.readFileSync(PRESETS_H, 'utf8');
    expect(raw.includes('\r')).toBe(false);
  });

  it('m2:presets:check passes cleanly via process.execPath + --import tsx (no npx ENOENT)', () => {
    const out = runTsxScript(GEN_SCRIPT, ['--check']);
    expect(out).toContain('[presets:gen] OK');
  });

  it('m2:presets:check works identically from an unrelated working directory', () => {
    withTempDir('morse preset cwd test ', (tmpDir) => {
      const out = runTsxScript(GEN_SCRIPT, ['--check'], { cwd: tmpDir });
      expect(out).toContain('[presets:gen] OK');
    });
  });

  it('tolerates CRLF + UTF-8 BOM converted header in an isolated temp fixture (without mutating checkout)', () => {
    withTempDir('morse crlf fixture ', (tmpDir) => {
      const fixturePath = path.join(tmpDir, 'Morse Factory Presets.h');
      const orig = fs.readFileSync(PRESETS_H, 'utf8');
      const crlfBom = '\uFEFF' + orig.replace(/\n/g, '\r\n');
      fs.writeFileSync(fixturePath, crlfBom, 'utf8');

      const out = runTsxScript(GEN_SCRIPT, ['--check-file', fixturePath], { cwd: tmpDir });
      expect(out).toContain('[presets:gen] OK');
    });
  });

  it('generates pure LF header into an isolated temp path with spaces', () => {
    withTempDir('morse gen out ', (tmpDir) => {
      const outFile = path.join(tmpDir, 'sub dir', 'MorseFactoryPresets.h');
      const out = runTsxScript(GEN_SCRIPT, ['--out', outFile], { cwd: tmpDir });
      expect(out).toContain('[presets:gen] Generated');
      const written = fs.readFileSync(outFile, 'utf8');
      expect(written.includes('\r')).toBe(false);
      expect(written).toBe(fs.readFileSync(PRESETS_H, 'utf8'));
    });
  });

  it('STILL rejects real content drift in an isolated temp fixture', () => {
    withTempDir('morse drift fixture ', (tmpDir) => {
      const fixturePath = path.join(tmpDir, 'MorseFactoryPresets.h');
      const orig = fs.readFileSync(PRESETS_H, 'utf8');
      fs.writeFileSync(fixturePath, orig.replace('CLASSIC CHOP', 'DRIFTED CHOP'), 'utf8');

      let failed = false;
      try {
        runTsxScript(GEN_SCRIPT, ['--check-file', fixturePath], { cwd: tmpDir });
      } catch {
        failed = true;
      }
      expect(failed).toBe(true);
    });
  });
});
