export type LiveChannelMode = 'mono-left' | 'mono-right' | 'stereo';

export interface AudioInputDevice {
  deviceId: string;
  label: string;
}

/**
 * Real-time microphone / instrument interface input via getUserMedia.
 * - Requests echoCancellation/noiseSuppression/autoGainControl = false for clean instrument signal.
 * - Starts with monitoring disabled to prevent acoustic feedback loops.
 * - Cleanly releases MediaStreamTracks when deactivated.
 */
export class AudioInput {
  private readonly ctx: AudioContext;
  public readonly outputNode: GainNode;
  private readonly monitorGainNode: GainNode;
  private readonly splitter: ChannelSplitterNode;
  private readonly merger: ChannelMergerNode;

  private stream: MediaStream | null = null;
  private sourceNode: MediaStreamAudioSourceNode | null = null;

  private active = false;
  private monitoring = false; // Always starts OFF for feedback safety
  private inputGain = 1.0;
  private channelMode: LiveChannelMode = 'mono-left';
  private selectedDeviceId = '';

  constructor(ctx: AudioContext) {
    this.ctx = ctx;
    this.splitter = ctx.createChannelSplitter(2);
    this.merger = ctx.createChannelMerger(2);
    this.monitorGainNode = ctx.createGain();
    this.monitorGainNode.gain.value = 0.0;
    this.outputNode = ctx.createGain();
    this.outputNode.gain.value = 1.0;

    this.merger.connect(this.monitorGainNode);
    this.monitorGainNode.connect(this.outputNode);
    this.rewireChannelRouting();
  }

  public isActive(): boolean {
    return this.active;
  }

  public isMonitoring(): boolean {
    return this.monitoring;
  }

  public getChannelMode(): LiveChannelMode {
    return this.channelMode;
  }

  public getSelectedDeviceId(): string {
    return this.selectedDeviceId;
  }

  public async listDevices(): Promise<AudioInputDevice[]> {
    if (!navigator.mediaDevices || !navigator.mediaDevices.enumerateDevices) {
      return [];
    }
    try {
      const devices = await navigator.mediaDevices.enumerateDevices();
      return devices
        .filter((d) => d.kind === 'audioinput')
        .map((d, idx) => ({
          deviceId: d.deviceId,
          label: d.label || `Audio Input ${idx + 1}`,
        }));
    } catch {
      return [];
    }
  }

  public async enable(deviceId?: string): Promise<AudioInputDevice[]> {
    if (!navigator.mediaDevices || !navigator.mediaDevices.getUserMedia) {
      throw new Error(
        'Live audio input is unavailable in this browser or preview frame (navigator.mediaDevices.getUserMedia is blocked or unsupported).'
      );
    }

    this.disable();

    const targetId = deviceId ?? this.selectedDeviceId;
    const constraints: MediaStreamConstraints = {
      audio: {
        deviceId: targetId ? { exact: targetId } : undefined,
        echoCancellation: false,
        noiseSuppression: false,
        autoGainControl: false,
        channelCount: { ideal: 2 },
      },
      video: false,
    };

    let stream: MediaStream;
    try {
      stream = await navigator.mediaDevices.getUserMedia(constraints);
    } catch (err) {
      const name = err instanceof DOMException ? err.name : '';
      if (name === 'NotAllowedError' || name === 'PermissionDeniedError') {
        throw new Error(
          'Microphone/interface permission was denied. Check browser permissions or open the app in a standalone tab if the preview sandbox blocks audio capture.'
        );
      }
      if (name === 'NotFoundError' || name === 'DevicesNotFoundError') {
        throw new Error('No audio input device was found on this system.');
      }
      if (name === 'OverconstrainedError' && targetId) {
        // Fallback to default device if saved deviceId disappeared
        this.selectedDeviceId = '';
        return this.enable('');
      }
      throw new Error(
        `Unable to access live audio input (${err instanceof Error ? err.message : 'device error'}).`
      );
    }

    this.stream = stream;
    const tracks = stream.getAudioTracks();
    const activeSettings = tracks[0]?.getSettings();
    if (activeSettings?.deviceId) {
      this.selectedDeviceId = activeSettings.deviceId;
    }

    this.sourceNode = this.ctx.createMediaStreamSource(stream);
    this.sourceNode.connect(this.splitter);
    this.rewireChannelRouting();
    this.active = true;
    this.applyMonitorGain();

    return this.listDevices();
  }

  public disable(): void {
    if (this.sourceNode) {
      try {
        this.sourceNode.disconnect();
      } catch {
        // Ignore disconnect error
      }
      this.sourceNode = null;
    }
    if (this.stream) {
      for (const track of this.stream.getTracks()) {
        track.stop();
      }
      this.stream = null;
    }
    this.active = false;
    this.monitoring = false;
    this.applyMonitorGain();
  }

  public setMonitoring(enabled: boolean): void {
    this.monitoring = Boolean(enabled) && this.active;
    this.applyMonitorGain();
  }

  public setGain(level: number): void {
    this.inputGain = Math.max(0, Math.min(3.0, level));
    const now = this.ctx.currentTime;
    this.outputNode.gain.cancelScheduledValues(now);
    this.outputNode.gain.setTargetAtTime(this.inputGain, now, 0.015);
  }

  public setChannelMode(mode: LiveChannelMode): void {
    this.channelMode = mode;
    this.rewireChannelRouting();
  }

  private applyMonitorGain(): void {
    const now = this.ctx.currentTime;
    this.monitorGainNode.gain.cancelScheduledValues(now);
    this.monitorGainNode.gain.setTargetAtTime(this.monitoring ? 1.0 : 0.0, now, 0.015);
  }

  private rewireChannelRouting(): void {
    try {
      this.splitter.disconnect();
    } catch {
      // Ignore if not connected
    }

    if (this.channelMode === 'mono-left') {
      this.splitter.connect(this.merger, 0, 0);
      this.splitter.connect(this.merger, 0, 1);
    } else if (this.channelMode === 'mono-right') {
      this.splitter.connect(this.merger, 1, 0);
      this.splitter.connect(this.merger, 1, 1);
    } else {
      this.splitter.connect(this.merger, 0, 0);
      this.splitter.connect(this.merger, 1, 1);
    }
  }

  public dispose(): void {
    this.disable();
    try {
      this.splitter.disconnect();
      this.merger.disconnect();
      this.monitorGainNode.disconnect();
      this.outputNode.disconnect();
    } catch {
      // Safe cleanup
    }
  }
}
