#!/usr/bin/env node
/**
 * Consolidates all M1.5 experimental JSON reports into a single verified summary
 * (`tools/parity/reports/m15-summary.json`) and prints an executive table.
 */

import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const ROOT = path.resolve(__dirname, '../..');
const REPORTS = path.join(ROOT, 'tools', 'parity', 'reports');

function readOptional(name) {
  const p = path.join(REPORTS, name);
  if (!fs.existsSync(p)) return null;
  return JSON.parse(fs.readFileSync(p, 'utf8'));
}

const parityM1 = readOptional('parity-full-release-m1-baseline.json');
const parityM15 = readOptional('parity-full-release-m15.json');
const allocM1 = readOptional('m1-baseline-alloc-trace.json');
const allocM15 = readOptional('m15-alloc-trace.json');
const memM1 = readOptional('m1-baseline-memory-profile.json');
const memM15 = readOptional('m15-memory-profile.json');
const benchComp = readOptional('m15-comparative-benchmarks.json');
const e09 = readOptional('e09-compiler-matrix.json');
const e10 = readOptional('e10-microbench.json');
const rtAudit = readOptional('m15-runtime-audit.json');

const m1InitStage = memM1?.stages?.find((s) => s.stage === 'B_after_runtime_init');
const m15InitStage = memM15?.stages?.find((s) => s.stage === 'B_after_runtime_init');
const compactCfg = e09?.matrix?.find((c) => c.id === 'gcc_single_O3_st_compact');
const b128 = memM15?.blockSizeComparison?.find((b) => b.blockFrames === 128);
const b4096 = memM15?.blockSizeComparison?.find((b) => b.blockFrames === 4096);
const leak100 =
  memM15?.createDestroy100Cycles
    ? memM15.createDestroy100Cycles.liveBytesAfter100 - memM15.createDestroy100Cycles.liveBytesBefore
    : null;
const textSec = rtAudit?.top15ElfSections?.find((s) => s.name === '.text');
const strtabSec = rtAudit?.top15ElfSections?.find((s) => s.name === '.strtab');
const exceptSec = rtAudit?.top15ElfSections?.find((s) => s.name === '.gcc_except_table');

const summary = {
  generatedAt: new Date().toISOString(),
  artifactsPresent: {
    parityM1: !!parityM1,
    parityM15: !!parityM15,
    allocM1: !!allocM1,
    allocM15: !!allocM15,
    memM1: !!memM1,
    memM15: !!memM15,
    benchComp: !!benchComp,
    e09: !!e09,
    e10: !!e10,
    rtAudit: !!rtAudit,
  },
  parity: {
    m15LayerA: parityM15
      ? {
          bitExact: parityM15.bitExactCount,
          total: parityM15.totalScenarios,
          failed: parityM15.failCount,
          framesCompared: parityM15.totalStereoSamplesCompared,
          worstMaxAbsError: parityM15.worstMaxAbsError,
          worstRmsError: parityM15.worstRmsError,
        }
      : null,
    m15LayerB: parityM15?.layerB ?? null,
    clockDrift10MinPass: parityM15?.clockDrift10Min?.pass ?? null,
    clockDrift10MinTsVsCppDiff:
      parityM15?.clockDrift10Min
        ? Math.abs(parityM15.clockDrift10Min.tsStepPhase - parityM15.clockDrift10Min.cppStepPhase)
        : null,
  },
  allocations: {
    m1TotalHotAllocs: allocM1 ? allocM1.phases.reduce((a, p) => a + p.allocs, 0) : null,
    m1TotalHotBytes: allocM1 ? allocM1.phases.reduce((a, p) => a + p.bytes, 0) : null,
    m15TotalHotAllocs: allocM15 ? allocM15.phases.reduce((a, p) => a + p.allocs, 0) : null,
    m15TotalHotBytes: allocM15 ? allocM15.phases.reduce((a, p) => a + p.bytes, 0) : null,
  },
  memory: {
    m1RuntimeInitBytes: m1InitStage?.liveBytes ?? null,
    m15DefaultRuntimeInitBytes: m15InitStage?.liveBytes ?? null,
    m15CompactRuntimeInitBytes: compactCfg?.runtimeInitBytes ?? null,
    m15CompactInst4096Bytes: compactCfg?.instanceCreateBytes ?? null,
    m15Block128Bytes: b128?.liveDeltaBytes ?? null,
    m15Block4096Bytes: b4096?.liveDeltaBytes ?? null,
    m15Leak100CyclesBytes: leak100,
  },
  benchmarks: benchComp ? benchComp.headline : null,
  e09MatrixCount: e09?.matrix?.length ?? 0,
  e10KernelsCount: e10?.kernels?.length ?? 0,
  binaryAudit: rtAudit
    ? {
        totalSymbols: rtAudit.totalSymbols,
        textBytes: textSec?.bytes ?? null,
        strtabBytes: strtabSec?.bytes ?? null,
        gccExceptTableBytes: exceptSec?.bytes ?? null,
        symbolBucketsBytes: rtAudit.symbolBucketsBytes,
      }
    : null,
};

const outPath = path.join(REPORTS, 'm15-summary.json');
fs.writeFileSync(outPath, JSON.stringify(summary, null, 2));

console.log('==============================================================');
console.log(' MORSE M1.5 — GeaStack DSP Optimization Lab Consolidated Report');
console.log('==============================================================');
if (summary.parity.m15LayerA) {
  const p = summary.parity.m15LayerA;
  console.log(
    ` Parity (Layer A): ${p.bitExact}/${p.total} BIT_EXACT | failed=${p.failed} | frames=${p.framesCompared}`
  );
  if (summary.parity.m15LayerB) {
    const b = summary.parity.m15LayerB;
    console.log(
      ` Parity (Layer B vs M1): ${b.bitExactCount}/${b.checkedScenarios} BIT_EXACT | failed=${b.failCount}`
    );
  }
  console.log(
    ` 10-min Drift: pass=${summary.parity.clockDrift10MinPass} (tsVsCppPhaseDiff=${summary.parity.clockDrift10MinTsVsCppDiff})`
  );
}
console.log(
  ` RT Allocations (11 phases): M1=${summary.allocations.m1TotalHotAllocs} (${summary.allocations.m1TotalHotBytes} B) -> M1.5=${summary.allocations.m15TotalHotAllocs} (${summary.allocations.m15TotalHotBytes} B)`
);
if (summary.benchmarks) {
  const on = summary.benchmarks.meteringOn_B01_us;
  const off = summary.benchmarks.meteringOff_B02_us;
  console.log(
    ` Perf 48k/128 Metering ON : M1=${on.m1}us -> M1.5=${on.m15}us (${on.speedupM1ToM15}x) | Manual=${on.manual}us (${on.m15OverManual}x)`
  );
  console.log(
    ` Perf 48k/128 Metering OFF: M1=${off.m1}us -> M1.5=${off.m15}us (${off.speedupM1ToM15}x) | Manual=${off.manual}us (${off.m15OverManual}x)`
  );
}
console.log(
  ` Memory: Init ${summary.memory.m15DefaultRuntimeInitBytes}B -> ${summary.memory.m15CompactRuntimeInitBytes}B (ST+Compact) | Inst(128fr)=${summary.memory.m15Block128Bytes}B vs Inst(4096fr)=${summary.memory.m15Block4096Bytes}B | 100-cycle leak=${summary.memory.m15Leak100CyclesBytes}B`
);
console.log(
  ` Matrix/Microbench: E09=${summary.e09MatrixCount} GCC configs | E10=${summary.e10KernelsCount} isolated kernels`
);
console.log(` Saved consolidated summary -> ${outPath}`);
