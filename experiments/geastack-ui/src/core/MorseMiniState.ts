/**
 * Multi-instance UI state for MORSE Mini Editor.
 * Strictly zero global singletons: every editor instance owns its own MorseMiniState.
 * Uses flat Int32Array/Float64Array fields for deterministic GeaStack C++20 codegen.
 */

import { STEP_COUNT } from '../layout/MorseLayout';

export const DIVISION_COUNT = 6;

export const HIT_NONE = 0;
export const HIT_KNOB_BASE = 10;   // 10..13 (Depth, Gate, Mix, Swing)
export const HIT_STEP_BASE = 100;  // 100..115
export const HIT_TIE_BASE = 200;   // 200..214
export const HIT_BANK_A = 300;
export const HIT_BANK_B = 301;
export const HIT_BYPASS = 302;
export const HIT_DIVISION = 303;
export const HIT_LEN_DEC = 304;
export const HIT_LEN_INC = 305;

export const PARAM_DEPTH = 0;
export const PARAM_GATE = 1;
export const PARAM_MIX = 2;
export const PARAM_SWING = 3;

export class MorseMiniState {
  public bpm: number = 124;
  public divisionIndex: number = 3; // 0:1/4, 1:1/8, 2:1/8T, 3:1/16, 4:1/16T, 5:1/32
  public depth: number = 0.85;
  public gate: number = 0.65;
  public mix: number = 1.0;
  public swing: number = 0.14;

  public selectedBank: number = 0; // 0 = Bank A, 1 = Bank B
  public bypass: number = 0;       // 0 = Active, 1 = Bypassed
  public playheadStep: number = 2; // 0..15 or -1 if stopped

  // Bank A and Bank B active step lengths (1..16)
  public activeLengthA: number = 12;
  public activeLengthB: number = 16;

  // Per-bank 16-step arrays (flat storage, zero dynamic reallocations):
  // stepMode: 0 = muted, 1 = active, 2 = accent
  // stepTie:  0 = articulated, 1 = continuous tie to next step
  // stepStaccato: 0 = normal, 1 = staccato short articulation
  public stepModeA: Int32Array = new Int32Array(STEP_COUNT);
  public stepTieA: Int32Array = new Int32Array(STEP_COUNT);
  public stepStaccatoA: Int32Array = new Int32Array(STEP_COUNT);

  public stepModeB: Int32Array = new Int32Array(STEP_COUNT);
  public stepTieB: Int32Array = new Int32Array(STEP_COUNT);
  public stepStaccatoB: Int32Array = new Int32Array(STEP_COUNT);

  // Interaction state
  public activeDragKnob: number = -1;
  public dragStartY: number = 0;
  public dragStartValue: number = 0;
  public hoverTarget: number = HIT_NONE;

  // Dirty & sync counters for host integration / dirty-rect tracking
  public dirty: number = 1;
  public revision: number = 1;
  public lastChangedParam: number = -1; // 0..3 knob, 10=bank, 11=bypass, 12=division, 20=grid
  public lastChangedValue: number = 0;

  constructor() {
    this.loadDefaultPatterns();
  }

  public loadDefaultPatterns(): void {
    // Bank A (12 steps active, steps 12..15 visibly out-of-length):
    // Showcases ALL required visual states simultaneously:
    //  - Steps 0-1: continuous tied phrase (accent -> active tied bridge!)
    //  - Step 2: muted
    //  - Step 3: staccato articulated cut
    //  - Step 4: active
    //  - Step 5: staccato articulated cut
    //  - Steps 6-7-8: long 3-step continuous tied bar!
    //  - Step 9: muted
    //  - Step 10: accent
    //  - Step 11: staccato
    //  - Steps 12..15: out-of-length (dimmed)
    const modeA = [2, 1, 0, 1, 1, 1, 2, 1, 1, 0, 2, 1, 1, 0, 1, 0];
    const tieA  = [1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0];
    const stacA = [0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0];

    // Bank B (full 16 steps): syncopated trance-gate phrase with ties and staccato hits
    const modeB = [2, 0, 1, 1, 2, 0, 1, 0, 2, 1, 0, 1, 1, 1, 0, 2];
    const tieB  = [0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0];
    const stacB = [1, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1];

    for (let i = 0; i < STEP_COUNT; i++) {
      this.stepModeA[i] = modeA[i];
      this.stepTieA[i] = tieA[i];
      this.stepStaccatoA[i] = stacA[i];
      this.stepModeB[i] = modeB[i];
      this.stepTieB[i] = tieB[i];
      this.stepStaccatoB[i] = stacB[i];
    }
    this.activeLengthA = 12;
    this.activeLengthB = 16;
    this.markDirty();
  }

  public markDirty(): void {
    this.dirty = 1;
    this.revision += 1;
  }

  public getActiveLength(): number {
    return this.selectedBank === 0 ? this.activeLengthA : this.activeLengthB;
  }

  public setActiveLength(len: number): void {
    const clamped = len < 1 ? 1 : len > STEP_COUNT ? STEP_COUNT : (len | 0);
    if (this.selectedBank === 0) {
      this.activeLengthA = clamped;
    } else {
      this.activeLengthB = clamped;
    }
    if (this.playheadStep >= clamped) {
      this.playheadStep = 0;
    }
    this.lastChangedParam = 20;
    this.lastChangedValue = clamped;
    this.markDirty();
  }

  public getStepMode(index: number): number {
    if (index < 0 || index >= STEP_COUNT) return 0;
    return this.selectedBank === 0 ? this.stepModeA[index] : this.stepModeB[index];
  }

  public setStepMode(index: number, mode: number): void {
    if (index < 0 || index >= STEP_COUNT) return;
    if (this.selectedBank === 0) {
      this.stepModeA[index] = mode;
      if (mode === 0) {
        this.stepTieA[index] = 0;
        this.stepStaccatoA[index] = 0;
      }
    } else {
      this.stepModeB[index] = mode;
      if (mode === 0) {
        this.stepTieB[index] = 0;
        this.stepStaccatoB[index] = 0;
      }
    }
    this.lastChangedParam = 20;
    this.lastChangedValue = index;
    this.markDirty();
  }

  public getStepTie(index: number): number {
    if (index < 0 || index >= STEP_COUNT) return 0;
    return this.selectedBank === 0 ? this.stepTieA[index] : this.stepTieB[index];
  }

  public setStepTie(index: number, tie: number): void {
    if (index < 0 || index >= STEP_COUNT - 1) return;
    if (this.selectedBank === 0) {
      this.stepTieA[index] = tie ? 1 : 0;
      if (tie) this.stepStaccatoA[index] = 0;
    } else {
      this.stepTieB[index] = tie ? 1 : 0;
      if (tie) this.stepStaccatoB[index] = 0;
    }
    this.lastChangedParam = 20;
    this.lastChangedValue = index;
    this.markDirty();
  }

  public getStepStaccato(index: number): number {
    if (index < 0 || index >= STEP_COUNT) return 0;
    return this.selectedBank === 0 ? this.stepStaccatoA[index] : this.stepStaccatoB[index];
  }

  public setStepStaccato(index: number, staccato: number): void {
    if (index < 0 || index >= STEP_COUNT) return;
    if (this.selectedBank === 0) {
      this.stepStaccatoA[index] = staccato ? 1 : 0;
      if (staccato) this.stepTieA[index] = 0;
    } else {
      this.stepStaccatoB[index] = staccato ? 1 : 0;
      if (staccato) this.stepTieB[index] = 0;
    }
    this.lastChangedParam = 20;
    this.lastChangedValue = index;
    this.markDirty();
  }

  public getKnobValue(knobIdx: number): number {
    if (knobIdx === PARAM_DEPTH) return this.depth;
    if (knobIdx === PARAM_GATE) return this.gate;
    if (knobIdx === PARAM_MIX) return this.mix;
    if (knobIdx === PARAM_SWING) return this.swing;
    return 0;
  }

  public setKnobValue(knobIdx: number, value: number): void {
    const v = value < 0 ? 0 : value > 1 ? 1 : value;
    if (knobIdx === PARAM_DEPTH) this.depth = v;
    else if (knobIdx === PARAM_GATE) this.gate = v;
    else if (knobIdx === PARAM_MIX) this.mix = v;
    else if (knobIdx === PARAM_SWING) this.swing = v;
    else return;
    this.lastChangedParam = knobIdx;
    this.lastChangedValue = v;
    this.markDirty();
  }
}
