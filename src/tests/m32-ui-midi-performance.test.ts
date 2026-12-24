import { describe, expect, it } from 'vitest';
import {
  MorseMiniState,
  OVERLAY_MIDI_SETTINGS,
  OVERLAY_NONE,
  OVERLAY_PERF_LOCK,
  OVERLAY_USER_PRESETS,
  VST3_PARAM_BPM,
  VST3_PARAM_DEPTH,
  VST3_PARAM_MIX,
} from '../../experiments/geastack-ui/src/core/MorseMiniState';
import { MorseMiniController } from '../../experiments/geastack-ui/src/interaction/MorseMiniController';
import { MorseMiniRenderer } from '../../experiments/geastack-ui/src/controls/MorseMiniRenderer';
import { RenderCommandBuffer } from '../../experiments/geastack-ui/src/geapanel/RenderCommandBuffer';
import {
  UI_EVENT_MIDI_CONFIG_CHANGED,
  UI_EVENT_MIDI_LEARN_CMD,
  UI_EVENT_PERF_LOCK_CHANGED,
  UI_EVENT_UI_FLAGS_CHANGED,
  UI_EVENT_USER_PRESET_ACTION,
} from '../../experiments/geastack-ui/src/geapanel/UiEvents';
import {
  LEARN_ARMED,
  LEARN_CAPTURED,
  LEARN_REJECTED_RESERVED,
  MIDI_CURVE_S_CURVE,
  MIDI_MODE_CONTINUOUS,
  MIDI_PROFILE_EXPRESSION,
  MIDI_SRC_HOST_PARAM_CHANGE,
  MIDI_SRC_MIDI_CONTROLLER,
  MIDI_TARGET_PARAMETER,
  PERF_LOCK_BPM,
  PERF_LOCK_DEPTH,
  PERF_LOCK_MIX,
} from '../../experiments/geastack-ui/src/midi/MorseMidiModel';
import {
  createWebMidiRouterRuntime,
  exportMorseMidiProfileJson,
  exportMorseUserPresetJson,
  importMorseMidiProfileJson,
  importMorseUserPresetJson,
  processWebPreviewMidiCc,
  processWebPreviewProgramChange,
  resetWebMidiPickupRuntime,
  syncFactoryPresetWithPerfLock,
} from '../utils/webMidiPreview';

function click(ctrl: MorseMiniController, st: MorseMiniState, x: number, y: number): void {
  ctrl.onPointerDown(st, x, y, 0);
  ctrl.onPointerUp(st);
}

describe('M3.2 Canonical UI — Performance Mode, MIDI Settings, Performance Lock & User Presets', () => {
  it('EDIT <-> PERFORM toggle emits ONLY UI_EVENT_UI_FLAGS_CHANGED (0 audio/param/clock events)', () => {
    const st = new MorseMiniState();
    const ctrl = new MorseMiniController();
    const buf = new RenderCommandBuffer();
    const ren = new MorseMiniRenderer();
    st.events.clear();

    expect(st.midi.performanceMode).toBe(0);
    // Click PERF header button (x=193, y=32)
    click(ctrl, st, 193, 32);
    expect(st.midi.performanceMode).toBe(1);
    expect(st.events.count).toBe(1);
    expect(st.events.types[0]).toBe(UI_EVENT_UI_FLAGS_CHANGED);
    st.events.clear();

    // Render Performance Mode with zero command overflow
    ren.render(st, buf);
    expect(buf.count).toBeGreaterThan(100);
    expect(buf.overflowCount).toBe(0);

    // Return to EDIT mode via PERF_EDIT button (x=1003, y=36)
    click(ctrl, st, 1003, 36);
    expect(st.midi.performanceMode).toBe(0);
    expect(st.events.count).toBe(1);
    expect(st.events.types[0]).toBe(UI_EVENT_UI_FLAGS_CHANGED);
  });

  it('LOCK GRID protects step edits in Performance Mode', () => {
    const st = new MorseMiniState();
    const ctrl = new MorseMiniController();
    click(ctrl, st, 193, 32); // Enter PERFORM (lockGrid defaults ON = 1)
    st.events.clear();

    const before = st.stepEnabled[0];
    click(ctrl, st, 48, 437); // Click step 1 in stage overview
    expect(st.stepEnabled[0]).toBe(before);
    expect(st.events.count).toBe(0);
  });

  it('MIDI Settings modal opens, switches all 6 tabs cleanly, and arms/cancels MIDI Learn', () => {
    const st = new MorseMiniState();
    const ctrl = new MorseMiniController();
    const ren = new MorseMiniRenderer();
    const buf = new RenderCommandBuffer();
    st.events.clear();

    click(ctrl, st, 252, 32); // MIDI header button
    expect(st.openOverlay).toBe(OVERLAY_MIDI_SETTINGS);

    for (let t = 0; t < 6; t++) {
      click(ctrl, st, 90 + 14 + t * 146 + 60, 56 + 62);
      expect(st.midi.activeMidiTab).toBe(t);
      ren.render(st, buf);
      expect(buf.overflowCount).toBe(0);
    }

    // Back to ASSIGN tab, click MIDI LEARN
    click(ctrl, st, 90 + 14 + 60, 56 + 62);
    st.events.clear();
    click(ctrl, st, 584, 378);
    expect(st.midi.learnStatus).toBe(LEARN_ARMED);
    expect(st.events.count).toBe(1);
    expect(st.events.types[0]).toBe(UI_EVENT_MIDI_LEARN_CMD);
  });

  it('MIDI Learn rejects reserved CC 120..127 and captures valid CC 0..119', () => {
    const st = new MorseMiniState();
    st.midi.armLearn(MIDI_TARGET_PARAMETER, VST3_PARAM_MIX, MIDI_MODE_CONTINUOUS);
    expect(st.midi.applyLearnCapture(1, 120)).toBe(false);
    expect(st.midi.learnStatus).toBe(LEARN_REJECTED_RESERVED);

    st.midi.armLearn(MIDI_TARGET_PARAMETER, VST3_PARAM_MIX, MIDI_MODE_CONTINUOUS);
    expect(st.midi.applyLearnCapture(2, 74)).toBe(true);
    expect(st.midi.learnStatus).toBe(LEARN_CAPTURED);
    expect(st.midi.findCcForParam(VST3_PARAM_MIX)).toBe(74);
  });

  it('Performance Lock modal toggles lock bits and emits UI_EVENT_PERF_LOCK_CHANGED', () => {
    const st = new MorseMiniState();
    const ctrl = new MorseMiniController();
    st.events.clear();

    click(ctrl, st, 341, 598); // LOCK footer button
    expect(st.openOverlay).toBe(OVERLAY_PERF_LOCK);
    click(ctrl, st, 300, 210); // Toggle BPM lock (bit 0)
    expect(st.midi.perfLockMask & PERF_LOCK_BPM).toBe(PERF_LOCK_BPM);
    expect(st.events.types[0]).toBe(UI_EVENT_PERF_LOCK_CHANGED);
  });

  it('User Presets modal enforces 2-step delete confirmation and supports Save & Duplicate', () => {
    const st = new MorseMiniState();
    const ctrl = new MorseMiniController();
    st.events.clear();

    click(ctrl, st, 402, 598); // USER footer button
    expect(st.openOverlay).toBe(OVERLAY_USER_PRESETS);
    const startCount = st.midi.userPresetCount;

    // Save current as new user preset (px+18..214, py+50..78 -> center 260, 145)
    click(ctrl, st, 260, 145);
    expect(st.midi.userPresetCount).toBe(startCount + 1);
    expect(st.events.types[0]).toBe(UI_EVENT_USER_PRESET_ACTION);

    // First click on DEL button for row 0 must NOT delete — only arms confirm!
    // User modal px=170, py=82, row 0 y=82+94=176, DEL button x=170+654=824..892
    click(ctrl, st, 858, 190);
    expect(st.midi.userPresetCount).toBe(startCount + 1);
    expect(st.midi.userPresetConfirmDeleteIdx).toBe(0);

    // Confirm delete (YES button at px+USER_MODAL_W-210 = 700..798, py+USER_MODAL_H-46 = 492..520)
    click(ctrl, st, 749, 506);
    expect(st.midi.userPresetCount).toBe(startCount);
  });

  it('Web Preview MIDI Router enforces Pickup, Footswitch Duplicate Dedup, Program Change & Performance Lock', () => {
    const st = new MorseMiniState();
    const rt = createWebMidiRouterRuntime();
    syncFactoryPresetWithPerfLock(st, 2, false);

    // Performance Lock BPM + Depth + Mix
    st.setHostParameter(VST3_PARAM_BPM, (144 - 30) / 270);
    st.setHostParameter(VST3_PARAM_DEPTH, 0.55);
    st.setHostParameter(VST3_PARAM_MIX, 0.72);
    st.midi.perfLockMask = PERF_LOCK_BPM | PERF_LOCK_DEPTH | PERF_LOCK_MIX;

    // Program Change 9 must preserve locked values
    const pcOk = processWebPreviewProgramChange(st, rt, 1, 9);
    expect(pcOk.presetLoaded).toBe(true);
    expect(st.presetIndex).toBe(9);
    expect(st.bpm).toBeCloseTo(144, 0.5);
    expect(st.depth).toBeCloseTo(0.55, 2);
    expect(st.mix).toBeCloseTo(0.72, 2);

    // Program Change 16 ignored
    const pcBad = processWebPreviewProgramChange(st, rt, 1, 16);
    expect(pcBad.presetLoaded).toBe(false);
    expect(st.presetIndex).toBe(9);

    // Footswitch CC80 duplicate 127, 127, 127, 0 toggles bypass ONCE
    expect(st.bypass).toBe(0);
    processWebPreviewMidiCc(st, rt, 1, 80, 127, true, 100);
    processWebPreviewMidiCc(st, rt, 1, 80, 127, true, 110);
    processWebPreviewMidiCc(st, rt, 1, 80, 127, true, 120);
    processWebPreviewMidiCc(st, rt, 1, 80, 0, true, 130);
    expect(st.bypass).toBe(1);

    // Pickup takeover with Expression profile
    st.midi.loadBuiltinProfile(MIDI_PROFILE_EXPRESSION);
    expect(st.midi.slotCurve[0]).toBe(MIDI_CURVE_S_CURVE);
    st.setHostParameter(VST3_PARAM_DEPTH, 0.8);
    resetWebMidiPickupRuntime(rt);
    processWebPreviewMidiCc(st, rt, 1, 11, 5, true, 200);
    expect(st.depth).toBeCloseTo(0.8, 2); // Waiting for pickup!
    processWebPreviewMidiCc(st, rt, 1, 11, 91, true, 210); // Crosses ~0.8
    processWebPreviewMidiCc(st, rt, 1, 11, 127, true, 220);
    expect(st.depth).toBeCloseTo(1.0, 2);
  });

  it('Honest MIDI Monitor distinguishes MIDI CC from Host Param Change & JSON roundtrips .morsemidi/.morsepreset', () => {
    const st = new MorseMiniState();
    st.midi.pushMonitorEntry(MIDI_SRC_HOST_PARAM_CHANGE, -1, -1, -1, MIDI_TARGET_PARAMETER, VST3_PARAM_MIX, 0.5, 0);
    st.midi.pushMonitorEntry(MIDI_SRC_MIDI_CONTROLLER, 1, 11, 90, MIDI_TARGET_PARAMETER, VST3_PARAM_DEPTH, 0.7, 0);
    expect(st.midi.monTotalHostParamEvents).toBe(1);
    expect(st.midi.monTotalMidiEvents).toBe(1);
    expect(st.midi.monChannel[1]).toBe(-1);
    expect(st.midi.monCc[1]).toBe(-1);

    const midiJson = exportMorseMidiProfileJson(st);
    const st2 = new MorseMiniState();
    importMorseMidiProfileJson(st2, midiJson);
    expect(st2.midi.getActiveSlotCount()).toBe(st.midi.getActiveSlotCount());

    const pstJson = exportMorseUserPresetJson(st, 'Stage Chop');
    const st3 = new MorseMiniState();
    importMorseUserPresetJson(st3, pstJson);
    expect(st3.activeLength).toBe(st.activeLength);
  });

  it('MIDI Settings profile switch emits UI_EVENT_MIDI_CONFIG_CHANGED', () => {
    const st = new MorseMiniState();
    const ctrl = new MorseMiniController();
    click(ctrl, st, 252, 32); // MIDI modal
    click(ctrl, st, 90 + 14 + 5 * 146 + 60, 56 + 62); // Tab 5 (PROFILES)
    st.events.clear();
    click(ctrl, st, 90 + 20 + 436 + 50, 56 + 88 + 24 + 30); // Profile 1 card
    expect(st.events.count).toBeGreaterThanOrEqual(1);
    expect(st.events.types[0]).toBe(UI_EVENT_MIDI_CONFIG_CHANGED);
  });
});
