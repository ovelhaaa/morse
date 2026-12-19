import { clamp } from './DspTypes';

/**
 * Click-free one-pole exponential parameter smoother.
 * Allocation-free and suitable for direct translation to C++/WASM.
 */
export class GainSmoother {
  private current: number;
  private target: number;
  private coeff: number;
  private timeConstantSec: number;
  private sampleRate: number;

  constructor(initialValue = 0, timeConstantMs = 5, sampleRate = 48000) {
    const safeInit = Number.isFinite(initialValue) ? initialValue : 0;
    this.current = safeInit;
    this.target = safeInit;
    this.timeConstantSec = Math.max(0.0001, timeConstantMs * 0.001);
    this.sampleRate = Math.max(8000, sampleRate);
    this.coeff = this.computeCoeff();
  }

  private computeCoeff(): number {
    return 1.0 - Math.exp(-1.0 / (this.timeConstantSec * this.sampleRate));
  }

  public setSampleRate(sampleRate: number): void {
    if (!Number.isFinite(sampleRate) || sampleRate <= 0) return;
    this.sampleRate = sampleRate;
    this.coeff = this.computeCoeff();
  }

  public setTimeConstantMs(ms: number): void {
    this.timeConstantSec = Math.max(0.0001, clamp(ms, 0.1, 1000) * 0.001);
    this.coeff = this.computeCoeff();
  }

  public setTarget(value: number): void {
    if (!Number.isFinite(value)) return;
    this.target = value;
  }

  public snapTo(value: number): void {
    if (!Number.isFinite(value)) return;
    this.current = value;
    this.target = value;
  }

  public getCurrent(): number {
    return this.current;
  }

  public getTarget(): number {
    return this.target;
  }

  public next(): number {
    const diff = this.target - this.current;
    if (Math.abs(diff) < 1e-7) {
      this.current = this.target;
    } else {
      this.current += diff * this.coeff;
    }
    return this.current;
  }
}
