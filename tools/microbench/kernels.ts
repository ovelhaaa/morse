/**
 * E10 — 20 Isolated GeaDSP Microbenchmark Kernels (K01..K20).
 *
 * Compiled with `geatsc compile --translation-units single` (NO --dynamic-fallback)
 * and compared directly against an identical minimal C++20 reference compiled with
 * the exact same flags (-std=c++20 -O3 -DNDEBUG -fno-fast-math).
 */

export const KERNEL_N = 1024;

class SmootherObj {
  public cur = 0.0;
  public tgt = 1.0;
  public coeff = 0.004158;

  public step(x: number): number {
    const d = this.tgt - this.cur;
    this.cur += d * this.coeff;
    return x * this.cur;
  }
}

function stepFree(s: SmootherObj, x: number): number {
  const d = s.tgt - s.cur;
  s.cur += d * s.coeff;
  return x * s.cur;
}

class BenchState {
  public inL = new Float32Array(KERNEL_N);
  public inR = new Float32Array(KERNEL_N);
  public outL = new Float32Array(KERNEL_N);
  public outR = new Float32Array(KERNEL_N);
  public f64 = new Float64Array(KERNEL_N);
  public mask = new Uint8Array(32);
  public delayBuf = new Float32Array(KERNEL_N);
  public smoother = new SmootherObj();
  public z1 = 0.0;
  public z2 = 0.0;
  public delayPos = 0;
  public cursor = 0.0;
  public stepIdx = 0;

  constructor() {
    for (let i = 0; i < KERNEL_N; i++) {
      const t = i / 48000.0;
      const vL = Math.sin(2.0 * Math.PI * 440.0 * t) * 0.6;
      const vR = Math.cos(2.0 * Math.PI * 330.0 * t) * 0.6;
      this.inL[i] = vL;
      this.inR[i] = vR;
      this.f64[i] = (i + 0.5) / KERNEL_N;
      this.delayBuf[i] = vL * 0.5;
    }
    for (let i = 0; i < 32; i++) {
      this.mask[i] = i % 3 === 0 ? 0 : 1;
    }
  }
}

const gState = new BenchState();

const STRING_TABLE: Record<string, number> = {
  A: 0.25,
  B: 0.5,
  AB: 0.75,
  AABB: 1.0,
};

// K01: Float32Array linear gain scaling
export function k01_f32_gain(seed: number): number {
  const inp = gState.inL;
  const out = gState.outL;
  const gain = 0.75 + (seed & 7) * 0.01;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    const y = inp[i] * gain;
    out[i] = y;
    acc += y;
  }
  return acc;
}

// K02: Float64Array energy / dot accumulation
export function k02_f64_energy(seed: number): number {
  const arr = gState.f64;
  const bias = (seed & 3) * 1e-4;
  let sum = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    const x = arr[i] + bias;
    sum += x * x;
  }
  return sum;
}

// K03: Uint8Array step-gate mask lookup
export function k03_u8_mask(seed: number): number {
  const inp = gState.inL;
  const mask = gState.mask;
  const off = seed & 31;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    const m = mask[(i + off) & 31];
    acc += m !== 0 ? inp[i] : 0.0;
  }
  return acc;
}

// K04: Class method call per sample (exposes nativeClassMethodValue overhead)
export function k04_class_method(seed: number): number {
  const s = gState.smoother;
  s.cur = 0.1;
  s.tgt = 0.9 + (seed & 3) * 0.02;
  const inp = gState.inL;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    acc += s.step(inp[i]);
  }
  return acc;
}

// K05: Free-function call per sample (direct contrast to K04)
export function k05_free_func(seed: number): number {
  const s = gState.smoother;
  s.cur = 0.1;
  s.tgt = 0.9 + (seed & 3) * 0.02;
  const inp = gState.inL;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    acc += stepFree(s, inp[i]);
  }
  return acc;
}

// K06: Hoisted block-local scalar smoother loop
export function k06_hoisted_smoother(seed: number): number {
  const s = gState.smoother;
  let cur = 0.1;
  const tgt = 0.9 + (seed & 3) * 0.02;
  const coeff = s.coeff;
  const inp = gState.inL;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    cur += (tgt - cur) * coeff;
    acc += inp[i] * cur;
  }
  s.cur = cur;
  return acc;
}

// K07: Unhoisted object-field smoother loop (field load/store per sample)
export function k07_unhoisted_smoother(seed: number): number {
  const s = gState.smoother;
  s.cur = 0.1;
  s.tgt = 0.9 + (seed & 3) * 0.02;
  const inp = gState.inL;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    s.cur += (s.tgt - s.cur) * s.coeff;
    acc += inp[i] * s.cur;
  }
  return acc;
}

// K08: Biquad IIR filter (DF-II Transposed, hoisted state)
export function k08_biquad_iir(seed: number): number {
  const inp = gState.inL;
  const out = gState.outL;
  const b0 = 0.06745527;
  const b1 = 0.13491055;
  const b2 = 0.06745527;
  const a1 = -1.1429805;
  const a2 = 0.4128016;
  let z1 = (seed & 1) * 1e-5;
  let z2 = 0.0;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    const x = inp[i];
    const y = b0 * x + z1;
    z1 = b1 * x - a1 * y + z2;
    z2 = b2 * x - a2 * y;
    out[i] = y;
    acc += y;
  }
  gState.z1 = z1;
  gState.z2 = z2;
  return acc;
}

// K09: Circular delay line ring buffer (power-of-2 bitmask)
export function k09_ring_delay(seed: number): number {
  const inp = gState.inL;
  const out = gState.outL;
  const buf = gState.delayBuf;
  const mask = KERNEL_N - 1;
  let w = seed & mask;
  const tap = 257;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    const r = (w - tap) & mask;
    const delayed = buf[r];
    const y = inp[i] * 0.7 + delayed * 0.3;
    buf[w] = y;
    out[i] = y;
    w = (w + 1) & mask;
    acc += y;
  }
  gState.delayPos = w;
  return acc;
}

// K10: Stereo MORSE wet/dry/depth/active mix math
export function k10_stereo_mix(seed: number): number {
  const inL = gState.inL;
  const inR = gState.inR;
  const outL = gState.outL;
  const outR = gState.outR;
  const depth = 0.85;
  const mix = 0.9;
  const outGain = 1.05;
  const act = 1.0;
  const envBase = 0.4 + (seed & 3) * 0.05;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    const rawL = inL[i];
    const rawR = inR[i];
    const envL = envBase + (i & 15) * 0.02;
    const envR = 1.0 - envL;
    const egL = 1.0 - depth + depth * envL;
    const egR = 1.0 - depth + depth * envR;
    const pL = ((1.0 - mix) * rawL + mix * (rawL * egL)) * outGain;
    const pR = ((1.0 - mix) * rawR + mix * (rawR * egR)) * outGain;
    const fL = (1.0 - act) * rawL + act * pL;
    const fR = (1.0 - act) * rawR + act * pR;
    outL[i] = fL;
    outR[i] = fR;
    acc += fL + fR;
  }
  return acc;
}

// K11: Math.cos raised-cosine envelope curve
export function k11_math_cos(seed: number): number {
  const arr = gState.f64;
  const shift = (seed & 3) * 0.01;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    const x = arr[i] * 0.95 + shift;
    acc += 0.5 * (1.0 - Math.cos(Math.PI * x));
  }
  return acc;
}

// K12: Math.exp exponential envelope curve
const EXP_K = 4.5;
const EXP_DENOM = 1.0 - Math.exp(-EXP_K);
export function k12_math_exp(seed: number): number {
  const arr = gState.f64;
  const shift = (seed & 3) * 0.01;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    const x = arr[i] * 0.95 + shift;
    acc += (1.0 - Math.exp(-EXP_K * x)) / EXP_DENOM;
  }
  return acc;
}

// K13: Math.pow optical envelope curve
export function k13_math_pow(seed: number): number {
  const arr = gState.f64;
  const shift = (seed & 3) * 0.01;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    const x = arr[i] * 0.95 + shift;
    const u = 1.0 - x;
    const smooth = u * u * (3.0 - 2.0 * u);
    acc += Math.pow(smooth, 1.45);
  }
  return acc;
}

// K14: Cubic smoothstep polynomial
export function k14_smoothstep(seed: number): number {
  const arr = gState.f64;
  const shift = (seed & 3) * 0.01;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    const t = arr[i] * 0.95 + shift;
    acc += t * t * (3.0 - 2.0 * t);
  }
  return acc;
}

// K15: Sample-accurate clock accumulator with wrap branch
export function k15_clock_accum(seed: number): number {
  let cursor = (seed & 15) * 10.0;
  let step = 0;
  const stepDur = 317.3333333333333;
  const len = 16;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    acc += cursor / 48000.0;
    cursor += 1.0;
    if (cursor >= stepDur) {
      cursor -= stepDur;
      step += 1;
      if (step >= len) step = 0;
    }
  }
  gState.cursor = cursor;
  gState.stepIdx = step;
  return acc + step;
}

// K16: Number.isFinite input sanitization pass
export function k16_is_finite(seed: number): number {
  const inp = gState.inL;
  const out = gState.outL;
  const scale = 1.0 + (seed & 1) * 0.01;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    const v = inp[i] * scale;
    const safe = Number.isFinite(v) ? v : 0.0;
    out[i] = safe;
    acc += safe;
  }
  return acc;
}

// K17: 4-channel Peak + RMS stereo metering pass
export function k17_metering_peak_rms(seed: number): number {
  const inL = gState.inL;
  const inR = gState.inR;
  let pL = (seed & 1) * 0.001;
  let pR = 0.0;
  let sL = 0.0;
  let sR = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    const vL = inL[i];
    const vR = inR[i];
    const aL = vL < 0 ? -vL : vL;
    const aR = vR < 0 ? -vR : vR;
    if (aL > pL) pL = aL;
    if (aR > pR) pR = aR;
    sL += vL * vL;
    sR += vR * vR;
  }
  return pL + pR + sL + sR;
}

// K18: Dynamic string-keyed Record lookup (exposes makeViewWithOrigin / AllocationPool)
export function k18_record_string_lookup(seed: number): number {
  const key = (seed & 3) === 0 ? 'A' : (seed & 3) === 1 ? 'B' : (seed & 3) === 2 ? 'AB' : 'AABB';
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    acc += STRING_TABLE[key] ?? 0.25;
  }
  return acc;
}

// K19: Numeric switch/enum dispatch (direct contrast to K18)
export function k19_numeric_dispatch(seed: number): number {
  const mode = seed & 3;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    const m = (mode + i) & 3;
    acc += m === 0 ? 0.25 : m === 1 ? 0.5 : m === 2 ? 0.75 : 1.0;
  }
  return acc;
}

// K20: Math.fround float32 rounding boundary in float64 loop
export function k20_math_fround(seed: number): number {
  const arr = gState.f64;
  const bias = (seed & 3) * 0.001;
  let acc = 0.0;
  for (let i = 0; i < KERNEL_N; i++) {
    acc += Math.fround(arr[i] + bias);
  }
  return acc;
}

export const microbenchApi = {
  k01: k01_f32_gain,
  k02: k02_f64_energy,
  k03: k03_u8_mask,
  k04: k04_class_method,
  k05: k05_free_func,
  k06: k06_hoisted_smoother,
  k07: k07_unhoisted_smoother,
  k08: k08_biquad_iir,
  k09: k09_ring_delay,
  k10: k10_stereo_mix,
  k11: k11_math_cos,
  k12: k12_math_exp,
  k13: k13_math_pow,
  k14: k14_smoothstep,
  k15: k15_clock_accum,
  k16: k16_is_finite,
  k17: k17_metering_peak_rms,
  k18: k18_record_string_lookup,
  k19: k19_numeric_dispatch,
  k20: k20_math_fround,
};

if (KERNEL_N < 0) {
  const s =
    microbenchApi.k01(0) +
    microbenchApi.k02(0) +
    microbenchApi.k03(0) +
    microbenchApi.k04(0) +
    microbenchApi.k05(0) +
    microbenchApi.k06(0) +
    microbenchApi.k07(0) +
    microbenchApi.k08(0) +
    microbenchApi.k09(0) +
    microbenchApi.k10(0) +
    microbenchApi.k11(0) +
    microbenchApi.k12(0) +
    microbenchApi.k13(0) +
    microbenchApi.k14(0) +
    microbenchApi.k15(0) +
    microbenchApi.k16(0) +
    microbenchApi.k17(0) +
    microbenchApi.k18(0) +
    microbenchApi.k19(0) +
    microbenchApi.k20(0);
  console.log(s);
}
