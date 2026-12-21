/**
 * GeaStack C++20 native entry point for MORSE Mini Editor UI PoC.
 * Exports a strictly multi-instance `MorseUiSlot` factory + flat numeric command-buffer
 * accessors so C++ host code (rasterizer / VST3 IPlugView) drives the canonical TS UI
 * with ZERO singletons and ZERO per-frame allocations.
 */

import { renderMorseMiniEditor } from './controls/MorseMiniRenderer';
import { MorseMiniState } from './core/MorseMiniState';
import {
  handlePointerDown,
  handlePointerMove,
  handlePointerUp,
  handleWheel,
} from './interaction/MorseMiniController';
import { EDITOR_BASE_HEIGHT, EDITOR_BASE_WIDTH, STEP_COUNT } from './layout/MorseLayout';
import { CMD_STRIDE, RenderCommandBuffer } from './rendering/RenderCommandBuffer';

export class MorseUiSlot {
  public readonly state: MorseMiniState;
  public readonly commands: RenderCommandBuffer;

  constructor() {
    this.state = new MorseMiniState();
    this.commands = new RenderCommandBuffer();
  }
}

export const morseUiNativeApi = {
  baseWidth(): number {
    return EDITOR_BASE_WIDTH;
  },
  baseHeight(): number {
    return EDITOR_BASE_HEIGHT;
  },
  createSlot(): MorseUiSlot {
    return new MorseUiSlot();
  },
  renderFrame(slot: MorseUiSlot): number {
    renderMorseMiniEditor(slot.state, slot.commands);
    slot.state.dirty = 0;
    return slot.commands.count;
  },
  getCommandCount(slot: MorseUiSlot): number {
    return slot.commands.count;
  },
  getCommandOpcode(slot: MorseUiSlot, idx: number): number {
    return slot.commands.opcodes[idx];
  },
  getCommandColor(slot: MorseUiSlot, idx: number): number {
    return slot.commands.colors[idx];
  },
  getCommandParam(slot: MorseUiSlot, idx: number, field: number): number {
    return slot.commands.params[idx * CMD_STRIDE + field];
  },
  getTextArenaLength(slot: MorseUiSlot): number {
    return slot.commands.textLen;
  },
  getTextArenaChar(slot: MorseUiSlot, idx: number): number {
    return slot.commands.textArena[idx];
  },
  pointerDown(slot: MorseUiSlot, x: number, y: number, button: number): number {
    return handlePointerDown(slot.state, x, y, button);
  },
  pointerMove(slot: MorseUiSlot, x: number, y: number): number {
    return handlePointerMove(slot.state, x, y);
  },
  pointerUp(slot: MorseUiSlot): number {
    return handlePointerUp(slot.state);
  },
  wheel(slot: MorseUiSlot, x: number, y: number, deltaY: number): number {
    return handleWheel(slot.state, x, y, deltaY);
  },
  setBpm(slot: MorseUiSlot, bpm: number): void {
    slot.state.bpm = bpm;
    slot.state.markDirty();
  },
  setDivision(slot: MorseUiSlot, divIdx: number): void {
    slot.state.divisionIndex = divIdx | 0;
    slot.state.markDirty();
  },
  setKnob(slot: MorseUiSlot, idx: number, val: number): void {
    slot.state.setKnobValue(idx | 0, val);
  },
  getKnob(slot: MorseUiSlot, idx: number): number {
    return slot.state.getKnobValue(idx | 0);
  },
  setBank(slot: MorseUiSlot, bank: number): void {
    slot.state.selectedBank = bank ? 1 : 0;
    slot.state.markDirty();
  },
  getBank(slot: MorseUiSlot): number {
    return slot.state.selectedBank;
  },
  setBypass(slot: MorseUiSlot, bypass: number): void {
    slot.state.bypass = bypass ? 1 : 0;
    slot.state.markDirty();
  },
  getBypass(slot: MorseUiSlot): number {
    return slot.state.bypass;
  },
  setPlayhead(slot: MorseUiSlot, step: number): void {
    slot.state.playheadStep = step | 0;
    slot.state.markDirty();
  },
  setActiveLength(slot: MorseUiSlot, len: number): void {
    slot.state.setActiveLength(len | 0);
  },
  getActiveLength(slot: MorseUiSlot): number {
    return slot.state.getActiveLength();
  },
  getStepMode(slot: MorseUiSlot, idx: number): number {
    return slot.state.getStepMode(idx | 0);
  },
  getStepTie(slot: MorseUiSlot, idx: number): number {
    return slot.state.getStepTie(idx | 0);
  },
  getStepStaccato(slot: MorseUiSlot, idx: number): number {
    return slot.state.getStepStaccato(idx | 0);
  },
  setStepState(slot: MorseUiSlot, idx: number, mode: number, tie: number, staccato: number): void {
    if (idx < 0 || idx >= STEP_COUNT) return;
    slot.state.setStepMode(idx | 0, mode | 0);
    slot.state.setStepTie(idx | 0, tie | 0);
    slot.state.setStepStaccato(idx | 0, staccato | 0);
  },
  getDirty(slot: MorseUiSlot): number {
    return slot.state.dirty;
  },
  getRevision(slot: MorseUiSlot): number {
    return slot.state.revision;
  },
  getLastChangedParam(slot: MorseUiSlot): number {
    return slot.state.lastChangedParam;
  },
  getLastChangedValue(slot: MorseUiSlot): number {
    return slot.state.lastChangedValue;
  },
  getDivision(slot: MorseUiSlot): number {
    return slot.state.divisionIndex;
  },
};

// Keep every exported API method live through geatsc reachability analysis without runtime overhead.
if (Math.random() < -1.0) {
  const s = morseUiNativeApi.createSlot();
  morseUiNativeApi.setBpm(s, 120);
  morseUiNativeApi.setDivision(s, 3);
  morseUiNativeApi.setKnob(s, 0, 0.5);
  morseUiNativeApi.setBank(s, 0);
  morseUiNativeApi.setBypass(s, 0);
  morseUiNativeApi.setPlayhead(s, 0);
  morseUiNativeApi.setActiveLength(s, 12);
  morseUiNativeApi.setStepState(s, 0, 1, 0, 0);
  morseUiNativeApi.pointerDown(s, 10, 10, 0);
  morseUiNativeApi.pointerMove(s, 12, 12);
  morseUiNativeApi.pointerUp(s);
  morseUiNativeApi.wheel(s, 10, 10, 1);
  const c = morseUiNativeApi.renderFrame(s);
  const sink =
    c +
    morseUiNativeApi.baseWidth() +
    morseUiNativeApi.baseHeight() +
    morseUiNativeApi.getCommandCount(s) +
    morseUiNativeApi.getCommandOpcode(s, 0) +
    morseUiNativeApi.getCommandColor(s, 0) +
    morseUiNativeApi.getCommandParam(s, 0, 0) +
    morseUiNativeApi.getTextArenaLength(s) +
    morseUiNativeApi.getTextArenaChar(s, 0) +
    morseUiNativeApi.getKnob(s, 0) +
    morseUiNativeApi.getBank(s) +
    morseUiNativeApi.getBypass(s) +
    morseUiNativeApi.getActiveLength(s) +
    morseUiNativeApi.getStepMode(s, 0) +
    morseUiNativeApi.getStepTie(s, 0) +
    morseUiNativeApi.getStepStaccato(s, 0) +
    morseUiNativeApi.getDirty(s) +
    morseUiNativeApi.getRevision(s) +
    morseUiNativeApi.getLastChangedParam(s) +
    morseUiNativeApi.getLastChangedValue(s) +
    morseUiNativeApi.getDivision(s);
  console.log(sink);
}

