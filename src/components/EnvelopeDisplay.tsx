import React, { useEffect, useMemo, useRef } from 'react';
import { computeStepDurationSeconds } from '../dsp/Clock';
import {
  DspParameters,
  PatternBankId,
  Step,
  TelemetrySnapshot,
  createPackedPattern,
  packStepsInto,
  shapeToId,
} from '../dsp/DspTypes';
import { sampleCycleEnvelopeCurve } from '../dsp/Envelope';
import { normalizePackedPattern } from '../dsp/PatternEngine';

export type DisplayViewMode = 'envelope' | 'audio';

export interface EnvelopeDisplayProps {
  stepsL: Step[];
  stepsR: Step[];
  params: DspParameters;
  viewMode: DisplayViewMode;
  onChangeViewMode: (mode: DisplayViewMode) => void;
  telemetryRef: React.MutableRefObject<TelemetrySnapshot>;
  editingBank: PatternBankId;
  playingBank: PatternBankId;
  pendingBank: PatternBankId | null;
}

const CURVE_POINTS = 640;

/**
 * High-precision oscilloscope-style display rendering either:
 * - ENVELOPE: exact DSP gain curve across one full pattern cycle (reflecting Swing, Ties, Ratchets, Gate, Attack, Release, Depth, Stereo)
 * - AUDIO: real-time stereo output waveform streamed from the AudioWorklet
 */
export const EnvelopeDisplay: React.FC<EnvelopeDisplayProps> = ({
  stepsL,
  stepsR,
  params,
  viewMode,
  onChangeViewMode,
  telemetryRef,
  editingBank,
  playingBank,
  pendingBank,
}) => {
  const canvasRef = useRef<HTMLCanvasElement | null>(null);
  const containerRef = useRef<HTMLDivElement | null>(null);

  // Precompute exact mathematical gain curves using the shared DSP Envelope module
  const { curveL, curveR, stepBoundaries } = useMemo(() => {
    const packedL = createPackedPattern();
    packStepsInto(stepsL, packedL);
    normalizePackedPattern(packedL, params.length);

    const packedR = createPackedPattern();
    packStepsInto(stepsR, packedR);
    normalizePackedPattern(packedR, params.length);

    const cL = new Float32Array(CURVE_POINTS);
    const cR = new Float32Array(CURVE_POINTS);
    const shapeId = shapeToId(params.shape);

    sampleCycleEnvelopeCurve(
      cL,
      packedL,
      params.length,
      params.bpm,
      params.division,
      params.swing,
      params.gate,
      params.attackMs,
      params.releaseMs,
      shapeId,
      params.depth,
      false,
      0
    );

    if (params.stereoMode === 'linked') {
      cR.set(cL);
    } else if (params.stereoMode === 'offset') {
      sampleCycleEnvelopeCurve(
        cR,
        packedL,
        params.length,
        params.bpm,
        params.division,
        params.swing,
        params.gate,
        params.attackMs,
        params.releaseMs,
        shapeId,
        params.depth,
        false,
        params.stereoOffset
      );
    } else if (params.stereoMode === 'inverse') {
      sampleCycleEnvelopeCurve(
        cR,
        packedL,
        params.length,
        params.bpm,
        params.division,
        params.swing,
        params.gate,
        params.attackMs,
        params.releaseMs,
        shapeId,
        params.depth,
        true,
        0
      );
    } else {
      sampleCycleEnvelopeCurve(
        cR,
        packedR,
        params.length,
        params.bpm,
        params.division,
        params.swing,
        params.gate,
        params.attackMs,
        params.releaseMs,
        shapeId,
        params.depth,
        false,
        0
      );
    }

    // Compute exact normalized horizontal step boundary positions reflecting Swing
    const durs: number[] = [];
    let total = 0;
    for (let i = 0; i < params.length; i++) {
      const d = computeStepDurationSeconds(
        i,
        params.length,
        params.bpm,
        params.division,
        params.swing
      );
      durs.push(d);
      total += d;
    }

    const bounds: number[] = [0];
    let acc = 0;
    for (let i = 0; i < params.length; i++) {
      acc += durs[i];
      bounds.push(total > 0 ? acc / total : (i + 1) / params.length);
    }

    return { curveL: cL, curveR: cR, stepBoundaries: bounds };
  }, [
    stepsL,
    stepsR,
    params.length,
    params.bpm,
    params.division,
    params.swing,
    params.gate,
    params.attackMs,
    params.releaseMs,
    params.shape,
    params.depth,
    params.stereoMode,
    params.stereoOffset,
  ]);

  useEffect(() => {
    let rafId = 0;
    const canvas = canvasRef.current;
    const container = containerRef.current;
    if (!canvas || !container) return;

    const draw = () => {
      const rect = container.getBoundingClientRect();
      const dpr = Math.min(window.devicePixelRatio || 1, 2);
      const width = Math.max(240, Math.floor(rect.width));
      const height = Math.max(110, Math.floor(rect.height));

      if (canvas.width !== Math.floor(width * dpr) || canvas.height !== Math.floor(height * dpr)) {
        canvas.width = Math.floor(width * dpr);
        canvas.height = Math.floor(height * dpr);
      }

      const ctx = canvas.getContext('2d');
      if (!ctx) return;

      ctx.save();
      ctx.scale(dpr, dpr);

      const padX = 12;
      const padTop = 14;
      const padBottom = 18;
      const plotW = width - padX * 2;
      const plotH = height - padTop - padBottom;

      // Deep recessed oscilloscope glass background
      ctx.fillStyle = '#151716';
      ctx.fillRect(0, 0, width, height);

      // Subtle technical horizontal amplitude grid (0%, 25%, 50%, 75%, 100%)
      ctx.strokeStyle = 'rgba(233, 231, 223, 0.06)';
      ctx.lineWidth = 1;
      for (let g = 0; g <= 4; g++) {
        const y = Math.round(padTop + (g / 4) * plotH) + 0.5;
        ctx.beginPath();
        ctx.moveTo(padX, y);
        ctx.lineTo(padX + plotW, y);
        ctx.stroke();
      }

      const telemetry = telemetryRef.current;

      if (viewMode === 'envelope') {
        // Step division vertical lines (accurately reflecting Swing timing)
        for (let i = 0; i <= params.length; i++) {
          const frac = stepBoundaries[i] ?? i / params.length;
          const x = Math.round(padX + frac * plotW) + 0.5;
          const isGroup = i % 4 === 0;
          ctx.strokeStyle = isGroup
            ? 'rgba(233, 231, 223, 0.14)'
            : 'rgba(233, 231, 223, 0.055)';
          ctx.lineWidth = 1;
          ctx.beginPath();
          ctx.moveTo(x, padTop);
          ctx.lineTo(x, padTop + plotH);
          ctx.stroke();

          if (i < params.length && (params.length <= 16 || i % 2 === 0)) {
            ctx.fillStyle = isGroup ? 'rgba(233, 231, 223, 0.42)' : 'rgba(166, 167, 159, 0.28)';
            ctx.font = '500 9px "IBM Plex Mono", monospace';
            ctx.fillText(String(i + 1), x + 3, height - 5);
          }
        }

        // Depth floor reference line when Depth < 100%
        if (params.depth < 0.999) {
          const floorY = padTop + (1 - (1 - params.depth)) * plotH;
          ctx.save();
          ctx.setLineDash([3, 3]);
          ctx.strokeStyle = 'rgba(255, 180, 92, 0.28)';
          ctx.beginPath();
          ctx.moveTo(padX, floorY);
          ctx.lineTo(padX + plotW, floorY);
          ctx.stroke();
          ctx.restore();
        }

        const isStereoSplit = params.stereoMode !== 'linked';

        // Right channel curve (warm cream/amber) drawn behind Left when in stereo split mode
        if (isStereoSplit) {
          ctx.beginPath();
          for (let i = 0; i < CURVE_POINTS; i++) {
            const x = padX + (i / (CURVE_POINTS - 1)) * plotW;
            const y = padTop + (1 - curveR[i]) * plotH;
            if (i === 0) ctx.moveTo(x, y);
            else ctx.lineTo(x, y);
          }
          ctx.strokeStyle = 'rgba(247, 224, 178, 0.82)';
          ctx.lineWidth = 1.65;
          ctx.stroke();
        }

        // Left / Linked channel translucent fill
        ctx.beginPath();
        ctx.moveTo(padX, padTop + plotH);
        for (let i = 0; i < CURVE_POINTS; i++) {
          const x = padX + (i / (CURVE_POINTS - 1)) * plotW;
          const y = padTop + (1 - curveL[i]) * plotH;
          ctx.lineTo(x, y);
        }
        ctx.lineTo(padX + plotW, padTop + plotH);
        ctx.closePath();

        const grad = ctx.createLinearGradient(0, padTop, 0, padTop + plotH);
        grad.addColorStop(0, 'rgba(242, 115, 50, 0.28)');
        grad.addColorStop(1, 'rgba(242, 115, 50, 0.02)');
        ctx.fillStyle = grad;
        ctx.fill();

        // Left / Linked channel crisp signal trace
        ctx.beginPath();
        for (let i = 0; i < CURVE_POINTS; i++) {
          const x = padX + (i / (CURVE_POINTS - 1)) * plotW;
          const y = padTop + (1 - curveL[i]) * plotH;
          if (i === 0) ctx.moveTo(x, y);
          else ctx.lineTo(x, y);
        }
        ctx.strokeStyle = '#F27332';
        ctx.lineWidth = 2.0;
        ctx.stroke();

        // Real-time AudioWorklet playhead cursor
        if (telemetry.transportState !== 'stopped' && editingBank === playingBank) {
          const headX = padX + telemetry.cycleProgress * plotW;

          ctx.strokeStyle = 'rgba(255, 255, 255, 0.9)';
          ctx.lineWidth = 1.5;
          ctx.beginPath();
          ctx.moveTo(headX, padTop - 2);
          ctx.lineTo(headX, padTop + plotH + 2);
          ctx.stroke();

          // Luminous dot tracking active envelope amplitude
          const curveIdx = Math.min(
            CURVE_POINTS - 1,
            Math.max(0, Math.floor(telemetry.cycleProgress * (CURVE_POINTS - 1)))
          );
          const dotY = padTop + (1 - curveL[curveIdx]) * plotH;
          ctx.fillStyle = '#FFFFFF';
          ctx.beginPath();
          ctx.arc(headX, dotY, 3.2, 0, Math.PI * 2);
          ctx.fill();
        }
      } else {
        // Real-time AUDIO output oscilloscope
        const midY = padTop + plotH / 2;
        ctx.strokeStyle = 'rgba(233, 231, 223, 0.14)';
        ctx.beginPath();
        ctx.moveTo(padX, midY);
        ctx.lineTo(padX + plotW, midY);
        ctx.stroke();

        const scopeL = telemetry.scopeL;
        const scopeR = telemetry.scopeR;
        const len = scopeL?.length ?? 0;

        if (len > 1) {
          // Right channel audio trace
          if (params.stereoMode !== 'linked') {
            ctx.beginPath();
            for (let i = 0; i < len; i++) {
              const x = padX + (i / (len - 1)) * plotW;
              const y = midY - Math.max(-1, Math.min(1, scopeR[i])) * (plotH * 0.46);
              if (i === 0) ctx.moveTo(x, y);
              else ctx.lineTo(x, y);
            }
            ctx.strokeStyle = 'rgba(247, 224, 178, 0.68)';
            ctx.lineWidth = 1.4;
            ctx.stroke();
          }

          // Left channel audio trace
          ctx.beginPath();
          for (let i = 0; i < len; i++) {
            const x = padX + (i / (len - 1)) * plotW;
            const y = midY - Math.max(-1, Math.min(1, scopeL[i])) * (plotH * 0.46);
            if (i === 0) ctx.moveTo(x, y);
            else ctx.lineTo(x, y);
          }
          ctx.strokeStyle = '#F27332';
          ctx.lineWidth = 1.9;
          ctx.stroke();
        }
      }

      ctx.restore();
      rafId = requestAnimationFrame(draw);
    };

    rafId = requestAnimationFrame(draw);
    return () => cancelAnimationFrame(rafId);
  }, [curveL, curveR, stepBoundaries, params, viewMode, telemetryRef, editingBank, playingBank]);

  const isStereoSplit = params.stereoMode !== 'linked';

  return (
    <div className="morse-screen-bezel rounded-[3px] p-2 border border-[#101110]">
      {/* Subtle instrument display header bar */}
      <div className="flex flex-wrap items-center justify-between gap-2 px-1.5 pb-1.5 text-[10px]">
        <div className="flex items-center gap-3">
          <span className="morse-silkscreen text-[#A6A79F] tracking-[0.16em]">
            {viewMode === 'envelope' ? 'ENVELOPE FUNCTION' : 'OUTPUT OSCILLOSCOPE'}
          </span>
          <span className="font-mono-num text-[#7E8078]">
            {params.length} STEPS · {params.division} · SWING {Math.round(params.swing * 100)}%
          </span>
          {editingBank !== playingBank && (
            <span className="font-mono-num text-[#FFB45C]">
              EDITING BANK {editingBank} (PLAYING {playingBank})
            </span>
          )}
          {pendingBank && (
            <span className="font-mono-num text-[#FF914D]">
              QUEUED → {pendingBank}
            </span>
          )}
        </div>

        <div className="flex items-center gap-3">
          {isStereoSplit && (
            <div className="flex items-center gap-2.5 font-mono-num text-[10px]">
              <span className="flex items-center gap-1 text-[#F27332]">
                <span className="inline-block w-2.5 h-[2px] bg-[#F27332]" />L
              </span>
              <span className="flex items-center gap-1 text-[#F7E0B2]">
                <span className="inline-block w-2.5 h-[2px] bg-[#F7E0B2]" />R
              </span>
            </div>
          )}

          <div className="inline-flex bg-[#0E100F] border border-[#2B2D2A] rounded-[2px] p-0.5">
            <button
              type="button"
              onClick={() => onChangeViewMode('envelope')}
              className={`px-2 py-0.5 text-[10px] morse-silkscreen rounded-[1px] transition-colors whitespace-nowrap ${
                viewMode === 'envelope'
                  ? 'bg-[#F27332] text-[#171918]'
                  : 'text-[#A6A79F] hover:text-[#E9E7DF]'
              }`}
            >
              ENVELOPE
            </button>
            <button
              type="button"
              onClick={() => onChangeViewMode('audio')}
              className={`px-2 py-0.5 text-[10px] morse-silkscreen rounded-[1px] transition-colors whitespace-nowrap ${
                viewMode === 'audio'
                  ? 'bg-[#F27332] text-[#171918]'
                  : 'text-[#A6A79F] hover:text-[#E9E7DF]'
              }`}
            >
              AUDIO
            </button>
          </div>
        </div>
      </div>

      {/* Canvas plot */}
      <div
        ref={containerRef}
        className="w-full h-[136px] sm:h-[152px] relative overflow-hidden rounded-[2px] border border-[#252724]"
      >
        <canvas ref={canvasRef} className="w-full h-full block" />
      </div>
    </div>
  );
};
