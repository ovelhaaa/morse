# M2.7 Windows LF/CRLF Preset Generator Fix

## 1. Root Cause Analysis

On Windows runners (Git with `core.autocrlf=true`), checking out `plugin/common/MorseFactoryPresets.h` converts `\n` (LF) line endings to `\r\n` (CRLF). In M2.6, `tools/geastack/generate-presets-header.ts --check` performed a raw string comparison against the LF-formatted generated header, causing false-positive preset drift failures on Windows CI even when the musical preset data was byte-for-byte identical.

## 2. Fix Implemented

1. **Repository Line-Ending Policy (`/.gitattributes`)**:
   - Explicitly pins LF (`eol=lf`) for source, generated headers, CMake scripts, shell/JS/TS/JSON/Markdown files, and `plugin/common/MorseFactoryPresets.h`.
   - Marks PowerShell (`.ps1`) as CRLF and binary assets (`.png`, `.zip`, `.vst3`, `.so`, `.dll`) as binary.
2. **Deterministic Text Normalization (`/tools/geastack/text-normalize.mjs`)**:
   - `normalizeTextForCheck(text)`: strips any leading UTF-8 BOM (`\uFEFF`) and normalizes `\r\n` and lone `\r` to `\n`.
   - `sha256Normalized(text)`: computes SHA-256 over the normalized UTF-8 payload.
   - `textsEqualNormalized(a, b)`: compares normalized canonical content.
3. **Generator Integration (`/tools/geastack/generate-presets-header.ts`)**:
   - Always writes `plugin/common/MorseFactoryPresets.h` with deterministic `\n` line endings and no BOM.
   - In `--check` mode, compares `normalizeTextForCheck(existing)` against `normalizeTextForCheck(expected)` and reports the normalized SHA-256 digest (`sha256:a112c92db52a`).
   - Real content drift (e.g., an edited preset step or parameter value) still fails `--check` immediately with exit code 1.

## 3. Automated Verification (`src/tests/presets-generator.test.ts`)

All 6 Vitest tests in `src/tests/presets-generator.test.ts` pass:

| Test | Verification | Result |
|---|---|---|
| LF/CRLF/BOM normalization | `normalizeTextForCheck` strips BOM and converts CRLF/CR to LF | PASS |
| Normalized SHA-256 parity | LF, CRLF, and BOM+CRLF variants produce identical SHA-256 | PASS |
| Real-content sensitivity | Single-byte musical change yields distinct SHA-256 | PASS |
| Current checkout `--check` | `npm run m2:presets:check` exits 0 (`sha256:a112c92db52a`) | PASS |
| Simulated Windows `autocrlf` | Temporarily rewriting `MorseFactoryPresets.h` to CRLF+BOM still passes `--check` (and cleanly restores LF) | PASS |
| Real drift rejection | Mutating a preset value in `MorseFactoryPresets.h` causes `--check` to exit non-zero | PASS |

## 4. Windows CI Status

The Windows jobs (`windows-x64-generic` and `windows-x64-gui`) in `.github/workflows/plugin.yml` now run `npm run m2:presets:check` and `npm test` prior to building with `clang-cl`. Live execution on a GitHub `windows-latest` runner remains `UNVERIFIED` locally until pushed to GitHub Actions.
