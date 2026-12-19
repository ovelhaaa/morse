import React, { useRef } from 'react';
import { Step, clamp } from '../dsp/DspTypes';
import { SequencerEditMode } from '../state/pattern';

export interface StepCellProps {
  index: number;
  step: Step;
  globalGate: number;
  tiedIn: boolean;
  tiedOut: boolean;
  isCurrentPlayhead: boolean;
  isSelected: boolean;
  editMode: SequencerEditMode;
  onSelect: (index: number) => void;
  onPaintStart: (index: number, paintState: boolean) => void;
  onPaintEnter: (index: number) => void;
  onToggleTie: (index: number) => void;
  onChangeLevel: (index: number, level: number) => void;
  onCycleRatchet: (index: number) => void;
  onChangeGateOverride: (index: number, gate: number | null) => void;
  onOpenInspector: (index: number) => void;
}

/**
 * Hardware step pad communicating enabled state, continuous ties, gate width,
 * level amplitude, ratchet subdivisions, and playhead LED without relying on color alone.
 */
export const StepCell: React.FC<StepCellProps> = ({
  index,
  step,
  globalGate,
  tiedIn,
  tiedOut,
  isCurrentPlayhead,
  isSelected,
  editMode,
  onSelect,
  onPaintStart,
  onPaintEnter,
  onToggleTie,
  onChangeLevel,
  onCycleRatchet,
  onChangeGateOverride,
  onOpenInspector,
}) => {
  const dragRef = useRef<{
    startY: number;
    startValue: number;
    mode: 'level' | 'length';
  } | null>(null);

  const effectiveGate = step.gateOverride !== null ? step.gateOverride : globalGate;
  const barHeightPct = step.enabled ? Math.max(18, Math.round(step.level * 100)) : 0;
  // When tied out, the orange bar occupies 100% width right into the connector; otherwise shows real gate width
  const gateWidthPct = tiedOut ? 100 : Math.max(14, Math.round(effectiveGate * 100));
  const isBeatStart = index % 4 === 0;

  const handlePointerDown = (e: React.PointerEvent<HTMLDivElement>) => {
    if (e.button === 2) return; // Right-click handled by onContextMenu
    e.preventDefault();
    onSelect(index);

    if (editMode === 'gate') {
      onPaintStart(index, !step.enabled);
    } else if (editMode === 'tie') {
      onToggleTie(index);
    } else if (editMode === 'ratchet') {
      onCycleRatchet(index);
    } else if (editMode === 'level') {
      e.currentTarget.setPointerCapture(e.pointerId);
      dragRef.current = {
        startY: e.clientY,
        startValue: step.level,
        mode: 'level',
      };
    } else if (editMode === 'length') {
      e.currentTarget.setPointerCapture(e.pointerId);
      dragRef.current = {
        startY: e.clientY,
        startValue: effectiveGate,
        mode: 'length',
      };
    }
  };

  const handlePointerEnter = (e: React.PointerEvent<HTMLDivElement>) => {
    if (e.buttons === 1 && editMode === 'gate') {
      onPaintEnter(index);
    }
  };

  const handlePointerMove = (e: React.PointerEvent<HTMLDivElement>) => {
    if (!dragRef.current) return;
    const dy = dragRef.current.startY - e.clientY;
    const sens = e.shiftKey ? 0.002 : 0.0085;
    if (dragRef.current.mode === 'level') {
      const next = clamp(dragRef.current.startValue + dy * sens, 0.05, 1.0);
      onChangeLevel(index, Math.round(next * 100) / 100);
    } else {
      const next = clamp(dragRef.current.startValue + dy * sens, 0.05, 1.0);
      onChangeGateOverride(index, Math.round(next * 100) / 100);
    }
  };

  const handlePointerUp = (e: React.PointerEvent<HTMLDivElement>) => {
    if (dragRef.current) {
      dragRef.current = null;
      if (e.currentTarget.hasPointerCapture(e.pointerId)) {
        e.currentTarget.releasePointerCapture(e.pointerId);
      }
    }
  };

  const handleDoubleClick = () => {
    if (editMode === 'level') {
      onChangeLevel(index, 1.0);
    } else if (editMode === 'length') {
      onChangeGateOverride(index, null);
    } else if (editMode === 'ratchet') {
      // Reset to x1 via inspect/cycle if needed
    }
  };

  const handleContextMenu = (e: React.MouseEvent) => {
    e.preventDefault();
    onSelect(index);
    onOpenInspector(index);
  };

  const cursorClass =
    editMode === 'level' || editMode === 'length'
      ? 'cursor-ns-resize'
      : 'cursor-pointer';

  const roundingClass =
    tiedIn && tiedOut
      ? 'rounded-none'
      : tiedIn
        ? 'rounded-l-none rounded-r-[2px]'
        : tiedOut
          ? 'rounded-l-[2px] rounded-r-none'
          : 'rounded-[2px]';

  return (
    <div
      role="button"
      tabIndex={0}
      aria-label={`Step ${index + 1}, ${step.enabled ? 'active' : 'muted'}${
        tiedOut ? ', tied to next' : ''
      }${step.ratchet > 1 ? `, ratchet x${step.ratchet}` : ''}`}
      onPointerDown={handlePointerDown}
      onPointerEnter={handlePointerEnter}
      onPointerMove={handlePointerMove}
      onPointerUp={handlePointerUp}
      onPointerCancel={handlePointerUp}
      onDoubleClick={handleDoubleClick}
      onContextMenu={handleContextMenu}
      onKeyDown={(e) => {
        if (e.key === 'Enter' || e.key === ' ') {
          e.preventDefault();
          onSelect(index);
          if (editMode === 'gate') onPaintStart(index, !step.enabled);
          else if (editMode === 'tie') onToggleTie(index);
          else if (editMode === 'ratchet') onCycleRatchet(index);
        }
      }}
      className={`relative flex-1 min-w-0 h-[92px] sm:h-[104px] flex flex-col justify-between select-none touch-none border transition-colors ${cursorClass} ${
        isBeatStart ? 'bg-[#1D1F1E]' : 'bg-[#191B1A]'
      } ${
        isSelected
          ? 'border-[#FFB45C] ring-1 ring-[#FFB45C]/40'
          : isCurrentPlayhead
            ? 'border-[#E9E7DF]/60'
            : 'border-[#2D2F2D] hover:border-[#494B47]'
      } rounded-[2px]`}
    >
      {/* Top strip: Step Number + Luminous White Playhead LED */}
      <div className="flex items-center justify-between px-1.5 pt-1 h-[22px] border-b border-[#252725]">
        <span
          className={`font-mono-num text-[10px] leading-none ${
            isBeatStart ? 'text-[#E9E7DF] font-semibold' : 'text-[#7F8179]'
          }`}
        >
          {index + 1}
        </span>

        {/* Luminous white playhead indicator LED */}
        <span
          className={`w-2 h-2 rounded-full transition-opacity duration-75 ${
            isCurrentPlayhead
              ? 'bg-white shadow-[0_0_8px_#FFFFFF,0_0_14px_rgba(255,255,255,0.65)] opacity-100'
              : step.enabled
                ? 'bg-[#F27332]/40 opacity-100'
                : 'bg-[#2C2E2C] opacity-70'
          }`}
        />
      </div>

      {/* Main Graphic Articulation Body */}
      <div className="relative flex-1 px-[2px] py-[2px] flex items-end overflow-hidden">
        {step.enabled ? (
          step.ratchet > 1 ? (
            /* Ratchet subdivided bars */
            <div className="w-full h-full flex items-end gap-[2px]">
              {Array.from({ length: step.ratchet }).map((_, subIdx) => (
                <div
                  key={subIdx}
                  style={{ height: `${barHeightPct}%` }}
                  className="flex-1 bg-[#141615] flex items-end overflow-hidden rounded-[1px]"
                >
                  <div
                    style={{ width: `${Math.max(35, gateWidthPct)}%` }}
                    className="h-full bg-gradient-to-t from-[#D85F22] to-[#F27332] border-t border-[#FF914D]"
                  />
                </div>
              ))}
            </div>
          ) : (
            /* Standard or Tied step bar */
            <div
              style={{
                height: `${barHeightPct}%`,
                width: `${gateWidthPct}%`,
              }}
              className={`relative bg-gradient-to-t from-[#DA6124] via-[#F27332] to-[#FF8A45] border-t border-[#FFA266] transition-[width,height] duration-75 ${roundingClass} ${
                isCurrentPlayhead ? 'brightness-115' : ''
              }`}
            >
              {/* Subtle Morse dash indicator inside tied bar */}
              {tiedOut && (
                <span className="absolute right-0.5 top-1/2 -translate-y-1/2 w-1.5 h-[2px] bg-[#171918]/50" />
              )}
              {tiedIn && (
                <span className="absolute left-0.5 top-1/2 -translate-y-1/2 w-1.5 h-[2px] bg-[#171918]/50" />
              )}
            </div>
          )
        ) : (
          /* Muted step recessed hatch */
          <div className="w-full h-full flex items-center justify-center">
            <span className="w-2.5 h-[1.5px] bg-[#303230]" />
          </div>
        )}
      </div>

      {/* Bottom metadata strip: Ratchet / Gate Override / Level readout */}
      <div className="flex items-center justify-between px-1 h-[20px] bg-[#141615] border-t border-[#252725] font-mono-num text-[9px]">
        <span
          className={
            step.ratchet > 1
              ? 'text-[#FFB45C] font-semibold'
              : step.gateOverride !== null
                ? 'text-[#E9E7DF]'
                : 'text-[#6A6C65]'
          }
        >
          {step.ratchet > 1
            ? `x${step.ratchet}`
            : step.gateOverride !== null
              ? `${Math.round(step.gateOverride * 100)}G`
              : step.enabled
                ? `${Math.round(step.level * 100)}`
                : '—'}
        </span>

        {/* Visual state glyphs (not relying purely on color) */}
        <span className="text-[8px] text-[#8A8C83]">
          {tiedIn && tiedOut
            ? '══'
            : tiedOut
              ? '──'
              : tiedIn
                ? '─┤'
                : step.enabled
                  ? '●'
                  : '○'}
        </span>
      </div>
    </div>
  );
};
