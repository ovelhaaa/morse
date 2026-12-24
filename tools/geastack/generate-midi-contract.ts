/**
 * MORSE M3.2.1 — Canonical MIDI Contract Code Generator
 *
 * Single Source of Truth: `shared/midi/morse_midi_schema.json`
 * Generates:
 *   1. `plugin/common/midi/MorseMidiContract.generated.h` (C++20)
 *   2. `experiments/geastack-ui/src/midi/MorseMidiContract.generated.ts` (GeaStack-strict TS)
 *
 * Usage:
 *   node --import tsx tools/geastack/generate-midi-contract.ts          # generate/overwrite
 *   node --import tsx tools/geastack/generate-midi-contract.ts --check  # fail if out of sync
 */

import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '..', '..');

const SCHEMA_PATH = path.join(ROOT, 'shared', 'midi', 'morse_midi_schema.json');
const CPP_OUT_PATH = path.join(ROOT, 'plugin', 'common', 'midi', 'MorseMidiContract.generated.h');
const TS_OUT_PATH = path.join(
  ROOT,
  'experiments',
  'geastack-ui',
  'src',
  'midi',
  'MorseMidiContract.generated.ts'
);

interface EnumEntry {
  name: string;
  tsName: string;
  value: number;
  label?: string;
}

interface LockBitEntry {
  name: string;
  cppName: string;
  tsName: string;
  bit: number;
  label: string;
}

interface SchemaSlot {
  channel: number;
  cc: number;
  targetKind: 'Parameter' | 'Action' | 'None';
  targetId: number;
  mode: 'Direct' | 'Absolute' | 'Momentary' | 'Toggle' | 'Trigger';
  curve: 'Linear' | 'EaseIn' | 'EaseOut' | 'SCurve';
  invert: boolean;
  pickup: boolean;
  minNorm: number | 'OUTPUT_SAFE_MIN' | 'OUTPUT_SAFE_MAX';
  maxNorm: number | 'OUTPUT_SAFE_MIN' | 'OUTPUT_SAFE_MAX';
}

interface SchemaProfile {
  id: number;
  cppName: string;
  tsName: string;
  displayName: string;
  uiName: string;
  description: string;
  slots: SchemaSlot[];
}

interface MidiContractSchema {
  schema: string;
  contractVersion: number;
  pluginVersion: string;
  constants: {
    maxMidiSlots: number;
    maxMidiMonitorEntries: number;
    maxUserPresetSlots: number;
    maxAssignableCc: number;
    reservedCcMin: number;
    reservedCcMax: number;
    ccUnassigned: number;
    channelOmni: number;
    midiSlotParamBase: number;
    outputMinDb: number;
    outputMaxDb: number;
    outputSafeMinDb: number;
    outputSafeMaxDb: number;
  };
  targetKinds: EnumEntry[];
  slotModes: EnumEntry[];
  curves: EnumEntry[];
  actions: EnumEntry[];
  eventSources: EnumEntry[];
  learnStatuses: EnumEntry[];
  perfLockBits: LockBitEntry[];
  builtinProfiles: SchemaProfile[];
}

function loadAndValidateSchema(): MidiContractSchema {
  const raw = fs.readFileSync(SCHEMA_PATH, 'utf8');
  const s = JSON.parse(raw) as MidiContractSchema;
  if (s.schema !== 'morse.midi.contract') {
    throw new Error(`Invalid schema identifier: ${s.schema}`);
  }
  const c = s.constants;
  if (c.maxMidiSlots !== 24) {
    throw new Error(`Expected canonical maxMidiSlots === 24, got ${c.maxMidiSlots}`);
  }
  const outSpan = c.outputMaxDb - c.outputMinDb;
  const outSafeMinNorm = (c.outputSafeMinDb - c.outputMinDb) / outSpan;
  const outSafeMaxNorm = (c.outputSafeMaxDb - c.outputMinDb) / outSpan;

  const targetKindMap = new Map(s.targetKinds.map((e) => [e.name, e.value]));
  const modeMap = new Map(s.slotModes.map((e) => [e.name, e.value]));
  const curveMap = new Map(s.curves.map((e) => [e.name, e.value]));
  const maxActionVal = Math.max(...s.actions.map((a) => a.value));

  for (const prof of s.builtinProfiles) {
    if (prof.slots.length > c.maxMidiSlots) {
      throw new Error(`Profile ${prof.cppName} exceeds maxMidiSlots (${prof.slots.length})`);
    }
    const seenCc = new Set<string>();
    for (const sl of prof.slots) {
      if (sl.cc < 0 || sl.cc > c.maxAssignableCc) {
        throw new Error(`Profile ${prof.cppName} uses reserved/invalid CC ${sl.cc}`);
      }
      if (!targetKindMap.has(sl.targetKind)) {
        throw new Error(`Unknown targetKind ${sl.targetKind}`);
      }
      if (!modeMap.has(sl.mode)) {
        throw new Error(`Unknown mode ${sl.mode}`);
      }
      if (!curveMap.has(sl.curve)) {
        throw new Error(`Unknown curve ${sl.curve}`);
      }
      const key = `${sl.channel}:${sl.cc}`;
      if (seenCc.has(key)) {
        throw new Error(`Profile ${prof.cppName} has duplicate channel:cc ${key}`);
      }
      seenCc.add(key);

      if (sl.targetKind === 'Parameter') {
        if (sl.targetId < 100 || sl.targetId > 118) {
          throw new Error(`Profile ${prof.cppName} invalid paramId ${sl.targetId}`);
        }
        if (sl.targetId === 112) {
          const maxN = sl.maxNorm === 'OUTPUT_SAFE_MAX' ? outSafeMaxNorm : Number(sl.maxNorm);
          if (maxN > outSafeMaxNorm + 1e-6) {
            throw new Error(`Profile ${prof.cppName} Output maxNorm ${maxN} exceeds safe 0 dB limit`);
          }
        }
      } else if (sl.targetKind === 'Action') {
        if (sl.targetId < 1 || sl.targetId > maxActionVal) {
          throw new Error(`Profile ${prof.cppName} invalid actionId ${sl.targetId}`);
        }
      }
    }
  }
  return s;
}

function resolveNormValue(
  v: number | 'OUTPUT_SAFE_MIN' | 'OUTPUT_SAFE_MAX',
  outSafeMinNorm: number,
  outSafeMaxNorm: number
): number {
  if (v === 'OUTPUT_SAFE_MIN') return outSafeMinNorm;
  if (v === 'OUTPUT_SAFE_MAX') return outSafeMaxNorm;
  return v;
}

function generateCppHeader(s: MidiContractSchema): string {
  const c = s.constants;
  const outSpan = c.outputMaxDb - c.outputMinDb;
  const outSafeMinNorm = (c.outputSafeMinDb - c.outputMinDb) / outSpan;
  const outSafeMaxNorm = (c.outputSafeMaxDb - c.outputMinDb) / outSpan;

  const targetKindMap = new Map(s.targetKinds.map((e) => [e.name, e.value]));
  const modeMap = new Map(s.slotModes.map((e) => [e.name, e.value]));
  const curveMap = new Map(s.curves.map((e) => [e.name, e.value]));

  const lines: string[] = [];
  lines.push('// AUTO-GENERATED FILE — DO NOT EDIT MANUALLY.');
  lines.push('// Source of Truth: shared/midi/morse_midi_schema.json');
  lines.push('// Regenerate via:  npm run midi:contract:generate');
  lines.push('#ifndef MORSE_MIDI_CONTRACT_GENERATED_H');
  lines.push('#define MORSE_MIDI_CONTRACT_GENERATED_H');
  lines.push('');
  lines.push('#include <cstdint>');
  lines.push('');
  lines.push('namespace morse_plugin {');
  lines.push('');
  lines.push(`static constexpr int32_t kMidiContractVersion = ${s.contractVersion};`);
  lines.push(`static constexpr int32_t kMaxMidiSlots = ${c.maxMidiSlots};`);
  lines.push(`static constexpr int32_t kMaxMidiMonitorEntries = ${c.maxMidiMonitorEntries};`);
  lines.push(`static constexpr int32_t kMaxUserPresetSlots = ${c.maxUserPresetSlots};`);
  lines.push(`static constexpr int32_t kMidiCcMaxAssignable = ${c.maxAssignableCc};`);
  lines.push(`static constexpr int32_t kMidiCcReservedMin = ${c.reservedCcMin};`);
  lines.push(`static constexpr int32_t kMidiCcReservedMax = ${c.reservedCcMax};`);
  lines.push(`static constexpr uint8_t kMidiCcUnassigned = ${c.ccUnassigned}u;`);
  lines.push(`static constexpr uint8_t kMidiChannelOmni = ${c.channelOmni}u;`);
  lines.push(`static constexpr uint32_t kParamMidiSlotBase = ${c.midiSlotParamBase}u;`);
  lines.push(`static constexpr double kMidiOutputMinDb = ${c.outputMinDb.toFixed(1)};`);
  lines.push(`static constexpr double kMidiOutputMaxDb = ${c.outputMaxDb.toFixed(1)};`);
  lines.push(`static constexpr double kMidiOutputSafeMinDb = ${c.outputSafeMinDb.toFixed(1)};`);
  lines.push(`static constexpr double kMidiOutputSafeMaxDb = ${c.outputSafeMaxDb.toFixed(1)};`);
  lines.push(
    `static constexpr double kMidiOutputSafeMinNorm = (${c.outputSafeMinDb.toFixed(1)} - (${c.outputMinDb.toFixed(1)})) / ${(c.outputMaxDb - c.outputMinDb).toFixed(1)};`
  );
  lines.push(
    `static constexpr double kMidiOutputSafeMaxNorm = (${c.outputSafeMaxDb.toFixed(1)} - (${c.outputMinDb.toFixed(1)})) / ${(c.outputMaxDb - c.outputMinDb).toFixed(1)};`
  );
  lines.push('');

  lines.push('// Canonical Performance Lock Bitmask (preserves selected params across preset/PC loads)');
  lines.push('static constexpr uint32_t kPerfLockNone = 0u;');
  for (const b of s.perfLockBits) {
    lines.push(`static constexpr uint32_t ${b.cppName} = 1u << ${b.bit};`);
  }
  lines.push(`static constexpr uint32_t kPerfLockAllMask = 0x${((1 << s.perfLockBits.length) - 1).toString(16).toUpperCase()}u;`);
  lines.push('');

  lines.push('enum class MidiTargetKind : uint8_t {');
  for (const e of s.targetKinds) {
    lines.push(`  ${e.name} = ${e.value},`);
  }
  lines.push('};');
  lines.push('');

  lines.push('enum class MidiSlotMode : uint8_t {');
  for (const e of s.slotModes) {
    lines.push(`  ${e.name} = ${e.value},`);
  }
  lines.push('};');
  lines.push(`static constexpr int32_t kNumMidiSlotModes = ${s.slotModes.length};`);
  lines.push('');

  lines.push('enum class MidiCurve : uint8_t {');
  for (const e of s.curves) {
    lines.push(`  ${e.name} = ${e.value},`);
  }
  lines.push('};');
  lines.push(`static constexpr int32_t kNumMidiCurves = ${s.curves.length};`);
  lines.push('');

  lines.push('enum class MidiActionId : uint32_t {');
  for (const e of s.actions) {
    lines.push(`  ${e.name} = ${e.value},`);
  }
  lines.push('};');
  lines.push(`static constexpr uint32_t kMaxMidiActionId = ${Math.max(...s.actions.map((a) => a.value))}u;`);
  lines.push('');

  lines.push('enum class MidiEventSource : uint8_t {');
  for (const e of s.eventSources) {
    lines.push(`  ${e.name} = ${e.value},`);
  }
  lines.push('};');
  lines.push('');

  lines.push('enum class MidiLearnStatus : uint8_t {');
  for (const e of s.learnStatuses) {
    lines.push(`  ${e.name} = ${e.value},`);
  }
  lines.push('};');
  lines.push('');

  lines.push('enum class BuiltinMidiProfileId : uint8_t {');
  for (const p of s.builtinProfiles) {
    lines.push(`  ${p.cppName} = ${p.id},`);
  }
  lines.push(`  Custom = ${s.builtinProfiles.length},`);
  lines.push('};');
  lines.push(`static constexpr int32_t kBuiltinMidiProfileCount = ${s.builtinProfiles.length};`);
  lines.push('');

  lines.push('struct MorseMidiCanonicalSlotSpec {');
  lines.push('  uint8_t channel;');
  lines.push('  uint8_t cc;');
  lines.push('  uint8_t targetKind;');
  lines.push('  uint32_t targetId;');
  lines.push('  uint8_t mode;');
  lines.push('  uint8_t curve;');
  lines.push('  uint8_t invert;');
  lines.push('  uint8_t pickup;');
  lines.push('  float minNorm;');
  lines.push('  float maxNorm;');
  lines.push('};');
  lines.push('');

  lines.push('inline const char* builtinMidiProfileName(BuiltinMidiProfileId id) noexcept {');
  lines.push('  switch (id) {');
  for (const p of s.builtinProfiles) {
    lines.push(`    case BuiltinMidiProfileId::${p.cppName}: return "${p.displayName}";`);
  }
  lines.push('    default: return "Custom Profile";');
  lines.push('  }');
  lines.push('}');
  lines.push('');

  for (const p of s.builtinProfiles) {
    if (p.slots.length === 0) continue;
    lines.push(`static constexpr MorseMidiCanonicalSlotSpec kBuiltinProfileSlots_${p.cppName}[${p.slots.length}] = {`);
    for (const sl of p.slots) {
      const tk = targetKindMap.get(sl.targetKind)!;
      const md = modeMap.get(sl.mode)!;
      const cv = curveMap.get(sl.curve)!;
      const minN = resolveNormValue(sl.minNorm, outSafeMinNorm, outSafeMaxNorm);
      const maxN = resolveNormValue(sl.maxNorm, outSafeMinNorm, outSafeMaxNorm);
      lines.push(
        `  { ${sl.channel}u, ${sl.cc}u, ${tk}u, ${sl.targetId}u, ${md}u, ${cv}u, ${sl.invert ? 1 : 0}u, ${sl.pickup ? 1 : 0}u, ${minN.toFixed(7)}f, ${maxN.toFixed(7)}f },`
      );
    }
    lines.push('};');
    lines.push('');
  }

  lines.push('inline const MorseMidiCanonicalSlotSpec* getBuiltinMidiProfileSlots(BuiltinMidiProfileId id, int32_t& outCount) noexcept {');
  lines.push('  switch (id) {');
  for (const p of s.builtinProfiles) {
    if (p.slots.length === 0) {
      lines.push(`    case BuiltinMidiProfileId::${p.cppName}: outCount = 0; return nullptr;`);
    } else {
      lines.push(
        `    case BuiltinMidiProfileId::${p.cppName}: outCount = ${p.slots.length}; return kBuiltinProfileSlots_${p.cppName};`
      );
    }
  }
  lines.push('    default: outCount = 0; return nullptr;');
  lines.push('  }');
  lines.push('}');
  lines.push('');
  lines.push('} // namespace morse_plugin');
  lines.push('');
  lines.push('#endif /* MORSE_MIDI_CONTRACT_GENERATED_H */');
  lines.push('');
  return lines.join('\n');
}

function generateTsModule(s: MidiContractSchema): string {
  const c = s.constants;
  const outSpan = c.outputMaxDb - c.outputMinDb;
  const outSafeMinNorm = (c.outputSafeMinDb - c.outputMinDb) / outSpan;
  const outSafeMaxNorm = (c.outputSafeMaxDb - c.outputMinDb) / outSpan;

  const targetKindMap = new Map(s.targetKinds.map((e) => [e.name, e.value]));
  const modeMap = new Map(s.slotModes.map((e) => [e.name, e.value]));
  const curveMap = new Map(s.curves.map((e) => [e.name, e.value]));

  const lines: string[] = [];
  lines.push('/**');
  lines.push(' * AUTO-GENERATED FILE — DO NOT EDIT MANUALLY.');
  lines.push(' * Source of Truth: shared/midi/morse_midi_schema.json');
  lines.push(' * Regenerate via:  npm run midi:contract:generate');
  lines.push(' * 100% GeaStack-strict (flat primitive constants and functions only).');
  lines.push(' */');
  lines.push('');
  lines.push(`export const MIDI_CONTRACT_VERSION = ${s.contractVersion};`);
  lines.push(`export const MAX_MIDI_SLOTS = ${c.maxMidiSlots};`);
  lines.push(`export const MAX_MIDI_MONITOR_ENTRIES = ${c.maxMidiMonitorEntries};`);
  lines.push(`export const MAX_USER_PRESET_SLOTS = ${c.maxUserPresetSlots};`);
  lines.push(`export const MIDI_CC_MAX_ASSIGNABLE = ${c.maxAssignableCc};`);
  lines.push(`export const MIDI_CC_RESERVED_MIN = ${c.reservedCcMin};`);
  lines.push(`export const MIDI_CC_RESERVED_MAX = ${c.reservedCcMax};`);
  lines.push(`export const MIDI_CC_UNASSIGNED = ${c.ccUnassigned};`);
  lines.push(`export const MIDI_CHANNEL_OMNI = ${c.channelOmni};`);
  lines.push(`export const MIDI_SLOT_PARAM_BASE = ${c.midiSlotParamBase};`);
  lines.push(`export const MIDI_OUTPUT_SAFE_MIN_NORM = ${outSafeMinNorm};`);
  lines.push(`export const MIDI_OUTPUT_SAFE_MAX_NORM = ${outSafeMaxNorm};`);
  lines.push('');

  lines.push('// Canonical MIDI Target Kinds (identical to C++ MidiTargetKind)');
  for (const e of s.targetKinds) {
    lines.push(`export const ${e.tsName} = ${e.value};`);
  }
  lines.push('');

  lines.push('// Canonical MIDI Slot Modes (identical to C++ MidiSlotMode)');
  for (const e of s.slotModes) {
    lines.push(`export const ${e.tsName} = ${e.value};`);
  }
  lines.push(`export const NUM_MIDI_MODES = ${s.slotModes.length};`);
  lines.push('');

  lines.push('// Canonical MIDI Curves (identical to C++ MidiCurve)');
  for (const e of s.curves) {
    lines.push(`export const ${e.tsName} = ${e.value};`);
  }
  lines.push(`export const NUM_MIDI_CURVES = ${s.curves.length};`);
  lines.push('');

  lines.push('// Canonical MIDI Discrete Actions (identical to C++ MidiActionId)');
  for (const e of s.actions) {
    lines.push(`export const ${e.tsName} = ${e.value};`);
  }
  lines.push(`export const NUM_MIDI_ACTIONS = ${s.actions.length};`);
  lines.push('');

  lines.push('// Canonical Built-in MIDI Profiles (identical to C++ BuiltinMidiProfileId)');
  for (const p of s.builtinProfiles) {
    lines.push(`export const ${p.tsName} = ${p.id};`);
  }
  lines.push(`export const MIDI_PROFILE_CUSTOM = ${s.builtinProfiles.length};`);
  lines.push(`export const NUM_MIDI_PROFILES = ${s.builtinProfiles.length};`);
  lines.push('');

  lines.push('// Canonical Honest MIDI Monitor Sources (identical to C++ MidiEventSource)');
  for (const e of s.eventSources) {
    lines.push(`export const ${e.tsName} = ${e.value};`);
  }
  lines.push('');

  lines.push('// Canonical MIDI Learn Statuses (identical to C++ MidiLearnStatus)');
  for (const e of s.learnStatuses) {
    lines.push(`export const ${e.tsName} = ${e.value};`);
  }
  lines.push('');

  lines.push('// Canonical Performance Lock Bitmask (identical to C++ kPerfLock*)');
  for (const b of s.perfLockBits) {
    lines.push(`export const ${b.tsName} = 1 << ${b.bit};`);
  }
  lines.push(`export const PERF_LOCK_ALL = 0x${((1 << s.perfLockBits.length) - 1).toString(16)};`);
  lines.push('');

  lines.push('export function getCanonicalMidiProfileName(profileId: number): string {');
  for (const p of s.builtinProfiles) {
    lines.push(`  if (profileId === ${p.tsName}) return '${p.uiName}';`);
  }
  lines.push("  return 'CUSTOM PROFILE';");
  lines.push('}');
  lines.push('');

  lines.push('export function getCanonicalMidiProfileDesc(profileId: number): string {');
  for (const p of s.builtinProfiles) {
    lines.push(`  if (profileId === ${p.tsName}) return '${p.description}';`);
  }
  lines.push("  return 'USER CUSTOMIZED MIDI ROUTING PROFILE.';");
  lines.push('}');
  lines.push('');

  lines.push('export function getCanonicalMidiModeLabel(mode: number): string {');
  for (const e of s.slotModes) {
    lines.push(`  if (mode === ${e.tsName}) return '${e.label}';`);
  }
  lines.push("  return 'DIRECT';");
  lines.push('}');
  lines.push('');

  lines.push('export function getCanonicalMidiCurveLabel(curve: number): string {');
  for (const e of s.curves) {
    lines.push(`  if (curve === ${e.tsName}) return '${e.label}';`);
  }
  lines.push("  return 'LINEAR';");
  lines.push('}');
  lines.push('');

  lines.push('export function getCanonicalMidiSourceLabel(src: number): string {');
  for (const e of s.eventSources) {
    lines.push(`  if (src === ${e.tsName}) return '${e.label}';`);
  }
  lines.push("  return '---';");
  lines.push('}');
  lines.push('');

  lines.push('export function getCanonicalMidiActionLabel(actionId: number): string {');
  for (const e of s.actions) {
    lines.push(`  if (actionId === ${e.tsName}) return '${e.label}';`);
  }
  lines.push("  return 'UNASSIGNED';");
  lines.push('}');
  lines.push('');

  lines.push('export function getCanonicalPerfLockLabel(bitIdx: number): string {');
  for (const b of s.perfLockBits) {
    lines.push(`  if (bitIdx === ${b.bit}) return '${b.label}';`);
  }
  lines.push("  return 'MIDI PROFILE';");
  lines.push('}');
  lines.push('');

  lines.push('export function getCanonicalBuiltinProfileSlotCount(profileId: number): number {');
  for (const p of s.builtinProfiles) {
    lines.push(`  if (profileId === ${p.tsName}) return ${p.slots.length};`);
  }
  lines.push('  return 0;');
  lines.push('}');
  lines.push('');

  // Flat slot loader callback-free helper (100% GeaStack-strict)
  lines.push('export interface CanonicalMidiSlotSink {');
  lines.push('  setSlot(');
  lines.push('    idx: number,');
  lines.push('    enabled: number,');
  lines.push('    ch: number,');
  lines.push('    cc: number,');
  lines.push('    kind: number,');
  lines.push('    targetId: number,');
  lines.push('    mode: number,');
  lines.push('    curve: number,');
  lines.push('    invert: number,');
  lines.push('    pickup: number,');
  lines.push('    minNorm: number,');
  lines.push('    maxNorm: number');
  lines.push('  ): void;');
  lines.push('}');
  lines.push('');

  lines.push('export function populateCanonicalBuiltinProfile(profileId: number, sink: CanonicalMidiSlotSink): void {');
  for (const p of s.builtinProfiles) {
    if (p.slots.length === 0) continue;
    lines.push(`  if (profileId === ${p.tsName}) {`);
    p.slots.forEach((sl, idx) => {
      const tk = targetKindMap.get(sl.targetKind)!;
      const md = modeMap.get(sl.mode)!;
      const cv = curveMap.get(sl.curve)!;
      const minExpr =
        sl.minNorm === 'OUTPUT_SAFE_MIN'
          ? 'MIDI_OUTPUT_SAFE_MIN_NORM'
          : sl.minNorm === 'OUTPUT_SAFE_MAX'
            ? 'MIDI_OUTPUT_SAFE_MAX_NORM'
            : sl.minNorm.toFixed(1);
      const maxExpr =
        sl.maxNorm === 'OUTPUT_SAFE_MIN'
          ? 'MIDI_OUTPUT_SAFE_MIN_NORM'
          : sl.maxNorm === 'OUTPUT_SAFE_MAX'
            ? 'MIDI_OUTPUT_SAFE_MAX_NORM'
            : sl.maxNorm.toFixed(1);
      lines.push(
        `    sink.setSlot(${idx}, 1, ${sl.channel}, ${sl.cc}, ${tk}, ${sl.targetId}, ${md}, ${cv}, ${sl.invert ? 1 : 0}, ${sl.pickup ? 1 : 0}, ${minExpr}, ${maxExpr});`
      );
    });
    lines.push('    return;');
    lines.push('  }');
  }
  lines.push('}');
  lines.push('');
  return lines.join('\n');
}

function main(): void {
  const checkOnly = process.argv.includes('--check');
  const schema = loadAndValidateSchema();
  const cppContent = generateCppHeader(schema);
  const tsContent = generateTsModule(schema);

  if (checkOnly) {
    const existingCpp = fs.existsSync(CPP_OUT_PATH) ? fs.readFileSync(CPP_OUT_PATH, 'utf8') : '';
    const existingTs = fs.existsSync(TS_OUT_PATH) ? fs.readFileSync(TS_OUT_PATH, 'utf8') : '';
    let ok = true;
    if (existingCpp !== cppContent) {
      console.error(`[midi:contract:check FAIL] Out of sync: ${path.relative(ROOT, CPP_OUT_PATH)}`);
      ok = false;
    }
    if (existingTs !== tsContent) {
      console.error(`[midi:contract:check FAIL] Out of sync: ${path.relative(ROOT, TS_OUT_PATH)}`);
      ok = false;
    }
    if (!ok) {
      console.error('Run `npm run midi:contract:generate` to regenerate canonical MIDI contract files.');
      process.exit(1);
    }
    console.log(
      `[midi:contract:check PASS] C++ and TS MIDI contracts are 100% synchronized with shared/midi/morse_midi_schema.json (v${schema.contractVersion}, ${schema.constants.maxMidiSlots} slots, ${schema.builtinProfiles.length} built-in profiles).`
    );
    return;
  }

  fs.mkdirSync(path.dirname(CPP_OUT_PATH), { recursive: true });
  fs.mkdirSync(path.dirname(TS_OUT_PATH), { recursive: true });
  fs.writeFileSync(CPP_OUT_PATH, cppContent, 'utf8');
  fs.writeFileSync(TS_OUT_PATH, tsContent, 'utf8');
  console.log(`[midi:contract:generate] Wrote ${path.relative(ROOT, CPP_OUT_PATH)}`);
  console.log(`[midi:contract:generate] Wrote ${path.relative(ROOT, TS_OUT_PATH)}`);
}

main();
