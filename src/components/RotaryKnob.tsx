import React, { useCallback, useRef, useState } from 'react';
import { clamp } from '../dsp/DspTypes';
import { logNormalizedToValue, logValueToNormalized } from '../state/parameters';

export interface RotaryKnobProps {
  label: string;
  value: number;
  min: number;
  max: number;
  defaultValue: number;
  step?: number;
  logarithmic?: boolean;
  size?: number;
  unit?: string;
  formatValue?: (v: number) => string;
  parseValue?: (text: string) => number | null;
  onChange: (value: number) => void;
  disabled?: boolean;
  darkSurface?: boolean;
}

const START_ANGLE = -135;
const END_ANGLE = 135;
const SWEEP_DEG = END_ANGLE - START_ANGLE;

function polarToCartesian(cx: number, cy: number, r: number, angleDeg: number) {
  const rad = ((angleDeg - 90) * Math.PI) / 180;
  return {
    x: cx + r * Math.cos(rad),
    y: cy + r * Math.sin(rad),
  };
}

function describeArc(
  cx: number,
  cy: number,
  r: number,
  startDeg: number,
  endDeg: number
): string {
  const start = polarToCartesian(cx, cy, r, startDeg);
  const end = polarToCartesian(cx, cy, r, endDeg);
  const largeArc = Math.abs(endDeg - startDeg) > 180 ? 1 : 0;
  const sweep = endDeg >= startDeg ? 1 : 0;
  return `M ${start.x.toFixed(2)} ${start.y.toFixed(2)} A ${r} ${r} 0 ${largeArc} ${sweep} ${end.x.toFixed(2)} ${end.y.toFixed(2)}`;
}

/**
 * Vintage studio hardware rotary potentiometer with:
 * - Vertical drag + pointer capture + Shift fine tuning
 * - Scroll wheel when focused
 * - Double-click reset to default
 * - Clickable numeric readout for direct entry
 * - Full keyboard navigation & touch support
 */
export const RotaryKnob: React.FC<RotaryKnobProps> = ({
  label,
  value,
  min,
  max,
  defaultValue,
  step,
  logarithmic = false,
  size = 64,
  unit = '',
  formatValue,
  parseValue,
  onChange,
  disabled = false,
  darkSurface = false,
}) => {
  const [editing, setEditing] = useState(false);
  const [draftText, setDraftText] = useState('');
  const [dragging, setDragging] = useState(false);

  const dragRef = useRef<{ startY: number; startNorm: number } | null>(null);

  const toNorm = useCallback(
    (v: number) =>
      logarithmic
        ? logValueToNormalized(v, min, max)
        : clamp((v - min) / (max - min), 0, 1),
    [logarithmic, min, max]
  );

  const fromNorm = useCallback(
    (n: number) => {
      const clampedN = clamp(n, 0, 1);
      let raw = logarithmic
        ? logNormalizedToValue(clampedN, min, max)
        : min + clampedN * (max - min);
      if (step && step > 0) {
        raw = Math.round(raw / step) * step;
      }
      return clamp(raw, min, max);
    },
    [logarithmic, min, max, step]
  );

  const norm = toNorm(value);
  const angle = START_ANGLE + norm * SWEEP_DEG;

  const handlePointerDown = (e: React.PointerEvent<HTMLDivElement>) => {
    if (disabled || e.button !== 0) return;
    e.preventDefault();
    e.currentTarget.setPointerCapture(e.pointerId);
    e.currentTarget.focus();
    setDragging(true);
    dragRef.current = {
      startY: e.clientY,
      startNorm: norm,
    };
  };

  const handlePointerMove = (e: React.PointerEvent<HTMLDivElement>) => {
    if (!dragRef.current || disabled) return;
    const dy = dragRef.current.startY - e.clientY;
    const sensitivity = e.shiftKey ? 0.0011 : 0.0052;
    const nextNorm = clamp(dragRef.current.startNorm + dy * sensitivity, 0, 1);
    onChange(fromNorm(nextNorm));
  };

  const handlePointerUp = (e: React.PointerEvent<HTMLDivElement>) => {
    if (dragRef.current) {
      dragRef.current = null;
      setDragging(false);
      if (e.currentTarget.hasPointerCapture(e.pointerId)) {
        e.currentTarget.releasePointerCapture(e.pointerId);
      }
    }
  };

  const handleDoubleClick = () => {
    if (disabled) return;
    onChange(defaultValue);
  };

  const handleWheel = (e: React.WheelEvent<HTMLDivElement>) => {
    if (disabled) return;
    if (document.activeElement !== e.currentTarget) return;
    e.preventDefault();
    const delta = e.deltaY < 0 ? 1 : -1;
    const inc = e.shiftKey ? 0.006 : 0.025;
    onChange(fromNorm(norm + delta * inc));
  };

  const handleKeyDown = (e: React.KeyboardEvent<HTMLDivElement>) => {
    if (disabled) return;
    const inc = e.shiftKey ? 0.008 : 0.04;
    if (e.key === 'ArrowUp' || e.key === 'ArrowRight') {
      e.preventDefault();
      onChange(fromNorm(norm + inc));
    } else if (e.key === 'ArrowDown' || e.key === 'ArrowLeft') {
      e.preventDefault();
      onChange(fromNorm(norm - inc));
    } else if (e.key === 'Home') {
      e.preventDefault();
      onChange(min);
    } else if (e.key === 'End') {
      e.preventDefault();
      onChange(max);
    } else if (e.key === 'Backspace' || e.key === 'Delete') {
      e.preventDefault();
      onChange(defaultValue);
    }
  };

  const formatted = formatValue
    ? formatValue(value)
    : `${Number(value.toFixed(1))}${unit}`;

  const beginNumericEdit = () => {
    if (disabled) return;
    setDraftText(formatted.replace(/[^0-9.+-]/g, ''));
    setEditing(true);
  };

  const commitNumericEdit = () => {
    setEditing(false);
    const parsed = parseValue ? parseValue(draftText) : parseFloat(draftText);
    if (parsed !== null && Number.isFinite(parsed)) {
      onChange(clamp(parsed, min, max));
    }
  };

  const vb = 88;
  const cx = vb / 2;
  const cy = vb / 2;
  const trackR = 35;
  const knobR = 25;
  const tickCount = 11;

  const labelColor = darkSurface ? 'text-[#A6A79F]' : 'text-[#4C4D48]';
  const valueBg = darkSurface
    ? 'bg-[#171918] text-[#E9E7DF] border-[#393B38]'
    : 'bg-[#DFDCD2] text-[#272825] border-[#C4C0B5]';

  const indicatorStart = polarToCartesian(cx, cy, 8, angle);
  const indicatorEnd = polarToCartesian(cx, cy, knobR - 3.5, angle);

  return (
    <div
      className={`flex flex-col items-center select-none ${
        disabled ? 'opacity-45 pointer-events-none' : ''
      }`}
    >
      <span
        className={`morse-silkscreen text-[10px] tracking-[0.14em] mb-1 whitespace-nowrap ${labelColor}`}
      >
        {label}
      </span>

      <div
        role="slider"
        tabIndex={disabled ? -1 : 0}
        aria-label={label}
        aria-valuemin={min}
        aria-valuemax={max}
        aria-valuenow={Number(value.toFixed(2))}
        aria-valuetext={formatted}
        title={`${label}: ${formatted} (Drag vertically, Shift for fine, double-click to reset)`}
        onPointerDown={handlePointerDown}
        onPointerMove={handlePointerMove}
        onPointerUp={handlePointerUp}
        onPointerCancel={handlePointerUp}
        onDoubleClick={handleDoubleClick}
        onWheel={handleWheel}
        onKeyDown={handleKeyDown}
        style={{ width: size, height: size }}
        className={`relative rounded-full touch-none outline-none focus-visible:ring-2 focus-visible:ring-[#F27332] ${
          dragging ? 'cursor-grabbing' : 'cursor-ns-resize'
        }`}
      >
        <svg viewBox={`0 0 ${vb} ${vb}`} className="w-full h-full overflow-visible">
          <defs>
            <radialGradient id={`knobCap-${label.replace(/\s+/g, '')}`} cx="35%" cy="30%" r="72%">
              <stop offset="0%" stopColor="#464844" />
              <stop offset="55%" stopColor="#262725" />
              <stop offset="100%" stopColor="#161716" />
            </radialGradient>
          </defs>

          {/* Outer calibrated scale ticks */}
          {Array.from({ length: tickCount }).map((_, idx) => {
            const frac = idx / (tickCount - 1);
            const deg = START_ANGLE + frac * SWEEP_DEG;
            const isMajor = idx === 0 || idx === 5 || idx === tickCount - 1;
            const p1 = polarToCartesian(cx, cy, trackR + 3.2, deg);
            const p2 = polarToCartesian(cx, cy, trackR + (isMajor ? 7.2 : 5.4), deg);
            return (
              <line
                key={idx}
                x1={p1.x}
                y1={p1.y}
                x2={p2.x}
                y2={p2.y}
                stroke={
                  frac <= norm + 0.001
                    ? '#F27332'
                    : darkSurface
                      ? '#5C5E58'
                      : '#9B988D'
                }
                strokeWidth={isMajor ? 1.6 : 1.1}
                strokeLinecap="round"
              />
            );
          })}

          {/* Recessed background arc */}
          <path
            d={describeArc(cx, cy, trackR, START_ANGLE, END_ANGLE)}
            fill="none"
            stroke={darkSurface ? '#333532' : '#C8C4B8'}
            strokeWidth="2.6"
            strokeLinecap="round"
          />

          {/* Active burnt-orange value arc */}
          {norm > 0.003 && (
            <path
              d={describeArc(cx, cy, trackR, START_ANGLE, angle)}
              fill="none"
              stroke="#F27332"
              strokeWidth="2.8"
              strokeLinecap="round"
            />
          )}

          {/* Physical drop shadow beneath anodized cap */}
          <circle cx={cx} cy={cy + 2.5} r={knobR} fill="rgba(0,0,0,0.34)" />

          {/* Machined metal skirt ring */}
          <circle
            cx={cx}
            cy={cy}
            r={knobR}
            fill={`url(#knobCap-${label.replace(/\s+/g, '')})`}
            stroke="#111211"
            strokeWidth="1.4"
          />

          {/* Subtle top chamfer bevel */}
          <circle
            cx={cx}
            cy={cy}
            r={knobR - 3.2}
            fill="none"
            stroke="rgba(255,255,255,0.11)"
            strokeWidth="1"
          />

          {/* Radial indicator pointer */}
          <line
            x1={indicatorStart.x}
            y1={indicatorStart.y}
            x2={indicatorEnd.x}
            y2={indicatorEnd.y}
            stroke="#FF914D"
            strokeWidth="2.8"
            strokeLinecap="round"
          />
        </svg>
      </div>

      {/* Clickable numeric readout */}
      <div className="mt-1 min-w-[58px] text-center">
        {editing ? (
          <input
            type="text"
            autoFocus
            value={draftText}
            onChange={(e) => setDraftText(e.target.value)}
            onBlur={commitNumericEdit}
            onKeyDown={(e) => {
              if (e.key === 'Enter') commitNumericEdit();
              if (e.key === 'Escape') setEditing(false);
            }}
            className="w-[62px] px-1 py-0.5 text-center text-[11px] font-mono-num bg-[#171918] text-[#FF914D] border border-[#F27332] rounded-[2px] outline-none"
          />
        ) : (
          <button
            type="button"
            onClick={beginNumericEdit}
            className={`px-1.5 py-0.5 text-[11px] font-mono-num leading-tight border rounded-[2px] hover:border-[#F27332] transition-colors ${valueBg}`}
            title="Click to enter numeric value"
          >
            {formatted}
          </button>
        )}
      </div>
    </div>
  );
};
