/**
 * Deterministic stereo test signal generators for MORSE TS-vs-C++ parity testing.
 * All signals are strictly deterministic Float32 buffers reproducible across runs.
 */

export type SignalKind =
  | 'dc'
  | 'sine_stereo'
  | 'noise_prng'
  | 'chirp'
  | 'impulse_train'
  | 'asymmetric_stereo'
  | 'nan_inf_stress';

export function generateTestSignal(
  kind: SignalKind,
  numSamples: number,
  sampleRate: number
): { inL: Float32Array; inR: Float32Array } {
  const inL = new Float32Array(numSamples);
  const inR = new Float32Array(numSamples);

  if (kind === 'dc') {
    inL.fill(1.0);
    inR.fill(1.0);
    return { inL, inR };
  }

  if (kind === 'sine_stereo') {
    const twoPi = 2 * Math.PI;
    for (let i = 0; i < numSamples; i++) {
      const t = i / sampleRate;
      inL[i] = Math.fround(0.7 * Math.sin(twoPi * 440 * t));
      inR[i] = Math.fround(0.7 * Math.cos(twoPi * 330 * t));
    }
    return { inL, inR };
  }

  if (kind === 'asymmetric_stereo') {
    const twoPi = 2 * Math.PI;
    for (let i = 0; i < numSamples; i++) {
      const t = i / sampleRate;
      inL[i] = Math.fround(0.8 * Math.sin(twoPi * 220 * t) + 0.15);
      inR[i] = Math.fround(-0.6 * Math.sin(twoPi * 554.37 * t));
    }
    return { inL, inR };
  }

  if (kind === 'noise_prng') {
    // Deterministic Xorshift32 PRNG
    let seed = 0x13579bdf;
    const nextFloat = (): number => {
      seed ^= seed << 13;
      seed ^= seed >>> 17;
      seed ^= seed << 5;
      return ((seed >>> 0) / 0xffffffff) * 2 - 1;
    };
    for (let i = 0; i < numSamples; i++) {
      inL[i] = Math.fround(nextFloat() * 0.8);
      inR[i] = Math.fround(nextFloat() * 0.8);
    }
    return { inL, inR };
  }

  if (kind === 'chirp') {
    const twoPi = 2 * Math.PI;
    const dur = Math.max(1 / sampleRate, numSamples / sampleRate);
    const f0 = 110;
    const f1 = 2200;
    const k = (f1 - f0) / dur;
    for (let i = 0; i < numSamples; i++) {
      const t = i / sampleRate;
      inL[i] = Math.fround(0.75 * Math.sin(twoPi * (f0 * t + 0.5 * k * t * t)));
      inR[i] = Math.fround(0.75 * Math.cos(twoPi * (f0 * t + 0.5 * k * t * t)));
    }
    return { inL, inR };
  }

  if (kind === 'impulse_train') {
    for (let i = 0; i < numSamples; i++) {
      inL[i] = i % 64 === 0 ? 0.95 : 0.0;
      inR[i] = i % 96 === 0 ? -0.95 : 0.0;
    }
    return { inL, inR };
  }

  // nan_inf_stress
  for (let i = 0; i < numSamples; i++) {
    inL[i] = 0.5;
    inR[i] = -0.5;
  }
  if (numSamples > 200) {
    inL[17] = Number.NaN;
    inR[42] = Number.POSITIVE_INFINITY;
    inL[99] = Number.NEGATIVE_INFINITY;
    inR[177] = Number.NaN;
  }
  return { inL, inR };
}
