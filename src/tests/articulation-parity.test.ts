import { expect, it } from 'vitest';
import * as dsp from '../dsp/PatternEngine';
import type { Step } from '../dsp/DspTypes';
import * as ui from '../../experiments/geastack-ui/src/core/MorseArticulation';

for (const length of [2, 7, 16, 31, 32]) {
  it(`keeps both UI banks aligned with DSP after circular edits at length ${length}`, () => {
    const enabled = new Uint8Array(64).fill(1);
    const tie = new Uint8Array(64);
    const ratchet = new Uint8Array(64).fill(1);
    const level = new Float64Array(64).fill(0.85);
    const gate = new Float64Array(64).fill(-1);
    const modified = new Int32Array(4);
    const banks: Step[][] = [0, 1].map(() => Array.from({ length: 32 }, () => ({
      enabled: true, tieToNext: false, ratchet: 1, level: 0.85, gateOverride: null,
    })));
    for (let n = 0; n < 100; n++) {
      const b = n % 2;
      const i = (length - 1 + Math.floor(n / 10)) % length;
      const j = (i + 1) % length;
      const args = [enabled, tie, ratchet, level, gate, b * 32, length] as const;
      const steps = banks[b];
      switch (Math.floor(n / 2) % 5) {
        case 0:
          ui.applyStepTie(...args, i, 1, modified);
          banks[b] = dsp.setStepTie(steps, i, true, length);
          break;
        case 1:
          ui.applyStepStaccato(...args, j, 1, modified);
          banks[b] = dsp.setStepStaccato(steps, j, true, length);
          break;
        case 2:
          ui.applyStepPadCycle(...args, j, modified);
          banks[b] = steps[j].enabled && steps[j].level >= dsp.ACCENT_LEVEL_THRESHOLD
            ? dsp.setStepEnabled(steps, j, false, length)
            : dsp.setStepAccent(steps, j, steps[j].enabled, length);
          break;
        case 3:
          ui.applyStepRatchet(...args, j, 2 + b, modified);
          banks[b] = dsp.setStepRatchet(steps, j, 2 + b, length);
          break;
        case 4:
          ui.applyStepEnabled(...args, j, 0, modified);
          banks[b] = dsp.setStepEnabled(steps, j, false, length);
      }
      const actual = Array.from(enabled, (on, k) => ({
        enabled: !!on, tieToNext: !!tie[k], ratchet: ratchet[k], level: level[k],
        gateOverride: gate[k] < 0 ? null : gate[k],
      }));
      expect(actual, `edit ${n}`).toEqual(banks.flat());
    }
  });
}
