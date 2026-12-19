import React, { useEffect, useRef, useState } from 'react';
import { TelemetrySnapshot } from '../dsp/DspTypes';

export interface LevelMeterProps {
  label: string;
  source: 'input' | 'output';
  telemetryRef: React.MutableRefObject<TelemetrySnapshot>;
}

const SEGMENTS = 14;
const MIN_DB = -48;
const MAX_DB = 0;

function linearToNormDb(linear: number): number {
  if (!Number.isFinite(linear) || linear <= 1e-6) return 0;
  const db = 20 * Math.log10(linear);
  return Math.max(0, Math.min(1, (db - MIN_DB) / (MAX_DB - MIN_DB)));
}

/**
 * Stereo studio LED bar meter with Peak, RMS, Peak Hold, and click-to-clear Clip indicator.
 */
export const LevelMeter: React.FC<LevelMeterProps> = ({
  label,
  source,
  telemetryRef,
}) => {
  const [levels, setLevels] = useState({
    peakL: 0,
    peakR: 0,
    rmsL: 0,
    rmsR: 0,
    holdL: 0,
    holdR: 0,
    clipL: false,
    clipR: false,
  });

  const holdRef = useRef({ holdL: 0, holdR: 0, holdTimeL: 0, holdTimeR: 0, clipL: false, clipR: false });

  useEffect(() => {
    let rafId = 0;
    let lastDraw = 0;

    const tick = (now: number) => {
      if (now - lastDraw >= 45) {
        lastDraw = now;
        const t = telemetryRef.current;
        const rawPeakL = source === 'input' ? t.inPeakL : t.outPeakL;
        const rawPeakR = source === 'input' ? t.inPeakR : t.outPeakR;
        const rawRmsL = source === 'input' ? t.inRmsL : t.outRmsL;
        const rawRmsR = source === 'input' ? t.inRmsR : t.outRmsR;

        const pL = linearToNormDb(rawPeakL);
        const pR = linearToNormDb(rawPeakR);
        const rL = linearToNormDb(rawRmsL);
        const rR = linearToNormDb(rawRmsR);

        const h = holdRef.current;
        if (pL >= h.holdL) {
          h.holdL = pL;
          h.holdTimeL = now;
        } else if (now - h.holdTimeL > 850) {
          h.holdL = Math.max(pL, h.holdL - 0.045);
        }

        if (pR >= h.holdR) {
          h.holdR = pR;
          h.holdTimeR = now;
        } else if (now - h.holdTimeR > 850) {
          h.holdR = Math.max(pR, h.holdR - 0.045);
        }

        if (rawPeakL >= 0.995) h.clipL = true;
        if (rawPeakR >= 0.995) h.clipR = true;

        setLevels({
          peakL: pL,
          peakR: pR,
          rmsL: rL,
          rmsR: rR,
          holdL: h.holdL,
          holdR: h.holdR,
          clipL: h.clipL,
          clipR: h.clipR,
        });
      }
      rafId = requestAnimationFrame(tick);
    };

    rafId = requestAnimationFrame(tick);
    return () => cancelAnimationFrame(rafId);
  }, [source, telemetryRef]);

  const clearClip = () => {
    holdRef.current.clipL = false;
    holdRef.current.clipR = false;
    setLevels((prev) => ({ ...prev, clipL: false, clipR: false }));
  };

  const renderBar = (peak: number, rms: number, hold: number, clip: boolean, ch: string) => {
    const peakSeg = Math.round(peak * SEGMENTS);
    const rmsSeg = Math.round(rms * SEGMENTS);
    const holdSeg = Math.round(hold * SEGMENTS);

    return (
      <div className="flex flex-col items-center gap-0.5">
        <button
          type="button"
          onClick={clearClip}
          title={clip ? 'Clipping detected — click to clear' : 'Peak clip indicator'}
          className={`w-2.5 h-1.5 rounded-[1px] transition-colors ${
            clip ? 'bg-[#E14A38] shadow-[0_0_5px_#E14A38]' : 'bg-[#2C2D2B]'
          }`}
        />
        <div className="flex flex-col-reverse gap-[2px] p-[2px] bg-[#141514] border border-[#2C2E2B] rounded-[2px]">
          {Array.from({ length: SEGMENTS }).map((_, i) => {
            const idx = i + 1;
            const isPeakLit = idx <= peakSeg;
            const isRmsLit = idx <= rmsSeg;
            const isHold = idx === holdSeg && holdSeg > 0;

            let color = '#272927';
            if (isPeakLit || isHold) {
              if (idx >= SEGMENTS - 1) color = '#E14A38';
              else if (idx >= SEGMENTS - 4) color = '#F27332';
              else color = isRmsLit ? '#FFB45C' : '#C98A42';
            }

            return (
              <div
                key={i}
                style={{ backgroundColor: color }}
                className="w-2.5 h-[4px] rounded-[0.5px]"
              />
            );
          })}
        </div>
        <span className="font-mono-num text-[9px] text-[#7E8078]">{ch}</span>
      </div>
    );
  };

  return (
    <div className="flex flex-col items-center select-none">
      <span className="morse-silkscreen text-[9px] text-[#575852] mb-1">
        {label}
      </span>
      <div className="flex items-center gap-1">
        {renderBar(levels.peakL, levels.rmsL, levels.holdL, levels.clipL, 'L')}
        {renderBar(levels.peakR, levels.rmsR, levels.holdR, levels.clipR, 'R')}
      </div>
    </div>
  );
};
