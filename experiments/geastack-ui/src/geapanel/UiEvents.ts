/**
 * GeaPanel — Consumable Host/Plugin UI Event Queue
 *
 * Strict one-shot, non-allocating SoA ring/queue of outgoing user-initiated
 * gestures. Host -> GUI synchronization NEVER pushes events into this queue,
 * guaranteeing zero feedback loops and zero spurious edits on hover.
 *
 * Continuous parameter gestures ALWAYS emit the exact DAW automation protocol:
 *   UI_EVENT_BEGIN_PARAM_EDIT -> UI_EVENT_CHANGE_PARAM* -> UI_EVENT_END_PARAM_EDIT
 */

export const UI_EVENT_NONE = 0;
export const UI_EVENT_BEGIN_PARAM_EDIT = 1;
export const UI_EVENT_CHANGE_PARAM = 2;
export const UI_EVENT_END_PARAM_EDIT = 3;
export const UI_EVENT_SET_PARAM_INSTANT = 4;
export const UI_EVENT_STEP_EDIT = 5;
export const UI_EVENT_SELECT_BANK = 6;
export const UI_EVENT_SELECT_PRESET = 7;

export const MAX_UI_EVENTS = 256;

export class UiEventQueue {
  public count: number = 0;

  // Flat SoA event payload arrays (pre-allocated once, zero alloc per gesture)
  public types: Int32Array = new Int32Array(MAX_UI_EVENTS);
  public idA: Int32Array = new Int32Array(MAX_UI_EVENTS);
  public idB: Int32Array = new Int32Array(MAX_UI_EVENTS);
  public idC: Int32Array = new Int32Array(MAX_UI_EVENTS);
  public valA: Float64Array = new Float64Array(MAX_UI_EVENTS);
  public valB: Float64Array = new Float64Array(MAX_UI_EVENTS);

  public push(
    type: number,
    idA: number,
    idB: number,
    idC: number,
    valA: number,
    valB: number
  ): void {
    const idx = this.count;
    if (idx >= MAX_UI_EVENTS) return;
    this.types[idx] = type | 0;
    this.idA[idx] = idA | 0;
    this.idB[idx] = idB | 0;
    this.idC[idx] = idC | 0;
    this.valA[idx] = valA;
    this.valB[idx] = valB;
    this.count = idx + 1;
  }

  public clear(): void {
    this.count = 0;
  }

  public pushBeginParam(paramId: number): void {
    this.push(UI_EVENT_BEGIN_PARAM_EDIT, paramId, 0, 0, 0.0, 0.0);
  }

  public pushChangeParam(paramId: number, normalizedValue: number): void {
    this.push(UI_EVENT_CHANGE_PARAM, paramId, 0, 0, normalizedValue, 0.0);
  }

  public pushEndParam(paramId: number): void {
    this.push(UI_EVENT_END_PARAM_EDIT, paramId, 0, 0, 0.0, 0.0);
  }

  public pushInstantParam(paramId: number, normalizedValue: number): void {
    this.push(UI_EVENT_SET_PARAM_INSTANT, paramId, 0, 0, normalizedValue, 0.0);
  }

  /**
   * Step edit payload:
   *   idA = bankIndex (0=A, 1=B)
   *   idB = channelIndex (0=L or shared, 1=R in Independent mode; 2=both L+R)
   *   idC = (stepIndex & 63) | ((enabled ? 1 : 0) << 6) | ((tieToNext ? 1 : 0) << 7) | ((ratchet & 7) << 8)
   *   valA = level [0..1]
   *   valB = gateOverride (<0 means null / global gate, else [0.01..1.0])
   */
  public pushStepEdit(
    bankIndex: number,
    channelIndex: number,
    stepIndex: number,
    enabled: number,
    tieToNext: number,
    ratchet: number,
    level: number,
    gateOverride: number
  ): void {
    const packed =
      (stepIndex & 63) |
      ((enabled !== 0 ? 1 : 0) << 6) |
      ((tieToNext !== 0 ? 1 : 0) << 7) |
      ((ratchet & 7) << 8);
    this.push(UI_EVENT_STEP_EDIT, bankIndex, channelIndex, packed, level, gateOverride);
  }

  public pushSelectBank(bankIndex: number): void {
    this.push(UI_EVENT_SELECT_BANK, bankIndex, 0, 0, bankIndex !== 0 ? 1.0 : 0.0, 0.0);
  }

  public pushSelectPreset(presetIndex: number, normalizedValue: number): void {
    this.push(UI_EVENT_SELECT_PRESET, presetIndex, 0, 0, normalizedValue, 0.0);
  }
}
