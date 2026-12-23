#!/usr/bin/env tsx
/**
 * Generates plugin/common/MorseFactoryPresets.h directly from canonical TypeScript
 * src/presets/factoryPresets.ts. Eliminates manual preset duplication between the
 * Web MORSE application and the native/VST3 plugin.
 *
 * Usage:
 *   npx tsx tools/geastack/generate-presets-header.ts
 *   npx tsx tools/geastack/generate-presets-header.ts --check
 */

import crypto from 'node:crypto';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import {
  MAX_STEPS,
  chainModeToId,
  divisionToIndex,
  shapeToId,
  stereoModeToId,
  Step,
} from '../../src/dsp/DspTypes';
import {
  DEFAULT_INITIAL_PRESET_INDEX,
  FACTORY_PRESETS,
  MorsePreset,
  PRESET_FORMAT_VERSION,
} from '../../src/presets/factoryPresets';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');
const OUT_FILE = path.join(ROOT, 'plugin', 'common', 'MorseFactoryPresets.h');
const SRC_PRESETS_FILE = path.join(ROOT, 'src', 'presets', 'factoryPresets.ts');

function cEscape(str: string): string {
  return str
    .replace(/\\/g, '\\\\')
    .replace(/"/g, '\\"')
    .replace(/\n/g, '\\n');
}

function formatFloat(v: number): string {
  if (!Number.isFinite(v)) return '0.0';
  const s = Number(v).toPrecision(9);
  const trimmed = s.includes('.') ? s.replace(/0+$/, '').replace(/\.$/, '.0') : `${s}.0`;
  return trimmed;
}

function formatStepArray(steps: readonly Step[], indent: string): string {
  const lines: string[] = [];
  for (let i = 0; i < MAX_STEPS; i++) {
    const s = steps[i] ?? {
      enabled: false,
      tieToNext: false,
      level: 1.0,
      ratchet: 1,
      gateOverride: null,
    };
    const en = s.enabled ? 1 : 0;
    const tie = s.tieToNext ? 1 : 0;
    const lvl = formatFloat(s.level);
    const rat = Math.max(1, Math.min(4, Math.round(s.ratchet)));
    const gate = s.gateOverride === null ? '-1.0f' : `${formatFloat(s.gateOverride)}f`;
    const comma = i + 1 < MAX_STEPS ? ',' : '';
    lines.push(`${indent}{ ${en}, ${tie}, ${rat}, ${lvl}f, ${gate} }${comma}`);
  }
  return lines.join('\n');
}

function renderPreset(p: MorsePreset, idx: number, total: number): string {
  const divIdx = divisionToIndex(p.params.division);
  const shapeId = shapeToId(p.params.shape);
  const stereoModeId = stereoModeToId(p.params.stereoMode);
  const chainId = chainModeToId(p.params.chainMode);
  const comma = idx + 1 < total ? ',' : '';
  return `  {
    "${cEscape(p.id)}",
    "${cEscape(p.name)}",
    "${cEscape(p.category)}",
    ${formatFloat(p.params.bpm)},
    ${divIdx},
    ${p.params.length},
    ${formatFloat(p.params.swing)},
    ${formatFloat(p.params.gate)},
    ${formatFloat(p.params.attackMs)},
    ${formatFloat(p.params.releaseMs)},
    ${formatFloat(p.params.depth)},
    ${shapeId},
    ${formatFloat(p.params.outputDb)},
    ${formatFloat(p.params.mix)},
    ${stereoModeId},
    ${p.params.stereoOffset},
    ${p.params.monoToStereo ? 1 : 0},
    ${chainId},
    ${p.params.quantizeBankSwitch ? 1 : 0},
    {
${formatStepArray(p.patterns.A.L, '      ')}
    },
    {
${formatStepArray(p.patterns.A.R, '      ')}
    },
    {
${formatStepArray(p.patterns.B.L, '      ')}
    },
    {
${formatStepArray(p.patterns.B.R, '      ')}
    }
  }${comma}`;
}

const rawPresetsSource = fs.readFileSync(SRC_PRESETS_FILE, 'utf8');
const normalizedPresetsSource = rawPresetsSource.replace(/^\uFEFF/, '').replace(/\r\n/g, '\n').replace(/\r/g, '\n');
const sourceHash = crypto
  .createHash('sha256')
  .update(normalizedPresetsSource, 'utf8')
  .digest('hex');

const header = `/* AUTO-GENERATED FILE — DO NOT EDIT MANUALLY.
 * Source: src/presets/factoryPresets.ts (sha256:${sourceHash.slice(0, 16)})
 * Generator: tools/geastack/generate-presets-header.ts
 */
#ifndef MORSE_FACTORY_PRESETS_H
#define MORSE_FACTORY_PRESETS_H

#include <stdint.h>

namespace morse_plugin {

static constexpr int32_t kMorsePresetFormatVersion = ${PRESET_FORMAT_VERSION};
static constexpr int32_t kMorseMaxSteps = ${MAX_STEPS};
static constexpr int32_t kMorseFactoryPresetCount = ${FACTORY_PRESETS.length};
static constexpr int32_t kMorseDefaultPresetIndex = ${DEFAULT_INITIAL_PRESET_INDEX};
static constexpr const char* kMorseFactoryPresetsSourceHash = "${sourceHash}";

struct MorseStepData {
  uint8_t enabled;
  uint8_t tieToNext;
  uint8_t ratchet;
  float level;
  float gateOverride; /* < 0.0f means null (use global gate) */
};

struct MorseFactoryPresetData {
  const char* id;
  const char* name;
  const char* category;
  double bpm;
  int32_t divisionIndex;
  int32_t length;
  double swing;
  double gate;
  double attackMs;
  double releaseMs;
  double depth;
  int32_t shapeId;
  double outputDb;
  double mix;
  int32_t stereoModeId;
  int32_t stereoOffset;
  uint8_t monoToStereo;
  int32_t chainModeId;
  uint8_t quantizeBankSwitch;
  MorseStepData bankAL[kMorseMaxSteps];
  MorseStepData bankAR[kMorseMaxSteps];
  MorseStepData bankBL[kMorseMaxSteps];
  MorseStepData bankBR[kMorseMaxSteps];
};

static const MorseFactoryPresetData kMorseFactoryPresets[kMorseFactoryPresetCount] = {
${FACTORY_PRESETS.map((p, idx) => renderPreset(p, idx, FACTORY_PRESETS.length)).join('\n')}
};

} // namespace morse_plugin

#endif /* MORSE_FACTORY_PRESETS_H */
`.replace(/\r\n/g, '\n');

function getCliArg(flag: string): string | null {
  const idx = process.argv.indexOf(flag);
  if (idx !== -1 && idx + 1 < process.argv.length) {
    return process.argv[idx + 1];
  }
  return null;
}

const checkOnly = process.argv.includes('--check');
const checkFileArg = getCliArg('--check-file');
const outFileArg = getCliArg('--out');
const targetFile = checkFileArg
  ? path.resolve(process.cwd(), checkFileArg)
  : outFileArg
    ? path.resolve(process.cwd(), outFileArg)
    : OUT_FILE;
const displayPath = path.relative(ROOT, targetFile) || targetFile;

if (checkOnly || checkFileArg !== null) {
  if (!fs.existsSync(targetFile)) {
    console.error(`[presets:gen] Missing ${displayPath}. Run generator first.`);
    process.exit(1);
  }
  const existingRaw = fs.readFileSync(targetFile, 'utf8');
  const existingNorm = existingRaw.replace(/^\uFEFF/, '').replace(/\r\n/g, '\n').replace(/\r/g, '\n');
  if (existingNorm !== header) {
    console.error(
      `[presets:gen] Drift detected in ${displayPath} vs src/presets/factoryPresets.ts!`
    );
    process.exit(1);
  }
  console.log(
    `[presets:gen] OK — ${displayPath} matches canonical TS (${FACTORY_PRESETS.length} presets, sha256:${sourceHash.slice(0, 12)})`
  );
  process.exit(0);
}

fs.mkdirSync(path.dirname(targetFile), { recursive: true });
fs.writeFileSync(targetFile, header, 'utf8');
console.log(
  `[presets:gen] Generated ${displayPath} (${FACTORY_PRESETS.length} factory presets, default=#${DEFAULT_INITIAL_PRESET_INDEX}, sha256:${sourceHash.slice(0, 12)})`
);
