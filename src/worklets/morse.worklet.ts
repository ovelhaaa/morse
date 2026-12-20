/// <reference lib="webworker" />
import {
  DspParameters,
  PatternBankId,
  Step,
} from '../dsp/DspTypes';
import {
  MorseProcessor,
  MutableTelemetryBuffer,
  SCOPE_SIZE,
  createMutableTelemetryBuffer,
} from '../dsp/MorseProcessor';

// Ambient AudioWorklet global declarations for strict TypeScript compilation
declare const sampleRate: number;
declare class AudioWorkletProcessor {
  readonly port: MessagePort;
  constructor(options?: unknown);
  process(
    inputs: Float32Array[][],
    outputs: Float32Array[][],
    parameters: Record<string, Float32Array>
  ): boolean;
}
declare function registerProcessor(
  name: string,
  processorCtor: new (options?: unknown) => AudioWorkletProcessor
): void;

export type WorkletInboundMessage =
  | { type: 'params'; payload: Partial<DspParameters> }
  | { type: 'pattern'; bank: PatternBankId; channel: 'L' | 'R'; steps: Step[] }
  | { type: 'transport'; action: 'play' | 'pause' | 'stop' | 'restart' | 'reset' }
  | { type: 'selectBank'; bank: PatternBankId; forceImmediate?: boolean }
  | { type: 'panic' }
  | { type: 'releasePanic' };

type WorkletTelemetryPayload = MutableTelemetryBuffer & {
  type: 'telemetry';
  scopeL: Float32Array;
  scopeR: Float32Array;
};

class MorseAudioWorkletProcessor extends AudioWorkletProcessor {
  private readonly dsp: MorseProcessor;
  private readonly telemetryScopeL = new Float32Array(SCOPE_SIZE);
  private readonly telemetryScopeR = new Float32Array(SCOPE_SIZE);
  private readonly telemetryPayload: WorkletTelemetryPayload;
  private readonly telemetryIntervalSamples: number;
  private samplesSinceTelemetry = 0;

  constructor() {
    super();
    const sr = typeof sampleRate === 'number' && sampleRate > 0 ? sampleRate : 48000;
    this.dsp = new MorseProcessor(sr);
    this.telemetryPayload = Object.assign(createMutableTelemetryBuffer(), {
      type: 'telemetry' as const,
      scopeL: this.telemetryScopeL,
      scopeR: this.telemetryScopeR,
    });
    // ~30 Hz telemetry cadence derived strictly from sample count
    this.telemetryIntervalSamples = Math.max(512, Math.round(sr / 30));

    this.port.onmessage = (event: MessageEvent<WorkletInboundMessage>) => {
      const msg = event.data;
      if (!msg || typeof msg !== 'object') return;

      switch (msg.type) {
        case 'params':
          this.dsp.applyParameters(msg.payload);
          break;
        case 'pattern':
          this.dsp.setPatternSteps(msg.bank, msg.channel, msg.steps);
          break;
        case 'transport':
          if (msg.action === 'play') this.dsp.play();
          else if (msg.action === 'pause') this.dsp.pause();
          else if (msg.action === 'stop') this.dsp.stop();
          else if (msg.action === 'restart') this.dsp.restartPattern();
          else if (msg.action === 'reset') this.dsp.reset();
          break;
        case 'selectBank':
          this.dsp.selectBank(msg.bank, Boolean(msg.forceImmediate));
          break;
        case 'panic':
          this.dsp.triggerPanic();
          break;
        case 'releasePanic':
          this.dsp.releasePanic();
          break;
      }
    };
  }

  public process(
    inputs: Float32Array[][],
    outputs: Float32Array[][]
  ): boolean {
    const output = outputs[0];
    if (!output || output.length === 0) {
      return true;
    }

    const outL = output[0];
    const outR = output.length > 1 ? output[1] : null;
    const numSamples = outL.length;

    const input = inputs[0];
    const inL = input && input.length > 0 ? input[0] : null;
    const inR = input && input.length > 1 ? input[1] : null;

    this.dsp.processBlock(inL, inR, outL, outR, numSamples);

    this.samplesSinceTelemetry += numSamples;
    if (this.samplesSinceTelemetry >= this.telemetryIntervalSamples) {
      this.samplesSinceTelemetry = 0;
      this.dsp.fillTelemetry(
        this.telemetryPayload,
        this.telemetryScopeL,
        this.telemetryScopeR
      );
      this.port.postMessage(this.telemetryPayload);
    }

    return true;
  }
}

registerProcessor('morse-processor', MorseAudioWorkletProcessor);
