import { describe, expect, it } from 'vitest';
import { MorseProcessor } from '../dsp/MorseProcessor';
import {
  ACCENT_LEVEL_VALUE,
  NORMAL_LEVEL_VALUE,
  STACCATO_GATE_OVERRIDE,
  isStepStaccato,
  normalizeSteps,
  setStepAccent,
  setStepEnabled,
  setStepGateOverride,
  setStepRatchet,
  setStepStaccato,
  setStepTie,
  validatePattern,
} from '../dsp/PatternEngine';
import { Step } from '../dsp/DspTypes';
import { createEmptySteps } from '../state/pattern';
import { MorseMiniState, VST3_PARAM_STEPS } from '../../experiments/geastack-ui/src/core/MorseMiniState';
import { MorseMiniController } from '../../experiments/geastack-ui/src/interaction/MorseMiniController';
import {
  GRID_STEP_H,
  GRID_STEP_W,
  GRID_Y,
  STEP_POPOVER_W,
  getStepPopoverX,
  getStepPopoverY,
  getStepX,
  getTieGapWidth,
} from '../../experiments/geastack-ui/src/layout/MorseLayout';

/**
 * Standard M2.7.1 musical articulation test fixture:
 *  - Sample rate: 48000 Hz
 *  - Tempo: 120 BPM, Division: 1/16 -> exact 6000 frames/step (125 ms)
 *  - Depth: 100%, Mix: 100%, Swing: 50%, Attack: 1 ms (48 frames), Release: 2 ms (96 frames)
 *  - Global Gate: 72% (4320 frames), Staccato Gate: 25% (1500 frames)
 *  - Constant DC 1.0 input -> output sample equals exact applied envelope amplitude.
 */
const SR = 48000;
const STEP_FRAMES = 6000; // 125 ms at 120 BPM 1/16

function renderStepsDc(
  steps: readonly Step[],
  length: number,
  numStepsToRender: number,
  opts?: {
    gate?: number;
    attackMs?: number;
    releaseMs?: number;
    depth?: number;
    mix?: number;
    stereoMode?: 'linked' | 'offset' | 'inverse' | 'independent';
    stepsR?: readonly Step[];
    dcL?: number;
    dcR?: number;
  }
): { outL: Float32Array; outR: Float32Array } {
  const dsp = new MorseProcessor(SR);
  dsp.applyParameters({
    bpm: 120,
    division: '1/16',
    length,
    swing: 0.5,
    gate: opts?.gate ?? 0.72,
    attackMs: opts?.attackMs ?? 1.0,
    releaseMs: opts?.releaseMs ?? 2.0,
    depth: opts?.depth ?? 1.0,
    mix: opts?.mix ?? 1.0,
    outputDb: 0.0,
    shape: 'linear',
    stereoMode: opts?.stereoMode ?? 'linked',
  });
  dsp.setPatternSteps('A', 'L', steps as Step[]);
  dsp.setPatternSteps('A', 'R', (opts?.stepsR ?? steps) as Step[]);
  dsp.play();
  dsp.snapSmoothers();

  const totalFrames = numStepsToRender * STEP_FRAMES;
  const outL = new Float32Array(totalFrames);
  const outR = new Float32Array(totalFrames);
  const blockSize = 128;
  const inL = new Float32Array(blockSize).fill(opts?.dcL ?? 1.0);
  const inR = new Float32Array(blockSize).fill(opts?.dcR ?? 1.0);
  const tmpL = new Float32Array(blockSize);
  const tmpR = new Float32Array(blockSize);

  let off = 0;
  while (off < totalFrames) {
    const n = Math.min(blockSize, totalFrames - off);
    dsp.processBlock(inL.subarray(0, n), inR.subarray(0, n), tmpL.subarray(0, n), tmpR.subarray(0, n), n);
    outL.set(tmpL.subarray(0, n), off);
    outR.set(tmpR.subarray(0, n), off);
    off += n;
  }
  return { outL, outR };
}

function makeNativeUi(steps: readonly Step[], length: number): {
  ui: MorseMiniState;
  ctrl: MorseMiniController;
} {
  const ui = new MorseMiniState();
  const ctrl = new MorseMiniController();
  ui.setHostParameter(VST3_PARAM_STEPS, (length - 1) / 31);
  for (let i = 0; i < 32; i++) {
    const s = steps[i];
    ui.syncStepRaw(0, 0, i, s.enabled ? 1 : 0, s.tieToNext ? 1 : 0, s.ratchet, s.level, s.gateOverride ?? -1.0);
    ui.syncStepRaw(0, 1, i, s.enabled ? 1 : 0, s.tieToNext ? 1 : 0, s.ratchet, s.level, s.gateOverride ?? -1.0);
  }
  ui.events.clear();
  return { ui, ctrl };
}

function clickStepTie(ctrl: MorseMiniController, ui: MorseMiniState, visIdx: number): void {
  const x = getStepX(visIdx) + GRID_STEP_W + getTieGapWidth(visIdx) * 0.5;
  const y = GRID_Y + 60;
  ctrl.onPointerDown(ui, x, y, 0);
  ctrl.onPointerUp(ui);
}

function clickStepStaccato(ctrl: MorseMiniController, ui: MorseMiniState, visIdx: number): void {
  const x = getStepX(visIdx) + GRID_STEP_W * 0.5;
  const y = GRID_Y + GRID_STEP_H - 12;
  ctrl.onPointerDown(ui, x, y, 0);
  ctrl.onPointerUp(ui);
}

function clickStepPad(ctrl: MorseMiniController, ui: MorseMiniState, visIdx: number, mods = 0): void {
  const x = getStepX(visIdx) + GRID_STEP_W * 0.5;
  const y = GRID_Y + 56;
  ctrl.onPointerDown(ui, x, y, mods);
  ctrl.onPointerUp(ui);
}

function setRatchetViaPopover(ctrl: MorseMiniController, ui: MorseMiniState, visIdx: number, ratchet: number): void {
  clickStepPad(ctrl, ui, visIdx, 8); // Right-click opens Step Editor popover
  const px = getStepPopoverX(visIdx);
  const py = getStepPopoverY();
  const rIdx = Math.max(0, Math.min(3, ratchet - 1));
  ctrl.onPointerDown(ui, px + 74 + rIdx * 42 + 21, py + 152 + 12, 0);
  ctrl.onPointerUp(ui);
  ctrl.onPointerDown(ui, px + STEP_POPOVER_W - 16, py + 16, 0); // Close popover
  ctrl.onPointerUp(ui);
}

function assertUiMatchesSteps(ui: MorseMiniState, steps: readonly Step[], length: number): void {
  for (let i = 0; i < length; i++) {
    expect(ui.getStepEnabled(i)).toBe(steps[i].enabled ? 1 : 0);
    expect(ui.getStepTie(i)).toBe(steps[i].tieToNext ? 1 : 0);
    expect(ui.getStepRatchet(i)).toBe(steps[i].ratchet);
    expect(ui.getStepStaccato(i)).toBe(isStepStaccato(steps[i]) ? 1 : 0);
    expect(ui.getStepLevel(i)).toBeCloseTo(steps[i].level, 5);
  }
}

describe('M2.7.1 Canonical Musical Articulation Matrix (M01-M25)', () => {
  it('M01: Single Normal step (Gate 72%) opens cleanly, holds 0.85, closes at 4320 frames', () => {
    let steps = createEmptySteps(false);
    steps[0] = { enabled: true, tieToNext: false, level: NORMAL_LEVEL_VALUE, ratchet: 1, gateOverride: null };
    expect(validatePattern(steps, 16).valid).toBe(true);

    const { outL } = renderStepsDc(steps, 16, 1);
    expect(outL[200]).toBeCloseTo(NORMAL_LEVEL_VALUE, 4);
    expect(outL[3000]).toBeCloseTo(NORMAL_LEVEL_VALUE, 4);
    expect(outL[4200]).toBeCloseTo(NORMAL_LEVEL_VALUE, 4);
    expect(outL[4350]).toBe(0);
    expect(outL[5999]).toBe(0);
  });

  it('M02: Single Staccato step (25%) closes early at 1500 frames and stays silent for 75% of step', () => {
    let steps = createEmptySteps(false);
    steps = setStepStaccato(steps, 0, true, 16);
    expect(steps[0].enabled).toBe(true);
    expect(steps[0].gateOverride).toBe(STACCATO_GATE_OVERRIDE);
    expect(isStepStaccato(steps[0])).toBe(true);

    const { outL } = renderStepsDc(steps, 16, 1);
    expect(outL[500]).toBeGreaterThan(0.8);
    expect(outL[1350]).toBeGreaterThan(0.8);
    expect(outL[1505]).toBe(0);
    expect(outL[3000]).toBe(0);
    expect(outL[4500]).toBe(0);
    expect(outL[5999]).toBe(0);
  });

  it('M03: Single Accent step (level 1.0) is audibly louder than Normal step (0.85)', () => {
    let steps = createEmptySteps(false);
    steps = setStepAccent(steps, 0, true, 16);
    steps = setStepAccent(steps, 1, false, 16);

    const { outL } = renderStepsDc(steps, 16, 2);
    expect(outL[1500]).toBeCloseTo(ACCENT_LEVEL_VALUE, 4);
    expect(outL[STEP_FRAMES + 1500]).toBeCloseTo(NORMAL_LEVEL_VALUE, 4);
    expect(outL[1500]).toBeGreaterThan(outL[STEP_FRAMES + 1500] + 0.14);
  });

  it('M04: Accent + Staccato coexist cleanly (peak 1.0, closes at 25% = 1500 frames)', () => {
    let steps = createEmptySteps(false);
    steps = setStepAccent(steps, 0, true, 16);
    steps = setStepStaccato(steps, 0, true, 16);
    expect(steps[0].level).toBe(ACCENT_LEVEL_VALUE);
    expect(steps[0].gateOverride).toBe(STACCATO_GATE_OVERRIDE);

    const { outL } = renderStepsDc(steps, 16, 1);
    expect(outL[700]).toBeCloseTo(ACCENT_LEVEL_VALUE, 4);
    expect(outL[1510]).toBe(0);
    expect(outL[4500]).toBe(0);
  });

  it('M05: Two consecutive active steps WITHOUT Tie show clear silence gap before boundary', () => {
    let steps = createEmptySteps(false);
    steps[0].enabled = true;
    steps[1].enabled = true;

    const { outL } = renderStepsDc(steps, 16, 2);
    expect(outL[2000]).toBeCloseTo(1.0, 4);
    expect(outL[5000]).toBe(0);
    expect(outL[5999]).toBe(0);
    expect(outL[STEP_FRAMES + 2000]).toBeCloseTo(1.0, 4);
  });

  it('M06: Two consecutive active steps WITH Tie stay continuously open across step boundary', () => {
    let steps = createEmptySteps(false);
    steps[0].enabled = true;
    steps[1].enabled = true;
    steps = setStepTie(steps, 0, true, 16);

    const { outL } = renderStepsDc(steps, 16, 2);
    for (let s = 4000; s <= 7500; s++) {
      expect(outL[s]).toBeCloseTo(1.0, 4);
    }
    expect(outL[STEP_FRAMES + 4350]).toBe(0);
  });

  it('M07 [M2.7 REGRESSION FIX]: Tied step 0 -> enabling Staccato on step 0 breaks Tie and produces immediate audible Staccato', () => {
    let steps = createEmptySteps(false);
    steps[0].enabled = true;
    steps[1].enabled = true;
    steps = setStepTie(steps, 0, true, 16);

    // Native UI parity check on the exact same gesture!
    const { ui, ctrl } = makeNativeUi(steps, 16);
    clickStepStaccato(ctrl, ui, 0);

    // Canonical PatternEngine
    steps = setStepStaccato(steps, 0, true, 16);
    expect(steps[0].tieToNext).toBe(false);
    expect(steps[0].gateOverride).toBe(STACCATO_GATE_OVERRIDE);
    expect(validatePattern(steps, 16).valid).toBe(true);
    assertUiMatchesSteps(ui, steps, 16);

    // Actual DSP audio output MUST close at 25% (1500 frames) and stay 0 across boundary!
    const { outL } = renderStepsDc(steps, 16, 2);
    expect(outL[600]).toBeCloseTo(1.0, 4);
    expect(outL[1520]).toBe(0);
    expect(outL[3000]).toBe(0);
    expect(outL[4500]).toBe(0);
    expect(outL[5999]).toBe(0);
    // Step 1 still fires independently
    expect(outL[STEP_FRAMES + 1000]).toBeCloseTo(1.0, 4);
  });

  it('M08 [M2.7 REGRESSION FIX]: Staccato step 0 -> enabling Tie clears Staccato on step 0 and produces continuous Tie', () => {
    let steps = createEmptySteps(false);
    steps = setStepStaccato(steps, 0, true, 16);
    steps[1].enabled = true;

    const { ui, ctrl } = makeNativeUi(steps, 16);
    clickStepTie(ctrl, ui, 0);

    steps = setStepTie(steps, 0, true, 16);
    expect(steps[0].tieToNext).toBe(true);
    expect(steps[0].gateOverride).toBeNull();
    expect(validatePattern(steps, 16).valid).toBe(true);
    assertUiMatchesSteps(ui, steps, 16);

    const { outL } = renderStepsDc(steps, 16, 2);
    for (let s = 1500; s <= 7500; s += 50) {
      expect(outL[s]).toBeCloseTo(1.0, 4);
    }
  });

  it('M09: Tied phrase ending on Staccato step (0->1 where step 1 is Staccato) sustains across boundary and closes at 1500 frames of step 1', () => {
    let steps = createEmptySteps(false);
    steps[0].enabled = true;
    steps[1].enabled = true;
    steps = setStepTie(steps, 0, true, 16);

    const { ui, ctrl } = makeNativeUi(steps, 16);
    clickStepStaccato(ctrl, ui, 1);

    steps = setStepStaccato(steps, 1, true, 16);
    // Incoming tie from step 0 MUST be preserved!
    expect(steps[0].tieToNext).toBe(true);
    expect(steps[1].gateOverride).toBe(STACCATO_GATE_OVERRIDE);
    expect(steps[1].tieToNext).toBe(false);
    assertUiMatchesSteps(ui, steps, 16);

    const { outL } = renderStepsDc(steps, 16, 2);
    // Unbroken across step 0 -> step 1 boundary
    expect(outL[5999]).toBeCloseTo(1.0, 4);
    expect(outL[6000]).toBeCloseTo(1.0, 4);
    expect(outL[STEP_FRAMES + 800]).toBeCloseTo(1.0, 4);
    // Closes at 25% of step 1 (1500 frames into step 1)
    expect(outL[STEP_FRAMES + 1520]).toBe(0);
    expect(outL[STEP_FRAMES + 4500]).toBe(0);
  });

  it('M10: Creating Tie into an already-Staccato step 1 preserves Staccato on step 1', () => {
    let steps = createEmptySteps(false);
    steps[0].enabled = true;
    steps = setStepStaccato(steps, 1, true, 16);

    const { ui, ctrl } = makeNativeUi(steps, 16);
    clickStepTie(ctrl, ui, 0);

    steps = setStepTie(steps, 0, true, 16);
    expect(steps[0].tieToNext).toBe(true);
    expect(steps[0].gateOverride).toBeNull();
    expect(steps[1].gateOverride).toBe(STACCATO_GATE_OVERRIDE);
    assertUiMatchesSteps(ui, steps, 16);
  });

  it('M11: Creating Tie on muted step or into muted next step auto-activates BOTH steps and emits multi-step edits', () => {
    let steps = createEmptySteps(false);
    const { ui, ctrl } = makeNativeUi(steps, 16);
    clickStepTie(ctrl, ui, 2);

    // Must emit 2 atomic step edits (step 2 AND step 3)!
    expect(ui.events.count).toBe(2);

    steps = setStepTie(steps, 2, true, 16);
    expect(steps[2].enabled).toBe(true);
    expect(steps[2].tieToNext).toBe(true);
    expect(steps[3].enabled).toBe(true);
    assertUiMatchesSteps(ui, steps, 16);
  });

  it('M12: Removing Tie from step 0 keeps both steps enabled and restores distinct articulation', () => {
    let steps = createEmptySteps(false);
    steps = setStepTie(steps, 0, true, 16);
    steps = setStepTie(steps, 0, false, 16);
    expect(steps[0].enabled).toBe(true);
    expect(steps[1].enabled).toBe(true);
    expect(steps[0].tieToNext).toBe(false);

    const { outL } = renderStepsDc(steps, 16, 2);
    expect(outL[5000]).toBe(0);
    expect(outL[STEP_FRAMES + 1000]).toBeCloseTo(1.0, 4);
  });

  it('M13: Circular wrap Tie (len-1 -> 0) and length=1 continuous drone stay unbroken across cycle wrap', () => {
    // 4-step circular wrap (step 3 -> step 0)
    let steps = createEmptySteps(false);
    steps[0].enabled = true;
    steps[3].enabled = true;
    const { ui, ctrl } = makeNativeUi(steps, 4);
    clickStepTie(ctrl, ui, 3); // Right-edge circular wrap tie connector!

    steps = setStepTie(steps, 3, true, 4);
    expect(steps[3].tieToNext).toBe(true);
    assertUiMatchesSteps(ui, steps, 4);

    const { outL } = renderStepsDc(steps, 4, 5);
    const boundary = 4 * STEP_FRAMES;
    for (let s = boundary - 500; s <= boundary + 500; s += 25) {
      expect(outL[s]).toBeCloseTo(1.0, 4);
    }

    // Length=1 self-tie drone
    let single = createEmptySteps(false);
    single = setStepTie(single, 0, true, 1);
    const drone = renderStepsDc(single, 1, 3);
    for (let s = 100; s < 3 * STEP_FRAMES; s += 100) {
      expect(drone.outL[s]).toBeCloseTo(1.0, 4);
    }
  });

  it('M14: Cross-page Tie 16 -> 17 (index 15 -> 16) in 32-step pattern is clickable and sustained', () => {
    let steps = createEmptySteps(false);
    steps[15].enabled = true;
    steps[16].enabled = true;

    const { ui, ctrl } = makeNativeUi(steps, 32);
    clickStepTie(ctrl, ui, 15); // Page 1 right edge of step 16!

    steps = setStepTie(steps, 15, true, 32);
    expect(steps[15].tieToNext).toBe(true);
    expect(steps[16].enabled).toBe(true);
    assertUiMatchesSteps(ui, steps, 32);

    const { outL } = renderStepsDc(steps, 32, 18);
    const boundary = 16 * STEP_FRAMES;
    for (let s = boundary - 300; s <= boundary + 300; s += 25) {
      expect(outL[s]).toBeCloseTo(1.0, 4);
    }
  });

  it('M15: Muting step 1 inside tied chain 0->1->2 clears BOTH incoming (0->1) and outgoing (1->2) ties atomically', () => {
    let steps = createEmptySteps(false);
    steps = setStepTie(steps, 0, true, 16);
    steps = setStepTie(steps, 1, true, 16);
    steps = setStepAccent(steps, 1, true, 16); // Accent so next click on pad cycles to OFF

    const { ui, ctrl } = makeNativeUi(steps, 16);
    clickStepPad(ctrl, ui, 1, 0); // ACCENT -> OFF!
    // Must emit edits for BOTH step 1 AND step 0!
    expect(ui.events.count).toBe(2);

    steps = setStepEnabled(steps, 1, false, 16);
    expect(steps[0].tieToNext).toBe(false);
    expect(steps[1].enabled).toBe(false);
    expect(steps[1].tieToNext).toBe(false);
    expect(steps[2].enabled).toBe(true);
    expect(validatePattern(steps, 16).valid).toBe(true);
    assertUiMatchesSteps(ui, steps, 16);

    const { outL } = renderStepsDc(steps, 16, 3);
    // Step 0 now closes at 72%
    expect(outL[4500]).toBe(0);
    // Step 1 completely silent
    expect(outL[STEP_FRAMES + 1000]).toBe(0);
    // Step 2 still plays
    expect(outL[2 * STEP_FRAMES + 1000]).toBeCloseTo(1.0, 4);
  });

  it('M16: Muting a Staccato step preserves gateOverride on mute and never recreates old ties on unmute', () => {
    let steps = createEmptySteps(false);
    steps = setStepTie(steps, 0, true, 16);
    steps = setStepStaccato(steps, 1, true, 16);
    steps = setStepEnabled(steps, 1, false, 16);
    expect(steps[0].tieToNext).toBe(false);
    expect(steps[1].gateOverride).toBe(STACCATO_GATE_OVERRIDE);

    steps = setStepEnabled(steps, 1, true, 16);
    expect(steps[0].tieToNext).toBe(false); // Never auto-recreated
    expect(steps[1].gateOverride).toBe(STACCATO_GATE_OVERRIDE);
    expect(isStepStaccato(steps[1])).toBe(true);
  });

  it('M17: Ratchet > 1 on tied step clears BOTH incoming and outgoing ties and emits multi-step edits', () => {
    let steps = createEmptySteps(false);
    steps = setStepTie(steps, 0, true, 16);
    steps = setStepTie(steps, 1, true, 16);

    const { ui, ctrl } = makeNativeUi(steps, 16);
    setRatchetViaPopover(ctrl, ui, 1, 2); // M3.0 Right-click popover -> Ratchet 2x
    expect(ui.events.count).toBe(2); // step 1 + step 0!

    steps = setStepRatchet(steps, 1, 2, 16);
    expect(steps[0].tieToNext).toBe(false);
    expect(steps[1].tieToNext).toBe(false);
    expect(steps[1].ratchet).toBe(2);
    expect(validatePattern(steps, 16).valid).toBe(true);
    assertUiMatchesSteps(ui, steps, 16);

    const { outL } = renderStepsDc(steps, 16, 2);
    // Two distinct pulses inside step 1 (each 3000 frames, gate 72% = 2160 frames)
    expect(outL[STEP_FRAMES + 500]).toBeCloseTo(1.0, 4);
    expect(outL[STEP_FRAMES + 2500]).toBe(0);
    expect(outL[STEP_FRAMES + 3500]).toBeCloseTo(1.0, 4);
    expect(outL[STEP_FRAMES + 5500]).toBe(0);
  });

  it('M18: Creating Tie onto/from a Ratchet step normalizes BOTH ratchets to 1 and produces clean Tie', () => {
    let steps = createEmptySteps(false);
    steps[0].enabled = true;
    steps[1].enabled = true;
    steps = setStepRatchet(steps, 0, 3, 16);
    steps = setStepRatchet(steps, 1, 4, 16);

    const { ui, ctrl } = makeNativeUi(steps, 16);
    clickStepTie(ctrl, ui, 0);

    steps = setStepTie(steps, 0, true, 16);
    expect(steps[0].tieToNext).toBe(true);
    expect(steps[0].ratchet).toBe(1);
    expect(steps[1].ratchet).toBe(1);
    assertUiMatchesSteps(ui, steps, 16);

    const { outL } = renderStepsDc(steps, 16, 2);
    expect(outL[5999]).toBeCloseTo(1.0, 4);
    expect(outL[6000]).toBeCloseTo(1.0, 4);
  });

  it('M19: Ratchet + Staccato coexist (short crisp sub-pulses at 25% of each sub-slice)', () => {
    let steps = createEmptySteps(false);
    steps[0].enabled = true;
    steps = setStepRatchet(steps, 0, 2, 16);
    steps = setStepStaccato(steps, 0, true, 16);

    const { outL } = renderStepsDc(steps, 16, 1);
    // Sub-slice = 3000 frames, 25% = 750 frames
    expect(outL[300]).toBeCloseTo(1.0, 4);
    expect(outL[800]).toBe(0);
    expect(outL[3300]).toBeCloseTo(1.0, 4);
    expect(outL[3800]).toBe(0);
  });

  it('M20: Disabling Staccato clears <=0.40 gateOverride but preserves custom long gate >0.40 and never recreates removed Tie', () => {
    let steps = createEmptySteps(false);
    steps = setStepTie(steps, 0, true, 16);
    steps = setStepStaccato(steps, 0, true, 16);
    steps = setStepStaccato(steps, 0, false, 16);
    expect(steps[0].tieToNext).toBe(false);
    expect(steps[0].gateOverride).toBeNull();

    // Custom long gate 0.85 is NOT cleared by setStepStaccato(false)
    steps = setStepGateOverride(steps, 1, 0.85, 16);
    steps = setStepStaccato(steps, 1, false, 16);
    expect(steps[1].gateOverride).toBeCloseTo(0.85, 5);
  });

  it('M21: Custom gateOverride <= 0.40 via setStepGateOverride also clears outgoing Tie', () => {
    let steps = createEmptySteps(false);
    steps = setStepTie(steps, 0, true, 16);
    steps = setStepGateOverride(steps, 0, 0.30, 16);
    expect(steps[0].tieToNext).toBe(false);
    expect(steps[0].gateOverride).toBeCloseTo(0.30, 5);
    expect(validatePattern(steps, 16).valid).toBe(true);
  });

  it('M22: Multi-step tied phrase (0->1->2->3) with Accent glide transitions smoothly without dropouts', () => {
    let steps = createEmptySteps(false);
    steps = setStepAccent(steps, 0, false, 16); // 0.85
    steps = setStepAccent(steps, 1, true, 16);  // 1.00
    steps = setStepAccent(steps, 2, false, 16); // 0.85
    steps = setStepAccent(steps, 3, true, 16);  // 1.00
    steps = setStepTie(steps, 0, true, 16);
    steps = setStepTie(steps, 1, true, 16);
    steps = setStepTie(steps, 2, true, 16);

    const { outL } = renderStepsDc(steps, 16, 4);
    for (let s = 100; s < 3 * STEP_FRAMES + 4000; s += 50) {
      expect(outL[s]).toBeGreaterThanOrEqual(0.84);
      expect(outL[s]).toBeLessThanOrEqual(1.001);
    }
    expect(outL[3 * STEP_FRAMES + 4400]).toBe(0);
  });

  it('M23: Defensive normalization repairs legacy/corrupt contradictory tieToNext=1 + gateOverride=0.25', () => {
    const raw = createEmptySteps(false);
    raw[0] = { enabled: true, tieToNext: true, level: 1.0, ratchet: 1, gateOverride: 0.25 };
    raw[1] = { enabled: true, tieToNext: false, level: 1.0, ratchet: 1, gateOverride: null };
    expect(validatePattern(raw, 16).valid).toBe(false);

    const fixed = normalizeSteps(raw, 16);
    expect(fixed[0].tieToNext).toBe(true);
    expect(fixed[0].gateOverride).toBeNull();
    expect(validatePattern(fixed, 16).valid).toBe(true);
  });

  it('M24: Independent Stereo L/R allows Tied L against Staccato R simultaneously', () => {
    let stepsL = createEmptySteps(false);
    stepsL = setStepTie(stepsL, 0, true, 16);

    let stepsR = createEmptySteps(false);
    stepsR = setStepStaccato(stepsR, 0, true, 16);
    stepsR[1].enabled = true;

    const { outL, outR } = renderStepsDc(stepsL, 16, 2, {
      stereoMode: 'independent',
      stepsR,
    });
    // At 3000 frames (mid step 0): L is still sustained (1.0), R is already silent (0.0)
    expect(outL[3000]).toBeCloseTo(1.0, 4);
    expect(outR[3000]).toBe(0);
    // At boundary (5999): L stays 1.0, R stays 0.0
    expect(outL[5999]).toBeCloseTo(1.0, 4);
    expect(outR[5999]).toBe(0);
  });

  it('M25: Complex randomized gesture sequence preserves 100% invariant validity & Web==Native parity', () => {
    const len = 16;
    let webSteps = createEmptySteps(false);
    const { ui, ctrl } = makeNativeUi(webSteps, len);

    let seed = 0x51a7c0de;
    const nextRand = () => {
      seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
      return seed;
    };

    for (let iter = 0; iter < 80; iter++) {
      const idx = nextRand() % len;
      const op = nextRand() % 5;

      if (op === 0) {
        // Toggle Tie
        const nextTie = !webSteps[idx].tieToNext;
        webSteps = setStepTie(webSteps, idx, nextTie, len);
        clickStepTie(ctrl, ui, idx);
      } else if (op === 1) {
        // Toggle Staccato
        const nextStac = !isStepStaccato(webSteps[idx]);
        webSteps = setStepStaccato(webSteps, idx, nextStac, len);
        clickStepStaccato(ctrl, ui, idx);
      } else if (op === 2) {
        // Click pad: toggles OFF <-> ON
        webSteps = setStepEnabled(webSteps, idx, !webSteps[idx].enabled, len);
        clickStepPad(ctrl, ui, idx, 0);
      } else if (op === 3) {
        // Shift+Click: toggles Accent (0.85 <-> 1.00)
        const nextAcc = !(webSteps[idx].enabled && webSteps[idx].level >= 0.94);
        webSteps = setStepAccent(webSteps, idx, nextAcc, len);
        clickStepPad(ctrl, ui, idx, 1);
      } else {
        // Step Editor Popover: set Ratchet 1..4
        const nextRat = (webSteps[idx].ratchet % 4) + 1;
        if (nextRat > 1 && !webSteps[idx].enabled) {
          webSteps = setStepEnabled(webSteps, idx, true, len);
        }
        webSteps = setStepRatchet(webSteps, idx, nextRat, len);
        setRatchetViaPopover(ctrl, ui, idx, nextRat);
      }

      expect(validatePattern(webSteps, len).valid).toBe(true);
      assertUiMatchesSteps(ui, webSteps, len);
    }
  });
});
