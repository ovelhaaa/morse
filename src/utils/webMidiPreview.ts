/**
 * MORSE M3.2 — Web Preview MIDI Router, Performance Lock & JSON Preset/Profile Helpers
 *
 * IMPORTANT HONESTY NOTE:
 * This module runs ONLY in the Web Preview harness (NativeEditorPreview.tsx).
 * Web MIDI API in the browser does NOT prove REAPER VST3 MIDI functionality.
 * The real VST3 plugin uses Steinberg VST3 SDK 3.8.1 (IMidiMapping, IMidiLearn,
 * addEventInput, IUnitInfo::getUnitByBus) implemented in plugin/common/midi/* and
 * plugin/vst3/Morse{Processor,Controller}.cpp.
 */

import {
  MorseMiniState,
  NUM_FACTORY_PRESETS,
  VST3_PARAM_ATTACK_MS,
  VST3_PARAM_BPM,
  VST3_PARAM_BYPASS,
  VST3_PARAM_CHAIN,
  VST3_PARAM_DEPTH,
  VST3_PARAM_DIVISION,
  VST3_PARAM_FACTORY_PRESET,
  VST3_PARAM_GATE,
  VST3_PARAM_MIX,
  VST3_PARAM_OUTPUT_DB,
  VST3_PARAM_PATTERN,
  VST3_PARAM_QUANTIZE,
  VST3_PARAM_RELEASE_MS,
  VST3_PARAM_SHAPE,
  VST3_PARAM_STEPS,
  VST3_PARAM_STEREO_MODE,
  VST3_PARAM_STEREO_OFFSET,
  VST3_PARAM_SWING,
  VST3_PARAM_SYNC,
} from '../../experiments/geastack-ui/src/core/MorseMiniState';
import {
  LEARN_ARMED,
  MAX_MIDI_SLOTS,
  MIDI_ACTION_NEXT_PRESET,
  MIDI_ACTION_PREV_PRESET,
  MIDI_ACTION_RESTART_PATTERN,
  MIDI_ACTION_SELECT_BANK_A,
  MIDI_ACTION_SELECT_BANK_B,
  MIDI_ACTION_SET_BYPASS_OFF,
  MIDI_ACTION_SET_BYPASS_ON,
  MIDI_ACTION_TAP_TEMPO,
  MIDI_ACTION_TOGGLE_BANK_AB,
  MIDI_ACTION_TOGGLE_BYPASS,
  MIDI_ACTION_TOGGLE_PERF_MODE,
  MIDI_ACTION_TOGGLE_QUANTIZE,
  MIDI_ACTION_TOGGLE_SYNC,
  MIDI_MODE_ABSOLUTE,
  MIDI_MODE_DIRECT,
  MIDI_MODE_MOMENTARY,
  MIDI_MODE_TOGGLE,
  MIDI_MODE_TRIGGER,
  MIDI_SRC_MIDI_CONTROLLER,
  MIDI_SRC_PROGRAM_CHANGE,
  MIDI_SRC_SIMULATED_TEST,
  MIDI_TARGET_ACTION,
  MIDI_TARGET_PARAMETER,
  PERF_LOCK_BPM,
  PERF_LOCK_BYPASS,
  PERF_LOCK_DEPTH,
  PERF_LOCK_DIVISION,
  PERF_LOCK_MIX,
  PERF_LOCK_OUTPUT,
  PERF_LOCK_SYNC,
  isReservedMidiCc,
  mapMidiNormalizedTs,
} from '../../experiments/geastack-ui/src/midi/MorseMidiModel';
import { FACTORY_PRESETS } from '../presets/factoryPresets';
import { EnvelopeShape, StereoMode, Step } from '../dsp/DspTypes';

const SHAPE_NAMES: EnvelopeShape[] = ['linear', 'smooth', 'exponential', 'optical'];
const STEREO_NAMES: StereoMode[] = ['linked', 'offset', 'inverse', 'independent'];
const DIVISION_NAMES = [
  '1/1', '1/2', '1/4', '1/8', '1/16', '1/32', '1/64',
  '1/4T', '1/8T', '1/16T', '1/32T', '1/4D', '1/8D', '1/16D',
];
const CHAIN_NAMES = ['A', 'B', 'AB', 'AABB', 'AAAB', 'ABBA'];

export interface WebMidiSlotRuntime {
  prevPressed: boolean;
  lastRawVal: number;
  pickupCaught: boolean;
}

export interface WebMidiRouterRuntime {
  slots: WebMidiSlotRuntime[];
  tapTimesMs: number[];
}

export function createWebMidiRouterRuntime(): WebMidiRouterRuntime {
  const slots: WebMidiSlotRuntime[] = [];
  for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
    slots.push({ prevPressed: false, lastRawVal: -1, pickupCaught: true });
  }
  return { slots, tapTimesMs: [] };
}

export function resetWebMidiPickupRuntime(rt: WebMidiRouterRuntime): void {
  for (let i = 0; i < rt.slots.length; i++) {
    rt.slots[i].pickupCaught = false;
  }
}

export function getUiParamNormalized(uiState: MorseMiniState, paramId: number): number {
  switch (paramId) {
    case VST3_PARAM_BYPASS: return uiState.bypass !== 0 ? 1 : 0;
    case VST3_PARAM_SYNC: return uiState.syncEnabled !== 0 ? 1 : 0;
    case VST3_PARAM_BPM: return (uiState.bpm - 30) / 270;
    case VST3_PARAM_DIVISION: return uiState.divisionIndex / 13;
    case VST3_PARAM_STEPS: return (uiState.activeLength - 1) / 31;
    case VST3_PARAM_GATE: return uiState.gate;
    case VST3_PARAM_ATTACK_MS: return uiState.attackNorm;
    case VST3_PARAM_RELEASE_MS: return uiState.releaseNorm;
    case VST3_PARAM_DEPTH: return uiState.depth;
    case VST3_PARAM_SHAPE: return uiState.shapeId / 3;
    case VST3_PARAM_SWING: return uiState.swing;
    case VST3_PARAM_MIX: return uiState.mix;
    case VST3_PARAM_OUTPUT_DB: return uiState.outputNorm;
    case VST3_PARAM_STEREO_MODE: return uiState.stereoMode / 3;
    case VST3_PARAM_STEREO_OFFSET: return uiState.stereoOffset / 31;
    case VST3_PARAM_PATTERN: return uiState.selectedBank === 1 ? 1 : 0;
    case VST3_PARAM_CHAIN: return uiState.chainMode / 5;
    case VST3_PARAM_QUANTIZE: return uiState.quantize !== 0 ? 1 : 0;
    case VST3_PARAM_FACTORY_PRESET: return uiState.presetIndex / 15;
    default: return 0;
  }
}

/**
 * Sync a factory preset into MorseMiniState while honoring M3.2 Performance Lock flags!
 */
export function syncFactoryPresetWithPerfLock(
  uiState: MorseMiniState,
  presetIdx: number,
  respectPerfLock: boolean
): void {
  const safeIdx = Math.max(0, Math.min(FACTORY_PRESETS.length - 1, presetIdx));
  const preset = FACTORY_PRESETS[safeIdx];
  const p = preset.params;
  const lockMask = respectPerfLock ? uiState.midi.perfLockMask : 0;

  if ((lockMask & PERF_LOCK_BPM) === 0) {
    uiState.setHostParameter(VST3_PARAM_BPM, (p.bpm - 30) / 270);
  }
  if ((lockMask & PERF_LOCK_DIVISION) === 0) {
    uiState.setHostParameter(
      VST3_PARAM_DIVISION,
      Math.max(0, DIVISION_NAMES.indexOf(p.division)) / 13
    );
  }
  uiState.setHostParameter(VST3_PARAM_STEPS, (p.length - 1) / 31);
  uiState.setHostParameter(VST3_PARAM_SWING, (p.swing - 0.5) / 0.25);
  uiState.setHostParameter(VST3_PARAM_GATE, (p.gate - 0.01) / 0.99);
  uiState.setHostParameter(
    VST3_PARAM_ATTACK_MS,
    Math.log(p.attackMs / 0.1) / Math.log(150 / 0.1)
  );
  uiState.setHostParameter(
    VST3_PARAM_RELEASE_MS,
    Math.log(p.releaseMs / 0.1) / Math.log(250 / 0.1)
  );
  if ((lockMask & PERF_LOCK_DEPTH) === 0) {
    uiState.setHostParameter(VST3_PARAM_DEPTH, p.depth);
  }
  uiState.setHostParameter(VST3_PARAM_SHAPE, Math.max(0, SHAPE_NAMES.indexOf(p.shape)) / 3);
  if ((lockMask & PERF_LOCK_MIX) === 0) {
    uiState.setHostParameter(VST3_PARAM_MIX, p.mix);
  }
  if ((lockMask & PERF_LOCK_OUTPUT) === 0) {
    uiState.setHostParameter(VST3_PARAM_OUTPUT_DB, (p.outputDb + 24) / 36);
  }
  // Note: Sync and Bypass are preserved if locked (or kept at current state since factory presets don't force bypass on)
  if ((lockMask & PERF_LOCK_SYNC) === 0) {
    // Factory preset keeps current sync mode unless explicitly unlocked
  }
  if ((lockMask & PERF_LOCK_BYPASS) === 0) {
    // Keep bypass untouched on preset load unless explicitly altered
  }
  uiState.setHostParameter(
    VST3_PARAM_STEREO_MODE,
    Math.max(0, STEREO_NAMES.indexOf(p.stereoMode)) / 3
  );
  uiState.setHostParameter(VST3_PARAM_STEREO_OFFSET, p.stereoOffset / 31);
  uiState.setHostParameter(VST3_PARAM_CHAIN, Math.max(0, CHAIN_NAMES.indexOf(p.chainMode)) / 5);
  uiState.setHostParameter(VST3_PARAM_QUANTIZE, p.quantizeBankSwitch ? 1 : 0);
  uiState.setHostParameter(VST3_PARAM_FACTORY_PRESET, safeIdx / 15);

  const syncArr = (bank: number, ch: number, steps: Step[]) => {
    for (let i = 0; i < 32; i++) {
      const s = steps[i];
      if (!s) continue;
      uiState.syncStepRaw(
        bank,
        ch,
        i,
        s.enabled ? 1 : 0,
        s.tieToNext ? 1 : 0,
        s.ratchet,
        s.level,
        s.gateOverride === null ? -1 : s.gateOverride
      );
    }
  };
  syncArr(0, 0, preset.patterns.A.L);
  syncArr(0, 1, preset.patterns.A.R);
  syncArr(1, 0, preset.patterns.B.L);
  syncArr(1, 1, preset.patterns.B.R);
  uiState.markFullDirty();
}

export interface MidiDispatchResult {
  paramsChanged: boolean;
  presetLoaded: boolean;
  bankSelected: number; // -1 none, 0=A, 1=B
  restartRequested: boolean;
  learnCaptured: boolean;
  statusNote: string;
}

/**
 * Route an incoming MIDI CC message (from Web MIDI API or Virtual Controller)
 * through uiState.midi with identical semantics to plugin/common/midi/MorseMidiRouter.h.
 */
export function processWebPreviewMidiCc(
  uiState: MorseMiniState,
  rt: WebMidiRouterRuntime,
  channel1To16: number,
  cc: number,
  value0To127: number,
  isSimulated: boolean,
  nowMs: number
): MidiDispatchResult {
  const res: MidiDispatchResult = {
    paramsChanged: false,
    presetLoaded: false,
    bankSelected: -1,
    restartRequested: false,
    learnCaptured: false,
    statusNote: '',
  };

  const m = uiState.midi;
  const ch = Math.max(1, Math.min(16, channel1To16 | 0));
  const ccNum = Math.max(0, Math.min(127, cc | 0));
  const val = Math.max(0, Math.min(127, value0To127 | 0));
  const src = isSimulated ? MIDI_SRC_SIMULATED_TEST : MIDI_SRC_MIDI_CONTROLLER;

  // 1. Live MIDI Learn takes precedence (even if global filter is set, rejects CC 120..127)
  if (m.learnStatus === LEARN_ARMED) {
    if (isReservedMidiCc(ccNum)) {
      m.applyLearnCapture(ch, ccNum);
      m.pushMonitorEntry(src, ch, ccNum, val, 0, 0, val / 127, 0);
      uiState.markFullDirty();
      res.statusNote = `Rejected reserved MIDI CC ${ccNum} (120-127 are Channel Mode messages).`;
      return res;
    }
    if (m.applyLearnCapture(ch, ccNum)) {
      m.hostLiveLearnSeen = 1;
      m.pushMonitorEntry(src, ch, ccNum, val, m.learnTargetKind, m.learnTargetId, val / 127, 0);
      uiState.markFullDirty();
      res.learnCaptured = true;
      res.statusNote = `MIDI Learn captured CH ${ch} CC ${ccNum}.`;
      return res;
    }
  }

  if (m.midiEnabled === 0) {
    res.statusNote = 'MIDI processing is disabled.';
    return res;
  }
  if (isReservedMidiCc(ccNum)) {
    m.pushMonitorEntry(src, ch, ccNum, val, 0, 0, val / 127, 0);
    uiState.markFullDirty();
    res.statusNote = `Ignored reserved CC ${ccNum} (120-127).`;
    return res;
  }
  if (m.channelFilter !== 0 && m.channelFilter !== ch) {
    return res;
  }

  const rawNorm = val / 127;
  let matchedAny = false;

  for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
    if (m.slotEnabled[i] === 0) continue;
    if (m.slotCc[i] !== ccNum) continue;
    if (m.slotChannel[i] !== 0 && m.slotChannel[i] !== ch) continue;

    matchedAny = true;
    const kind = m.slotTargetKind[i];
    const targetId = m.slotTargetId[i];
    const mode = m.slotMode[i];
    const sRt = rt.slots[i];

    // Parameter target (Direct / Absolute / Toggle / Momentary / Trigger — mirrors MorseMidiRouter.h)
    if (kind === MIDI_TARGET_PARAMETER) {
      const curNorm = getUiParamNormalized(uiState, targetId);
      const minV = m.slotMinNorm[i];
      const maxV = m.slotMaxNorm[i];

      if (mode === MIDI_MODE_TOGGLE || mode === MIDI_MODE_MOMENTARY || mode === MIDI_MODE_TRIGGER) {
        const pressed = val >= 64;
        const risingEdge = pressed && !sRt.prevPressed;
        const isDuplicate = val === sRt.lastRawVal;
        sRt.lastRawVal = val;
        sRt.prevPressed = pressed;

        let outNorm = curNorm;
        let emit = false;
        if (mode === MIDI_MODE_TOGGLE) {
          if (risingEdge && !isDuplicate) {
            const mid = 0.5 * (minV + maxV);
            outNorm = curNorm >= mid ? minV : maxV;
            emit = true;
          }
        } else if (mode === MIDI_MODE_MOMENTARY) {
          if (!isDuplicate) {
            outNorm = pressed ? (m.slotInvert[i] !== 0 ? minV : maxV) : (m.slotInvert[i] !== 0 ? maxV : minV);
            emit = true;
          }
        } else if (mode === MIDI_MODE_TRIGGER) {
          if (risingEdge && !isDuplicate) {
            outNorm = maxV;
            emit = true;
          }
        }

        if (!emit) {
          m.pushMonitorEntry(src, ch, ccNum, val, kind, targetId, curNorm, 0);
          res.statusNote = `CH ${ch} CC ${ccNum} = ${val} (release/duplicate ignored).`;
          continue;
        }
        uiState.setHostParameter(targetId, outNorm);
        if (targetId === VST3_PARAM_PATTERN) {
          res.bankSelected = outNorm >= 0.5 ? 1 : 0;
        }
        m.pushMonitorEntry(src, ch, ccNum, val, kind, targetId, outNorm, 0);
        res.paramsChanged = true;
        res.statusNote = `CH ${ch} CC ${ccNum} = ${val} -> Param ${targetId} (${Math.round(outNorm * 100)}%)`;
        continue;
      }

      const mapped = mapMidiNormalizedTs(
        rawNorm,
        m.slotCurve[i],
        m.slotInvert[i],
        minV,
        maxV
      );

      // Pickup / Soft Takeover
      if (
        m.slotPickup[i] !== 0 &&
        (mode === MIDI_MODE_DIRECT || mode === MIDI_MODE_ABSOLUTE)
      ) {
        if (!sRt.pickupCaught) {
          if (Math.abs(mapped - curNorm) <= 0.035) {
            sRt.pickupCaught = true;
          } else {
            m.pushMonitorEntry(src, ch, ccNum, val, kind, targetId, mapped, 1);
            uiState.markFullDirty();
            res.statusNote = `CC ${ccNum} waiting for Pickup takeover (${Math.round(mapped * 100)}% -> ${Math.round(curNorm * 100)}%).`;
            continue;
          }
        }
      }

      uiState.setHostParameter(targetId, mapped);
      m.pushMonitorEntry(src, ch, ccNum, val, kind, targetId, mapped, 0);
      res.paramsChanged = true;
      res.statusNote = `CH ${ch} CC ${ccNum} = ${val} -> Param ${targetId} (${Math.round(mapped * 100)}%)`;
      continue;
    }

    // Discrete action (footswitch)
    if (kind === MIDI_TARGET_ACTION) {
      const pressed = val >= 64;
      const risingEdge = pressed && !sRt.prevPressed;
      const isDuplicate = val === sRt.lastRawVal;
      sRt.lastRawVal = val;
      sRt.prevPressed = pressed;

      let fire = false;
      if (mode === MIDI_MODE_TOGGLE || mode === MIDI_MODE_TRIGGER) {
        fire = risingEdge && !isDuplicate;
      } else if (mode === MIDI_MODE_MOMENTARY) {
        fire = !isDuplicate;
      } else {
        fire = risingEdge;
      }

      m.pushMonitorEntry(src, ch, ccNum, val, kind, targetId, rawNorm, 0);
      if (!fire) {
        res.statusNote = `CH ${ch} CC ${ccNum} = ${val} (release/duplicate ignored).`;
        continue;
      }

      if (targetId === MIDI_ACTION_TOGGLE_BYPASS) {
        const nextByp = mode === MIDI_MODE_MOMENTARY ? (pressed ? 1 : 0) : uiState.bypass !== 0 ? 0 : 1;
        uiState.setHostParameter(VST3_PARAM_BYPASS, nextByp);
        res.paramsChanged = true;
      } else if (targetId === MIDI_ACTION_SET_BYPASS_ON) {
        uiState.setHostParameter(VST3_PARAM_BYPASS, 1);
        res.paramsChanged = true;
      } else if (targetId === MIDI_ACTION_SET_BYPASS_OFF) {
        uiState.setHostParameter(VST3_PARAM_BYPASS, 0);
        res.paramsChanged = true;
      } else if (targetId === MIDI_ACTION_SELECT_BANK_A) {
        uiState.setHostParameter(VST3_PARAM_PATTERN, 0);
        res.bankSelected = 0;
        res.paramsChanged = true;
      } else if (targetId === MIDI_ACTION_SELECT_BANK_B) {
        uiState.setHostParameter(VST3_PARAM_PATTERN, 1);
        res.bankSelected = 1;
        res.paramsChanged = true;
      } else if (targetId === MIDI_ACTION_TOGGLE_BANK_AB) {
        const nextBank = uiState.selectedBank === 1 ? 0 : 1;
        uiState.setHostParameter(VST3_PARAM_PATTERN, nextBank);
        res.bankSelected = nextBank;
        res.paramsChanged = true;
      } else if (targetId === MIDI_ACTION_NEXT_PRESET) {
        const nextIdx = (uiState.presetIndex + 1) % NUM_FACTORY_PRESETS;
        syncFactoryPresetWithPerfLock(uiState, nextIdx, true);
        resetWebMidiPickupRuntime(rt);
        res.presetLoaded = true;
        res.paramsChanged = true;
      } else if (targetId === MIDI_ACTION_PREV_PRESET) {
        const prevIdx = (uiState.presetIndex - 1 + NUM_FACTORY_PRESETS) % NUM_FACTORY_PRESETS;
        syncFactoryPresetWithPerfLock(uiState, prevIdx, true);
        resetWebMidiPickupRuntime(rt);
        res.presetLoaded = true;
        res.paramsChanged = true;
      } else if (targetId === MIDI_ACTION_TAP_TEMPO) {
        const taps = rt.tapTimesMs;
        if (taps.length > 0 && nowMs - taps[taps.length - 1] > 2200) {
          taps.length = 0;
        }
        taps.push(nowMs);
        if (taps.length > 5) taps.shift();
        if (taps.length >= 2) {
          let sum = 0;
          for (let k = 1; k < taps.length; k++) sum += taps[k] - taps[k - 1];
          const avgMs = sum / (taps.length - 1);
          if (avgMs > 10) {
            const bpm = Math.max(30, Math.min(300, Math.round((60000 / avgMs) * 10) / 10));
            uiState.setHostParameter(VST3_PARAM_BPM, (bpm - 30) / 270);
            res.paramsChanged = true;
          }
        }
      } else if (targetId === MIDI_ACTION_RESTART_PATTERN) {
        res.restartRequested = true;
      } else if (targetId === MIDI_ACTION_TOGGLE_SYNC) {
        uiState.setHostParameter(VST3_PARAM_SYNC, uiState.syncEnabled !== 0 ? 0 : 1);
        res.paramsChanged = true;
      } else if (targetId === MIDI_ACTION_TOGGLE_QUANTIZE) {
        uiState.setHostParameter(VST3_PARAM_QUANTIZE, uiState.quantize !== 0 ? 0 : 1);
        res.paramsChanged = true;
      } else if (targetId === MIDI_ACTION_TOGGLE_PERF_MODE) {
        m.performanceMode = m.performanceMode !== 0 ? 0 : 1;
        res.paramsChanged = true;
      }
      res.statusNote = `CH ${ch} CC ${ccNum} = ${val} -> Action #${targetId}`;
    }
  }

  if (!matchedAny) {
    m.pushMonitorEntry(src, ch, ccNum, val, 0, 0, rawNorm, 0);
    res.statusNote = `CH ${ch} CC ${ccNum} = ${val} (unassigned).`;
  }
  uiState.markFullDirty();
  return res;
}

export function processWebPreviewProgramChange(
  uiState: MorseMiniState,
  rt: WebMidiRouterRuntime,
  channel1To16: number,
  program0To127: number
): MidiDispatchResult {
  const res: MidiDispatchResult = {
    paramsChanged: false,
    presetLoaded: false,
    bankSelected: -1,
    restartRequested: false,
    learnCaptured: false,
    statusNote: '',
  };
  const m = uiState.midi;
  const ch = Math.max(1, Math.min(16, channel1To16 | 0));
  const pgm = Math.max(0, Math.min(127, program0To127 | 0));

  if (m.midiEnabled === 0 || m.programChangeEnabled === 0) {
    res.statusNote = 'Program Change disabled.';
    return res;
  }
  if (m.channelFilter !== 0 && m.channelFilter !== ch) {
    return res;
  }

  if (pgm >= NUM_FACTORY_PRESETS) {
    m.pushMonitorEntry(MIDI_SRC_PROGRAM_CHANGE, ch, -1, pgm, 0, 0, 0, 0);
    uiState.markFullDirty();
    res.statusNote = `Program Change ${pgm} ignored (valid factory range 0..15).`;
    return res;
  }

  syncFactoryPresetWithPerfLock(uiState, pgm, true);
  resetWebMidiPickupRuntime(rt);
  m.pushMonitorEntry(
    MIDI_SRC_PROGRAM_CHANGE,
    ch,
    -1,
    pgm,
    MIDI_TARGET_PARAMETER,
    VST3_PARAM_FACTORY_PRESET,
    pgm / 15,
    0
  );
  uiState.markFullDirty();
  res.presetLoaded = true;
  res.paramsChanged = true;
  res.statusNote = `Program Change ${pgm} -> Factory Preset #${pgm + 1}`;
  return res;
}

/**
 * Export active MIDI profile as `.morsemidi` JSON (matches plugin/common/midi/MorseMidiProfile.h).
 */
export function exportMorseMidiProfileJson(uiState: MorseMiniState): string {
  const m = uiState.midi;
  const slots = [];
  for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
    if (m.slotEnabled[i] === 0) continue;
    slots.push({
      slot: i,
      enabled: true,
      channel: m.slotChannel[i],
      cc: m.slotCc[i],
      targetKind: m.slotTargetKind[i],
      targetId: m.slotTargetId[i],
      mode: m.slotMode[i],
      curve: m.slotCurve[i],
      invert: m.slotInvert[i] !== 0,
      pickup: m.slotPickup[i] !== 0,
      minNorm: Number(m.slotMinNorm[i].toFixed(4)),
      maxNorm: Number(m.slotMaxNorm[i].toFixed(4)),
    });
  }
  return JSON.stringify(
    {
      schema: 'morse.midi.profile',
      format: 'morsemidi',
      formatVersion: 1,
      pluginVersion: '0.3.2.1',
      activeProfileId: m.activeProfileId,
      midiEnabled: m.midiEnabled !== 0,
      programChangeEnabled: m.programChangeEnabled !== 0,
      channelFilter: m.channelFilter,
      slots,
    },
    null,
    2
  );
}

/**
 * Validate and import `.morsemidi` JSON into MorseMiniState.
 * Accepts both canonical C++ (`schema: "morse.midi.profile"`) and Web (`format: "morsemidi"`).
 */
export function importMorseMidiProfileJson(uiState: MorseMiniState, jsonText: string): string {
  const parsed = JSON.parse(jsonText);
  const validFormat =
    parsed &&
    (parsed.schema === 'morse.midi.profile' || parsed.format === 'morsemidi') &&
    (parsed.formatVersion === 1 || parsed.version === 1) &&
    Array.isArray(parsed.slots);
  if (!validFormat) {
    throw new Error('Invalid .morsemidi file (expected schema="morse.midi.profile" or format="morsemidi").');
  }
  const m = uiState.midi;
  m.clearAllSlots();
  m.midiEnabled = parsed.midiEnabled === false ? 0 : 1;
  m.programChangeEnabled = parsed.programChangeEnabled === false ? 0 : 1;
  m.channelFilter = Math.max(0, Math.min(16, Number(parsed.channelFilter) || 0));
  let loaded = 0;
  for (let i = 0; i < parsed.slots.length && loaded < MAX_MIDI_SLOTS; i++) {
    const s = parsed.slots[i];
    if (!s || typeof s.cc !== 'number' || s.cc < 0 || s.cc > 119) continue;
    m.setSlot(
      loaded,
      s.enabled === false ? 0 : 1,
      Number(s.channel) || 0,
      s.cc | 0,
      Number(s.targetKind) || 0,
      Number(s.targetId) || 0,
      Number(s.mode) || 0,
      Number(s.curve) || 0,
      s.invert ? 1 : 0,
      s.pickup ? 1 : 0,
      typeof s.minNorm === 'number' ? s.minNorm : 0,
      typeof s.maxNorm === 'number' ? s.maxNorm : 1
    );
    loaded++;
  }
  uiState.markFullDirty();
  return `Imported .morsemidi profile (${loaded} active CC slots).`;
}

/**
 * Export current state as `.morsepreset` JSON (matches plugin/common/MorseUserPreset.h).
 */
export function exportMorseUserPresetJson(uiState: MorseMiniState, name: string): string {
  const dumpBank = (bank: number, ch: number) => {
    const out = [];
    const base = uiState.channelBaseOffset(bank, ch);
    for (let i = 0; i < 32; i++) {
      const idx = base + i;
      out.push({
        enabled: uiState.stepEnabled[idx] !== 0,
        tieToNext: uiState.stepTie[idx] !== 0,
        ratchet: uiState.stepRatchet[idx],
        level: Number(uiState.stepLevel[idx].toFixed(4)),
        gateOverride: uiState.stepGateOverride[idx] < 0 ? null : Number(uiState.stepGateOverride[idx].toFixed(4)),
      });
    }
    return out;
  };
  return JSON.stringify(
    {
      schema: 'morse.preset',
      format: 'morsepreset',
      formatVersion: 1,
      pluginVersion: '0.3.2.1',
      name: name || 'MORSE User Preset',
      category: 'User',
      params: {
        bpm: Number(uiState.internalBpm.toFixed(2)),
        divisionIndex: uiState.divisionIndex,
        length: uiState.activeLength,
        gateNorm: Number(uiState.gate.toFixed(4)),
        attackNorm: Number(uiState.attackNorm.toFixed(4)),
        releaseNorm: Number(uiState.releaseNorm.toFixed(4)),
        depth: Number(uiState.depth.toFixed(4)),
        shapeId: uiState.shapeId,
        swingNorm: Number(uiState.swing.toFixed(4)),
        mix: Number(uiState.mix.toFixed(4)),
        outputNorm: Number(uiState.outputNorm.toFixed(4)),
        stereoMode: uiState.stereoMode,
        stereoOffset: uiState.stereoOffset,
        selectedBank: uiState.selectedBank,
        chainMode: uiState.chainMode,
        quantize: uiState.quantize !== 0,
      },
      patterns: {
        A: { L: dumpBank(0, 0), R: dumpBank(0, 1) },
        B: { L: dumpBank(1, 0), R: dumpBank(1, 1) },
      },
    },
    null,
    2
  );
}

/**
 * Validate and import `.morsepreset` JSON into MorseMiniState (respecting Performance Lock).
 * Accepts both canonical (`schema: "morse.preset"`) and Web (`format: "morsepreset"`).
 */
export function importMorseUserPresetJson(uiState: MorseMiniState, jsonText: string): string {
  const parsed = JSON.parse(jsonText);
  const validFormat =
    parsed &&
    (parsed.schema === 'morse.preset' || parsed.format === 'morsepreset') &&
    (parsed.formatVersion === 1 || parsed.version === 1) &&
    parsed.params;
  if (!validFormat) {
    throw new Error('Invalid .morsepreset file (expected schema="morse.preset" or format="morsepreset").');
  }
  const p = parsed.params;
  const lockMask = uiState.midi.perfLockMask;
  if ((lockMask & PERF_LOCK_BPM) === 0 && typeof p.bpm === 'number') {
    uiState.setHostParameter(VST3_PARAM_BPM, (p.bpm - 30) / 270);
  }
  if ((lockMask & PERF_LOCK_DIVISION) === 0 && typeof p.divisionIndex === 'number') {
    uiState.setHostParameter(VST3_PARAM_DIVISION, p.divisionIndex / 13);
  }
  if (typeof p.length === 'number') uiState.setHostParameter(VST3_PARAM_STEPS, (p.length - 1) / 31);
  if (typeof p.gateNorm === 'number') uiState.setHostParameter(VST3_PARAM_GATE, p.gateNorm);
  if (typeof p.attackNorm === 'number') uiState.setHostParameter(VST3_PARAM_ATTACK_MS, p.attackNorm);
  if (typeof p.releaseNorm === 'number') uiState.setHostParameter(VST3_PARAM_RELEASE_MS, p.releaseNorm);
  if ((lockMask & PERF_LOCK_DEPTH) === 0 && typeof p.depth === 'number') {
    uiState.setHostParameter(VST3_PARAM_DEPTH, p.depth);
  }
  if (typeof p.shapeId === 'number') uiState.setHostParameter(VST3_PARAM_SHAPE, p.shapeId / 3);
  if (typeof p.swingNorm === 'number') uiState.setHostParameter(VST3_PARAM_SWING, p.swingNorm);
  if ((lockMask & PERF_LOCK_MIX) === 0 && typeof p.mix === 'number') {
    uiState.setHostParameter(VST3_PARAM_MIX, p.mix);
  }
  if ((lockMask & PERF_LOCK_OUTPUT) === 0 && typeof p.outputNorm === 'number') {
    uiState.setHostParameter(VST3_PARAM_OUTPUT_DB, p.outputNorm);
  }
  if (typeof p.stereoMode === 'number') uiState.setHostParameter(VST3_PARAM_STEREO_MODE, p.stereoMode / 3);
  if (typeof p.stereoOffset === 'number') uiState.setHostParameter(VST3_PARAM_STEREO_OFFSET, p.stereoOffset / 31);
  if (typeof p.chainMode === 'number') uiState.setHostParameter(VST3_PARAM_CHAIN, p.chainMode / 5);
  if (typeof p.quantize === 'boolean') uiState.setHostParameter(VST3_PARAM_QUANTIZE, p.quantize ? 1 : 0);

  const loadBank = (bank: number, ch: number, arr: unknown) => {
    if (!Array.isArray(arr)) return;
    for (let i = 0; i < 32 && i < arr.length; i++) {
      const s = arr[i] as Record<string, unknown>;
      if (!s) continue;
      uiState.syncStepRaw(
        bank,
        ch,
        i,
        s.enabled ? 1 : 0,
        s.tieToNext ? 1 : 0,
        typeof s.ratchet === 'number' ? s.ratchet : 1,
        typeof s.level === 'number' ? s.level : 1.0,
        typeof s.gateOverride === 'number' ? s.gateOverride : -1
      );
    }
  };
  if (parsed.patterns?.A) {
    loadBank(0, 0, parsed.patterns.A.L);
    loadBank(0, 1, parsed.patterns.A.R);
  }
  if (parsed.patterns?.B) {
    loadBank(1, 0, parsed.patterns.B.L);
    loadBank(1, 1, parsed.patterns.B.R);
  }
  uiState.markFullDirty();
  return `Loaded user preset "${String(parsed.name || 'Untitled')}".`;
}
