export type SynthTimbre = 'warm-pad' | 'electric-organ' | 'saw-chord' | 'soft-drone';
export type SynthChord = 'Am7' | 'Em7' | 'Cmaj7' | 'Dm9' | 'Gmaj7' | 'Fmaj7';

export const SYNTH_TIMBRES: readonly { id: SynthTimbre; label: string }[] = [
  { id: 'warm-pad', label: 'Warm Pad' },
  { id: 'electric-organ', label: 'Electric Organ' },
  { id: 'saw-chord', label: 'Saw Chord' },
  { id: 'soft-drone', label: 'Soft Drone' },
];

export const SYNTH_CHORDS: readonly SynthChord[] = [
  'Am7',
  'Em7',
  'Cmaj7',
  'Dm9',
  'Gmaj7',
  'Fmaj7',
];

const CHORD_MIDI_NOTES: Record<SynthChord, readonly number[]> = {
  Am7: [45, 52, 55, 60, 64], // A2, E3, G3, C4, E4
  Em7: [40, 47, 50, 55, 59], // E2, B2, D3, G3, B3
  Cmaj7: [48, 55, 59, 64, 67], // C3, G3, B3, E4, G4
  Dm9: [50, 57, 60, 64, 69], // D3, A3, C4, E4, A4
  Gmaj7: [43, 50, 54, 59, 62], // G2, D3, F#3, B3, D4
  Fmaj7: [41, 48, 52, 57, 60], // F2, C3, E3, A3, C4
};

const AUTO_PROGRESSION: readonly SynthChord[] = ['Am7', 'Fmaj7', 'Cmaj7', 'Gmaj7'];

function midiToFreq(midi: number): number {
  return 440 * Math.pow(2, (midi - 69) / 12);
}

interface ActiveVoice {
  oscillators: OscillatorNode[];
  voiceGain: GainNode;
  panner: StereoPannerNode;
}

/**
 * Polyphonic Web Audio demonstration synthesizer with 4 harmonically rich timbres,
 * 6 sustained chords, HOLD control, and clock-synced auto chord progression.
 */
export class DemoSynth {
  private readonly ctx: AudioContext;
  public readonly outputNode: GainNode;
  private readonly filterNode: BiquadFilterNode;
  private readonly lfoOsc: OscillatorNode;
  private readonly lfoGain: GainNode;

  private timbre: SynthTimbre = 'warm-pad';
  private chord: SynthChord = 'Am7';
  private holding = false;
  private autoProgression = false;
  private voices: ActiveVoice[] = [];
  private gainLevel = 0.72;
  private progressionIndex = 0;

  constructor(ctx: AudioContext) {
    this.ctx = ctx;

    this.filterNode = ctx.createBiquadFilter();
    this.filterNode.type = 'lowpass';
    this.filterNode.frequency.value = 1800;
    this.filterNode.Q.value = 0.85;

    this.outputNode = ctx.createGain();
    this.outputNode.gain.value = 0.0;

    // Gentle filter movement LFO for organic pad/drone richness
    this.lfoOsc = ctx.createOscillator();
    this.lfoOsc.type = 'sine';
    this.lfoOsc.frequency.value = 0.22;
    this.lfoGain = ctx.createGain();
    this.lfoGain.gain.value = 260;

    this.lfoOsc.connect(this.lfoGain);
    this.lfoGain.connect(this.filterNode.frequency);
    this.filterNode.connect(this.outputNode);
    this.lfoOsc.start();
  }

  public getTimbre(): SynthTimbre {
    return this.timbre;
  }

  public getChord(): SynthChord {
    return this.chord;
  }

  public isHolding(): boolean {
    return this.holding;
  }

  public isAutoProgression(): boolean {
    return this.autoProgression;
  }

  public setGain(level: number): void {
    this.gainLevel = Math.max(0, Math.min(1.5, level));
    if (this.holding) {
      const now = this.ctx.currentTime;
      this.outputNode.gain.cancelScheduledValues(now);
      this.outputNode.gain.setTargetAtTime(this.gainLevel * 0.42, now, 0.025);
    }
  }

  public setTimbre(timbre: SynthTimbre): void {
    if (this.timbre === timbre) return;
    this.timbre = timbre;
    this.configureFilterForTimbre();
    if (this.holding) {
      this.rebuildVoices();
    }
  }

  public setChord(chord: SynthChord): void {
    if (this.chord === chord && this.voices.length > 0) return;
    this.chord = chord;
    if (this.holding) {
      this.rebuildVoices();
    }
  }

  public setAutoProgression(enabled: boolean): void {
    this.autoProgression = enabled;
    if (enabled) {
      const idx = AUTO_PROGRESSION.indexOf(this.chord);
      this.progressionIndex = idx >= 0 ? idx : 0;
    }
  }

  /**
   * Called from the main engine whenever the AudioWorklet completes a pattern cycle.
   * Advances chord progression strictly in sync with the musical clock.
   */
  public onCycleAdvance(cycleCount: number): SynthChord | null {
    if (!this.autoProgression || !this.holding) return null;
    const nextIdx = cycleCount % AUTO_PROGRESSION.length;
    if (nextIdx !== this.progressionIndex) {
      this.progressionIndex = nextIdx;
      const nextChord = AUTO_PROGRESSION[nextIdx];
      this.setChord(nextChord);
      return nextChord;
    }
    return null;
  }

  public setHold(hold: boolean): void {
    if (this.holding === hold) return;
    this.holding = hold;
    const now = this.ctx.currentTime;
    if (hold) {
      this.configureFilterForTimbre();
      this.rebuildVoices();
      this.outputNode.gain.cancelScheduledValues(now);
      this.outputNode.gain.setValueAtTime(this.outputNode.gain.value, now);
      this.outputNode.gain.linearRampToValueAtTime(this.gainLevel * 0.42, now + 0.045);
    } else {
      this.stopVoices(0.08);
    }
  }

  public panicStop(): void {
    this.holding = false;
    this.stopVoices(0.015);
  }

  private configureFilterForTimbre(): void {
    const now = this.ctx.currentTime;
    switch (this.timbre) {
      case 'warm-pad':
        this.filterNode.frequency.setTargetAtTime(1650, now, 0.04);
        this.filterNode.Q.setTargetAtTime(0.9, now, 0.04);
        this.lfoOsc.frequency.setTargetAtTime(0.22, now, 0.05);
        this.lfoGain.gain.setTargetAtTime(320, now, 0.05);
        break;
      case 'electric-organ':
        this.filterNode.frequency.setTargetAtTime(3600, now, 0.04);
        this.filterNode.Q.setTargetAtTime(0.6, now, 0.04);
        this.lfoOsc.frequency.setTargetAtTime(4.8, now, 0.05);
        this.lfoGain.gain.setTargetAtTime(140, now, 0.05);
        break;
      case 'saw-chord':
        this.filterNode.frequency.setTargetAtTime(2600, now, 0.04);
        this.filterNode.Q.setTargetAtTime(1.6, now, 0.04);
        this.lfoOsc.frequency.setTargetAtTime(0.35, now, 0.05);
        this.lfoGain.gain.setTargetAtTime(480, now, 0.05);
        break;
      case 'soft-drone':
        this.filterNode.frequency.setTargetAtTime(980, now, 0.04);
        this.filterNode.Q.setTargetAtTime(1.2, now, 0.04);
        this.lfoOsc.frequency.setTargetAtTime(0.11, now, 0.05);
        this.lfoGain.gain.setTargetAtTime(220, now, 0.05);
        break;
    }
  }

  private rebuildVoices(): void {
    this.fadeOutOldVoices(this.voices, 0.045);
    this.voices = [];

    const now = this.ctx.currentTime;
    const notes = CHORD_MIDI_NOTES[this.chord];
    const perNoteGain = 1.0 / Math.max(notes.length, 1);

    notes.forEach((midi, idx) => {
      const freq = midiToFreq(midi);
      const voiceGain = this.ctx.createGain();
      voiceGain.gain.setValueAtTime(0.0001, now);
      voiceGain.gain.linearRampToValueAtTime(perNoteGain, now + 0.06);

      const panner = this.ctx.createStereoPanner();
      const spread = notes.length > 1 ? ((idx / (notes.length - 1)) * 2 - 1) * 0.45 : 0;
      panner.pan.value = spread;

      const oscillators: OscillatorNode[] = [];

      if (this.timbre === 'warm-pad') {
        const osc1 = this.ctx.createOscillator();
        osc1.type = 'sawtooth';
        osc1.frequency.value = freq;
        osc1.detune.value = -6;

        const osc2 = this.ctx.createOscillator();
        osc2.type = 'triangle';
        osc2.frequency.value = freq;
        osc2.detune.value = 6;

        const g1 = this.ctx.createGain();
        g1.gain.value = 0.42;
        const g2 = this.ctx.createGain();
        g2.gain.value = 0.65;

        osc1.connect(g1).connect(voiceGain);
        osc2.connect(g2).connect(voiceGain);
        osc1.start(now);
        osc2.start(now);
        oscillators.push(osc1, osc2);
      } else if (this.timbre === 'electric-organ') {
        // Drawbar harmonic stack: 8', 4', 2 2/3'
        const harmonics: [number, number, OscillatorType][] = [
          [1, 0.58, 'sine'],
          [2, 0.28, 'sine'],
          [3, 0.14, 'triangle'],
        ];
        for (const [mult, amp, type] of harmonics) {
          const osc = this.ctx.createOscillator();
          osc.type = type;
          osc.frequency.value = freq * mult;
          const g = this.ctx.createGain();
          g.gain.value = amp;
          osc.connect(g).connect(voiceGain);
          osc.start(now);
          oscillators.push(osc);
        }
      } else if (this.timbre === 'saw-chord') {
        const detunes = [-9, 0, 9];
        for (const d of detunes) {
          const osc = this.ctx.createOscillator();
          osc.type = 'sawtooth';
          osc.frequency.value = freq;
          osc.detune.value = d;
          const g = this.ctx.createGain();
          g.gain.value = 0.26;
          osc.connect(g).connect(voiceGain);
          osc.start(now);
          oscillators.push(osc);
        }
      } else {
        // Soft Drone: fundamental + sub octave on root + warm triangle fifth
        const osc1 = this.ctx.createOscillator();
        osc1.type = 'triangle';
        osc1.frequency.value = idx === 0 ? freq * 0.5 : freq;
        osc1.detune.value = -4;

        const osc2 = this.ctx.createOscillator();
        osc2.type = 'sine';
        osc2.frequency.value = freq * (idx === 0 ? 1.0 : 1.002);
        osc2.detune.value = 4;

        const g1 = this.ctx.createGain();
        g1.gain.value = 0.55;
        const g2 = this.ctx.createGain();
        g2.gain.value = 0.5;

        osc1.connect(g1).connect(voiceGain);
        osc2.connect(g2).connect(voiceGain);
        osc1.start(now);
        osc2.start(now);
        oscillators.push(osc1, osc2);
      }

      voiceGain.connect(panner).connect(this.filterNode);
      this.voices.push({ oscillators, voiceGain, panner });
    });
  }

  private fadeOutOldVoices(oldVoices: ActiveVoice[], fadeSec: number): void {
    if (oldVoices.length === 0) return;
    const now = this.ctx.currentTime;
    const stopAt = now + fadeSec + 0.015;
    for (const v of oldVoices) {
      try {
        v.voiceGain.gain.cancelScheduledValues(now);
        v.voiceGain.gain.setValueAtTime(v.voiceGain.gain.value, now);
        v.voiceGain.gain.linearRampToValueAtTime(0.0001, now + fadeSec);
        for (const osc of v.oscillators) {
          osc.stop(stopAt);
        }
      } catch {
        // Ignore already-stopped oscillators
      }
    }
  }

  private stopVoices(fadeSec: number): void {
    const now = this.ctx.currentTime;
    this.outputNode.gain.cancelScheduledValues(now);
    this.outputNode.gain.setValueAtTime(this.outputNode.gain.value, now);
    this.outputNode.gain.linearRampToValueAtTime(0.0, now + fadeSec);
    const old = this.voices;
    this.voices = [];
    this.fadeOutOldVoices(old, fadeSec);
  }

  public dispose(): void {
    this.stopVoices(0.01);
    try {
      this.lfoOsc.stop();
      this.lfoOsc.disconnect();
      this.lfoGain.disconnect();
      this.filterNode.disconnect();
      this.outputNode.disconnect();
    } catch {
      // Safe cleanup
    }
  }
}
