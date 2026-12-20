/**
 * MORSE Native DSP Entry Point for GeaStack (geatsc).
 *
 * Imports the canonical MorseProcessor directly from src/dsp/ without duplicating
 * any DSP algorithm. Exposes a handle-based multi-instance façade and pre-allocated
 * Float32Array I/O buffers so a native C++ host adapter can drive arbitrary parity
 * scenarios, allocation audits, sanitizer stress tests, and benchmarks.
 */

import {
  ChainMode,
  DIVISION_LIST,
  DivisionId,
  EnvelopeShape,
  MAX_STEPS,
  PackedPattern,
  PatternBankId,
  StereoMode,
  createPackedPattern,
} from '../../src/dsp/DspTypes';
import {
  MorseProcessor,
  MutableTelemetryBuffer,
  SCOPE_SIZE,
  createMutableTelemetryBuffer,
} from '../../src/dsp/MorseProcessor';

export const PARAM_BPM = 0;
export const PARAM_DIVISION = 1;
export const PARAM_LENGTH = 2;
export const PARAM_SWING = 3;
export const PARAM_GATE = 4;
export const PARAM_ATTACK_MS = 5;
export const PARAM_RELEASE_MS = 6;
export const PARAM_DEPTH = 7;
export const PARAM_SHAPE = 8;
export const PARAM_OUTPUT_DB = 9;
export const PARAM_MIX = 10;
export const PARAM_STEREO_MODE = 11;
export const PARAM_STEREO_OFFSET = 12;
export const PARAM_BYPASS = 13;
export const PARAM_MONO_TO_STEREO = 14;
export const PARAM_CHAIN_MODE = 15;
export const PARAM_QUANTIZE_BANK_SWITCH = 16;
export const PARAM_METERING_ENABLED = 17;

export const MAX_INSTANCES = 16;
export const MAX_BLOCK_FRAMES = 4096;

class NativeInstanceSlot {
  public dsp: MorseProcessor;
  public inL: Float32Array;
  public inR: Float32Array;
  public outL: Float32Array;
  public outR: Float32Array;
  public scopeL: Float32Array;
  public scopeR: Float32Array;
  public telemetry: MutableTelemetryBuffer;
  public tempAL: PackedPattern;
  public tempAR: PackedPattern;
  public tempBL: PackedPattern;
  public tempBR: PackedPattern;
  public active: boolean;

  constructor(sampleRate: number) {
    this.dsp = new MorseProcessor(sampleRate);
    this.inL = new Float32Array(MAX_BLOCK_FRAMES);
    this.inR = new Float32Array(MAX_BLOCK_FRAMES);
    this.outL = new Float32Array(MAX_BLOCK_FRAMES);
    this.outR = new Float32Array(MAX_BLOCK_FRAMES);
    this.scopeL = new Float32Array(SCOPE_SIZE);
    this.scopeR = new Float32Array(SCOPE_SIZE);
    this.telemetry = createMutableTelemetryBuffer();
    this.tempAL = createPackedPattern();
    this.tempAR = createPackedPattern();
    this.tempBL = createPackedPattern();
    this.tempBR = createPackedPattern();
    this.active = true;
  }
}

const gSlots: Array<NativeInstanceSlot | null> = [];
for (let i = 0; i < MAX_INSTANCES; i++) {
  gSlots.push(null);
}

function getSlot(handle: number): NativeInstanceSlot | null {
  const idx = handle | 0;
  if (idx < 0 || idx >= MAX_INSTANCES) return null;
  const slot = gSlots[idx];
  if (slot === null || !slot.active) return null;
  return slot;
}

function divisionFromIndex(idx: number): DivisionId {
  const i = idx | 0;
  if (i >= 0 && i < DIVISION_LIST.length) {
    return DIVISION_LIST[i];
  }
  return '1/16';
}

function shapeFromIndex(idx: number): EnvelopeShape {
  const i = idx | 0;
  if (i === 0) return 'linear';
  if (i === 1) return 'smooth';
  if (i === 2) return 'exponential';
  if (i === 3) return 'optical';
  return 'smooth';
}

function stereoModeFromIndex(idx: number): StereoMode {
  const i = idx | 0;
  if (i === 0) return 'linked';
  if (i === 1) return 'offset';
  if (i === 2) return 'inverse';
  if (i === 3) return 'independent';
  return 'linked';
}

function chainModeFromIndex(idx: number): ChainMode {
  const i = idx | 0;
  if (i === 0) return 'A';
  if (i === 1) return 'B';
  if (i === 2) return 'AB';
  if (i === 3) return 'AABB';
  if (i === 4) return 'AAAB';
  if (i === 5) return 'ABBA';
  return 'A';
}

export function morse_ts_create(sampleRate: number): number {
  for (let i = 0; i < MAX_INSTANCES; i++) {
    if (gSlots[i] === null) {
      gSlots[i] = new NativeInstanceSlot(sampleRate);
      return i;
    }
  }
  return -1;
}

export function morse_ts_destroy(handle: number): void {
  const idx = handle | 0;
  if (idx < 0 || idx >= MAX_INSTANCES) return;
  gSlots[idx] = null;
}

export function morse_ts_reset(handle: number): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  slot.dsp.reset();
}

export function morse_ts_restart(handle: number): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  slot.dsp.restartPattern();
}

export function morse_ts_play(handle: number): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  slot.dsp.play();
}

export function morse_ts_pause(handle: number): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  slot.dsp.pause();
}

export function morse_ts_stop(handle: number): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  slot.dsp.stop();
}

export function morse_ts_panic(handle: number): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  slot.dsp.triggerPanic();
}

export function morse_ts_release_panic(handle: number): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  slot.dsp.releasePanic();
}

export function morse_ts_snap_smoothers(handle: number): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  slot.dsp.snapSmoothers();
}

export function morse_ts_select_bank(
  handle: number,
  bankIndex: number,
  forceImmediate: number
): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  const bank: PatternBankId = (bankIndex | 0) === 1 ? 'B' : 'A';
  slot.dsp.selectBank(bank, forceImmediate !== 0);
}

export function morse_ts_set_parameter(
  handle: number,
  paramId: number,
  value: number
): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  const id = paramId | 0;

  if (id === PARAM_BPM) {
    slot.dsp.applyParameters({ bpm: value });
  } else if (id === PARAM_DIVISION) {
    slot.dsp.applyParameters({ division: divisionFromIndex(value) });
  } else if (id === PARAM_LENGTH) {
    slot.dsp.applyParameters({ length: value });
  } else if (id === PARAM_SWING) {
    slot.dsp.applyParameters({ swing: value });
  } else if (id === PARAM_GATE) {
    slot.dsp.applyParameters({ gate: value });
  } else if (id === PARAM_ATTACK_MS) {
    slot.dsp.applyParameters({ attackMs: value });
  } else if (id === PARAM_RELEASE_MS) {
    slot.dsp.applyParameters({ releaseMs: value });
  } else if (id === PARAM_DEPTH) {
    slot.dsp.applyParameters({ depth: value });
  } else if (id === PARAM_SHAPE) {
    slot.dsp.applyParameters({ shape: shapeFromIndex(value) });
  } else if (id === PARAM_OUTPUT_DB) {
    slot.dsp.applyParameters({ outputDb: value });
  } else if (id === PARAM_MIX) {
    slot.dsp.applyParameters({ mix: value });
  } else if (id === PARAM_STEREO_MODE) {
    slot.dsp.applyParameters({ stereoMode: stereoModeFromIndex(value) });
  } else if (id === PARAM_STEREO_OFFSET) {
    slot.dsp.applyParameters({ stereoOffset: value });
  } else if (id === PARAM_BYPASS) {
    slot.dsp.applyParameters({ bypass: value !== 0 });
  } else if (id === PARAM_MONO_TO_STEREO) {
    slot.dsp.applyParameters({ monoToStereo: value !== 0 });
  } else if (id === PARAM_CHAIN_MODE) {
    slot.dsp.applyParameters({ chainMode: chainModeFromIndex(value) });
  } else if (id === PARAM_QUANTIZE_BANK_SWITCH) {
    slot.dsp.applyParameters({ quantizeBankSwitch: value !== 0 });
  } else if (id === PARAM_METERING_ENABLED) {
    slot.dsp.setMeteringEnabled(value !== 0);
  }
}

export function morse_ts_set_step(
  handle: number,
  bankIndex: number,
  channelIndex: number,
  stepIndex: number,
  enabled: number,
  tieToNext: number,
  level: number,
  ratchet: number,
  gateOverride: number
): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  const idx = stepIndex | 0;
  if (idx < 0 || idx >= MAX_STEPS) return;

  const isBankB = (bankIndex | 0) === 1;
  const isRight = (channelIndex | 0) === 1;
  const packed = isBankB
    ? isRight
      ? slot.tempBR
      : slot.tempBL
    : isRight
      ? slot.tempAR
      : slot.tempAL;

  packed.enabled[idx] = enabled !== 0 ? 1 : 0;
  packed.tieToNext[idx] = tieToNext !== 0 ? 1 : 0;
  packed.level[idx] = level;
  packed.ratchet[idx] = ratchet | 0;
  packed.gateOverride[idx] = gateOverride;

  slot.dsp.setPatternPacked(isBankB ? 'B' : 'A', isRight ? 'R' : 'L', packed);
}

export function morse_ts_clear_bank_channel(
  handle: number,
  bankIndex: number,
  channelIndex: number
): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  const isBankB = (bankIndex | 0) === 1;
  const isRight = (channelIndex | 0) === 1;
  const packed = isBankB
    ? isRight
      ? slot.tempBR
      : slot.tempBL
    : isRight
      ? slot.tempAR
      : slot.tempAL;

  for (let i = 0; i < MAX_STEPS; i++) {
    packed.enabled[i] = 0;
    packed.tieToNext[i] = 0;
    packed.level[i] = 1.0;
    packed.ratchet[i] = 1;
    packed.gateOverride[i] = -1.0;
  }
  slot.dsp.setPatternPacked(isBankB ? 'B' : 'A', isRight ? 'R' : 'L', packed);
}

export function morse_ts_get_in_l(handle: number): Float32Array | null {
  const slot = getSlot(handle);
  return slot ? slot.inL : null;
}

export function morse_ts_get_in_r(handle: number): Float32Array | null {
  const slot = getSlot(handle);
  return slot ? slot.inR : null;
}

export function morse_ts_get_out_l(handle: number): Float32Array | null {
  const slot = getSlot(handle);
  return slot ? slot.outL : null;
}

export function morse_ts_get_out_r(handle: number): Float32Array | null {
  const slot = getSlot(handle);
  return slot ? slot.outR : null;
}

export function morse_ts_process(handle: number, frames: number): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  const n = frames | 0;
  if (n <= 0 || n > MAX_BLOCK_FRAMES) return;
  slot.dsp.processBlock(slot.inL, slot.inR, slot.outL, slot.outR, n);
}

export function morse_ts_fill_telemetry(handle: number): void {
  const slot = getSlot(handle);
  if (slot === null) return;
  slot.dsp.fillTelemetry(slot.telemetry, slot.scopeL, slot.scopeR);
}

export function morse_ts_get_current_step(handle: number): number {
  const slot = getSlot(handle);
  if (slot === null) return -1;
  return slot.dsp.sequencer.clock.getCurrentStep();
}

export function morse_ts_get_step_phase(handle: number): number {
  const slot = getSlot(handle);
  if (slot === null) return 0;
  return slot.dsp.sequencer.clock.getStepPhase();
}

export function morse_ts_get_cycle_count(handle: number): number {
  const slot = getSlot(handle);
  if (slot === null) return 0;
  return slot.dsp.sequencer.clock.getCycleCount();
}

export function morse_ts_get_playing_bank(handle: number): number {
  const slot = getSlot(handle);
  if (slot === null) return 0;
  return slot.dsp.sequencer.getPlayingBank() === 'B' ? 1 : 0;
}

export function morse_ts_get_pending_bank(handle: number): number {
  const slot = getSlot(handle);
  if (slot === null) return -1;
  const pb = slot.dsp.sequencer.getPendingBank();
  if (pb === null) return -1;
  return pb === 'B' ? 1 : 0;
}

export function morse_ts_get_chain_position(handle: number): number {
  const slot = getSlot(handle);
  if (slot === null) return 0;
  return slot.dsp.sequencer.getChainPosition();
}

export function morse_ts_get_cycle_progress(handle: number): number {
  const slot = getSlot(handle);
  if (slot === null) return 0;
  return slot.dsp.sequencer.clock.getCycleProgress();
}

export function morse_ts_get_transport_state(handle: number): number {
  const slot = getSlot(handle);
  if (slot === null) return 0;
  const st = slot.dsp.getTransportState();
  if (st === 'playing') return 1;
  if (st === 'paused') return 2;
  return 0;
}

export function morse_ts_get_telemetry_in_peak_l(handle: number): number {
  const slot = getSlot(handle);
  return slot ? slot.telemetry.inPeakL : 0;
}

export function morse_ts_get_telemetry_out_peak_l(handle: number): number {
  const slot = getSlot(handle);
  return slot ? slot.telemetry.outPeakL : 0;
}

export function morse_ts_get_telemetry_env_l(handle: number): number {
  const slot = getSlot(handle);
  return slot ? slot.telemetry.envL : 0;
}

export function morse_ts_get_telemetry_env_r(handle: number): number {
  const slot = getSlot(handle);
  return slot ? slot.telemetry.envR : 0;
}

export function morse_ts_poc_smoke(): number {
  const h = morse_ts_create(48000);
  if (h < 0) return -1;
  morse_ts_set_parameter(h, PARAM_BPM, 120);
  morse_ts_set_parameter(h, PARAM_DIVISION, 4);
  morse_ts_set_parameter(h, PARAM_LENGTH, 4);
  morse_ts_set_parameter(h, PARAM_GATE, 0.75);
  morse_ts_set_parameter(h, PARAM_ATTACK_MS, 1.0);
  morse_ts_set_parameter(h, PARAM_RELEASE_MS, 1.0);
  morse_ts_set_parameter(h, PARAM_DEPTH, 1.0);
  morse_ts_set_parameter(h, PARAM_MIX, 1.0);
  morse_ts_set_step(h, 0, 0, 0, 1, 1, 1.0, 1, -1);
  morse_ts_set_step(h, 0, 0, 1, 1, 0, 1.0, 1, -1);
  morse_ts_play(h);
  morse_ts_snap_smoothers(h);

  const inL = morse_ts_get_in_l(h);
  const inR = morse_ts_get_in_r(h);
  const outL = morse_ts_get_out_l(h);
  if (!inL || !inR || !outL) {
    morse_ts_destroy(h);
    return -2;
  }

  for (let i = 0; i < 128; i++) {
    inL[i] = 1.0;
    inR[i] = 1.0;
  }

  let acc = 0.0;
  let remaining = 12000;
  while (remaining > 0) {
    const n = remaining < 128 ? remaining : 128;
    morse_ts_process(h, n);
    for (let i = 0; i < n; i++) {
      acc += outL[i];
    }
    remaining -= n;
  }

  morse_ts_destroy(h);
  return acc;
}

export const morseNativeApi = {
  create: morse_ts_create,
  destroy: morse_ts_destroy,
  reset: morse_ts_reset,
  restart: morse_ts_restart,
  play: morse_ts_play,
  pause: morse_ts_pause,
  stop: morse_ts_stop,
  panic: morse_ts_panic,
  releasePanic: morse_ts_release_panic,
  snapSmoothers: morse_ts_snap_smoothers,
  selectBank: morse_ts_select_bank,
  setParameter: morse_ts_set_parameter,
  setStep: morse_ts_set_step,
  clearBankChannel: morse_ts_clear_bank_channel,
  getInL: morse_ts_get_in_l,
  getInR: morse_ts_get_in_r,
  getOutL: morse_ts_get_out_l,
  getOutR: morse_ts_get_out_r,
  process: morse_ts_process,
  fillTelemetry: morse_ts_fill_telemetry,
  getCurrentStep: morse_ts_get_current_step,
  getStepPhase: morse_ts_get_step_phase,
  getCycleCount: morse_ts_get_cycle_count,
  getPlayingBank: morse_ts_get_playing_bank,
  getPendingBank: morse_ts_get_pending_bank,
  getChainPosition: morse_ts_get_chain_position,
  getCycleProgress: morse_ts_get_cycle_progress,
  getTransportState: morse_ts_get_transport_state,
  getTelemetryInPeakL: morse_ts_get_telemetry_in_peak_l,
  getTelemetryOutPeakL: morse_ts_get_telemetry_out_peak_l,
  getTelemetryEnvL: morse_ts_get_telemetry_env_l,
  getTelemetryEnvR: morse_ts_get_telemetry_env_r,
  pocSmoke: morse_ts_poc_smoke,
};

if (gSlots.length > MAX_INSTANCES) {
  const h = morseNativeApi.create(48000);
  morseNativeApi.setParameter(h, 0, 120);
  morseNativeApi.setStep(h, 0, 0, 0, 1, 0, 1, 1, -1);
  morseNativeApi.clearBankChannel(h, 0, 0);
  morseNativeApi.selectBank(h, 0, 1);
  morseNativeApi.play(h);
  morseNativeApi.pause(h);
  morseNativeApi.stop(h);
  morseNativeApi.restart(h);
  morseNativeApi.reset(h);
  morseNativeApi.panic(h);
  morseNativeApi.releasePanic(h);
  morseNativeApi.snapSmoothers(h);
  const inL = morseNativeApi.getInL(h);
  const inR = morseNativeApi.getInR(h);
  const outL = morseNativeApi.getOutL(h);
  const outR = morseNativeApi.getOutR(h);
  if (inL && inR && outL && outR) {
    inL[0] = 1.0;
    inR[0] = 1.0;
    morseNativeApi.process(h, 1);
  }
  morseNativeApi.fillTelemetry(h);
  const sink =
    morseNativeApi.getCurrentStep(h) +
    morseNativeApi.getStepPhase(h) +
    morseNativeApi.getCycleCount(h) +
    morseNativeApi.getPlayingBank(h) +
    morseNativeApi.getPendingBank(h) +
    morseNativeApi.getChainPosition(h) +
    morseNativeApi.getCycleProgress(h) +
    morseNativeApi.getTransportState(h) +
    morseNativeApi.getTelemetryInPeakL(h) +
    morseNativeApi.getTelemetryOutPeakL(h) +
    morseNativeApi.getTelemetryEnvL(h) +
    morseNativeApi.getTelemetryEnvR(h) +
    morseNativeApi.pocSmoke();
  morseNativeApi.destroy(h);
  console.log(sink);
}
