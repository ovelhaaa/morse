/**
 * GeaStack Native UI Entry Point — MORSE M3.1 Hardware Editor
 *
 * Compiles with `@geastack/compiler@1.0.101` (NO `--dynamic-fallback`) into a
 * self-contained C++20 translation unit bridged by `morse_ui_bridge.cpp`.
 */

import { MorseMiniState } from './core/MorseMiniState';
import { MorseMiniController } from './interaction/MorseMiniController';
import { MorseMiniRenderer } from './controls/MorseMiniRenderer';
import { RenderCommandBuffer } from './geapanel/RenderCommandBuffer';
import { ENVELOPE_CURVE_POINTS } from './core/MorseEnvelopePreview';
import {
  getKnobCx,
  getKnobCy,
  getStepX,
  getTieGapWidth,
} from './layout/MorseLayout';

export const MAX_UI_SLOTS = 32;

export class MorseUiNativeApi {
  private states: Array<MorseMiniState | null> = [];
  private buffers: Array<RenderCommandBuffer | null> = [];
  private controller: MorseMiniController = new MorseMiniController();
  private renderer: MorseMiniRenderer = new MorseMiniRenderer();

  constructor() {
    for (let i = 0; i < MAX_UI_SLOTS; i++) {
      this.states.push(null);
      this.buffers.push(null);
    }
  }

  private getSlotState(slot: number): MorseMiniState | null {
    const idx = slot | 0;
    if (idx < 0 || idx >= MAX_UI_SLOTS) return null;
    return this.states[idx];
  }

  private getSlotBuffer(slot: number): RenderCommandBuffer | null {
    const idx = slot | 0;
    if (idx < 0 || idx >= MAX_UI_SLOTS) return null;
    return this.buffers[idx];
  }

  public morse_ui_create(): number {
    for (let i = 0; i < MAX_UI_SLOTS; i++) {
      if (this.states[i] === null) {
        this.states[i] = new MorseMiniState();
        this.buffers[i] = new RenderCommandBuffer();
        return i;
      }
    }
    return -1;
  }

  public morse_ui_destroy(slot: number): number {
    const idx = slot | 0;
    if (idx < 0 || idx >= MAX_UI_SLOTS) return 0;
    this.states[idx] = null;
    this.buffers[idx] = null;
    return 1;
  }

  public morse_ui_set_time_ms(slot: number, timeMs: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.setUiTimeMs(timeMs);
    return 1;
  }

  public morse_ui_pointer_down(slot: number, x: number, y: number, modifiers: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    this.controller.onPointerDown(s, x, y, modifiers | 0);
    return s.revision;
  }

  public morse_ui_pointer_move(slot: number, x: number, y: number, modifiers: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    this.controller.onPointerMove(s, x, y, modifiers | 0);
    return s.revision;
  }

  public morse_ui_pointer_up(slot: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    this.controller.onPointerUp(s);
    return s.revision;
  }

  public morse_ui_pointer_cancel(slot: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    this.controller.onPointerCancel(s);
    return s.revision;
  }

  public morse_ui_pointer_leave(slot: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    this.controller.onPointerLeave(s);
    return s.revision;
  }

  public morse_ui_pointer_enter(slot: number, x: number, y: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    this.controller.onPointerEnter(s, x, y);
    return s.revision;
  }

  public morse_ui_capture_lost(slot: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    this.controller.onCaptureLost(s);
    return s.revision;
  }

  public morse_ui_key_down(slot: number, keyCode: number, charCode: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    return this.controller.onKeyDown(s, keyCode | 0, charCode | 0);
  }

  public morse_ui_wheel(slot: number, x: number, y: number, deltaY: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    this.controller.onWheel(s, x, y, deltaY);
    return s.revision;
  }

  public morse_ui_set_host_param(slot: number, vst3ParamId: number, normalizedValue: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.setHostParameter(vst3ParamId | 0, normalizedValue);
    return 1;
  }

  public morse_ui_set_knob(slot: number, knobIdx: number, normValue: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.setKnobNormalizedFromHost(knobIdx | 0, normValue);
    return 1;
  }

  public morse_ui_sync_step(
    slot: number,
    bank: number,
    channel: number,
    stepIdx: number,
    enabled: number,
    tieToNext: number,
    ratchet: number,
    level: number,
    gateOverride: number
  ): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.syncStepRaw(
      bank | 0, channel | 0, stepIdx | 0,
      enabled | 0, tieToNext | 0, ratchet | 0,
      level, gateOverride
    );
    return 1;
  }

  public morse_ui_set_playhead(slot: number, step: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    const clamped = step < 0 ? 0 : (step | 0) % 32;
    if (s.playheadStep !== clamped) {
      s.playheadStep = clamped;
      s.cycleProgress = s.activeLength > 0 ? clamped / s.activeLength : 0.0;
      s.markPlayheadDirty();
    }
    return 1;
  }

  public morse_ui_update_telemetry(
    slot: number,
    stepIndex: number,
    stepPhase: number,
    cycleProgress: number,
    playingBank: number,
    pendingBank: number,
    hostSyncActive: number,
    isPlaying: number,
    effectiveBpm: number,
    envL: number,
    envR: number
  ): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.updateTelemetry(
      stepIndex | 0, stepPhase, cycleProgress,
      playingBank | 0, pendingBank | 0, hostSyncActive | 0,
      isPlaying | 0, effectiveBpm, envL, envR
    );
    return 1;
  }

  public morse_ui_render(slot: number): number {
    const s = this.getSlotState(slot);
    const b = this.getSlotBuffer(slot);
    if (s === null || b === null) return 0;
    this.renderer.render(s, b);
    return b.count;
  }

  public morse_ui_is_dirty(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.dirty : 0;
  }

  public morse_ui_dirty_is_full(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.dirtyRegion.isFull : 0;
  }

  public morse_ui_dirty_x(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.dirtyRegion.x0 : 0;
  }

  public morse_ui_dirty_y(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.dirtyRegion.y0 : 0;
  }

  public morse_ui_dirty_w(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.dirtyRegion.getWidth() : 0;
  }

  public morse_ui_dirty_h(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.dirtyRegion.getHeight() : 0;
  }

  public morse_ui_event_count(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.events.count : 0;
  }

  public morse_ui_event_type(slot: number, idx: number): number {
    const s = this.getSlotState(slot);
    const i = idx | 0;
    if (s === null || i < 0 || i >= s.events.count) return 0;
    return s.events.types[i];
  }

  public morse_ui_event_id_a(slot: number, idx: number): number {
    const s = this.getSlotState(slot);
    const i = idx | 0;
    if (s === null || i < 0 || i >= s.events.count) return 0;
    return s.events.idA[i];
  }

  public morse_ui_event_id_b(slot: number, idx: number): number {
    const s = this.getSlotState(slot);
    const i = idx | 0;
    if (s === null || i < 0 || i >= s.events.count) return 0;
    return s.events.idB[i];
  }

  public morse_ui_event_id_c(slot: number, idx: number): number {
    const s = this.getSlotState(slot);
    const i = idx | 0;
    if (s === null || i < 0 || i >= s.events.count) return 0;
    return s.events.idC[i];
  }

  public morse_ui_event_val_a(slot: number, idx: number): number {
    const s = this.getSlotState(slot);
    const i = idx | 0;
    if (s === null || i < 0 || i >= s.events.count) return 0.0;
    return s.events.valA[i];
  }

  public morse_ui_event_val_b(slot: number, idx: number): number {
    const s = this.getSlotState(slot);
    const i = idx | 0;
    if (s === null || i < 0 || i >= s.events.count) return 0.0;
    return s.events.valB[i];
  }

  public morse_ui_events_clear(slot: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.events.clear();
    return 1;
  }

  public morse_ui_cmd_count(slot: number): number {
    const b = this.getSlotBuffer(slot);
    return b !== null ? b.count : 0;
  }

  public morse_ui_cmd_overflow(slot: number): number {
    const b = this.getSlotBuffer(slot);
    return b !== null ? b.overflowCount + b.textOverflowCount + b.polyOverflowCount : 0;
  }

  public morse_ui_cmd_opcode(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.count ? b.opcodes[i] : 0;
  }

  public morse_ui_cmd_x(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.count ? b.x[i] : 0;
  }

  public morse_ui_cmd_y(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.count ? b.y[i] : 0;
  }

  public morse_ui_cmd_w(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.count ? b.w[i] : 0;
  }

  public morse_ui_cmd_h(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.count ? b.h[i] : 0;
  }

  public morse_ui_cmd_p0(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.count ? b.p0[i] : 0;
  }

  public morse_ui_cmd_p1(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.count ? b.p1[i] : 0;
  }

  public morse_ui_cmd_color(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.count ? b.color[i] : 0;
  }

  public morse_ui_cmd_color2(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.count ? b.color2[i] : 0;
  }

  public morse_ui_cmd_text_offset(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.count ? b.textOffset[i] : 0;
  }

  public morse_ui_cmd_text_length(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.count ? b.textLength[i] : 0;
  }

  public morse_ui_text_arena_used(slot: number): number {
    const b = this.getSlotBuffer(slot);
    return b !== null ? b.textArenaUsed : 0;
  }

  public morse_ui_text_arena_char(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.textArenaUsed ? b.textArena[i] : 0;
  }

  public morse_ui_poly_used(slot: number): number {
    const b = this.getSlotBuffer(slot);
    return b !== null ? b.polyUsed : 0;
  }

  public morse_ui_poly_x(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.polyUsed ? b.polyX[i] : 0;
  }

  public morse_ui_poly_y(slot: number, idx: number): number {
    const b = this.getSlotBuffer(slot);
    const i = idx | 0;
    return b !== null && i >= 0 && i < b.polyUsed ? b.polyY[i] : 0;
  }

  public morse_ui_get_knob(slot: number, knobIdx: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.getKnobValue(knobIdx | 0) : 0;
  }

  public morse_ui_get_bank(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.selectedBank : 0;
  }

  public morse_ui_get_chain(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.chainMode : 0;
  }

  public morse_ui_get_division(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.divisionIndex : 4;
  }

  public morse_ui_get_length(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.activeLength : 16;
  }

  public morse_ui_get_bypass(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.bypass : 0;
  }

  public morse_ui_get_preset(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.presetIndex : 2;
  }

  public morse_ui_get_preset_modified(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.presetModified : 0;
  }

  public morse_ui_get_overlay(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.openOverlay : 0;
  }

  public morse_ui_get_undo_depth(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.getUndoDepth() : 0;
  }

  public morse_ui_get_redo_depth(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.getRedoDepth() : 0;
  }

  public morse_ui_get_env_compute_count(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.envelopeCache.computeCount : 0;
  }

  public morse_ui_get_env_curve_l(slot: number, idx: number): number {
    const s = this.getSlotState(slot);
    const i = idx | 0;
    return s !== null && i >= 0 && i < ENVELOPE_CURVE_POINTS ? s.envelopeCache.curveL[i] : 0;
  }

  public morse_ui_get_active_drag_knob(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.activeDragKnob : -1;
  }

  public morse_ui_get_follow_playback(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.followPlayback : 0;
  }

  public morse_ui_get_sel_start(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.selStart : -1;
  }

  public morse_ui_get_sel_end(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.selEnd : -1;
  }

  public morse_ui_get_step_mode(slot: number, stepIdx: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.getStepMode(stepIdx | 0) : 0;
  }

  public morse_ui_get_step_tie(slot: number, stepIdx: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.getStepTie(stepIdx | 0) : 0;
  }

  public morse_ui_get_step_staccato(slot: number, stepIdx: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.getStepStaccato(stepIdx | 0) : 0;
  }

  public morse_ui_get_step_enabled(slot: number, stepIdx: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.getStepEnabled(stepIdx | 0) : 0;
  }

  public morse_ui_get_step_ratchet(slot: number, stepIdx: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.getStepRatchet(stepIdx | 0) : 1;
  }

  public morse_ui_get_step_level(slot: number, stepIdx: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.getStepLevel(stepIdx | 0) : 1.0;
  }

  public morse_ui_get_step_gate_override(slot: number, stepIdx: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.getStepGateOverride(stepIdx | 0) : -1.0;
  }

  public morse_ui_layout_knob_cx(knobIdx: number): number {
    return getKnobCx(knobIdx | 0);
  }

  public morse_ui_layout_knob_cy(knobIdx: number): number {
    return getKnobCy(knobIdx | 0);
  }

  public morse_ui_layout_step_x(visIdx: number): number {
    return getStepX(visIdx | 0);
  }

  public morse_ui_layout_tie_gap_w(visIdx: number): number {
    return getTieGapWidth(visIdx | 0);
  }

  // M3.2 MIDI, Performance Mode & Performance Lock Bridge APIs
  public morse_ui_sync_perf_lock(slot: number, lockMask: number, uiFlags: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.syncPerfLockAndFlagsFromHost(lockMask | 0, uiFlags | 0);
    return 1;
  }

  public morse_ui_sync_midi_header(
    slot: number,
    enabled: number,
    pgmEnabled: number,
    channelFilter: number,
    profileId: number
  ): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.syncMidiHeaderFromHost(enabled | 0, pgmEnabled | 0, channelFilter | 0, profileId | 0);
    return 1;
  }

  public morse_ui_sync_midi_slot(
    slot: number,
    idx: number,
    enabled: number,
    ch: number,
    cc: number,
    kind: number,
    targetId: number,
    mode: number,
    curve: number,
    invert: number,
    pickup: number,
    minNorm: number,
    maxNorm: number
  ): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.syncMidiSlotFromHost(
      idx | 0, enabled | 0, ch | 0, cc | 0, kind | 0, targetId | 0,
      mode | 0, curve | 0, invert | 0, pickup | 0, minNorm, maxNorm
    );
    return 1;
  }

  public morse_ui_sync_midi_learn(
    slot: number,
    status: number,
    targetKind: number,
    targetId: number,
    mode: number,
    ch: number,
    cc: number,
    hostLiveSeen: number
  ): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.syncMidiLearnFromHost(status | 0, targetKind | 0, targetId | 0, mode | 0, ch | 0, cc | 0, hostLiveSeen | 0);
    return 1;
  }

  public morse_ui_push_midi_monitor(
    slot: number,
    source: number,
    channel: number,
    cc: number,
    val: number,
    targetKind: number,
    targetId: number,
    norm: number,
    pickupWait: number
  ): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.pushMidiMonitorFromHost(source | 0, channel | 0, cc | 0, val | 0, targetKind | 0, targetId | 0, norm, pickupWait | 0);
    return 1;
  }

  public morse_ui_get_perf_mode(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.midi.performanceMode : 0;
  }

  public morse_ui_get_perf_lock_mask(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.midi.perfLockMask : 0;
  }

  public morse_ui_get_ui_flags(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.getUiFlagsBitmask() : 0;
  }

  public morse_ui_get_midi_enabled(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.midi.midiEnabled : 1;
  }

  public morse_ui_get_midi_pgm_enabled(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.midi.programChangeEnabled : 1;
  }

  public morse_ui_get_midi_ch_filter(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.midi.channelFilter : 0;
  }

  public morse_ui_get_midi_profile_id(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.midi.activeProfileId : 1;
  }

  public morse_ui_get_midi_slot_packed(slot: number, idx: number): number {
    const s = this.getSlotState(slot);
    const i = idx | 0;
    if (s === null || i < 0 || i >= 24) return 0;
    const m = s.midi;
    return (
      (m.slotEnabled[i] & 1) |
      ((m.slotChannel[i] & 31) << 1) |
      ((m.slotCc[i] & 127) << 6) |
      ((m.slotTargetKind[i] & 3) << 13) |
      ((m.slotMode[i] & 7) << 15) |
      ((m.slotCurve[i] & 3) << 18) |
      ((m.slotInvert[i] & 1) << 20) |
      ((m.slotPickup[i] & 1) << 21)
    );
  }

  public morse_ui_get_midi_slot_target_id(slot: number, idx: number): number {
    const s = this.getSlotState(slot);
    const i = idx | 0;
    if (s === null || i < 0 || i >= 24) return 0;
    return s.midi.slotTargetId[i];
  }

  public morse_ui_get_midi_slot_min(slot: number, idx: number): number {
    const s = this.getSlotState(slot);
    const i = idx | 0;
    if (s === null || i < 0 || i >= 24) return 0.0;
    return s.midi.slotMinNorm[i];
  }

  public morse_ui_get_midi_slot_max(slot: number, idx: number): number {
    const s = this.getSlotState(slot);
    const i = idx | 0;
    if (s === null || i < 0 || i >= 24) return 1.0;
    return s.midi.slotMaxNorm[i];
  }

  // M3.2.1 Numeric-only User Presets Host Sync & Name Readback FFI
  public morse_ui_clear_user_presets(slot: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.midi.clearUserPresetsFromHost();
    s.markFullDirty();
    return 1;
  }

  public morse_ui_begin_user_preset_name(slot: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.midi.beginUserPresetNameFromHost();
    return 1;
  }

  public morse_ui_push_user_preset_name_char(slot: number, charCode: number): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.midi.pushUserPresetNameCharFromHost(charCode | 0);
    return 1;
  }

  public morse_ui_commit_user_preset_slot(
    slot: number,
    idx: number,
    fav: number,
    steps: number,
    bpm: number,
    div: number,
    baseFactory: number
  ): number {
    const s = this.getSlotState(slot);
    if (s === null) return 0;
    s.midi.commitUserPresetSlotFromHost(idx | 0, fav | 0, steps | 0, bpm, div | 0, baseFactory | 0);
    s.markFullDirty();
    return 1;
  }

  public morse_ui_get_user_preset_count(slot: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.midi.userPresetCount : 0;
  }

  public morse_ui_get_user_preset_name_len(slot: number, idx: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.midi.getUserPresetNameLen(idx | 0) : 0;
  }

  public morse_ui_get_user_preset_name_char(slot: number, idx: number, pos: number): number {
    const s = this.getSlotState(slot);
    return s !== null ? s.midi.getUserPresetNameChar(idx | 0, pos | 0) : 0;
  }
}

const g_api = new MorseUiNativeApi();

export const MORSE_UI_EXPORTS = {
  morse_ui_create: (): number => g_api.morse_ui_create(),
  morse_ui_destroy: (slot: number): number => g_api.morse_ui_destroy(slot),
  morse_ui_set_time_ms: (slot: number, timeMs: number): number => g_api.morse_ui_set_time_ms(slot, timeMs),
  morse_ui_pointer_down: (slot: number, x: number, y: number, modifiers: number): number =>
    g_api.morse_ui_pointer_down(slot, x, y, modifiers),
  morse_ui_pointer_move: (slot: number, x: number, y: number, modifiers: number): number =>
    g_api.morse_ui_pointer_move(slot, x, y, modifiers),
  morse_ui_pointer_up: (slot: number): number => g_api.morse_ui_pointer_up(slot),
  morse_ui_pointer_cancel: (slot: number): number => g_api.morse_ui_pointer_cancel(slot),
  morse_ui_pointer_leave: (slot: number): number => g_api.morse_ui_pointer_leave(slot),
  morse_ui_pointer_enter: (slot: number, x: number, y: number): number => g_api.morse_ui_pointer_enter(slot, x, y),
  morse_ui_capture_lost: (slot: number): number => g_api.morse_ui_capture_lost(slot),
  morse_ui_key_down: (slot: number, keyCode: number, charCode: number): number =>
    g_api.morse_ui_key_down(slot, keyCode, charCode),
  morse_ui_wheel: (slot: number, x: number, y: number, deltaY: number): number =>
    g_api.morse_ui_wheel(slot, x, y, deltaY),
  morse_ui_set_host_param: (slot: number, vst3ParamId: number, normalizedValue: number): number =>
    g_api.morse_ui_set_host_param(slot, vst3ParamId, normalizedValue),
  morse_ui_set_knob: (slot: number, knobIdx: number, normValue: number): number =>
    g_api.morse_ui_set_knob(slot, knobIdx, normValue),
  morse_ui_sync_step: (
    slot: number, bank: number, channel: number, stepIdx: number,
    enabled: number, tieToNext: number, ratchet: number, level: number, gateOverride: number
  ): number =>
    g_api.morse_ui_sync_step(slot, bank, channel, stepIdx, enabled, tieToNext, ratchet, level, gateOverride),
  morse_ui_set_playhead: (slot: number, step: number): number => g_api.morse_ui_set_playhead(slot, step),
  morse_ui_update_telemetry: (
    slot: number, stepIndex: number, stepPhase: number, cycleProgress: number,
    playingBank: number, pendingBank: number, hostSyncActive: number,
    isPlaying: number, effectiveBpm: number, envL: number, envR: number
  ): number =>
    g_api.morse_ui_update_telemetry(
      slot, stepIndex, stepPhase, cycleProgress, playingBank, pendingBank,
      hostSyncActive, isPlaying, effectiveBpm, envL, envR
    ),
  morse_ui_render: (slot: number): number => g_api.morse_ui_render(slot),
  morse_ui_is_dirty: (slot: number): number => g_api.morse_ui_is_dirty(slot),
  morse_ui_dirty_is_full: (slot: number): number => g_api.morse_ui_dirty_is_full(slot),
  morse_ui_dirty_x: (slot: number): number => g_api.morse_ui_dirty_x(slot),
  morse_ui_dirty_y: (slot: number): number => g_api.morse_ui_dirty_y(slot),
  morse_ui_dirty_w: (slot: number): number => g_api.morse_ui_dirty_w(slot),
  morse_ui_dirty_h: (slot: number): number => g_api.morse_ui_dirty_h(slot),
  morse_ui_event_count: (slot: number): number => g_api.morse_ui_event_count(slot),
  morse_ui_event_type: (slot: number, idx: number): number => g_api.morse_ui_event_type(slot, idx),
  morse_ui_event_id_a: (slot: number, idx: number): number => g_api.morse_ui_event_id_a(slot, idx),
  morse_ui_event_id_b: (slot: number, idx: number): number => g_api.morse_ui_event_id_b(slot, idx),
  morse_ui_event_id_c: (slot: number, idx: number): number => g_api.morse_ui_event_id_c(slot, idx),
  morse_ui_event_val_a: (slot: number, idx: number): number => g_api.morse_ui_event_val_a(slot, idx),
  morse_ui_event_val_b: (slot: number, idx: number): number => g_api.morse_ui_event_val_b(slot, idx),
  morse_ui_events_clear: (slot: number): number => g_api.morse_ui_events_clear(slot),
  morse_ui_cmd_count: (slot: number): number => g_api.morse_ui_cmd_count(slot),
  morse_ui_cmd_overflow: (slot: number): number => g_api.morse_ui_cmd_overflow(slot),
  morse_ui_cmd_opcode: (slot: number, idx: number): number => g_api.morse_ui_cmd_opcode(slot, idx),
  morse_ui_cmd_x: (slot: number, idx: number): number => g_api.morse_ui_cmd_x(slot, idx),
  morse_ui_cmd_y: (slot: number, idx: number): number => g_api.morse_ui_cmd_y(slot, idx),
  morse_ui_cmd_w: (slot: number, idx: number): number => g_api.morse_ui_cmd_w(slot, idx),
  morse_ui_cmd_h: (slot: number, idx: number): number => g_api.morse_ui_cmd_h(slot, idx),
  morse_ui_cmd_p0: (slot: number, idx: number): number => g_api.morse_ui_cmd_p0(slot, idx),
  morse_ui_cmd_p1: (slot: number, idx: number): number => g_api.morse_ui_cmd_p1(slot, idx),
  morse_ui_cmd_color: (slot: number, idx: number): number => g_api.morse_ui_cmd_color(slot, idx),
  morse_ui_cmd_color2: (slot: number, idx: number): number => g_api.morse_ui_cmd_color2(slot, idx),
  morse_ui_cmd_text_offset: (slot: number, idx: number): number => g_api.morse_ui_cmd_text_offset(slot, idx),
  morse_ui_cmd_text_length: (slot: number, idx: number): number => g_api.morse_ui_cmd_text_length(slot, idx),
  morse_ui_text_arena_used: (slot: number): number => g_api.morse_ui_text_arena_used(slot),
  morse_ui_text_arena_char: (slot: number, idx: number): number => g_api.morse_ui_text_arena_char(slot, idx),
  morse_ui_poly_used: (slot: number): number => g_api.morse_ui_poly_used(slot),
  morse_ui_poly_x: (slot: number, idx: number): number => g_api.morse_ui_poly_x(slot, idx),
  morse_ui_poly_y: (slot: number, idx: number): number => g_api.morse_ui_poly_y(slot, idx),
  morse_ui_get_knob: (slot: number, knobIdx: number): number => g_api.morse_ui_get_knob(slot, knobIdx),
  morse_ui_get_bank: (slot: number): number => g_api.morse_ui_get_bank(slot),
  morse_ui_get_chain: (slot: number): number => g_api.morse_ui_get_chain(slot),
  morse_ui_get_division: (slot: number): number => g_api.morse_ui_get_division(slot),
  morse_ui_get_length: (slot: number): number => g_api.morse_ui_get_length(slot),
  morse_ui_get_bypass: (slot: number): number => g_api.morse_ui_get_bypass(slot),
  morse_ui_get_preset: (slot: number): number => g_api.morse_ui_get_preset(slot),
  morse_ui_get_preset_modified: (slot: number): number => g_api.morse_ui_get_preset_modified(slot),
  morse_ui_get_overlay: (slot: number): number => g_api.morse_ui_get_overlay(slot),
  morse_ui_get_undo_depth: (slot: number): number => g_api.morse_ui_get_undo_depth(slot),
  morse_ui_get_redo_depth: (slot: number): number => g_api.morse_ui_get_redo_depth(slot),
  morse_ui_get_env_compute_count: (slot: number): number => g_api.morse_ui_get_env_compute_count(slot),
  morse_ui_get_env_curve_l: (slot: number, idx: number): number => g_api.morse_ui_get_env_curve_l(slot, idx),
  morse_ui_get_active_drag_knob: (slot: number): number => g_api.morse_ui_get_active_drag_knob(slot),
  morse_ui_get_follow_playback: (slot: number): number => g_api.morse_ui_get_follow_playback(slot),
  morse_ui_get_sel_start: (slot: number): number => g_api.morse_ui_get_sel_start(slot),
  morse_ui_get_sel_end: (slot: number): number => g_api.morse_ui_get_sel_end(slot),
  morse_ui_get_step_mode: (slot: number, stepIdx: number): number => g_api.morse_ui_get_step_mode(slot, stepIdx),
  morse_ui_get_step_tie: (slot: number, stepIdx: number): number => g_api.morse_ui_get_step_tie(slot, stepIdx),
  morse_ui_get_step_staccato: (slot: number, stepIdx: number): number => g_api.morse_ui_get_step_staccato(slot, stepIdx),
  morse_ui_get_step_enabled: (slot: number, stepIdx: number): number => g_api.morse_ui_get_step_enabled(slot, stepIdx),
  morse_ui_get_step_ratchet: (slot: number, stepIdx: number): number => g_api.morse_ui_get_step_ratchet(slot, stepIdx),
  morse_ui_get_step_level: (slot: number, stepIdx: number): number => g_api.morse_ui_get_step_level(slot, stepIdx),
  morse_ui_get_step_gate_override: (slot: number, stepIdx: number): number => g_api.morse_ui_get_step_gate_override(slot, stepIdx),
  morse_ui_layout_knob_cx: (knobIdx: number): number => g_api.morse_ui_layout_knob_cx(knobIdx),
  morse_ui_layout_knob_cy: (knobIdx: number): number => g_api.morse_ui_layout_knob_cy(knobIdx),
  morse_ui_layout_step_x: (visIdx: number): number => g_api.morse_ui_layout_step_x(visIdx),
  morse_ui_layout_tie_gap_w: (visIdx: number): number => g_api.morse_ui_layout_tie_gap_w(visIdx),
  morse_ui_sync_perf_lock: (slot: number, lockMask: number, uiFlags: number): number =>
    g_api.morse_ui_sync_perf_lock(slot, lockMask, uiFlags),
  morse_ui_sync_midi_header: (slot: number, enabled: number, pgmEnabled: number, channelFilter: number, profileId: number): number =>
    g_api.morse_ui_sync_midi_header(slot, enabled, pgmEnabled, channelFilter, profileId),
  morse_ui_sync_midi_slot: (
    slot: number, idx: number, enabled: number, ch: number, cc: number, kind: number,
    targetId: number, mode: number, curve: number, invert: number, pickup: number, minNorm: number, maxNorm: number
  ): number =>
    g_api.morse_ui_sync_midi_slot(slot, idx, enabled, ch, cc, kind, targetId, mode, curve, invert, pickup, minNorm, maxNorm),
  morse_ui_sync_midi_learn: (
    slot: number, status: number, targetKind: number, targetId: number, mode: number, ch: number, cc: number, hostLiveSeen: number
  ): number =>
    g_api.morse_ui_sync_midi_learn(slot, status, targetKind, targetId, mode, ch, cc, hostLiveSeen),
  morse_ui_push_midi_monitor: (
    slot: number, source: number, channel: number, cc: number, val: number,
    targetKind: number, targetId: number, norm: number, pickupWait: number
  ): number =>
    g_api.morse_ui_push_midi_monitor(slot, source, channel, cc, val, targetKind, targetId, norm, pickupWait),
  morse_ui_get_perf_mode: (slot: number): number => g_api.morse_ui_get_perf_mode(slot),
  morse_ui_get_perf_lock_mask: (slot: number): number => g_api.morse_ui_get_perf_lock_mask(slot),
  morse_ui_get_ui_flags: (slot: number): number => g_api.morse_ui_get_ui_flags(slot),
  morse_ui_get_midi_enabled: (slot: number): number => g_api.morse_ui_get_midi_enabled(slot),
  morse_ui_get_midi_pgm_enabled: (slot: number): number => g_api.morse_ui_get_midi_pgm_enabled(slot),
  morse_ui_get_midi_ch_filter: (slot: number): number => g_api.morse_ui_get_midi_ch_filter(slot),
  morse_ui_get_midi_profile_id: (slot: number): number => g_api.morse_ui_get_midi_profile_id(slot),
  morse_ui_get_midi_slot_packed: (slot: number, idx: number): number => g_api.morse_ui_get_midi_slot_packed(slot, idx),
  morse_ui_get_midi_slot_target_id: (slot: number, idx: number): number => g_api.morse_ui_get_midi_slot_target_id(slot, idx),
  morse_ui_get_midi_slot_min: (slot: number, idx: number): number => g_api.morse_ui_get_midi_slot_min(slot, idx),
  morse_ui_get_midi_slot_max: (slot: number, idx: number): number => g_api.morse_ui_get_midi_slot_max(slot, idx),
  morse_ui_clear_user_presets: (slot: number): number => g_api.morse_ui_clear_user_presets(slot),
  morse_ui_begin_user_preset_name: (slot: number): number => g_api.morse_ui_begin_user_preset_name(slot),
  morse_ui_push_user_preset_name_char: (slot: number, charCode: number): number =>
    g_api.morse_ui_push_user_preset_name_char(slot, charCode),
  morse_ui_commit_user_preset_slot: (
    slot: number, idx: number, fav: number, steps: number, bpm: number, div: number, baseFactory: number
  ): number => g_api.morse_ui_commit_user_preset_slot(slot, idx, fav, steps, bpm, div, baseFactory),
  morse_ui_get_user_preset_count: (slot: number): number => g_api.morse_ui_get_user_preset_count(slot),
  morse_ui_get_user_preset_name_len: (slot: number, idx: number): number =>
    g_api.morse_ui_get_user_preset_name_len(slot, idx),
  morse_ui_get_user_preset_name_char: (slot: number, idx: number, pos: number): number =>
    g_api.morse_ui_get_user_preset_name_char(slot, idx, pos),
};

// Guarded non-executing reference so GeaStack retains the complete MORSE_UI_EXPORTS record struct
const __morseUiKeepAlive = new Uint8Array(0);
if (__morseUiKeepAlive.length > 0) {
  const s = MORSE_UI_EXPORTS.morse_ui_create();
  MORSE_UI_EXPORTS.morse_ui_set_time_ms(s, 0);
  MORSE_UI_EXPORTS.morse_ui_pointer_down(s, 0, 0, 0);
  MORSE_UI_EXPORTS.morse_ui_pointer_move(s, 0, 0, 0);
  MORSE_UI_EXPORTS.morse_ui_pointer_up(s);
  MORSE_UI_EXPORTS.morse_ui_pointer_cancel(s);
  MORSE_UI_EXPORTS.morse_ui_pointer_leave(s);
  MORSE_UI_EXPORTS.morse_ui_pointer_enter(s, 0, 0);
  MORSE_UI_EXPORTS.morse_ui_capture_lost(s);
  MORSE_UI_EXPORTS.morse_ui_key_down(s, 0, 0);
  MORSE_UI_EXPORTS.morse_ui_wheel(s, 0, 0, 0);
  MORSE_UI_EXPORTS.morse_ui_set_host_param(s, 108, 0.5);
  MORSE_UI_EXPORTS.morse_ui_set_knob(s, 0, 0.5);
  MORSE_UI_EXPORTS.morse_ui_sync_step(s, 0, 0, 0, 1, 0, 1, 1.0, -1.0);
  MORSE_UI_EXPORTS.morse_ui_set_playhead(s, 0);
  MORSE_UI_EXPORTS.morse_ui_update_telemetry(s, 0, 0, 0, 0, -1, 0, 0, 120.0, 0, 0);
  const sink =
    MORSE_UI_EXPORTS.morse_ui_render(s) +
    MORSE_UI_EXPORTS.morse_ui_is_dirty(s) +
    MORSE_UI_EXPORTS.morse_ui_dirty_is_full(s) +
    MORSE_UI_EXPORTS.morse_ui_dirty_x(s) +
    MORSE_UI_EXPORTS.morse_ui_dirty_y(s) +
    MORSE_UI_EXPORTS.morse_ui_dirty_w(s) +
    MORSE_UI_EXPORTS.morse_ui_dirty_h(s) +
    MORSE_UI_EXPORTS.morse_ui_event_count(s) +
    MORSE_UI_EXPORTS.morse_ui_event_type(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_event_id_a(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_event_id_b(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_event_id_c(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_event_val_a(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_event_val_b(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_events_clear(s) +
    MORSE_UI_EXPORTS.morse_ui_cmd_count(s) +
    MORSE_UI_EXPORTS.morse_ui_cmd_overflow(s) +
    MORSE_UI_EXPORTS.morse_ui_cmd_opcode(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_cmd_x(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_cmd_y(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_cmd_w(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_cmd_h(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_cmd_p0(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_cmd_p1(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_cmd_color(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_cmd_color2(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_cmd_text_offset(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_cmd_text_length(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_text_arena_used(s) +
    MORSE_UI_EXPORTS.morse_ui_text_arena_char(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_poly_used(s) +
    MORSE_UI_EXPORTS.morse_ui_poly_x(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_poly_y(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_knob(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_bank(s) +
    MORSE_UI_EXPORTS.morse_ui_get_chain(s) +
    MORSE_UI_EXPORTS.morse_ui_get_division(s) +
    MORSE_UI_EXPORTS.morse_ui_get_length(s) +
    MORSE_UI_EXPORTS.morse_ui_get_bypass(s) +
    MORSE_UI_EXPORTS.morse_ui_get_preset(s) +
    MORSE_UI_EXPORTS.morse_ui_get_preset_modified(s) +
    MORSE_UI_EXPORTS.morse_ui_get_overlay(s) +
    MORSE_UI_EXPORTS.morse_ui_get_undo_depth(s) +
    MORSE_UI_EXPORTS.morse_ui_get_redo_depth(s) +
    MORSE_UI_EXPORTS.morse_ui_get_env_compute_count(s) +
    MORSE_UI_EXPORTS.morse_ui_get_env_curve_l(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_active_drag_knob(s) +
    MORSE_UI_EXPORTS.morse_ui_get_follow_playback(s) +
    MORSE_UI_EXPORTS.morse_ui_get_sel_start(s) +
    MORSE_UI_EXPORTS.morse_ui_get_sel_end(s) +
    MORSE_UI_EXPORTS.morse_ui_get_step_mode(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_step_tie(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_step_staccato(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_step_enabled(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_step_ratchet(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_step_level(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_step_gate_override(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_layout_knob_cx(0) +
    MORSE_UI_EXPORTS.morse_ui_layout_knob_cy(0) +
    MORSE_UI_EXPORTS.morse_ui_layout_step_x(0) +
    MORSE_UI_EXPORTS.morse_ui_layout_tie_gap_w(0) +
    MORSE_UI_EXPORTS.morse_ui_sync_perf_lock(s, 0, 0) +
    MORSE_UI_EXPORTS.morse_ui_sync_midi_header(s, 1, 1, 0, 1) +
    MORSE_UI_EXPORTS.morse_ui_sync_midi_slot(s, 0, 1, 0, 11, 1, 108, 0, 0, 0, 0, 0.0, 1.0) +
    MORSE_UI_EXPORTS.morse_ui_sync_midi_learn(s, 0, 0, 0, 0, 0, 0, 0) +
    MORSE_UI_EXPORTS.morse_ui_push_midi_monitor(s, 1, 1, 11, 64, 1, 108, 0.5, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_perf_mode(s) +
    MORSE_UI_EXPORTS.morse_ui_get_perf_lock_mask(s) +
    MORSE_UI_EXPORTS.morse_ui_get_ui_flags(s) +
    MORSE_UI_EXPORTS.morse_ui_get_midi_enabled(s) +
    MORSE_UI_EXPORTS.morse_ui_get_midi_pgm_enabled(s) +
    MORSE_UI_EXPORTS.morse_ui_get_midi_ch_filter(s) +
    MORSE_UI_EXPORTS.morse_ui_get_midi_profile_id(s) +
    MORSE_UI_EXPORTS.morse_ui_get_midi_slot_packed(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_midi_slot_target_id(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_midi_slot_min(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_midi_slot_max(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_clear_user_presets(s) +
    MORSE_UI_EXPORTS.morse_ui_begin_user_preset_name(s) +
    MORSE_UI_EXPORTS.morse_ui_push_user_preset_name_char(s, 65) +
    MORSE_UI_EXPORTS.morse_ui_commit_user_preset_slot(s, 0, 0, 16, 120.0, 4, 2) +
    MORSE_UI_EXPORTS.morse_ui_get_user_preset_count(s) +
    MORSE_UI_EXPORTS.morse_ui_get_user_preset_name_len(s, 0) +
    MORSE_UI_EXPORTS.morse_ui_get_user_preset_name_char(s, 0, 0) +
    MORSE_UI_EXPORTS.morse_ui_destroy(s);
  console.log(sink);
}
