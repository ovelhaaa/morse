import {
  DspParameters,
  PatternBankId,
  Step,
  TelemetrySnapshot,
} from '../dsp/DspTypes';
import { SCOPE_SIZE } from '../dsp/MorseProcessor';
import morseWorkletUrl from '../worklets/morse.worklet.ts?worker&url';
import { AudioFileMetadata, AudioFilePlayer } from './AudioFilePlayer';
import { AudioInput, AudioInputDevice, LiveChannelMode } from './AudioInput';
import { AudioRouting, AudioSourceType } from './AudioRouting';
import { DemoSynth, SynthChord, SynthTimbre } from './DemoSynth';

export type WorkletStatus = 'idle' | 'initializing' | 'ready' | 'error';

export interface EngineStatusInfo {
  status: WorkletStatus;
  sampleRate: number;
  baseLatencyMs: number | null;
  contextState: AudioContextState | 'uninitialized';
  errorMessage: string | null;
}

type TelemetryListener = (snapshot: TelemetrySnapshot) => void;
type StatusListener = (info: EngineStatusInfo) => void;
type SynthChordListener = (chord: SynthChord) => void;

/**
 * Singleton-safe, React StrictMode-compatible Web Audio engine coordinating:
 * - Single AudioContext lifecycle
 * - Real-time MORSE AudioWorkletProcessor node
 * - DemoSynth, AudioFilePlayer, and Live AudioInput routing
 * - Throttled telemetry subscription without driving DSP clock from UI
 */
export class AudioEngine {
  private static instance: AudioEngine | null = null;

  private ctx: AudioContext | null = null;
  private workletNode: AudioWorkletNode | null = null;
  private routing: AudioRouting | null = null;
  private demoSynth: DemoSynth | null = null;
  private filePlayer: AudioFilePlayer | null = null;
  private liveInput: AudioInput | null = null;

  private initPromise: Promise<void> | null = null;
  private status: WorkletStatus = 'idle';
  private errorMessage: string | null = null;
  private lastCycleCount = -1;

  // Cached state synced automatically once the worklet finishes loading
  private cachedParams: Partial<DspParameters> = {};
  private cachedInputGainDb = 0;
  private cachedSource: AudioSourceType = 'synth';
  private cachedPatterns: Record<string, Step[]> = {};
  private cachedBank: PatternBankId | null = null;

  private readonly telemetryListeners = new Set<TelemetryListener>();
  private readonly statusListeners = new Set<StatusListener>();
  private readonly synthChordListeners = new Set<SynthChordListener>();

  private lastTelemetry: TelemetrySnapshot = {
    stepIndex: 0,
    stepPhase: 0,
    cycleProgress: 0,
    playingBank: 'A',
    pendingBank: null,
    chainPosition: 0,
    cycleCount: 0,
    transportState: 'stopped',
    inPeakL: 0,
    inPeakR: 0,
    inRmsL: 0,
    inRmsR: 0,
    outPeakL: 0,
    outPeakR: 0,
    outRmsL: 0,
    outRmsR: 0,
    envL: 0,
    envR: 0,
    scopeL: new Float32Array(SCOPE_SIZE),
    scopeR: new Float32Array(SCOPE_SIZE),
  };

  private constructor() {}

  public static getInstance(): AudioEngine {
    if (!AudioEngine.instance) {
      AudioEngine.instance = new AudioEngine();
    }
    return AudioEngine.instance;
  }

  public subscribeTelemetry(listener: TelemetryListener): () => void {
    this.telemetryListeners.add(listener);
    listener(this.lastTelemetry);
    return () => {
      this.telemetryListeners.delete(listener);
    };
  }

  public subscribeStatus(listener: StatusListener): () => void {
    this.statusListeners.add(listener);
    listener(this.getStatusInfo());
    return () => {
      this.statusListeners.delete(listener);
    };
  }

  public subscribeSynthChord(listener: SynthChordListener): () => void {
    this.synthChordListeners.add(listener);
    return () => {
      this.synthChordListeners.delete(listener);
    };
  }

  public getStatusInfo(): EngineStatusInfo {
    const baseLat =
      this.ctx && typeof this.ctx.baseLatency === 'number'
        ? Math.round(this.ctx.baseLatency * 1000 * 10) / 10
        : null;
    return {
      status: this.status,
      sampleRate: this.ctx?.sampleRate ?? 48000,
      baseLatencyMs: baseLat,
      contextState: this.ctx?.state ?? 'uninitialized',
      errorMessage: this.errorMessage,
    };
  }

  private emitStatus(): void {
    const info = this.getStatusInfo();
    this.statusListeners.forEach((cb) => cb(info));
  }

  /**
   * Initializes AudioContext and loads the MORSE AudioWorklet once.
   * Safe to call repeatedly from user gestures or StrictMode effects.
   */
  public async ensureInitialized(): Promise<void> {
    if (this.status === 'ready' && this.ctx && this.workletNode) {
      if (this.ctx.state === 'suspended') {
        await this.ctx.resume();
        this.emitStatus();
      }
      return;
    }

    if (this.initPromise) {
      await this.initPromise;
      if (this.ctx && this.ctx.state === 'suspended') {
        await this.ctx.resume();
        this.emitStatus();
      }
      return;
    }

    this.initPromise = this.performInit();
    try {
      await this.initPromise;
    } finally {
      this.initPromise = null;
    }
  }

  private async performInit(): Promise<void> {
    this.status = 'initializing';
    this.errorMessage = null;
    this.emitStatus();

    try {
      const AudioCtx =
        window.AudioContext ||
        (window as unknown as { webkitAudioContext: typeof AudioContext })
          .webkitAudioContext;

      if (!AudioCtx) {
        throw new Error('Web Audio API is not supported in this browser.');
      }

      const ctx = new AudioCtx({ latencyHint: 'interactive' });
      this.ctx = ctx;

      ctx.onstatechange = () => {
        this.emitStatus();
      };

      if (!ctx.audioWorklet) {
        throw new Error('AudioWorklet is not supported in this browser context.');
      }

      await ctx.audioWorklet.addModule(morseWorkletUrl);

      const workletNode = new AudioWorkletNode(ctx, 'morse-processor', {
        numberOfInputs: 1,
        numberOfOutputs: 1,
        outputChannelCount: [2],
        channelCount: 2,
        channelCountMode: 'explicit',
        channelInterpretation: 'speakers',
      });

      workletNode.onprocessorerror = (ev) => {
        this.status = 'error';
        this.errorMessage = `AudioWorklet runtime error: ${String(ev)}`;
        this.emitStatus();
      };

      workletNode.port.onmessage = (event: MessageEvent) => {
        const data = event.data;
        if (!data || data.type !== 'telemetry') return;

        this.lastTelemetry = data as TelemetrySnapshot;

        // Clock-synchronized auto chord progression for DemoSynth
        if (
          data.transportState === 'playing' &&
          data.cycleCount !== this.lastCycleCount
        ) {
          this.lastCycleCount = data.cycleCount;
          const nextChord = this.demoSynth?.onCycleAdvance(data.cycleCount);
          if (nextChord) {
            this.synthChordListeners.forEach((cb) => cb(nextChord));
          }
        }

        this.telemetryListeners.forEach((cb) => cb(this.lastTelemetry));
      };

      const routing = new AudioRouting(ctx);
      const demoSynth = new DemoSynth(ctx);
      const filePlayer = new AudioFilePlayer(ctx);
      const liveInput = new AudioInput(ctx);

      routing.connectSources(
        demoSynth.outputNode,
        filePlayer.outputNode,
        liveInput.outputNode
      );

      // Routing chain:
      // Sources -> Input Gain -> MORSE AudioWorklet (Output Gain + Metering) -> Safety Mute -> Destination
      routing.inputGainNode.connect(workletNode);
      workletNode.connect(routing.masterSafetyGain);
      routing.masterSafetyGain.connect(ctx.destination);

      this.workletNode = workletNode;
      this.routing = routing;
      this.demoSynth = demoSynth;
      this.filePlayer = filePlayer;
      this.liveInput = liveInput;

      // Flush cached configuration into newly initialized graph
      routing.selectSource(this.cachedSource);
      routing.setInputGainDb(this.cachedInputGainDb);
      if (Object.keys(this.cachedParams).length > 0) {
        workletNode.port.postMessage({ type: 'params', payload: this.cachedParams });
      }
      for (const [key, steps] of Object.entries(this.cachedPatterns)) {
        const [bank, channel] = key.split(':') as [PatternBankId, 'L' | 'R'];
        workletNode.port.postMessage({ type: 'pattern', bank, channel, steps });
      }
      if (this.cachedBank !== null) {
        workletNode.port.postMessage({
          type: 'selectBank',
          bank: this.cachedBank,
          forceImmediate: true,
        });
      }

      if (ctx.state === 'suspended') {
        await ctx.resume();
      }

      this.status = 'ready';
      this.errorMessage = null;
      this.emitStatus();
    } catch (err) {
      this.status = 'error';
      this.errorMessage =
        err instanceof Error ? err.message : 'Failed to initialize audio engine.';
      this.emitStatus();
      throw err;
    }
  }

  public updateParameters(params: Partial<DspParameters>): void {
    this.cachedParams = { ...this.cachedParams, ...params };
    this.workletNode?.port.postMessage({ type: 'params', payload: params });
  }

  public updatePattern(
    bank: PatternBankId,
    channel: 'L' | 'R',
    steps: Step[]
  ): void {
    this.cachedPatterns[`${bank}:${channel}`] = steps;
    this.workletNode?.port.postMessage({ type: 'pattern', bank, channel, steps });
  }

  public selectPlayingBank(bank: PatternBankId, forceImmediate = false): void {
    this.cachedBank = bank;
    this.workletNode?.port.postMessage({
      type: 'selectBank',
      bank,
      forceImmediate,
    });
  }

  public async play(): Promise<void> {
    await this.ensureInitialized();
    this.routing?.releaseSafetyMute();
    this.workletNode?.port.postMessage({ type: 'releasePanic' });
    this.workletNode?.port.postMessage({ type: 'transport', action: 'play' });
  }

  public pause(): void {
    this.workletNode?.port.postMessage({ type: 'transport', action: 'pause' });
  }

  public stop(): void {
    this.lastCycleCount = -1;
    this.cachedBank = null;
    this.workletNode?.port.postMessage({ type: 'transport', action: 'stop' });
  }

  public restartPattern(): void {
    this.workletNode?.port.postMessage({ type: 'transport', action: 'restart' });
  }

  public resetSequencer(): void {
    this.lastCycleCount = -1;
    this.workletNode?.port.postMessage({ type: 'transport', action: 'reset' });
  }

  /**
   * Emergency PANIC: smoothly mutes output, stops synth, file player, live input, and sequencer.
   */
  public panic(): void {
    this.routing?.triggerSafetyMute();
    this.workletNode?.port.postMessage({ type: 'panic' });
    this.demoSynth?.panicStop();
    this.filePlayer?.stop();
    this.liveInput?.disable();
    this.lastCycleCount = -1;
  }

  public setInputGainDb(db: number): void {
    this.cachedInputGainDb = db;
    this.routing?.setInputGainDb(db);
  }

  public async setAudioSource(source: AudioSourceType): Promise<void> {
    this.cachedSource = source;
    if (this.routing) {
      // Safely turn off previous active sources when leaving them
      if (source !== 'synth') {
        this.demoSynth?.setHold(false);
      }
      if (source !== 'file') {
        this.filePlayer?.pause();
      }
      if (source !== 'live') {
        this.liveInput?.disable();
      }
      this.routing.selectSource(source);
    }
  }

  // --- Demo Synth API ---
  public async setSynthHold(hold: boolean): Promise<void> {
    if (hold) {
      await this.ensureInitialized();
      this.routing?.releaseSafetyMute();
      this.workletNode?.port.postMessage({ type: 'releasePanic' });
    }
    this.demoSynth?.setHold(hold);
  }

  public setSynthTimbre(timbre: SynthTimbre): void {
    this.demoSynth?.setTimbre(timbre);
  }

  public setSynthChord(chord: SynthChord): void {
    this.demoSynth?.setChord(chord);
  }

  public setSynthAutoProgression(enabled: boolean): void {
    this.demoSynth?.setAutoProgression(enabled);
  }

  public setSynthGain(level: number): void {
    this.demoSynth?.setGain(level);
  }

  // --- Audio File Player API ---
  public async loadAudioFile(file: File): Promise<AudioFileMetadata> {
    await this.ensureInitialized();
    if (!this.filePlayer) {
      throw new Error('Audio file player is not initialized.');
    }
    return this.filePlayer.loadFile(file);
  }

  public async playAudioFile(restartPatternOnPlay = false): Promise<void> {
    await this.ensureInitialized();
    this.routing?.releaseSafetyMute();
    this.workletNode?.port.postMessage({ type: 'releasePanic' });
    if (restartPatternOnPlay) {
      this.restartPattern();
    }
    this.filePlayer?.play();
  }

  public pauseAudioFile(): void {
    this.filePlayer?.pause();
  }

  public stopAudioFile(): void {
    this.filePlayer?.stop();
  }

  public seekAudioFile(posSec: number): void {
    this.filePlayer?.seek(posSec);
  }

  public setAudioFileLoop(loop: boolean): void {
    this.filePlayer?.setLoop(loop);
  }

  public setAudioFileGain(level: number): void {
    this.filePlayer?.setGain(level);
  }

  public getAudioFilePosition(): number {
    return this.filePlayer?.getCurrentPosition() ?? 0;
  }

  public isAudioFilePlaying(): boolean {
    return this.filePlayer?.isPlaying() ?? false;
  }

  public setAudioFileOnEnded(cb: (() => void) | null): void {
    this.filePlayer?.setOnEnded(cb);
  }

  // --- Live Input API ---
  public async enableLiveInput(deviceId?: string): Promise<AudioInputDevice[]> {
    await this.ensureInitialized();
    if (!this.liveInput) {
      throw new Error('Live input module is not initialized.');
    }
    this.routing?.releaseSafetyMute();
    this.workletNode?.port.postMessage({ type: 'releasePanic' });
    return this.liveInput.enable(deviceId);
  }

  public disableLiveInput(): void {
    this.liveInput?.disable();
  }

  public async listInputDevices(): Promise<AudioInputDevice[]> {
    if (this.liveInput) {
      return this.liveInput.listDevices();
    }
    if (!navigator.mediaDevices?.enumerateDevices) return [];
    try {
      const list = await navigator.mediaDevices.enumerateDevices();
      return list
        .filter((d) => d.kind === 'audioinput')
        .map((d, idx) => ({
          deviceId: d.deviceId,
          label: d.label || `Audio Input ${idx + 1}`,
        }));
    } catch {
      return [];
    }
  }

  public setLiveMonitoring(enabled: boolean): void {
    this.liveInput?.setMonitoring(enabled);
  }

  public setLiveChannelMode(mode: LiveChannelMode): void {
    this.liveInput?.setChannelMode(mode);
  }

  public setLiveGain(level: number): void {
    this.liveInput?.setGain(level);
  }
}
