import { describe, expect, it } from 'vitest';
import crypto from 'node:crypto';
import fs from 'node:fs';
import path from 'node:path';
import { execFileSync } from 'node:child_process';
import { normalizeText, textsEqualNormalized } from '../../tools/geastack/text-normalize.mjs';

const ROOT = path.resolve(__dirname, '../..');
const PRESETS_TS = path.join(ROOT, 'src/presets/factoryPresets.ts');
const PRESETS_H = path.join(ROOT, 'plugin/common/MorseFactoryPresets.h');

describe('M2.7 Windows LF/CRLF Preset Generator Determinism', () => {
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

  it('m2:presets:check passes cleanly on current checkout', () => {
    const out = execFileSync(
      'npx',
      ['tsx', 'tools/geastack/generate-presets-header.ts', '--check'],
      { cwd: ROOT, encoding: 'utf8' }
    );
    expect(out).toContain('[presets:gen] OK');
  });

  it('m2:presets:check tolerates CRLF-converted MorseFactoryPresets.h (simulating Windows autocrlf)', () => {
    const orig = fs.readFileSync(PRESETS_H, 'utf8');
    const crlf = orig.replace(/\n/g, '\r\n');
    try {
      fs.writeFileSync(PRESETS_H, crlf, 'utf8');
      const out = execFileSync(
        'npx',
        ['tsx', 'tools/geastack/generate-presets-header.ts', '--check'],
        { cwd: ROOT, encoding: 'utf8' }
      );
      expect(out).toContain('[presets:gen] OK');
    } finally {
      fs.writeFileSync(PRESETS_H, orig, 'utf8');
    }
  });

  it('m2:presets:check STILL rejects real content drift', () => {
    const orig = fs.readFileSync(PRESETS_H, 'utf8');
    try {
      fs.writeFileSync(PRESETS_H, orig.replace('CLASSIC CHOP', 'DRIFTED CHOP'), 'utf8');
      let failed = false;
      try {
        execFileSync('npx', ['tsx', 'tools/geastack/generate-presets-header.ts', '--check'], {
          cwd: ROOT,
          stdio: 'pipe',
        });
      } catch {
        failed = true;
      }
      expect(failed).toBe(true);
    } finally {
      fs.writeFileSync(PRESETS_H, orig, 'utf8');
    }
  });
});
