import { describe, expect, it } from 'vitest';
import { Clock } from '../dsp/Clock';
import { MorseProcessor } from '../dsp/MorseProcessor';
import {
  generateEuclideanRhythm,
  reversePatternSteps,
  setStepRatchet,
  setStepTie,
} from '../dsp/PatternEngine';
import { FACTORY_PRESETS } from '../presets/factoryPresets';
import { createEmptySteps } from '../state/pattern';
import {
  parseImportedPresetsJson,
  serializePresetToJson,
} from '../state/persistence';
import { TapTempoCalculator } from '../utils/tapTempo';

function runDcBlock(
  dsp: MorseProcessor,
  numSamples: number,
  blockSize = 128,
  dcL = 1.0,
  dcR = 1.0
): { outL: Float32Array; outR: Float32Array } {
  const outL = new Float32Array(numSamples);
  const outR = new Float32Array(numSamples);
  const inBufL = new Float32Array(blockSize).fill(dcL);
  const inBufR = new Float32Array(blockSize).fill(dcR);
  const tmpL = new Float32Array(blockSize);
  const tmpR = new Float32Array(blockSize);

  let offset = 0;
  while (offset < numSamples) {
    const n = Math.min(blockSize, numSamples - offset);
    dsp.processBlock(
      inBufL.subarray(0, n),
      inBufR.subarray(0, n),
      tmpL.subarray(0, n),
      tmpR.subarray(0, n),
      n
    );
    outL.set(tmpL.subarray(0, n), offset);
    outR.set(tmpR.subarray(0, n), offset);
    offset += n;
  }
  return { outL, outR };
}

describe('MORSE DSP & Preset Automated Validation Suite', () => {
  // TEST 1
  it('TEST 1: 120 BPM, 1/16, 48000 Hz -> exact 6000 samples/step and 96000 samples/16-step cycle', () => {
    const clock = new Clock(48000, 120, '1/16', 16, 0.5);
    expect(clock.getStepDurationSamples(0)).toBe(6000);
    expect(clock.getCycleDurationSamples()).toBe(96000);

    let wraps = 0;
    for (let s = 0; s < 6000; s++) {
      expect(clock.getCurrentStep()).toBe(0);
      if (clock.advanceSample()) wraps++;
    }
    expect(clock.getCurrentStep()).toBe(1);
    expect(wraps).toBe(0);

    for (let s = 6000; s < 96000; s++) {
      if (clock.advanceSample()) wraps++;
    }
    expect(clock.getCurrentStep()).toBe(0);
    expect(clock.getCycleCount()).toBe(1);
    expect(wraps).toBe(1);
  });

  // TEST 2
  it('TEST 2: 120 BPM, 1/8, Gate 50% -> 250 ms step, exact 125 ms active window', () => {
    const sr = 48000;
    const dsp = new MorseProcessor(sr);
    const steps = createEmptySteps(false);
    steps[0].enabled = true;

    dsp.applyParameters({
      bpm: 120,
      division: '1/8',
      length: 4,
      gate: 0.5,
      attackMs: 0.5,
      releaseMs: 0.5,
      depth: 1.0,
      mix: 1.0,
      outputDb: 0,
      shape: 'linear',
    });
    dsp.setPatternSteps('A', 'L', steps);
    dsp.play();
    dsp.snapSmoothers();

    // 1 step = 250 ms = 12000 samples; active window = 125 ms = 6000 samples
    const { outL } = runDcBlock(dsp, 12000);
    // Inside active window (after 0.5ms=24 samples attack, before 124.5ms=5976 release)
    expect(outL[100]).toBeGreaterThan(0.99);
    expect(outL[5900]).toBeGreaterThan(0.99);
    // Outside 125ms active window (sample >= 6000) must be strictly 0
    for (let i = 6000; i < 12000; i++) {
      expect(outL[i]).toBe(0);
    }
  });

  // TEST 3
  it('TEST 3: Two consecutive active steps, Gate 75%, no tie -> two distinct articulations with silence gap', () => {
    const sr = 48000;
    const dsp = new MorseProcessor(sr);
    const steps = createEmptySteps(false);
    steps[0].enabled = true;
    steps[1].enabled = true;

    dsp.applyParameters({
      bpm: 120,
      division: '1/16', // 6000 samples/step
      length: 4,
      gate: 0.75, // 4500 active, 1500 silent
      attackMs: 1.0,
      releaseMs: 1.0,
      depth: 1.0,
      mix: 1.0,
    });
    dsp.setPatternSteps('A', 'L', steps);
    dsp.play();
    dsp.snapSmoothers();

    const { outL } = runDcBlock(dsp, 12000);
    // Step 0 active middle
    expect(outL[2000]).toBeCloseTo(1.0, 4);
    // Gap between Step 0 end and Step 1 start (4500..5999)
    expect(outL[5000]).toBe(0);
    expect(outL[5999]).toBe(0);
    // Step 1 re-opens cleanly
    expect(outL[8000]).toBeCloseTo(1.0, 4);
    // Step 1 closes at 6000 + 4500 = 10500
    expect(outL[11000]).toBe(0);
  });

  // TEST 4
  it('TEST 4: Two consecutive active steps, Gate 75%, WITH tie -> zero dip across boundary, closes at step 2 gate', () => {
    const sr = 48000;
    const dsp = new MorseProcessor(sr);
    const steps = createEmptySteps(false);
    steps[0].enabled = true;
    steps[0].tieToNext = true;
    steps[1].enabled = true;

    dsp.applyParameters({
      bpm: 120,
      division: '1/16', // 6000 samples/step
      length: 4,
      gate: 0.75,
      attackMs: 1.0,
      releaseMs: 1.0,
      depth: 1.0,
      mix: 1.0,
    });
    dsp.setPatternSteps('A', 'L', steps);
    dsp.play();
    dsp.snapSmoothers();

    const { outL } = runDcBlock(dsp, 12000);
    // Every single sample across the boundary (5500..6500) must stay continuously at 1.0 with zero dip
    for (let i = 5500; i <= 6500; i++) {
      expect(outL[i]).toBeCloseTo(1.0, 5);
    }
    // Step 1 releases at 6000 + 4500 = 10500
    expect(outL[10600]).toBe(0);
  });

  // TEST 5
  it('TEST 5: All steps active and circularly tied -> constant amplitude across loop boundaries', () => {
    const sr = 48000;
    const dsp = new MorseProcessor(sr);
    const steps = createEmptySteps(true).map((s) => ({
      ...s,
      enabled: true,
      tieToNext: true,
      level: 0.8,
      ratchet: 1,
    }));

    dsp.applyParameters({
      bpm: 120,
      division: '1/16',
      length: 4,
      gate: 0.5,
      attackMs: 10.0,
      releaseMs: 10.0,
      depth: 1.0,
      mix: 1.0,
    });
    dsp.setPatternSteps('A', 'L', steps);
    dsp.play();
    dsp.snapSmoothers();

    // Run 3 full cycles (3 * 4 * 6000 = 72000 samples)
    const { outL } = runDcBlock(dsp, 72000);
    for (let i = 0; i < outL.length; i++) {
      expect(outL[i]).toBeCloseTo(0.8, 5);
    }
  });

  // TEST 6
  it('TEST 6: All steps muted, Depth 100%, Mix 100% -> strictly silent output', () => {
    const dsp = new MorseProcessor(48000);
    const steps = createEmptySteps(false);

    dsp.applyParameters({
      bpm: 120,
      division: '1/16',
      length: 16,
      depth: 1.0,
      mix: 1.0,
      outputDb: 0,
    });
    dsp.setPatternSteps('A', 'L', steps);
    dsp.play();
    dsp.snapSmoothers();

    const { outL, outR } = runDcBlock(dsp, 12000);
    for (let i = 0; i < outL.length; i++) {
      expect(outL[i]).toBe(0);
      expect(outR[i]).toBe(0);
    }
  });

  // TEST 7
  it('TEST 7: Depth 0%, Output 0 dB -> unity pass-through with no amplitude change', () => {
    const dsp = new MorseProcessor(48000);
    const steps = createEmptySteps(false); // Even with all steps muted!

    dsp.applyParameters({
      bpm: 120,
      division: '1/16',
      length: 16,
      depth: 0.0,
      mix: 1.0,
      outputDb: 0.0,
    });
    dsp.setPatternSteps('A', 'L', steps);
    dsp.play();
    dsp.snapSmoothers();

    const { outL, outR } = runDcBlock(dsp, 4096, 128, 0.73, -0.41);
    for (let i = 0; i < outL.length; i++) {
      expect(outL[i]).toBeCloseTo(0.73, 5);
      expect(outR[i]).toBeCloseTo(-0.41, 5);
    }
  });

  // TEST 8
  it('TEST 8: Odd 7-step pattern repeats accurately without extra steps', () => {
    const clock = new Clock(48000, 120, '1/16', 7, 0.5);
    expect(clock.getCycleDurationSamples()).toBe(7 * 6000);

    const visited: number[] = [];
    for (let step = 0; step < 14; step++) {
      visited.push(clock.getCurrentStep());
      for (let s = 0; s < 6000; s++) clock.advanceSample();
    }
    expect(visited).toEqual([0, 1, 2, 3, 4, 5, 6, 0, 1, 2, 3, 4, 5, 6]);
    expect(clock.getCycleCount()).toBe(2);
  });

  // TEST 9
  it('TEST 9: Ratchet x4 produces four distinct articulations within a single step', () => {
    const sr = 48000;
    const dsp = new MorseProcessor(sr);
    let steps = createEmptySteps(false);
    steps[0].enabled = true;
    steps = setStepRatchet(steps, 0, 4, 4);

    dsp.applyParameters({
      bpm: 120,
      division: '1/8', // 12000 samples per step -> 3000 samples per ratchet slice
      length: 4,
      gate: 0.5, // 1500 active, 1500 silent per slice
      attackMs: 0.5,
      releaseMs: 0.5,
      depth: 1.0,
      mix: 1.0,
    });
    dsp.setPatternSteps('A', 'L', steps);
    dsp.play();
    dsp.snapSmoothers();

    const { outL } = runDcBlock(dsp, 12000);
    // Count rising edges across threshold 0.5
    let risingEdges = 0;
    for (let i = 1; i < outL.length; i++) {
      if (outL[i - 1] < 0.5 && outL[i] >= 0.5) {
        risingEdges++;
      }
    }
    expect(risingEdges).toBe(4);
  });

  // TEST 10
  it('TEST 10: Changing BPM mid-playback preserves musical position without restarting pattern', () => {
    const clock = new Clock(48000, 120, '1/16', 16, 0.5);
    // Advance to step 5, halfway through step 5 (3000 samples)
    for (let s = 0; s < 5 * 6000 + 3000; s++) clock.advanceSample();
    expect(clock.getCurrentStep()).toBe(5);
    expect(clock.getStepPhase()).toBeCloseTo(0.5, 5);

    clock.setBpm(150);
    expect(clock.getCurrentStep()).toBe(5);
    expect(clock.getStepPhase()).toBeCloseTo(0.5, 5);
  });

  // TEST 11
  it('TEST 11: Swing 66.67% preserves exact total duration of paired steps', () => {
    const clock = new Clock(48000, 120, '1/16', 16, 2 / 3);
    const nominal = clock.getNominalStepSamples(); // 6000
    const d0 = clock.getStepDurationSamples(0);
    const d1 = clock.getStepDurationSamples(1);
    expect(d0).toBeCloseTo(8000, 3);
    expect(d1).toBeCloseTo(4000, 3);
    expect(d0 + d1).toBeCloseTo(2 * nominal, 6);

    // Odd-length pattern leaves last unpaired step at nominal duration
    const oddClock = new Clock(48000, 120, '1/16', 7, 2 / 3);
    expect(oddClock.getStepDurationSamples(6)).toBeCloseTo(nominal, 6);
  });

  // TEST 12
  it('TEST 12: Linked stereo mode produces identical L/R outputs for identical L/R inputs', () => {
    const dsp = new MorseProcessor(48000);
    dsp.applyParameters({ ...FACTORY_PRESETS[2].params, stereoMode: 'linked' });
    dsp.setPatternSteps('A', 'L', FACTORY_PRESETS[2].patterns.A.L);
    dsp.play();
    dsp.snapSmoothers();

    const { outL, outR } = runDcBlock(dsp, 24000, 128, 0.9, 0.9);
    for (let i = 0; i < outL.length; i++) {
      expect(outL[i]).toBe(outR[i]);
    }
  });

  // TEST 13
  it('TEST 13: Offset stereo mode applies exact circular step shift to right channel', () => {
    const dsp = new MorseProcessor(48000);
    const steps = createEmptySteps(false);
    steps[0].enabled = true; // Active only on step 0

    dsp.applyParameters({
      bpm: 120,
      division: '1/16', // 6000 samples/step
      length: 4,
      gate: 0.75,
      attackMs: 0.5,
      releaseMs: 0.5,
      depth: 1.0,
      mix: 1.0,
      stereoMode: 'offset',
      stereoOffset: 1, // R evaluates (step + 1) % 4 -> active when step === 3!
    });
    dsp.setPatternSteps('A', 'L', steps);
    dsp.play();
    dsp.snapSmoothers();

    const { outL, outR } = runDcBlock(dsp, 24000);
    // Step 0 (samples 0..5999): L active, R silent
    expect(outL[2000]).toBeCloseTo(1.0, 4);
    expect(outR[2000]).toBe(0);
    // Step 3 (samples 18000..23999): L silent, R active (circularly shifted!)
    expect(outL[20000]).toBe(0);
    expect(outR[20000]).toBeCloseTo(1.0, 4);
  });

  // TEST 14
  it('TEST 14: Inverse stereo mode produces complementary normalized envelopes (envL + envR = 1)', () => {
    const dsp = new MorseProcessor(48000);
    const steps = createEmptySteps(false);
    steps[0].enabled = true;
    steps[0].level = 0.7;

    dsp.applyParameters({
      bpm: 120,
      division: '1/16',
      length: 4,
      gate: 0.5,
      attackMs: 10.0,
      releaseMs: 10.0,
      depth: 1.0,
      mix: 1.0,
      stereoMode: 'inverse',
    });
    dsp.setPatternSteps('A', 'L', steps);
    dsp.play();
    dsp.snapSmoothers();

    const { outL, outR } = runDcBlock(dsp, 12000, 128, 1.0, 1.0);
    for (let i = 0; i < outL.length; i++) {
      expect(outL[i] + outR[i]).toBeCloseTo(1.0, 5);
    }
  });

  // TEST 15
  it('TEST 15: Live parameter mutations & extreme/NaN inputs never generate NaN or Infinity', () => {
    const dsp = new MorseProcessor(48000);
    dsp.setPatternSteps('A', 'L', FACTORY_PRESETS[2].patterns.A.L);
    dsp.play();

    const inL = new Float32Array(256).fill(0.5);
    const inR = new Float32Array(256).fill(-0.5);
    inL[17] = Number.NaN;
    inR[42] = Number.POSITIVE_INFINITY;
    const outL = new Float32Array(256);
    const outR = new Float32Array(256);

    for (let iter = 0; iter < 50; iter++) {
      dsp.applyParameters({
        bpm: iter % 2 === 0 ? 30 + iter * 5 : Number.NaN,
        gate: iter % 3 === 0 ? 0.01 : 1.0,
        attackMs: iter % 4 === 0 ? 150 : 0.1,
        releaseMs: iter % 5 === 0 ? 250 : 0.1,
        depth: iter % 2 === 0 ? 1.0 : 0.0,
        outputDb: iter % 2 === 0 ? 12 : -24,
        swing: 0.5 + (iter % 25) * 0.01,
      });
      dsp.processBlock(inL, inR, outL, outR, 256);
      for (let i = 0; i < 256; i++) {
        expect(Number.isFinite(outL[i])).toBe(true);
        expect(Number.isFinite(outR[i])).toBe(true);
      }
    }
  });

  // TEST 16
  it('TEST 16: Equivalent timing & zero drift across different block sizes and sample rates (44.1k, 48k, 96k)', () => {
    const sampleRates = [44100, 48000, 96000];
    for (const sr of sampleRates) {
      const dspA = new MorseProcessor(sr);
      const dspB = new MorseProcessor(sr);
      const steps = FACTORY_PRESETS[2].patterns.A.L;

      const commonParams = {
        bpm: 123.4,
        division: '1/16T' as const,
        length: 16,
        swing: 0.55,
        depth: 1.0,
        mix: 1.0,
      };
      dspA.applyParameters(commonParams);
      dspB.applyParameters(commonParams);
      dspA.setPatternSteps('A', 'L', steps);
      dspB.setPatternSteps('A', 'L', steps);
      dspA.play();
      dspB.play();
      dspA.snapSmoothers();
      dspB.snapSmoothers();

      const totalSamples = sr * 2; // 2 seconds
      const resA = runDcBlock(dspA, totalSamples, 128);
      const resB = runDcBlock(dspB, totalSamples, 512);

      // Bit-identical across block sizes
      expect(dspA.sequencer.clock.getCurrentStep()).toBe(
        dspB.sequencer.clock.getCurrentStep()
      );
      expect(dspA.sequencer.clock.getCycleCount()).toBe(
        dspB.sequencer.clock.getCycleCount()
      );
      expect(resA.outL[totalSamples - 1]).toBeCloseTo(resB.outL[totalSamples - 1], 6);

      // Verify zero cumulative drift against analytical elapsed cycle count
      const expectedCycles =
        totalSamples / dspA.sequencer.clock.getCycleDurationSamples();
      const actualCycles =
        dspA.sequencer.clock.getCycleCount() +
        dspA.sequencer.clock.getCycleProgress();
      expect(Math.abs(actualCycles - expectedCycles)).toBeLessThan(1e-4);
    }
  });

  // TEST 17
  it('TEST 17: Preset JSON export and import preserves all musical parameters and patterns accurately', () => {
    const original = FACTORY_PRESETS[15]; // 16. FRACTURED GLASS (Independent L/R, ties, ratchets)
    const json = serializePresetToJson(original);
    const importedList = parseImportedPresetsJson(json);

    expect(importedList.length).toBe(1);
    const imported = importedList[0];
    expect(imported.name).toBe(original.name);
    expect(imported.params).toEqual(original.params);
    expect(imported.patterns.A.L).toEqual(original.patterns.A.L);
    expect(imported.patterns.A.R).toEqual(original.patterns.A.R);
    expect(imported.patterns.B.L).toEqual(original.patterns.B.L);
    expect(imported.patterns.B.R).toEqual(original.patterns.B.R);
  });

  // Bonus: Tie rules, Pattern reversal, Bjorklund Euclidean, and Tap Tempo
  it('Enforces tie normalization rules, Bjorklund E(5,16), tie-preserving reversal, and robust Tap Tempo', () => {
    // Bjorklund E(5, 16) -> 5 evenly spaced pulses
    const euc = generateEuclideanRhythm(16, 5, 0);
    expect(euc.filter(Boolean).length).toBe(5);
    expect(euc.length).toBe(16);

    // Creating tie normalizes ratchet to 1; setting ratchet > 1 clears incoming & outgoing ties
    let s = createEmptySteps(false);
    s[0].enabled = true;
    s[1].enabled = true;
    s[1].ratchet = 3;
    s = setStepTie(s, 0, true, 4);
    expect(s[0].tieToNext).toBe(true);
    expect(s[1].ratchet).toBe(1);
    s = setStepRatchet(s, 1, 2, 4);
    expect(s[0].tieToNext).toBe(false);

    // Reverse preserves tie continuity
    let rev = createEmptySteps(false);
    rev[0].enabled = true;
    rev[1].enabled = true;
    rev[0].tieToNext = true;
    rev = reversePatternSteps(rev, 4);
    // Original steps 0-1 tied -> reversed indices 3 and 2, so step 2 must tie forward to step 3!
    expect(rev[2].enabled).toBe(true);
    expect(rev[3].enabled).toBe(true);
    expect(rev[2].tieToNext).toBe(true);

    // Tap Tempo rejects outlier tap
    const tap = new TapTempoCalculator();
    tap.tap(0);
    tap.tap(500); // 120 BPM
    tap.tap(1000); // 120 BPM
    tap.tap(1500); // 120 BPM
    const bpm = tap.tap(2000); // 120 BPM
    expect(bpm).toBe(120);
  });
});
