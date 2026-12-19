import {
  ClockSourceMode,
  DIVISION_MULTIPLIERS,
  DivisionId,
  MAX_STEPS,
  clamp,
} from './DspTypes';

/**
 * Sample-accurate musical clock with swing support and zero accumulated drift.
 * Uses double-precision sample-cursor tracking within the active step so that:
 * - Constant BPM increments by exact +1.0 samples per tick (zero floating drift).
 * - Fractional step lengths carry exact sub-sample remainders across step boundaries.
 * - Live BPM / division / swing edits rescale the cursor proportionally to preserve musical position.
 * - Architecture is prepared for an external clock source hook.
 */
export class Clock {
  private sampleRate: number;
  private bpm: number;
  private division: DivisionId;
  private divisionMultiplier: number;
  private length: number;
  private swing: number; // 0.50 .. 0.75
  private clockSource: ClockSourceMode = 'internal';

  private currentStep = 0;
  private stepSampleCursor = 0.0; // 0.0 .. < currentStepDurationSamples
  private cycleCount = 0;
  private totalSamplesElapsed = 0;

  constructor(
    sampleRate = 48000,
    bpm = 120,
    division: DivisionId = '1/16',
    length = 16,
    swing = 0.5
  ) {
    this.sampleRate = clamp(sampleRate, 8000, 384000);
    this.bpm = clamp(bpm, 30, 300);
    this.division = division;
    this.divisionMultiplier = DIVISION_MULTIPLIERS[division] ?? 0.25;
    this.length = Math.round(clamp(length, 1, MAX_STEPS));
    this.swing = clamp(swing, 0.5, 0.75);
  }

  public setSampleRate(sampleRate: number): void {
    const newSr = clamp(sampleRate, 8000, 384000);
    if (newSr === this.sampleRate) return;
    const oldDur = this.getStepDurationSamples(this.currentStep);
    const phase = oldDur > 0 ? this.stepSampleCursor / oldDur : 0;
    this.sampleRate = newSr;
    const newDur = this.getStepDurationSamples(this.currentStep);
    this.stepSampleCursor = clamp(phase, 0, 0.999999999) * newDur;
  }

  public setBpm(bpm: number): void {
    const newBpm = clamp(bpm, 30, 300);
    if (newBpm === this.bpm) return;
    const oldDur = this.getStepDurationSamples(this.currentStep);
    const phase = oldDur > 0 ? this.stepSampleCursor / oldDur : 0;
    this.bpm = newBpm;
    const newDur = this.getStepDurationSamples(this.currentStep);
    this.stepSampleCursor = clamp(phase, 0, 0.999999999) * newDur;
  }

  public setDivision(division: DivisionId): void {
    const mult = DIVISION_MULTIPLIERS[division];
    if (mult === undefined || division === this.division) return;
    const oldDur = this.getStepDurationSamples(this.currentStep);
    const phase = oldDur > 0 ? this.stepSampleCursor / oldDur : 0;
    this.division = division;
    this.divisionMultiplier = mult;
    const newDur = this.getStepDurationSamples(this.currentStep);
    this.stepSampleCursor = clamp(phase, 0, 0.999999999) * newDur;
  }

  public setLength(length: number): void {
    const newLen = Math.round(clamp(length, 1, MAX_STEPS));
    if (newLen === this.length) return;
    const oldDur = this.getStepDurationSamples(this.currentStep);
    const phase = oldDur > 0 ? this.stepSampleCursor / oldDur : 0;
    this.length = newLen;
    if (this.currentStep >= this.length) {
      this.currentStep = this.currentStep % this.length;
    }
    const newDur = this.getStepDurationSamples(this.currentStep);
    this.stepSampleCursor = clamp(phase, 0, 0.999999999) * newDur;
  }

  public setSwing(swing: number): void {
    const newSwing = clamp(swing, 0.5, 0.75);
    if (newSwing === this.swing) return;
    const oldDur = this.getStepDurationSamples(this.currentStep);
    const phase = oldDur > 0 ? this.stepSampleCursor / oldDur : 0;
    this.swing = newSwing;
    const newDur = this.getStepDurationSamples(this.currentStep);
    this.stepSampleCursor = clamp(phase, 0, 0.999999999) * newDur;
  }

  public setClockSource(mode: ClockSourceMode): void {
    this.clockSource = mode;
  }

  public getClockSource(): ClockSourceMode {
    return this.clockSource;
  }

  public getSampleRate(): number {
    return this.sampleRate;
  }

  public getBpm(): number {
    return this.bpm;
  }

  public getDivision(): DivisionId {
    return this.division;
  }

  public getLength(): number {
    return this.length;
  }

  public getSwing(): number {
    return this.swing;
  }

  public getNominalStepSeconds(): number {
    const quarterNoteSeconds = 60.0 / this.bpm;
    return quarterNoteSeconds * this.divisionMultiplier;
  }

  public getNominalStepSamples(): number {
    return this.getNominalStepSeconds() * this.sampleRate;
  }

  /**
   * Swing adjusts paired steps (2k, 2k+1) while preserving total pair duration:
   *   firstStepDuration  = 2 * nominal * swing
   *   secondStepDuration = 2 * nominal * (1 - swing)
   * For odd-length patterns, the final unpaired step keeps its nominal duration.
   */
  public getStepDurationSeconds(stepIndex: number): number {
    const nominal = this.getNominalStepSeconds();
    if (this.length % 2 === 1 && stepIndex === this.length - 1) {
      return nominal;
    }
    if ((stepIndex & 1) === 0) {
      return 2.0 * nominal * this.swing;
    }
    return 2.0 * nominal * (1.0 - this.swing);
  }

  public getStepDurationSamples(stepIndex: number): number {
    return this.getStepDurationSeconds(stepIndex) * this.sampleRate;
  }

  public getCycleDurationSeconds(): number {
    return this.getNominalStepSeconds() * this.length;
  }

  public getCycleDurationSamples(): number {
    return this.getNominalStepSamples() * this.length;
  }

  public getStepStartTimeSeconds(stepIndex: number): number {
    const clampedIdx = Math.round(clamp(stepIndex, 0, this.length));
    const nominal = this.getNominalStepSeconds();
    const fullPairs = Math.floor(clampedIdx / 2);
    let t = fullPairs * 2.0 * nominal;
    if (clampedIdx % 2 === 1) {
      // Preceded by the first step of this pair
      if (this.length % 2 === 1 && clampedIdx - 1 === this.length - 1) {
        t += nominal;
      } else {
        t += 2.0 * nominal * this.swing;
      }
    }
    return t;
  }

  public getCurrentStep(): number {
    return this.currentStep;
  }

  public getStepSampleCursor(): number {
    return this.stepSampleCursor;
  }

  public getStepLocalTimeSeconds(): number {
    return this.stepSampleCursor / this.sampleRate;
  }

  public getStepPhase(): number {
    const dur = this.getStepDurationSamples(this.currentStep);
    return dur > 0 ? clamp(this.stepSampleCursor / dur, 0, 1) : 0;
  }

  public getCycleProgress(): number {
    const cycleSec = this.getCycleDurationSeconds();
    if (cycleSec <= 0) return 0;
    const elapsedSec =
      this.getStepStartTimeSeconds(this.currentStep) + this.getStepLocalTimeSeconds();
    return clamp(elapsedSec / cycleSec, 0, 1);
  }

  public getCycleCount(): number {
    return this.cycleCount;
  }

  public getTotalSamplesElapsed(): number {
    return this.totalSamplesElapsed;
  }

  public reset(): void {
    this.currentStep = 0;
    this.stepSampleCursor = 0.0;
    this.cycleCount = 0;
    this.totalSamplesElapsed = 0;
  }

  public restartPattern(): void {
    this.currentStep = 0;
    this.stepSampleCursor = 0.0;
  }

  /**
   * External clock hook for future DAW/MIDI/host PPQ synchronization.
   * Maps a continuous quarter-note position onto the current pattern cycle.
   */
  public setExternalQuarterNotePosition(quarterNotes: number): void {
    if (!Number.isFinite(quarterNotes) || quarterNotes < 0) return;
    const cycleQuarterNotes = this.divisionMultiplier * this.length;
    if (cycleQuarterNotes <= 0) return;
    this.cycleCount = Math.floor(quarterNotes / cycleQuarterNotes);
    const posInCycleSec = ((quarterNotes % cycleQuarterNotes) * 60.0) / this.bpm;
    let acc = 0;
    for (let i = 0; i < this.length; i++) {
      const dur = this.getStepDurationSeconds(i);
      if (posInCycleSec < acc + dur || i === this.length - 1) {
        this.currentStep = i;
        this.stepSampleCursor = clamp(posInCycleSec - acc, 0, dur) * this.sampleRate;
        return;
      }
      acc += dur;
    }
  }

  /**
   * Advances the clock by exactly 1 audio sample.
   * Returns true if a new pattern cycle wrapped around on this sample.
   */
  public advanceSample(): boolean {
    this.totalSamplesElapsed += 1;
    this.stepSampleCursor += 1.0;

    let wrappedCycle = false;
    let stepDur = this.getStepDurationSamples(this.currentStep);

    // Guard against tiny step durations with a bounded while loop
    let guard = 0;
    while (this.stepSampleCursor >= stepDur && stepDur > 0 && guard < MAX_STEPS + 2) {
      this.stepSampleCursor -= stepDur;
      this.currentStep += 1;
      if (this.currentStep >= this.length) {
        this.currentStep = 0;
        this.cycleCount += 1;
        wrappedCycle = true;
      }
      stepDur = this.getStepDurationSamples(this.currentStep);
      guard += 1;
    }

    return wrappedCycle;
  }
}

/**
 * Pure helper for calculating step duration seconds outside the Clock class
 * (used by both DSP and UI EnvelopeDisplay).
 */
export function computeStepDurationSeconds(
  stepIndex: number,
  length: number,
  bpm: number,
  division: DivisionId,
  swing: number
): number {
  const safeBpm = clamp(bpm, 30, 300);
  const mult = DIVISION_MULTIPLIERS[division] ?? 0.25;
  const nominal = (60.0 / safeBpm) * mult;
  const safeLen = Math.round(clamp(length, 1, MAX_STEPS));
  const safeSwing = clamp(swing, 0.5, 0.75);

  if (safeLen % 2 === 1 && stepIndex === safeLen - 1) {
    return nominal;
  }
  return (stepIndex & 1) === 0
    ? 2.0 * nominal * safeSwing
    : 2.0 * nominal * (1.0 - safeSwing);
}
