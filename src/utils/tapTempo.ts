import { clamp } from '../dsp/DspTypes';

/**
 * Robust Tap Tempo estimator that filters out stale taps and statistical outliers
 * using median-deviation rejection, returning 0.1 BPM precision in [30, 300].
 */
export class TapTempoCalculator {
  private timestamps: number[] = [];
  private readonly maxTaps = 8;
  private readonly resetGapMs = 2200; // < 27 BPM resets history

  public tap(nowMs: number = performance.now()): number | null {
    if (
      this.timestamps.length > 0 &&
      nowMs - this.timestamps[this.timestamps.length - 1] > this.resetGapMs
    ) {
      this.timestamps = [];
    }

    this.timestamps.push(nowMs);
    if (this.timestamps.length > this.maxTaps) {
      this.timestamps.shift();
    }

    if (this.timestamps.length < 2) {
      return null;
    }

    const intervals: number[] = [];
    for (let i = 1; i < this.timestamps.length; i++) {
      const dt = this.timestamps[i] - this.timestamps[i - 1];
      if (dt >= 180 && dt <= 2100) {
        intervals.push(dt);
      }
    }

    if (intervals.length === 0) return null;

    // Median-based robust outlier filtering
    const sorted = [...intervals].sort((a, b) => a - b);
    const median = sorted[Math.floor(sorted.length / 2)];
    const valid = intervals.filter(
      (dt) => Math.abs(dt - median) <= median * 0.35
    );

    const used = valid.length > 0 ? valid : intervals;
    const avgMs = used.reduce((sum, v) => sum + v, 0) / used.length;
    if (avgMs <= 0) return null;

    const bpm = clamp(60000 / avgMs, 30, 300);
    return Math.round(bpm * 10) / 10;
  }

  public reset(): void {
    this.timestamps = [];
  }
}
