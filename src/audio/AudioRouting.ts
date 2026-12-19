export type AudioSourceType = 'synth' | 'file' | 'live';

/**
 * Click-free stereo audio source router feeding the MORSE AudioWorklet input stage.
 * Guarantees smooth crossfades between Demo Synth, Audio File, and Live Input.
 */
export class AudioRouting {
  private readonly ctx: AudioContext;
  public readonly inputGainNode: GainNode;
  public readonly masterSafetyGain: GainNode;

  private readonly synthGate: GainNode;
  private readonly fileGate: GainNode;
  private readonly liveGate: GainNode;

  private activeSource: AudioSourceType = 'synth';

  constructor(ctx: AudioContext) {
    this.ctx = ctx;

    this.synthGate = ctx.createGain();
    this.fileGate = ctx.createGain();
    this.liveGate = ctx.createGain();

    this.synthGate.gain.value = 1.0;
    this.fileGate.gain.value = 0.0;
    this.liveGate.gain.value = 0.0;

    this.inputGainNode = ctx.createGain();
    this.inputGainNode.gain.value = 1.0;

    this.masterSafetyGain = ctx.createGain();
    this.masterSafetyGain.gain.value = 1.0;

    this.synthGate.connect(this.inputGainNode);
    this.fileGate.connect(this.inputGainNode);
    this.liveGate.connect(this.inputGainNode);
  }

  public connectSources(
    synthOut: AudioNode,
    fileOut: AudioNode,
    liveOut: AudioNode
  ): void {
    synthOut.connect(this.synthGate);
    fileOut.connect(this.fileGate);
    liveOut.connect(this.liveGate);
  }

  public selectSource(source: AudioSourceType): void {
    this.activeSource = source;
    const now = this.ctx.currentTime;
    const tau = 0.012;

    this.synthGate.gain.cancelScheduledValues(now);
    this.fileGate.gain.cancelScheduledValues(now);
    this.liveGate.gain.cancelScheduledValues(now);

    this.synthGate.gain.setTargetAtTime(source === 'synth' ? 1.0 : 0.0, now, tau);
    this.fileGate.gain.setTargetAtTime(source === 'file' ? 1.0 : 0.0, now, tau);
    this.liveGate.gain.setTargetAtTime(source === 'live' ? 1.0 : 0.0, now, tau);
  }

  public getActiveSource(): AudioSourceType {
    return this.activeSource;
  }

  public setInputGainDb(db: number): void {
    const safeDb = Math.max(-24, Math.min(18, Number.isFinite(db) ? db : 0));
    const linear = Math.pow(10, safeDb / 20);
    const now = this.ctx.currentTime;
    this.inputGainNode.gain.cancelScheduledValues(now);
    this.inputGainNode.gain.setTargetAtTime(linear, now, 0.01);
  }

  public triggerSafetyMute(): void {
    const now = this.ctx.currentTime;
    this.masterSafetyGain.gain.cancelScheduledValues(now);
    this.masterSafetyGain.gain.setValueAtTime(this.masterSafetyGain.gain.value, now);
    this.masterSafetyGain.gain.linearRampToValueAtTime(0.0, now + 0.01);
  }

  public releaseSafetyMute(): void {
    const now = this.ctx.currentTime;
    this.masterSafetyGain.gain.cancelScheduledValues(now);
    this.masterSafetyGain.gain.setTargetAtTime(1.0, now, 0.012);
  }

  public dispose(): void {
    try {
      this.synthGate.disconnect();
      this.fileGate.disconnect();
      this.liveGate.disconnect();
      this.inputGainNode.disconnect();
      this.masterSafetyGain.disconnect();
    } catch {
      // Safe cleanup
    }
  }
}
