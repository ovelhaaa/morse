import { clamp } from './DspTypes';

/**
 * Click-free one-pole exponential parameter smoother.
 * Allocation-free and suitable for direct translation to C++/WASM.
 */
export class GainSmoother {
  /** @internal Direct numeric fields for zero-dispatch free-function DSP helpers */
  public _current: number;
  public _target: number;
  public _coeff: number;
  private timeConstantSec: number;
  private sampleRate: number;

  constructor(initialValue = 0, timeConstantMs = 5, sampleRate = 48000) {
    const safeInit = Number.isFinite(initialValue) ? initialValue : 0;
    this._current = safeInit;
    this._target = safeInit;
    this.timeConstantSec = Math.max(0.0001, timeConstantMs * 0.001);
    this.sampleRate = Math.max(8000, sampleRate);
    this._coeff = 1.0 - Math.exp(-1.0 / (this.timeConstantSec * this.sampleRate));
  }

  private computeCoeff(): number {
    return 1.0 - Math.exp(-1.0 / (this.timeConstantSec * this.sampleRate));
  }

  public setSampleRate(sampleRate: number): void {
    if (!Number.isFinite(sampleRate) || sampleRate <= 0) return;
    this.sampleRate = sampleRate;
    this._coeff = this.computeCoeff();
  }

  public setTimeConstantMs(ms: number): void {
    this.timeConstantSec = Math.max(0.0001, clamp(ms, 0.1, 1000) * 0.001);
    this._coeff = this.computeCoeff();
  }

  public setTarget(value: number): void {
    if (!Number.isFinite(value)) return;
    this._target = value;
  }

  public snapTo(value: number): void {
    if (!Number.isFinite(value)) return;
    this._current = value;
    this._target = value;
  }

  public getCurrent(): number {
    return this._current;
  }

  public getTarget(): number {
    return this._target;
  }

  public next(): number {
    return stepGainSmoother(this);
  }
}

/**
 * Free-function per-sample smoother advance (compiles to a direct C++ call in GeaStack
 * with zero nativeClassMethodValue lookup or FunctionObjectIdentity allocation).
 */
export function stepGainSmoother(s: GainSmoother): number {
  const diff = s._target - s._current;
  if (diff > -1e-7 && diff < 1e-7) {
    s._current = s._target;
  } else {
    s._current += diff * s._coeff;
  }
  return s._current;
}

export function snapGainSmoother(s: GainSmoother): void {
  s._current = s._target;
}

export function setGainSmootherTarget(s: GainSmoother, value: number): void {
  if (!Number.isFinite(value)) return;
  s._target = value;
}
