import fs from 'node:fs';
import path from 'node:path';
import { describe, expect, it } from 'vitest';
import {
  MorseMiniState,
  VST3_PARAM_BYPASS,
  VST3_PARAM_DEPTH,
  VST3_PARAM_OUTPUT_DB,
  VST3_PARAM_PATTERN,
  VST3_PARAM_QUANTIZE,
} from '../../experiments/geastack-ui/src/core/MorseMiniState';
import {
  MAX_MIDI_SLOTS,
  MIDI_ACTION_TOGGLE_PERF_MODE,
  MIDI_CONTRACT_VERSION,
  MIDI_MODE_DIRECT,
  MIDI_PROFILE_DEFAULT,
  MIDI_PROFILE_EMPTY,
  MIDI_PROFILE_EXPRESSION,
  MIDI_PROFILE_FOUR_FOOT,
  MIDI_PROFILE_KEYBOARD,
  MIDI_PROFILE_TWO_FOOT,
  MIDI_TARGET_ACTION,
  MIDI_TARGET_NONE,
  MIDI_TARGET_PARAMETER,
  NUM_MIDI_MODES,
  NUM_MIDI_PROFILES,
  PERF_LOCK_BYPASS,
} from '../../experiments/geastack-ui/src/midi/MorseMidiModel';
import {
  createWebMidiRouterRuntime,
  exportMorseMidiProfileJson,
  exportMorseUserPresetJson,
  importMorseMidiProfileJson,
  importMorseUserPresetJson,
  processWebPreviewMidiCc,
} from '../utils/webMidiPreview';

describe('M3.2.1 Single Source of Truth MIDI Contract & Web Preview Parity', () => {
  it('shared/midi/morse_midi_schema.json matches generated TS constants & C++ header', () => {
    const schema = JSON.parse(
      fs.readFileSync(path.resolve(process.cwd(), 'shared/midi/morse_midi_schema.json'), 'utf8')
    );
    const cppHeader = fs.readFileSync(
      path.resolve(process.cwd(), 'plugin/common/midi/MorseMidiContract.generated.h'),
      'utf8'
    );

    expect(MIDI_CONTRACT_VERSION).toBe(schema.contractVersion);
    expect(MAX_MIDI_SLOTS).toBe(schema.constants.maxMidiSlots);
    expect(NUM_MIDI_MODES).toBe(schema.slotModes.length);
    expect(NUM_MIDI_PROFILES).toBe(schema.builtinProfiles.length);
    expect(MIDI_TARGET_PARAMETER).toBe(0);
    expect(MIDI_TARGET_ACTION).toBe(1);
    expect(MIDI_TARGET_NONE).toBe(2);
    expect(PERF_LOCK_BYPASS).toBe(1 << 6);

    expect(cppHeader).toContain(`kMidiContractVersion = ${schema.contractVersion}`);
    expect(cppHeader).toContain(`kMaxMidiSlots = ${schema.constants.maxMidiSlots}`);
    expect(cppHeader).toContain('TogglePerformanceMode = 5');
    expect(cppHeader).toContain('ToggleQuantize = 13');
  });

  it('all 6 built-in profiles populate canonical slot counts and safe Output <= 0 dB ceiling', () => {
    const st = new MorseMiniState();
    const expected: Array<[number, number]> = [
      [MIDI_PROFILE_EMPTY, 0],
      [MIDI_PROFILE_DEFAULT, 20],
      [MIDI_PROFILE_TWO_FOOT, 2],
      [MIDI_PROFILE_FOUR_FOOT, 4],
      [MIDI_PROFILE_EXPRESSION, 4],
      [MIDI_PROFILE_KEYBOARD, 7],
    ];
    for (const [id, count] of expected) {
      st.midi.loadBuiltinProfile(id);
      expect(st.midi.getActiveSlotCount()).toBe(count);
    }

    st.midi.loadBuiltinProfile(MIDI_PROFILE_DEFAULT);
    expect(st.midi.findCcForParam(VST3_PARAM_DEPTH)).toBe(11);
    expect(st.midi.findCcForParam(VST3_PARAM_BYPASS)).toBe(80);
    expect(st.midi.findCcForTarget(MIDI_TARGET_ACTION, MIDI_ACTION_TOGGLE_PERF_MODE)).toBe(89);

    // Output CC28 ceiling must be <= 0.0 dB (24/36 = 0.6667)
    let foundOut = false;
    for (let i = 0; i < MAX_MIDI_SLOTS; i++) {
      if (
        st.midi.slotEnabled[i] === 1 &&
        st.midi.slotTargetKind[i] === MIDI_TARGET_PARAMETER &&
        st.midi.slotTargetId[i] === VST3_PARAM_OUTPUT_DB
      ) {
        foundOut = true;
        expect(st.midi.slotCc[i]).toBe(28);
        expect(st.midi.slotMaxNorm[i]).toBeLessThanOrEqual(0.667);
      }
    }
    expect(foundOut).toBe(true);
  });

  it('Web Preview MIDI Router handles canonical Toggle/Momentary parameters (CC80/81/83/64) and CC89 Perf Mode', () => {
    const st = new MorseMiniState();
    const rt = createWebMidiRouterRuntime();
    st.midi.loadBuiltinProfile(MIDI_PROFILE_DEFAULT);

    // CC80 Bypass Toggle (rising edge ON, release ignored, next rising edge OFF)
    expect(st.bypass).toBe(0);
    processWebPreviewMidiCc(st, rt, 1, 80, 127, true, 1000);
    expect(st.bypass).toBe(1);
    processWebPreviewMidiCc(st, rt, 1, 80, 0, true, 1100);
    expect(st.bypass).toBe(1);
    processWebPreviewMidiCc(st, rt, 1, 80, 127, true, 1200);
    expect(st.bypass).toBe(0);

    // CC81 Bank A/B Toggle
    expect(st.selectedBank).toBe(0);
    processWebPreviewMidiCc(st, rt, 1, 81, 127, true, 1500);
    expect(st.selectedBank).toBe(1);

    // CC83 Quantize Toggle
    const qBefore = st.quantize;
    processWebPreviewMidiCc(st, rt, 1, 83, 127, true, 1600);
    expect(st.quantize).toBe(qBefore === 0 ? 1 : 0);

    // CC89 Toggle Performance Mode
    expect(st.midi.performanceMode).toBe(0);
    processWebPreviewMidiCc(st, rt, 1, 89, 127, true, 1700);
    expect(st.midi.performanceMode).toBe(1);

    // CC88 Restart Pattern
    const restartRes = processWebPreviewMidiCc(st, rt, 1, 88, 127, true, 1800);
    expect(restartRes.restartRequested).toBe(true);

    // CC64 Bypass Momentary (in Keyboard Controller profile)
    st.midi.loadBuiltinProfile(MIDI_PROFILE_KEYBOARD);
    st.setHostParameter(VST3_PARAM_BYPASS, 0);
    processWebPreviewMidiCc(st, rt, 1, 64, 127, true, 1900);
    expect(st.bypass).toBe(1);
    processWebPreviewMidiCc(st, rt, 1, 64, 0, true, 2000);
    expect(st.bypass).toBe(0);
  });

  it('Canonical .morsemidi and .morsepreset JSON roundtrip cleanly with v0.3.2.1 schema', () => {
    const st = new MorseMiniState();
    st.midi.loadBuiltinProfile(MIDI_PROFILE_EXPRESSION);
    const midiJson = exportMorseMidiProfileJson(st);
    const parsedMidi = JSON.parse(midiJson);
    expect(parsedMidi.schema).toBe('morse.midi.profile');
    expect(parsedMidi.pluginVersion).toBe('0.3.2.1');

    const st2 = new MorseMiniState();
    st2.midi.clearAllSlots();
    importMorseMidiProfileJson(st2, midiJson);
    expect(st2.midi.getActiveSlotCount()).toBe(4);

    st.setHostParameter(VST3_PARAM_DEPTH, 0.44);
    st.setHostParameter(VST3_PARAM_PATTERN, 1.0);
    st.setHostParameter(VST3_PARAM_QUANTIZE, 0.0);
    const presetJson = exportMorseUserPresetJson(st, 'M321 TEST PRESET');
    const parsedPreset = JSON.parse(presetJson);
    expect(parsedPreset.schema).toBe('morse.preset');
    expect(parsedPreset.pluginVersion).toBe('0.3.2.1');

    const st3 = new MorseMiniState();
    importMorseUserPresetJson(st3, presetJson);
    expect(st3.depth).toBeCloseTo(0.44, 3);
    expect(st3.midi.slotMode[0]).toBe(MIDI_MODE_DIRECT);
  });
});
