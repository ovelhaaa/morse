import {
  ClockSourceMode,
  DIVISION_MULTIPLIERS,
  DivisionId,
  MAX_STEPS,
  clamp,
  divisionMultiplierFromIndex,
  divisionToIndex,
  indexToDivision,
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
  /** @internal Direct numeric fields for zero-dispatch free-function DSP helpers */
  public _sampleRate: number;
  public _bpm: number;
  public _divisionIndex: number;
  public _divisionMultiplier: number;
  public _length: number;
  public _swing: number; // 0.50 .. 0.75
  private clockSource: ClockSourceMode = 'internal';

  // E05: Prepared / precomputed timing constants (recomputed only on param change)
  public _nominalStepSec = 0.125;
  public _evenStepSec = 0.125;
  public _oddStepSec = 0.125;
  public _nominalStepSamples = 6000.0;
  public _evenStepSamples = 6000.0;
  public _oddStepSamples = 6000.0;
  public _cycleDurationSec = 2.0;
  public _cycleDurationSamples = 96000.0;
  public _isOddLength = false;
  public _lastStepIndex = 15;
  public _currentStepDurSec = 0.125;
  public _currentStepDurSamples = 6000.0;
  public _timingRevision = 1;

  public _currentStep = 0;
  public _stepSampleCursor = 0.0; // 0.0 .. < currentStepDurationSamples
  public _cycleCount = 0;
  public _totalSamplesElapsed = 0;

  constructor(
    sampleRate = 48000,
    bpm = 120,
    division: DivisionId = '1/16',
    length = 16,
    swing = 0.5
  ) {
    this._sampleRate = clamp(sampleRate, 8000, 384000);
    this._bpm = clamp(bpm, 30, 300);
    this._divisionIndex = divisionToIndex(division);
    this._divisionMultiplier = divisionMultiplierFromIndex(this._divisionIndex);
    this._length = Math.round(clamp(length, 1, MAX_STEPS));
    this._swing = clamp(swing, 0.5, 0.75);
    clockRecomputeDerived(this);
  }

  public setSampleRate(sampleRate: number): void {
    clockSetSampleRate(this, sampleRate);
  }

  public setBpm(bpm: number): void {
    clockSetBpm(this, bpm);
  }

  public setDivisionIndex(divisionIndex: number): void {
    clockSetDivisionIndex(this, divisionIndex);
  }

  public setDivision(division: DivisionId): void {
    clockSetDivisionIndex(this, divisionToIndex(division));
  }

  public setLength(length: number): void {
    clockSetLength(this, length);
  }

  public setSwing(swing: number): void {
    clockSetSwing(this, swing);
  }

  public setClockSource(mode: ClockSourceMode): void {
    this.clockSource = mode;
  }

  public getClockSource(): ClockSourceMode {
    return this.clockSource;
  }

  public getSampleRate(): number {
    return this._sampleRate;
  }

  public getBpm(): number {
    return this._bpm;
  }

  public getDivisionIndex(): number {
    return this._divisionIndex;
  }

  public getDivision(): DivisionId {
    return indexToDivision(this._divisionIndex);
  }

  public getLength(): number {
    return this._length;
  }

  public getSwing(): number {
    return this._swing;
  }

  public getNominalStepSeconds(): number {
    return this._nominalStepSec;
  }

  public getNominalStepSamples(): number {
    return this._nominalStepSamples;
  }

  public getStepDurationSeconds(stepIndex: number): number {
    return clockStepDurationSeconds(this, stepIndex);
  }

  public getStepDurationSamples(stepIndex: number): number {
    return clockStepDurationSamples(this, stepIndex);
  }

  public getCycleDurationSeconds(): number {
    return this._cycleDurationSec;
  }

  public getCycleDurationSamples(): number {
    return this._cycleDurationSamples;
  }

  public getStepStartTimeSeconds(stepIndex: number): number {
    return clockStepStartTimeSeconds(this, stepIndex);
  }

  public getCurrentStep(): number {
    return this._currentStep;
  }

  public getStepSampleCursor(): number {
    return this._stepSampleCursor;
  }

  public getStepLocalTimeSeconds(): number {
    return this._stepSampleCursor / this._sampleRate;
  }

  public getStepPhase(): number {
    return clockGetStepPhase(this);
  }

  public getCycleProgress(): number {
    return clockGetCycleProgress(this);
  }

  public getCycleCount(): number {
    return this._cycleCount;
  }

  public getTotalSamplesElapsed(): number {
    return this._totalSamplesElapsed;
  }

  public reset(): void {
    clockReset(this);
  }

  public restartPattern(): void {
    clockRestartPattern(this);
  }

  /**
   * External clock hook for future DAW/MIDI/host PPQ synchronization.
   * Maps a continuous quarter-note position onto the current pattern cycle.
   */
  public setExternalQuarterNotePosition(quarterNotes: number): void {
    if (!Number.isFinite(quarterNotes) || quarterNotes < 0) return;
    const cycleQuarterNotes = this._divisionMultiplier * this._length;
    if (cycleQuarterNotes <= 0) return;
    this._cycleCount = Math.floor(quarterNotes / cycleQuarterNotes);
    const posInCycleSec = ((quarterNotes % cycleQuarterNotes) * 60.0) / this._bpm;
    let acc = 0;
    for (let i = 0; i < this._length; i++) {
      const dur = clockStepDurationSeconds(this, i);
      if (posInCycleSec < acc + dur || i === this._length - 1) {
        this._currentStep = i;
        this._stepSampleCursor = clamp(posInCycleSec - acc, 0, dur) * this._sampleRate;
        clockSyncCurrentStepDuration(this);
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
    return clockAdvanceSample(this);
  }
}

export function clockSyncCurrentStepDuration(clock: Clock): void {
  const stepIndex = clock._currentStep;
  if (clock._isOddLength && stepIndex === clock._lastStepIndex) {
    clock._currentStepDurSec = clock._nominalStepSec;
    clock._currentStepDurSamples = clock._nominalStepSamples;
  } else if ((stepIndex & 1) === 0) {
    clock._currentStepDurSec = clock._evenStepSec;
    clock._currentStepDurSamples = clock._evenStepSamples;
  } else {
    clock._currentStepDurSec = clock._oddStepSec;
    clock._currentStepDurSamples = clock._oddStepSamples;
  }
}

export function clockRecomputeDerived(clock: Clock): void {
  const nominal = (60.0 / clock._bpm) * clock._divisionMultiplier;
  const evenSec = 2.0 * nominal * clock._swing;
  const oddSec = 2.0 * nominal * (1.0 - clock._swing);

  clock._nominalStepSec = nominal;
  clock._evenStepSec = evenSec;
  clock._oddStepSec = oddSec;
  clock._nominalStepSamples = nominal * clock._sampleRate;
  clock._evenStepSamples = evenSec * clock._sampleRate;
  clock._oddStepSamples = oddSec * clock._sampleRate;
  clock._cycleDurationSec = nominal * clock._length;
  clock._cycleDurationSamples = clock._nominalStepSamples * clock._length;
  clock._isOddLength = (clock._length & 1) === 1;
  clock._lastStepIndex = clock._length - 1;
  clock._timingRevision += 1;
  clockSyncCurrentStepDuration(clock);
}

export function clockStepDurationSeconds(clock: Clock, stepIndex: number): number {
  if (clock._isOddLength && stepIndex === clock._lastStepIndex) {
    return clock._nominalStepSec;
  }
  if ((stepIndex & 1) === 0) {
    return clock._evenStepSec;
  }
  return clock._oddStepSec;
}

export function clockStepDurationSamples(clock: Clock, stepIndex: number): number {
  if (clock._isOddLength && stepIndex === clock._lastStepIndex) {
    return clock._nominalStepSamples;
  }
  if ((stepIndex & 1) === 0) {
    return clock._evenStepSamples;
  }
  return clock._oddStepSamples;
}

export function clockStepStartTimeSeconds(clock: Clock, stepIndex: number): number {
  const clampedIdx = Math.round(clamp(stepIndex, 0, clock._length));
  const nominal = clock._nominalStepSec;
  const fullPairs = Math.floor(clampedIdx / 2);
  let t = fullPairs * 2.0 * nominal;
  if (clampedIdx % 2 === 1) {
    if (clock._isOddLength && clampedIdx - 1 === clock._lastStepIndex) {
      t += nominal;
    } else {
      t += clock._evenStepSec;
    }
  }
  return t;
}

export function clockGetStepPhase(clock: Clock): number {
  const dur = clock._currentStepDurSamples;
  return dur > 0 ? clamp(clock._stepSampleCursor / dur, 0, 1) : 0;
}

export function clockGetCycleProgress(clock: Clock): number {
  const cycleSec = clock._cycleDurationSec;
  if (cycleSec <= 0) return 0;
  const elapsedSec =
    clockStepStartTimeSeconds(clock, clock._currentStep) +
    clock._stepSampleCursor / clock._sampleRate;
  return clamp(elapsedSec / cycleSec, 0, 1);
}

export function clockReset(clock: Clock): void {
  clock._currentStep = 0;
  clock._stepSampleCursor = 0.0;
  clock._cycleCount = 0;
  clock._totalSamplesElapsed = 0;
  clockSyncCurrentStepDuration(clock);
}

export function clockRestartPattern(clock: Clock): void {
  clock._currentStep = 0;
  clock._stepSampleCursor = 0.0;
  clockSyncCurrentStepDuration(clock);
}

export function clockSetMusicalPosition(
  clock: Clock,
  stepIndex: number,
  stepSampleCursor: number,
  cycleCount: number
): void {
  const len = clock._length;
  let safeStep = stepIndex | 0;
  if (safeStep < 0) safeStep = 0;
  if (safeStep >= len) safeStep = safeStep % len;
  clock._currentStep = safeStep;
  clockSyncCurrentStepDuration(clock);
  const maxCursor = clock._currentStepDurSamples > 0 ? clock._currentStepDurSamples : 0;
  let safeCursor = Number.isFinite(stepSampleCursor) ? stepSampleCursor : 0.0;
  if (safeCursor < 0.0) safeCursor = 0.0;
  if (maxCursor > 0.0 && safeCursor >= maxCursor) {
    safeCursor = maxCursor - 1e-9;
    if (safeCursor < 0.0) safeCursor = 0.0;
  }
  clock._stepSampleCursor = safeCursor;
  clock._cycleCount = cycleCount >= 0 && Number.isFinite(cycleCount) ? Math.floor(cycleCount) : 0;
}

export function clockSetSampleRate(clock: Clock, sampleRate: number): void {
  const newSr = clamp(sampleRate, 8000, 384000);
  if (newSr === clock._sampleRate) return;
  const oldDur = clock._currentStepDurSamples;
  const phase = oldDur > 0 ? clock._stepSampleCursor / oldDur : 0;
  clock._sampleRate = newSr;
  clockRecomputeDerived(clock);
  clock._stepSampleCursor = clamp(phase, 0, 0.999999999) * clock._currentStepDurSamples;
}

export function clockSetBpm(clock: Clock, bpm: number): void {
  const newBpm = clamp(bpm, 30, 300);
  if (newBpm === clock._bpm) return;
  const oldDur = clock._currentStepDurSamples;
  const phase = oldDur > 0 ? clock._stepSampleCursor / oldDur : 0;
  clock._bpm = newBpm;
  clockRecomputeDerived(clock);
  clock._stepSampleCursor = clamp(phase, 0, 0.999999999) * clock._currentStepDurSamples;
}

export function clockSetDivisionIndex(clock: Clock, divisionIndex: number): void {
  const idx = divisionIndex | 0;
  if (idx < 0 || idx > 13 || idx === clock._divisionIndex) return;
  const oldDur = clock._currentStepDurSamples;
  const phase = oldDur > 0 ? clock._stepSampleCursor / oldDur : 0;
  clock._divisionIndex = idx;
  clock._divisionMultiplier = divisionMultiplierFromIndex(idx);
  clockRecomputeDerived(clock);
  clock._stepSampleCursor = clamp(phase, 0, 0.999999999) * clock._currentStepDurSamples;
}

export function clockSetLength(clock: Clock, length: number): void {
  const newLen = Math.round(clamp(length, 1, MAX_STEPS));
  if (newLen === clock._length) return;
  const oldDur = clock._currentStepDurSamples;
  const phase = oldDur > 0 ? clock._stepSampleCursor / oldDur : 0;
  clock._length = newLen;
  if (clock._currentStep >= clock._length) {
    clock._currentStep = clock._currentStep % clock._length;
  }
  clockRecomputeDerived(clock);
  clock._stepSampleCursor = clamp(phase, 0, 0.999999999) * clock._currentStepDurSamples;
}

export function clockSetSwing(clock: Clock, swing: number): void {
  const newSwing = clamp(swing, 0.5, 0.75);
  if (newSwing === clock._swing) return;
  const oldDur = clock._currentStepDurSamples;
  const phase = oldDur > 0 ? clock._stepSampleCursor / oldDur : 0;
  clock._swing = newSwing;
  clockRecomputeDerived(clock);
  clock._stepSampleCursor = clamp(phase, 0, 0.999999999) * clock._currentStepDurSamples;
}

export function clockHandleStepWrap(clock: Clock): boolean {
  let stepDur = clock._currentStepDurSamples;
  let wrappedCycle = false;
  let guard = 0;
  while (clock._stepSampleCursor >= stepDur && stepDur > 0 && guard < MAX_STEPS + 2) {
    clock._stepSampleCursor -= stepDur;
    clock._currentStep += 1;
    if (clock._currentStep >= clock._length) {
      clock._currentStep = 0;
      clock._cycleCount += 1;
      wrappedCycle = true;
    }
    clockSyncCurrentStepDuration(clock);
    stepDur = clock._currentStepDurSamples;
    guard += 1;
  }
  return wrappedCycle;
}

export function clockAdvanceSample(clock: Clock): boolean {
  clock._totalSamplesElapsed += 1;
  clock._stepSampleCursor += 1.0;

  const stepDur = clock._currentStepDurSamples;
  if (clock._stepSampleCursor < stepDur || stepDur <= 0) {
    return false;
  }
  return clockHandleStepWrap(clock);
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
