/**
 * MORSE M2.7.1 Deterministic Offline WAV Demo Renderer
 *
 * Uses the canonical TypeScript MorseProcessor DSP (bit-exact with native GeaStack C++20)
 * at 48 kHz / 24-bit PCM stereo WAV to generate 9 reproducible musical evaluation clips
 * plus dist-demos/manifest.json.
 */

import * as crypto from 'node:crypto';
import * as fs from 'node:fs';
import * as path from 'node:path';
import { MorseProcessor } from '../../src/dsp/MorseProcessor';
import { FACTORY_PRESETS, MorsePreset } from '../../src/presets/factoryPresets';
import { DIAGNOSTIC_FIXTURES } from './diagnostic-fixtures';

const SAMPLE_RATE = 48000;
const BIT_DEPTH = 24;
const CHANNELS = 2;
const BLOCK_SIZE = 128;
const BPM = 120;
const SAMPLES_PER_BAR = SAMPLE_RATE * 2; // 4 beats @ 120 BPM = 2.0 seconds = 96000 samples

interface DemoMetrics {
  filename: string;
  title: string;
  description: string;
  sourcePreset: string;
  durationSec: number;
  sampleRate: number;
  bitDepth: number;
  channels: number;
  peakLinear: number;
  peakDbfs: number;
  rmsLinear: number;
  rmsDbfs: number;
  clippedSamples: number;
  sha256: string;
}

/**
 * Generates a warm, rich, musical stereo synth-pad + clean chord input signal
 * with gentle stereo width, zero clipping (~-6.5 dBFS peak), and deterministic phase.
 */
function synthesizeMusicalChordPad(totalSamples: number): { inL: Float32Array; inR: Float32Array } {
  const inL = new Float32Array(totalSamples);
  const inR = new Float32Array(totalSamples);

  // Two-bar harmonic progression: Dm9 (bar 1 & 3) -> Bbmaj7 (bar 2 & 4)
  const chordA = [146.83, 220.0, 261.63, 329.63, 440.0]; // D3 A3 C4 E4 A4
  const chordB = [116.54, 174.61, 220.0, 293.66, 349.23]; // Bb2 F3 A3 D4 F4

  const phasesL = new Float64Array(chordA.length);
  const phasesR = new Float64Array(chordA.length);
  const twoPi = 2.0 * Math.PI;

  for (let i = 0; i < totalSamples; i++) {
    const barIdx = Math.floor(i / SAMPLES_PER_BAR);
    const barPos = (i % SAMPLES_PER_BAR) / SAMPLES_PER_BAR;
    const freqs = barIdx % 2 === 0 ? chordA : chordB;

    // Gentle fade-in on very first 15 ms and fade-out on last 25 ms
    let env = 1.0;
    if (i < 720) env = i / 720;
    else if (i > totalSamples - 1200) env = (totalSamples - i) / 1200;

    // Subtle slow harmonic shimmer (0.25 Hz) so sustained notes feel alive
    const shimmer = 0.92 + 0.08 * Math.sin(twoPi * 0.25 * (i / SAMPLE_RATE));
    const barBreath = 0.96 + 0.04 * Math.sin(twoPi * barPos);

    let sumL = 0.0;
    let sumR = 0.0;
    for (let v = 0; v < freqs.length; v++) {
      const f = freqs[v];
      const detune = (v - 2) * 0.14; // Gentle stereo chorus detune (Hz)
      const fL = f + detune;
      const fR = f - detune;
      phasesL[v] += (twoPi * fL) / SAMPLE_RATE;
      phasesR[v] += (twoPi * fR) / SAMPLE_RATE;

      // Fundamental + warm 2nd & soft 3rd harmonics (electric-piano / pad timbre)
      const w = v === 0 ? 0.30 : 0.19;
      const sL =
        Math.sin(phasesL[v]) +
        0.34 * Math.sin(2.0 * phasesL[v]) +
        0.12 * Math.sin(3.0 * phasesL[v]);
      const sR =
        Math.sin(phasesR[v]) +
        0.34 * Math.sin(2.0 * phasesR[v]) +
        0.12 * Math.sin(3.0 * phasesR[v]);
      sumL += w * sL;
      sumR += w * sR;
    }

    // Scale to safe ~-6.5 dBFS peak (~0.47 linear)
    const gain = 0.30 * env * shimmer * barBreath;
    inL[i] = sumL * gain;
    inR[i] = sumR * gain;
  }
  return { inL, inR };
}

function loadPresetIntoDsp(dsp: MorseProcessor, preset: MorsePreset, bpmOverride = BPM): void {
  dsp.applyParameters({
    ...preset.params,
    bpm: bpmOverride,
    bypass: false,
  });
  dsp.setPatternSteps('A', 'L', preset.patterns.A.L);
  dsp.setPatternSteps('A', 'R', preset.patterns.A.R);
  dsp.setPatternSteps('B', 'L', preset.patterns.B.L);
  dsp.setPatternSteps('B', 'R', preset.patterns.B.R);
  dsp.selectBank(preset.params.chainMode === 'B' ? 'B' : 'A', true);
  dsp.reset();
  dsp.play();
  dsp.snapSmoothers();
}

function renderWithDsp(
  dsp: MorseProcessor,
  inL: Float32Array,
  inR: Float32Array
): { outL: Float32Array; outR: Float32Array } {
  const n = inL.length;
  const outL = new Float32Array(n);
  const outR = new Float32Array(n);
  const tmpL = new Float32Array(BLOCK_SIZE);
  const tmpR = new Float32Array(BLOCK_SIZE);

  let off = 0;
  while (off < n) {
    const frames = Math.min(BLOCK_SIZE, n - off);
    dsp.processBlock(
      inL.subarray(off, off + frames),
      inR.subarray(off, off + frames),
      tmpL.subarray(0, frames),
      tmpR.subarray(0, frames),
      frames
    );
    outL.set(tmpL.subarray(0, frames), off);
    outR.set(tmpR.subarray(0, frames), off);
    off += frames;
  }
  return { outL, outR };
}

/**
 * Encodes stereo Float32 arrays into standard 24-bit signed little-endian PCM RIFF/WAVE.
 */
function encodeWav24Stereo(left: Float32Array, right: Float32Array, sampleRate: number): Buffer {
  const numFrames = left.length;
  const bytesPerSample = 3;
  const blockAlign = CHANNELS * bytesPerSample;
  const dataBytes = numFrames * blockAlign;
  const buf = Buffer.alloc(44 + dataBytes);

  buf.write('RIFF', 0, 'ascii');
  buf.writeUInt32LE(36 + dataBytes, 4);
  buf.write('WAVE', 8, 'ascii');
  buf.write('fmt ', 12, 'ascii');
  buf.writeUInt32LE(16, 16); // PCM fmt chunk size
  buf.writeUInt16LE(1, 20); // PCM format
  buf.writeUInt16LE(CHANNELS, 22);
  buf.writeUInt32LE(sampleRate, 24);
  buf.writeUInt32LE(sampleRate * blockAlign, 28);
  buf.writeUInt16LE(blockAlign, 32);
  buf.writeUInt16LE(BIT_DEPTH, 34);
  buf.write('data', 36, 'ascii');
  buf.writeUInt32LE(dataBytes, 40);

  let p = 44;
  for (let i = 0; i < numFrames; i++) {
    const l = Math.max(-1.0, Math.min(1.0, left[i]));
    const r = Math.max(-1.0, Math.min(1.0, right[i]));
    const li = Math.max(-8388608, Math.min(8388607, Math.round(l * 8388607)));
    const ri = Math.max(-8388608, Math.min(8388607, Math.round(r * 8388607)));
    buf[p++] = li & 0xff;
    buf[p++] = (li >> 8) & 0xff;
    buf[p++] = (li >> 16) & 0xff;
    buf[p++] = ri & 0xff;
    buf[p++] = (ri >> 8) & 0xff;
    buf[p++] = (ri >> 16) & 0xff;
  }
  return buf;
}

function analyzeSignal(left: Float32Array, right: Float32Array): {
  peakLinear: number;
  peakDbfs: number;
  rmsLinear: number;
  rmsDbfs: number;
  clippedSamples: number;
} {
  let peak = 0;
  let sumSq = 0;
  let clipped = 0;
  const total = left.length * 2;
  for (let i = 0; i < left.length; i++) {
    const al = Math.abs(left[i]);
    const ar = Math.abs(right[i]);
    if (al > peak) peak = al;
    if (ar > peak) peak = ar;
    if (al >= 0.9999 || !Number.isFinite(left[i])) clipped++;
    if (ar >= 0.9999 || !Number.isFinite(right[i])) clipped++;
    sumSq += left[i] * left[i] + right[i] * right[i];
  }
  const rms = Math.sqrt(sumSq / total);
  const toDb = (x: number) => (x > 1e-9 ? 20 * Math.log10(x) : -180.0);
  return {
    peakLinear: Number(peak.toFixed(6)),
    peakDbfs: Number(toDb(peak).toFixed(2)),
    rmsLinear: Number(rms.toFixed(6)),
    rmsDbfs: Number(toDb(rms).toFixed(2)),
    clippedSamples: clipped,
  };
}

function writeDemoWav(
  outDir: string,
  filename: string,
  title: string,
  description: string,
  sourcePreset: string,
  left: Float32Array,
  right: Float32Array
): DemoMetrics {
  const wav = encodeWav24Stereo(left, right, SAMPLE_RATE);
  const fullPath = path.join(outDir, filename);
  fs.writeFileSync(fullPath, wav);
  const sha256 = crypto.createHash('sha256').update(wav).digest('hex');
  const stats = analyzeSignal(left, right);
  return {
    filename,
    title,
    description,
    sourcePreset,
    durationSec: Number((left.length / SAMPLE_RATE).toFixed(3)),
    sampleRate: SAMPLE_RATE,
    bitDepth: BIT_DEPTH,
    channels: CHANNELS,
    ...stats,
    sha256,
  };
}

function findFactoryPreset(match: string): MorsePreset {
  const p = FACTORY_PRESETS.find((x) => x.name.toUpperCase().includes(match.toUpperCase()));
  if (!p) throw new Error(`Factory preset not found matching: ${match}`);
  return p;
}

function findDiagnosticFixture(id: string): MorsePreset {
  const p = DIAGNOSTIC_FIXTURES.find((x) => x.id === id);
  if (!p) throw new Error(`Diagnostic fixture not found: ${id}`);
  return p;
}

function main(): void {
  const outDir = path.resolve(process.argv[2] ?? 'dist-demos');
  fs.mkdirSync(outDir, { recursive: true });

  // 4 bars @ 120 BPM = 8.0 seconds for primary demos
  const fourBars = SAMPLES_PER_BAR * 4;
  const pad4 = synthesizeMusicalChordPad(fourBars);

  const manifestEntries: DemoMetrics[] = [];

  // 01_Dry.wav
  manifestEntries.push(
    writeDemoWav(
      outDir,
      '01_Dry.wav',
      '01 — Dry Reference Chord Pad',
      'Unprocessed Dm9 -> Bbmaj7 stereo chord pad at 120 BPM (reference headroom ~-6.5 dBFS).',
      'Bypass / Dry',
      pad4.inL,
      pad4.inR
    )
  );

  // 02_ClassicChop.wav
  {
    const preset = findFactoryPreset('CLASSIC CHOP');
    const dsp = new MorseProcessor(SAMPLE_RATE);
    loadPresetIntoDsp(dsp, preset);
    const { outL, outR } = renderWithDsp(dsp, pad4.inL, pad4.inR);
    manifestEntries.push(
      writeDemoWav(
        outDir,
        '02_ClassicChop.wav',
        '02 — Classic Chop',
        'Factory preset 01. CLASSIC CHOP on the 4-bar chord pad.',
        preset.name,
        outL,
        outR
      )
    );
  }

  // 03_MorseCode.wav
  {
    const preset = findFactoryPreset('MORSE CODE');
    const dsp = new MorseProcessor(SAMPLE_RATE);
    loadPresetIntoDsp(dsp, preset);
    const { outL, outR } = renderWithDsp(dsp, pad4.inL, pad4.inR);
    manifestEntries.push(
      writeDemoWav(
        outDir,
        '03_MorseCode.wav',
        '03 — Morse Code (SOS)',
        'Default factory preset 03. MORSE CODE demonstrating dots and tied dashes.',
        preset.name,
        outL,
        outR
      )
    );
  }

  // 04_TiePhrase.wav
  let tieRms = 0;
  {
    const fixture = findDiagnosticFixture('test-03-tie-phrase');
    const dsp = new MorseProcessor(SAMPLE_RATE);
    loadPresetIntoDsp(dsp, fixture);
    const { outL, outR } = renderWithDsp(dsp, pad4.inL, pad4.inR);
    const m = writeDemoWav(
      outDir,
      '04_TiePhrase.wav',
      '04 — Tie Phrase (Legato)',
      'Diagnostic fixture TEST 03 — TIE PHRASE: continuous 4-step tied phrases without internal cuts.',
      fixture.name,
      outL,
      outR
    );
    tieRms = m.rmsLinear;
    manifestEntries.push(m);
  }

  // 05_Staccato.wav
  let staccatoRms = 0;
  {
    const fixture = findDiagnosticFixture('test-02-staccato');
    const dsp = new MorseProcessor(SAMPLE_RATE);
    loadPresetIntoDsp(dsp, fixture);
    const { outL, outR } = renderWithDsp(dsp, pad4.inL, pad4.inR);
    const m = writeDemoWav(
      outDir,
      '05_Staccato.wav',
      '05 — Staccato (25% Gate)',
      'Diagnostic fixture TEST 02 — STACCATO: sharp percussive 25% gate override pulses.',
      fixture.name,
      outL,
      outR
    );
    staccatoRms = m.rmsLinear;
    manifestEntries.push(m);
  }

  // 06_TieVsStaccatoCompare.wav (Bars 1-2: Tie Phrase, Bars 3-4: Staccato on identical chord pad)
  {
    const tieFix = findDiagnosticFixture('test-03-tie-phrase');
    const stacFix = findDiagnosticFixture('test-02-staccato');
    const half = SAMPLES_PER_BAR * 2;
    const dspA = new MorseProcessor(SAMPLE_RATE);
    loadPresetIntoDsp(dspA, tieFix);
    const partA = renderWithDsp(dspA, pad4.inL.subarray(0, half), pad4.inR.subarray(0, half));

    const dspB = new MorseProcessor(SAMPLE_RATE);
    loadPresetIntoDsp(dspB, stacFix);
    const partB = renderWithDsp(dspB, pad4.inL.subarray(half), pad4.inR.subarray(half));

    const outL = new Float32Array(fourBars);
    const outR = new Float32Array(fourBars);
    outL.set(partA.outL, 0);
    outR.set(partA.outR, 0);
    outL.set(partB.outL, half);
    outR.set(partB.outR, half);

    manifestEntries.push(
      writeDemoWav(
        outDir,
        '06_TieVsStaccatoCompare.wav',
        '06 — Tie vs Staccato A/B Comparison',
        'Bars 1-2 render sustained Tie phrases; Bars 3-4 switch immediately to 25% Staccato pulses.',
        `${tieFix.name} -> ${stacFix.name}`,
        outL,
        outR
      )
    );
  }

  // 07_StereoPingPong.wav
  {
    const preset = findFactoryPreset('PING PONG');
    const dsp = new MorseProcessor(SAMPLE_RATE);
    loadPresetIntoDsp(dsp, preset);
    const { outL, outR } = renderWithDsp(dsp, pad4.inL, pad4.inR);
    manifestEntries.push(
      writeDemoWav(
        outDir,
        '07_StereoPingPong.wav',
        '07 — Stereo Ping Pong',
        'Factory stereo preset demonstrating clean L/R alternating rhythmic panning.',
        preset.name,
        outL,
        outR
      )
    );
  }

  // 08_BankABChain.wav
  {
    const fixture = findDiagnosticFixture('test-05-bank-ab');
    const dsp = new MorseProcessor(SAMPLE_RATE);
    loadPresetIntoDsp(dsp, fixture);
    const { outL, outR } = renderWithDsp(dsp, pad4.inL, pad4.inR);
    manifestEntries.push(
      writeDemoWav(
        outDir,
        '08_BankABChain.wav',
        '08 — Bank A/B Chain',
        'Diagnostic fixture TEST 05 — BANK A/B: bar-quantized alternation between Bank A legato and Bank B staccato.',
        fixture.name,
        outL,
        outR
      )
    );
  }

  // 09_Ratchet.wav
  {
    const fixture = findDiagnosticFixture('test-04-ratchet');
    const dsp = new MorseProcessor(SAMPLE_RATE);
    loadPresetIntoDsp(dsp, fixture);
    const { outL, outR } = renderWithDsp(dsp, pad4.inL, pad4.inR);
    manifestEntries.push(
      writeDemoWav(
        outDir,
        '09_Ratchet.wav',
        '09 — Ratchet Subdivisions (1x/2x/3x/4x)',
        'Diagnostic fixture TEST 04 — RATCHET: 1x, 2x, 3x, and 4x rhythmic retriggers on 1/8 steps.',
        fixture.name,
        outL,
        outR
      )
    );
  }

  const tieVsStaccatoRmsRatio = staccatoRms > 0 ? Number((tieRms / staccatoRms).toFixed(3)) : 0;
  const manifest = {
    version: '0.2.7.2',
    dspEngine: 'Canonical TypeScript MorseProcessor (bit-exact with native GeaStack C++20)',
    sampleRate: SAMPLE_RATE,
    bitDepth: BIT_DEPTH,
    channels: CHANNELS,
    bpm: BPM,
    tieVsStaccatoRmsRatio,
    totalClips: manifestEntries.length,
    clips: manifestEntries,
  };

  fs.writeFileSync(path.join(outDir, 'manifest.json'), JSON.stringify(manifest, null, 2) + '\n');

  // Verify zero clipping and audible modulation contrast
  let clippedTotal = 0;
  for (const c of manifestEntries) {
    clippedTotal += c.clippedSamples;
    console.log(
      `  [WAV] ${c.filename.padEnd(28)} | ${c.durationSec.toFixed(1)}s | peak=${c.peakDbfs.toFixed(2)} dBFS | rms=${c.rmsDbfs.toFixed(2)} dBFS | clip=${c.clippedSamples}`
    );
  }
  console.log(`Tie vs Staccato RMS ratio: ${tieVsStaccatoRmsRatio}x`);
  if (clippedTotal > 0) {
    console.error(`ERROR: Detected ${clippedTotal} clipped samples!`);
    process.exit(1);
  }
  if (tieVsStaccatoRmsRatio <= 1.2) {
    console.error(`ERROR: Expected Tie RMS to exceed Staccato RMS clearly (got ${tieVsStaccatoRmsRatio}x)`);
    process.exit(1);
  }
  console.log(`[PASS] Generated ${manifestEntries.length} deterministic WAV demos + manifest.json in ${outDir}`);
}

main();
