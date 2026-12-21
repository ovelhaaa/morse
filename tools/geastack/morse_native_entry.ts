/**
 * MORSE Native DSP Entry Point for GeaStack (geatsc) — M2 Opaque Handle Edition.
 *
 * Imports the canonical MorseProcessor directly from src/dsp/ without duplicating
 * any DSP algorithm. Eliminates the M1/M1.5 fixed 16-slot global array (`gSlots`)
 * completely: each native instance is a self-contained `NativeInstanceSlot` object
 * returned directly to the C++ host adapter and owned via `gea::Ref<NativeInstanceSlot>`
 * inside an opaque `MorseInstance*` handle.
 *
 * Threading properties:
 * - Zero shared mutable globals between instances.
 * - Zero arbitrary 16-instance limit.
 * - Zero locks and zero dynamic allocations during `morse_ts_process`.
 */

import {
  MAX_STEPS,
  PackedPattern,
  clamp,
  createPackedPattern,
  dbToLinear,
} from '../../src/dsp/DspTypes';
import {
  clockGetCycleProgress,
  clockGetStepPhase,
  clockSetBpm,
  clockSetDivisionIndex,
  clockSetSwing,
} from '../../src/dsp/Clock';
import { setGainSmootherTarget } from '../../src/dsp/GainSmoother';
import {
  sequencerSetBankPackedById,
  sequencerSetLength,
} from '../../src/dsp/Sequencer';
import {
  MorseProcessor,
  MutableTelemetryBuffer,
  SCOPE_SIZE,
  createMutableTelemetryBuffer,
  morseFillTelemetry,
  morsePause,
  morsePlay,
  morseProcessBlock,
  morseReleasePanic,
  morseReset,
  morseRestart,
  morseSelectBankId,
  morseSetBypass,
  morseSetChainModeId,
  morseSetMeteringModeId,
  morseSetMusicalPosition,
  morseSetShapeId,
  morseSetStereoModeId,
  morseSnapSmoothers,
  morseStop,
  morseTriggerPanic,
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
export const PARAM_METERING_MODE = 18;

export const MAX_BLOCK_FRAMES = 4096;

export class NativeInstanceSlot {
  public dsp: MorseProcessor;
  public sampleRate: number;
  public maxBlockFrames: number;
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

  constructor(sampleRate: number, maxBlockFrames: number) {
    const safeSr = clamp(sampleRate, 8000, 384000);
    const safeFrames = Math.round(clamp(maxBlockFrames, 32, MAX_BLOCK_FRAMES));
    this.sampleRate = safeSr;
    this.maxBlockFrames = safeFrames;
    this.dsp = new MorseProcessor(safeSr);
    this.inL = new Float32Array(safeFrames);
    this.inR = new Float32Array(safeFrames);
    this.outL = new Float32Array(safeFrames);
    this.outR = new Float32Array(safeFrames);
    this.scopeL = new Float32Array(SCOPE_SIZE);
    this.scopeR = new Float32Array(SCOPE_SIZE);
    this.telemetry = createMutableTelemetryBuffer();
    this.tempAL = createPackedPattern();
    this.tempAR = createPackedPattern();
    this.tempBL = createPackedPattern();
    this.tempBR = createPackedPattern();
  }
}

export function morse_ts_create_slot(
  sampleRate: number,
  maxBlockFrames: number
): NativeInstanceSlot {
  return new NativeInstanceSlot(sampleRate, maxBlockFrames);
}

export function morse_ts_reset(slot: NativeInstanceSlot): void {
  morseReset(slot.dsp);
}

export function morse_ts_restart(slot: NativeInstanceSlot): void {
  morseRestart(slot.dsp);
}

export function morse_ts_play(slot: NativeInstanceSlot): void {
  morsePlay(slot.dsp);
}

export function morse_ts_pause(slot: NativeInstanceSlot): void {
  morsePause(slot.dsp);
}

export function morse_ts_stop(slot: NativeInstanceSlot): void {
  morseStop(slot.dsp);
}

export function morse_ts_panic(slot: NativeInstanceSlot): void {
  morseTriggerPanic(slot.dsp);
}

export function morse_ts_release_panic(slot: NativeInstanceSlot): void {
  morseReleasePanic(slot.dsp);
}

export function morse_ts_snap_smoothers(slot: NativeInstanceSlot): void {
  morseSnapSmoothers(slot.dsp);
}

export function morse_ts_select_bank(
  slot: NativeInstanceSlot,
  bankIndex: number,
  forceImmediate: number
): void {
  morseSelectBankId(slot.dsp, (bankIndex | 0) === 1 ? 1 : 0, forceImmediate !== 0);
}

export function morse_ts_set_musical_position(
  slot: NativeInstanceSlot,
  stepIndex: number,
  stepSampleCursor: number,
  cycleCount: number,
  playingBankId: number,
  chainPosition: number
): void {
  morseSetMusicalPosition(
    slot.dsp,
    stepIndex,
    stepSampleCursor,
    cycleCount,
    playingBankId,
    chainPosition
  );
}

export function morse_ts_set_parameter(
  slot: NativeInstanceSlot,
  paramId: number,
  value: number
): void {
  const dsp = slot.dsp;
  const seq = dsp.sequencer;
  const id = paramId | 0;

  if (id === PARAM_BPM) {
    clockSetBpm(seq.clock, value);
  } else if (id === PARAM_DIVISION) {
    clockSetDivisionIndex(seq.clock, value | 0);
  } else if (id === PARAM_LENGTH) {
    sequencerSetLength(seq, value);
  } else if (id === PARAM_SWING) {
    clockSetSwing(seq.clock, value);
  } else if (id === PARAM_GATE) {
    const next = clamp(value, 0.01, 1.0);
    if (next !== seq._globalGate) {
      seq._globalGate = next;
      seq._preparedDirty = true;
    }
  } else if (id === PARAM_ATTACK_MS) {
    const next = clamp(value, 0.1, 150.0) * 0.001;
    if (next !== seq._attackSec) {
      seq._attackSec = next;
      seq._preparedDirty = true;
    }
  } else if (id === PARAM_RELEASE_MS) {
    const next = clamp(value, 0.1, 250.0) * 0.001;
    if (next !== seq._releaseSec) {
      seq._releaseSec = next;
      seq._preparedDirty = true;
    }
  } else if (id === PARAM_DEPTH) {
    setGainSmootherTarget(dsp._depthSmoother, clamp(value, 0.0, 1.0));
  } else if (id === PARAM_SHAPE) {
    morseSetShapeId(dsp, value | 0);
  } else if (id === PARAM_OUTPUT_DB) {
    setGainSmootherTarget(
      dsp._outputGainSmoother,
      dbToLinear(clamp(value, -24.0, 12.0))
    );
  } else if (id === PARAM_MIX) {
    setGainSmootherTarget(dsp._mixSmoother, clamp(value, 0.0, 1.0));
  } else if (id === PARAM_STEREO_MODE) {
    morseSetStereoModeId(dsp, value | 0);
  } else if (id === PARAM_STEREO_OFFSET) {
    seq.stereo._offsetSteps = Math.round(clamp(value, 0, MAX_STEPS - 1));
  } else if (id === PARAM_BYPASS) {
    morseSetBypass(dsp, value !== 0);
  } else if (id === PARAM_MONO_TO_STEREO) {
    dsp._monoToStereo = value !== 0;
  } else if (id === PARAM_CHAIN_MODE) {
    morseSetChainModeId(dsp, value | 0);
  } else if (id === PARAM_QUANTIZE_BANK_SWITCH) {
    seq._quantizeBankSwitch = value !== 0;
  } else if (id === PARAM_METERING_ENABLED) {
    morseSetMeteringModeId(dsp, value !== 0 ? 3 : 0);
  } else if (id === PARAM_METERING_MODE) {
    morseSetMeteringModeId(dsp, value | 0);
  }
}

export function morse_ts_set_step(
  slot: NativeInstanceSlot,
  bankIndex: number,
  channelIndex: number,
  stepIndex: number,
  enabled: number,
  tieToNext: number,
  level: number,
  ratchet: number,
  gateOverride: number
): void {
  const idx = stepIndex | 0;
  if (idx < 0 || idx >= MAX_STEPS) return;

  const bankId: 0 | 1 = (bankIndex | 0) === 1 ? 1 : 0;
  const chanId: 0 | 1 = (channelIndex | 0) === 1 ? 1 : 0;
  const packed =
    bankId === 1
      ? chanId === 1
        ? slot.tempBR
        : slot.tempBL
      : chanId === 1
        ? slot.tempAR
        : slot.tempAL;

  packed.enabled[idx] = enabled !== 0 ? 1 : 0;
  packed.tieToNext[idx] = tieToNext !== 0 ? 1 : 0;
  packed.level[idx] = level;
  packed.ratchet[idx] = ratchet | 0;
  packed.gateOverride[idx] = gateOverride;

  sequencerSetBankPackedById(slot.dsp.sequencer, bankId, chanId, packed);
}

export function morse_ts_clear_bank_channel(
  slot: NativeInstanceSlot,
  bankIndex: number,
  channelIndex: number
): void {
  const bankId: 0 | 1 = (bankIndex | 0) === 1 ? 1 : 0;
  const chanId: 0 | 1 = (channelIndex | 0) === 1 ? 1 : 0;
  const packed =
    bankId === 1
      ? chanId === 1
        ? slot.tempBR
        : slot.tempBL
      : chanId === 1
        ? slot.tempAR
        : slot.tempAL;

  for (let i = 0; i < MAX_STEPS; i++) {
    packed.enabled[i] = 0;
    packed.tieToNext[i] = 0;
    packed.level[i] = 1.0;
    packed.ratchet[i] = 1;
    packed.gateOverride[i] = -1.0;
  }
  sequencerSetBankPackedById(slot.dsp.sequencer, bankId, chanId, packed);
}

export function morse_ts_get_in_l(slot: NativeInstanceSlot): Float32Array {
  return slot.inL;
}

export function morse_ts_get_in_r(slot: NativeInstanceSlot): Float32Array {
  return slot.inR;
}

export function morse_ts_get_out_l(slot: NativeInstanceSlot): Float32Array {
  return slot.outL;
}

export function morse_ts_get_out_r(slot: NativeInstanceSlot): Float32Array {
  return slot.outR;
}

export function morse_ts_process(slot: NativeInstanceSlot, frames: number): void {
  const n = frames | 0;
  if (n <= 0 || n > slot.maxBlockFrames) return;
  morseProcessBlock(slot.dsp, slot.inL, slot.inR, slot.outL, slot.outR, n);
}

export function morse_ts_fill_telemetry(slot: NativeInstanceSlot): void {
  morseFillTelemetry(slot.dsp, slot.telemetry, slot.scopeL, slot.scopeR);
}

export function morse_ts_get_sample_rate(slot: NativeInstanceSlot): number {
  return slot.sampleRate;
}

export function morse_ts_get_current_step(slot: NativeInstanceSlot): number {
  return slot.dsp.sequencer.clock._currentStep;
}

export function morse_ts_get_step_sample_cursor(slot: NativeInstanceSlot): number {
  return slot.dsp.sequencer.clock._stepSampleCursor;
}

export function morse_ts_get_step_phase(slot: NativeInstanceSlot): number {
  return clockGetStepPhase(slot.dsp.sequencer.clock);
}

export function morse_ts_get_cycle_count(slot: NativeInstanceSlot): number {
  return slot.dsp.sequencer.clock._cycleCount;
}

export function morse_ts_get_playing_bank(slot: NativeInstanceSlot): number {
  return slot.dsp.sequencer._playingBank;
}

export function morse_ts_get_pending_bank(slot: NativeInstanceSlot): number {
  return slot.dsp.sequencer._pendingBank;
}

export function morse_ts_get_chain_position(slot: NativeInstanceSlot): number {
  return slot.dsp.sequencer._chainPosition;
}

export function morse_ts_get_cycle_progress(slot: NativeInstanceSlot): number {
  return clockGetCycleProgress(slot.dsp.sequencer.clock);
}

export function morse_ts_get_transport_state(slot: NativeInstanceSlot): number {
  return slot.dsp._transportStateId;
}

export function morse_ts_get_telemetry_in_peak_l(slot: NativeInstanceSlot): number {
  return slot.telemetry.inPeakL;
}

export function morse_ts_get_telemetry_in_peak_r(slot: NativeInstanceSlot): number {
  return slot.telemetry.inPeakR;
}

export function morse_ts_get_telemetry_out_peak_l(slot: NativeInstanceSlot): number {
  return slot.telemetry.outPeakL;
}

export function morse_ts_get_telemetry_out_peak_r(slot: NativeInstanceSlot): number {
  return slot.telemetry.outPeakR;
}

export function morse_ts_get_telemetry_in_rms_l(slot: NativeInstanceSlot): number {
  return slot.telemetry.inRmsL;
}

export function morse_ts_get_telemetry_in_rms_r(slot: NativeInstanceSlot): number {
  return slot.telemetry.inRmsR;
}

export function morse_ts_get_telemetry_out_rms_l(slot: NativeInstanceSlot): number {
  return slot.telemetry.outRmsL;
}

export function morse_ts_get_telemetry_out_rms_r(slot: NativeInstanceSlot): number {
  return slot.telemetry.outRmsR;
}

export function morse_ts_get_telemetry_env_l(slot: NativeInstanceSlot): number {
  return slot.telemetry.envL;
}

export function morse_ts_get_telemetry_env_r(slot: NativeInstanceSlot): number {
  return slot.telemetry.envR;
}

export function morse_ts_poc_smoke(): number {
  const slot = morse_ts_create_slot(48000, 128);
  morse_ts_set_parameter(slot, PARAM_BPM, 120);
  morse_ts_set_parameter(slot, PARAM_DIVISION, 4);
  morse_ts_set_parameter(slot, PARAM_LENGTH, 4);
  morse_ts_set_parameter(slot, PARAM_GATE, 0.75);
  morse_ts_set_parameter(slot, PARAM_ATTACK_MS, 1.0);
  morse_ts_set_parameter(slot, PARAM_RELEASE_MS, 1.0);
  morse_ts_set_parameter(slot, PARAM_DEPTH, 1.0);
  morse_ts_set_parameter(slot, PARAM_MIX, 1.0);
  morse_ts_set_step(slot, 0, 0, 0, 1, 1, 1.0, 1, -1);
  morse_ts_set_step(slot, 0, 0, 1, 1, 0, 1.0, 1, -1);
  morse_ts_play(slot);
  morse_ts_snap_smoothers(slot);

  const inL = slot.inL;
  const inR = slot.inR;
  const outL = slot.outL;

  for (let i = 0; i < 128; i++) {
    inL[i] = 1.0;
    inR[i] = 1.0;
  }

  let acc = 0.0;
  let remaining = 12000;
  while (remaining > 0) {
    const n = remaining < 128 ? remaining : 128;
    morse_ts_process(slot, n);
    for (let i = 0; i < n; i++) {
      acc += outL[i];
    }
    remaining -= n;
  }

  return acc;
}

export const morseNativeApi = {
  createSlot: morse_ts_create_slot,
  reset: morse_ts_reset,
  restart: morse_ts_restart,
  play: morse_ts_play,
  pause: morse_ts_pause,
  stop: morse_ts_stop,
  panic: morse_ts_panic,
  releasePanic: morse_ts_release_panic,
  snapSmoothers: morse_ts_snap_smoothers,
  selectBank: morse_ts_select_bank,
  setMusicalPosition: morse_ts_set_musical_position,
  setParameter: morse_ts_set_parameter,
  setStep: morse_ts_set_step,
  clearBankChannel: morse_ts_clear_bank_channel,
  getInL: morse_ts_get_in_l,
  getInR: morse_ts_get_in_r,
  getOutL: morse_ts_get_out_l,
  getOutR: morse_ts_get_out_r,
  process: morse_ts_process,
  fillTelemetry: morse_ts_fill_telemetry,
  getSampleRate: morse_ts_get_sample_rate,
  getCurrentStep: morse_ts_get_current_step,
  getStepSampleCursor: morse_ts_get_step_sample_cursor,
  getStepPhase: morse_ts_get_step_phase,
  getCycleCount: morse_ts_get_cycle_count,
  getPlayingBank: morse_ts_get_playing_bank,
  getPendingBank: morse_ts_get_pending_bank,
  getChainPosition: morse_ts_get_chain_position,
  getCycleProgress: morse_ts_get_cycle_progress,
  getTransportState: morse_ts_get_transport_state,
  getTelemetryInPeakL: morse_ts_get_telemetry_in_peak_l,
  getTelemetryInPeakR: morse_ts_get_telemetry_in_peak_r,
  getTelemetryOutPeakL: morse_ts_get_telemetry_out_peak_l,
  getTelemetryOutPeakR: morse_ts_get_telemetry_out_peak_r,
  getTelemetryInRmsL: morse_ts_get_telemetry_in_rms_l,
  getTelemetryInRmsR: morse_ts_get_telemetry_in_rms_r,
  getTelemetryOutRmsL: morse_ts_get_telemetry_out_rms_l,
  getTelemetryOutRmsR: morse_ts_get_telemetry_out_rms_r,
  getTelemetryEnvL: morse_ts_get_telemetry_env_l,
  getTelemetryEnvR: morse_ts_get_telemetry_env_r,
  pocSmoke: morse_ts_poc_smoke,
};

const __morseKeepAlive = new Uint8Array(0);
if (__morseKeepAlive.length > 0) {
  const s = morseNativeApi.createSlot(48000, 128);
  morseNativeApi.setParameter(s, 0, 120);
  morseNativeApi.setStep(s, 0, 0, 0, 1, 0, 1, 1, -1);
  morseNativeApi.clearBankChannel(s, 0, 0);
  morseNativeApi.selectBank(s, 0, 1);
  morseNativeApi.setMusicalPosition(s, 0, 0, 0, 0, 0);
  morseNativeApi.play(s);
  morseNativeApi.pause(s);
  morseNativeApi.stop(s);
  morseNativeApi.restart(s);
  morseNativeApi.reset(s);
  morseNativeApi.panic(s);
  morseNativeApi.releasePanic(s);
  morseNativeApi.snapSmoothers(s);
  const inL = morseNativeApi.getInL(s);
  const inR = morseNativeApi.getInR(s);
  const outL = morseNativeApi.getOutL(s);
  const outR = morseNativeApi.getOutR(s);
  inL[0] = 1.0;
  inR[0] = 1.0;
  morseNativeApi.process(s, 1);
  morseNativeApi.fillTelemetry(s);
  const sink =
    morseNativeApi.getSampleRate(s) +
    morseNativeApi.getCurrentStep(s) +
    morseNativeApi.getStepSampleCursor(s) +
    morseNativeApi.getStepPhase(s) +
    morseNativeApi.getCycleCount(s) +
    morseNativeApi.getPlayingBank(s) +
    morseNativeApi.getPendingBank(s) +
    morseNativeApi.getChainPosition(s) +
    morseNativeApi.getCycleProgress(s) +
    morseNativeApi.getTransportState(s) +
    morseNativeApi.getTelemetryInPeakL(s) +
    morseNativeApi.getTelemetryInPeakR(s) +
    morseNativeApi.getTelemetryOutPeakL(s) +
    morseNativeApi.getTelemetryOutPeakR(s) +
    morseNativeApi.getTelemetryInRmsL(s) +
    morseNativeApi.getTelemetryInRmsR(s) +
    morseNativeApi.getTelemetryOutRmsL(s) +
    morseNativeApi.getTelemetryOutRmsR(s) +
    morseNativeApi.getTelemetryEnvL(s) +
    morseNativeApi.getTelemetryEnvR(s) +
    morseNativeApi.pocSmoke() +
    outL[0] +
    outR[0];
  console.log(sink);
}
