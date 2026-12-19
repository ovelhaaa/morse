export interface AudioFileMetadata {
  name: string;
  duration: number;
  sampleRate: number;
  numberOfChannels: number;
  peaks: Float32Array;
}

/**
 * Web Audio file player supporting WAV, MP3, and browser-decodable formats.
 * Uses native AudioBufferSourceNode looping and exact AudioContext clock offset tracking.
 */
export class AudioFilePlayer {
  private readonly ctx: AudioContext;
  public readonly outputNode: GainNode;

  private buffer: AudioBuffer | null = null;
  private sourceNode: AudioBufferSourceNode | null = null;
  private metadata: AudioFileMetadata | null = null;

  private playing = false;
  private looping = true;
  private offsetSec = 0;
  private startedAtCtxTime = 0;
  private gainLevel = 1.0;

  private onEndedCallback: (() => void) | null = null;

  constructor(ctx: AudioContext) {
    this.ctx = ctx;
    this.outputNode = ctx.createGain();
    this.outputNode.gain.value = 1.0;
  }

  public setOnEnded(cb: (() => void) | null): void {
    this.onEndedCallback = cb;
  }

  public async loadFile(file: File): Promise<AudioFileMetadata> {
    this.stop();
    const arrayBuffer = await file.arrayBuffer();
    let decoded: AudioBuffer;
    try {
      decoded = await this.ctx.decodeAudioData(arrayBuffer.slice(0));
    } catch (err) {
      throw new Error(
        `Could not decode "${file.name}". Please choose a valid WAV, MP3, OGG, or browser-supported audio file.`
      );
    }

    this.buffer = decoded;
    this.offsetSec = 0;
    const peaks = this.computeWaveformPeaks(decoded, 240);
    this.metadata = {
      name: file.name,
      duration: decoded.duration,
      sampleRate: decoded.sampleRate,
      numberOfChannels: decoded.numberOfChannels,
      peaks,
    };
    return this.metadata;
  }

  private computeWaveformPeaks(buffer: AudioBuffer, bins: number): Float32Array {
    const peaks = new Float32Array(bins);
    const ch0 = buffer.getChannelData(0);
    const ch1 = buffer.numberOfChannels > 1 ? buffer.getChannelData(1) : null;
    const total = ch0.length;
    if (total === 0) return peaks;

    const samplesPerBin = Math.max(1, Math.floor(total / bins));
    const stride = Math.max(1, Math.floor(samplesPerBin / 64));

    for (let b = 0; b < bins; b++) {
      const start = b * samplesPerBin;
      const end = Math.min(total, start + samplesPerBin);
      let maxVal = 0;
      for (let i = start; i < end; i += stride) {
        const a0 = Math.abs(ch0[i]);
        const a1 = ch1 ? Math.abs(ch1[i]) : a0;
        const m = a0 > a1 ? a0 : a1;
        if (m > maxVal) maxVal = m;
      }
      peaks[b] = maxVal;
    }
    return peaks;
  }

  public getMetadata(): AudioFileMetadata | null {
    return this.metadata;
  }

  public hasBuffer(): boolean {
    return this.buffer !== null;
  }

  public isPlaying(): boolean {
    return this.playing;
  }

  public isLooping(): boolean {
    return this.looping;
  }

  public setLoop(loop: boolean): void {
    this.looping = loop;
    if (this.sourceNode) {
      this.sourceNode.loop = loop;
    }
  }

  public setGain(level: number): void {
    this.gainLevel = Math.max(0, Math.min(2.0, level));
    const now = this.ctx.currentTime;
    this.outputNode.gain.cancelScheduledValues(now);
    this.outputNode.gain.setTargetAtTime(this.gainLevel, now, 0.015);
  }

  public getCurrentPosition(): number {
    if (!this.buffer || this.buffer.duration <= 0) return 0;
    if (!this.playing) return Math.min(this.offsetSec, this.buffer.duration);
    const elapsed = this.offsetSec + (this.ctx.currentTime - this.startedAtCtxTime);
    if (this.looping) {
      return ((elapsed % this.buffer.duration) + this.buffer.duration) % this.buffer.duration;
    }
    return Math.min(elapsed, this.buffer.duration);
  }

  public play(): void {
    if (!this.buffer || this.playing) return;
    this.startSourceAt(this.offsetSec);
  }

  public pause(): void {
    if (!this.playing || !this.buffer) return;
    this.offsetSec = this.getCurrentPosition();
    this.teardownSource();
    this.playing = false;
  }

  public stop(): void {
    this.teardownSource();
    this.playing = false;
    this.offsetSec = 0;
  }

  public seek(positionSec: number): void {
    if (!this.buffer) return;
    const clamped = Math.max(0, Math.min(this.buffer.duration, positionSec));
    this.offsetSec = clamped;
    if (this.playing) {
      this.teardownSource();
      this.startSourceAt(clamped);
    }
  }

  private startSourceAt(offset: number): void {
    if (!this.buffer) return;
    this.teardownSource();

    const src = this.ctx.createBufferSource();
    src.buffer = this.buffer;
    src.loop = this.looping;
    src.loopStart = 0;
    src.loopEnd = this.buffer.duration;
    src.connect(this.outputNode);

    const safeOffset =
      this.buffer.duration > 0 ? offset % this.buffer.duration : 0;

    const now = this.ctx.currentTime;
    this.outputNode.gain.cancelScheduledValues(now);
    this.outputNode.gain.setValueAtTime(0.0001, now);
    this.outputNode.gain.linearRampToValueAtTime(this.gainLevel, now + 0.012);

    this.startedAtCtxTime = now;
    this.offsetSec = safeOffset;
    this.playing = true;
    this.sourceNode = src;

    src.onended = () => {
      if (this.sourceNode === src && !this.looping) {
        this.playing = false;
        this.offsetSec = 0;
        this.sourceNode = null;
        this.onEndedCallback?.();
      }
    };

    src.start(now, safeOffset);
  }

  private teardownSource(): void {
    if (this.sourceNode) {
      const src = this.sourceNode;
      this.sourceNode = null;
      src.onended = null;
      try {
        src.stop();
      } catch {
        // Ignore if already stopped
      }
      try {
        src.disconnect();
      } catch {
        // Ignore disconnect error
      }
    }
  }

  public dispose(): void {
    this.stop();
    try {
      this.outputNode.disconnect();
    } catch {
      // Safe cleanup
    }
  }
}
