import React, { useCallback, useEffect, useState } from 'react';
import {
  ArrowLeft,
  ArrowRight,
  CopyPlus,
  Dices,
  FlipHorizontal2,
  Redo2,
  RefreshCw,
  SlidersHorizontal,
  Square,
  SquareCheck,
  Undo2,
} from 'lucide-react';
import { Step, clamp } from '../dsp/DspTypes';
import { SequencerEditMode, StereoEditChannel } from '../state/pattern';
import { StepCell } from './StepCell';
import { TieConnector } from './TieConnector';

export interface MainSequencerProps {
  steps: Step[];
  length: number;
  globalGate: number;
  editMode: SequencerEditMode;
  onChangeEditMode: (mode: SequencerEditMode) => void;
  currentPlayheadStep: number;
  isPlayheadVisible: boolean;
  selectedStep: number;
  onSelectStep: (index: number) => void;
  onToggleStepEnabled: (index: number, enabled: boolean) => void;
  onToggleTie: (index: number) => void;
  onChangeLevel: (index: number, level: number) => void;
  onChangeRatchet: (index: number, ratchet: number) => void;
  onChangeGateOverride: (index: number, gate: number | null) => void;
  onClear: () => void;
  onFill: () => void;
  onInvert: () => void;
  onShiftLeft: () => void;
  onShiftRight: () => void;
  onReverse: () => void;
  onDuplicate: () => void;
  onQuickRandomize: () => void;
  onUndo: () => void;
  onRedo: () => void;
  canUndo: boolean;
  canRedo: boolean;
  isIndependentStereo: boolean;
  stereoEditChannel: StereoEditChannel;
  onChangeStereoEditChannel: (ch: StereoEditChannel) => void;
}

const EDIT_MODES: readonly { id: SequencerEditMode; label: string; hint: string }[] = [
  { id: 'gate', label: 'GATE', hint: 'Click or drag horizontally to activate / mute steps' },
  { id: 'tie', label: 'TIE', hint: 'Click step or bridge to tie consecutive active steps continuously' },
  { id: 'level', label: 'LEVEL', hint: 'Drag vertically to set step intensity (Shift: fine, dbl-click: 100%)' },
  { id: 'ratchet', label: 'REPEAT', hint: 'Click to cycle x1 / x2 / x3 / x4 subdivisions (clears ties)' },
  { id: 'length', label: 'LENGTH', hint: 'Drag vertically to override individual Gate % (dbl-click: global)' },
];

export const MainSequencer: React.FC<MainSequencerProps> = ({
  steps,
  length,
  globalGate,
  editMode,
  onChangeEditMode,
  currentPlayheadStep,
  isPlayheadVisible,
  selectedStep,
  onSelectStep,
  onToggleStepEnabled,
  onToggleTie,
  onChangeLevel,
  onChangeRatchet,
  onChangeGateOverride,
  onClear,
  onFill,
  onInvert,
  onShiftLeft,
  onShiftRight,
  onReverse,
  onDuplicate,
  onQuickRandomize,
  onUndo,
  onRedo,
  canUndo,
  canRedo,
  isIndependentStereo,
  stereoEditChannel,
  onChangeStereoEditChannel,
}) => {
  const [paintState, setPaintState] = useState<boolean | null>(null);
  const [showInspector, setShowInspector] = useState(false);

  useEffect(() => {
    const endPaint = () => setPaintState(null);
    window.addEventListener('pointerup', endPaint);
    return () => window.removeEventListener('pointerup', endPaint);
  }, []);

  const handlePaintStart = useCallback(
    (index: number, nextEnabled: boolean) => {
      setPaintState(nextEnabled);
      onToggleStepEnabled(index, nextEnabled);
    },
    [onToggleStepEnabled]
  );

  const handlePaintEnter = useCallback(
    (index: number) => {
      if (paintState !== null) {
        onToggleStepEnabled(index, paintState);
      }
    },
    [paintState, onToggleStepEnabled]
  );

  const handleCycleRatchet = useCallback(
    (index: number) => {
      const cur = steps[index]?.ratchet ?? 1;
      const next = cur >= 4 ? 1 : cur + 1;
      onChangeRatchet(index, next);
    },
    [steps, onChangeRatchet]
  );

  const safeSelected = clamp(selectedStep, 0, Math.max(0, length - 1));
  const selStep = steps[safeSelected];
  const selNextIdx = (safeSelected + 1) % length;
  const selCanTie = Boolean(selStep?.enabled && steps[selNextIdx]?.enabled);

  // Split into rows of up to 16 steps on desktop (responsive flex wrapping for mobile handled per-row)
  const rows: number[][] = [];
  if (length <= 16) {
    rows.push(Array.from({ length }, (_, i) => i));
  } else {
    rows.push(Array.from({ length: 16 }, (_, i) => i));
    rows.push(Array.from({ length: length - 16 }, (_, i) => i + 16));
  }

  const activeModeMeta = EDIT_MODES.find((m) => m.id === editMode)!;

  const isTiedOutValid = (idx: number) => {
    const next = (idx + 1) % length;
    const s = steps[idx];
    const n = steps[next];
    return Boolean(s?.enabled && n?.enabled && s.tieToNext && s.ratchet === 1 && n.ratchet === 1);
  };

  const isTiedInValid = (idx: number) => {
    const prev = (idx - 1 + length) % length;
    return isTiedOutValid(prev);
  };

  return (
    <div className="flex flex-col gap-2.5">
      {/* Sequencer Mode Bar + Pattern Editing Toolbar */}
      <div className="flex flex-wrap items-center justify-between gap-2 pt-0.5">
        {/* Left: Edit Modes + Independent Stereo Channel Selector */}
        <div className="flex flex-wrap items-center gap-2">
          <div className="inline-flex bg-[#161817] border border-[#343633] rounded-[2px] p-0.5">
            {EDIT_MODES.map((m) => (
              <button
                key={m.id}
                type="button"
                onClick={() => onChangeEditMode(m.id)}
                className={`px-2.5 py-1 text-[10px] morse-silkscreen rounded-[1px] transition-colors whitespace-nowrap ${
                  editMode === m.id
                    ? 'bg-[#F27332] text-[#171918]'
                    : 'text-[#A6A79F] hover:text-[#E9E7DF]'
                }`}
              >
                {m.label}
              </button>
            ))}
          </div>

          {isIndependentStereo && (
            <div className="inline-flex items-center bg-[#161817] border border-[#343633] rounded-[2px] p-0.5">
              <span className="px-1.5 text-[9px] morse-silkscreen text-[#7E8078]">CH</span>
              {(['L', 'R', 'BOTH'] as const).map((ch) => (
                <button
                  key={ch}
                  type="button"
                  onClick={() => onChangeStereoEditChannel(ch)}
                  className={`px-2 py-0.5 text-[10px] font-mono-num rounded-[1px] transition-colors ${
                    stereoEditChannel === ch
                      ? ch === 'R'
                        ? 'bg-[#F7E0B2] text-[#171918] font-semibold'
                        : 'bg-[#F27332] text-[#171918] font-semibold'
                      : 'text-[#A6A79F] hover:text-[#E9E7DF]'
                  }`}
                >
                  {ch}
                </button>
              ))}
            </div>
          )}
        </div>

        {/* Right: Pattern Transform Toolbar */}
        <div className="flex flex-wrap items-center gap-1">
          <button
            type="button"
            onClick={onClear}
            title="Clear active steps"
            className="morse-dark-btn px-2 py-1 text-[10px] morse-silkscreen text-[#C8C7BF] rounded-[2px] flex items-center gap-1 whitespace-nowrap"
          >
            <Square className="w-3 h-3" /> CLEAR
          </button>
          <button
            type="button"
            onClick={onFill}
            title="Fill all active steps"
            className="morse-dark-btn px-2 py-1 text-[10px] morse-silkscreen text-[#C8C7BF] rounded-[2px] flex items-center gap-1 whitespace-nowrap"
          >
            <SquareCheck className="w-3 h-3" /> FILL
          </button>
          <button
            type="button"
            onClick={onInvert}
            title="Invert active and muted steps"
            className="morse-dark-btn px-2 py-1 text-[10px] morse-silkscreen text-[#C8C7BF] rounded-[2px] flex items-center gap-1 whitespace-nowrap"
          >
            <RefreshCw className="w-3 h-3" /> INV
          </button>
          <button
            type="button"
            onClick={onShiftLeft}
            title="Rotate pattern 1 step left"
            className="morse-dark-btn px-1.5 py-1 text-[#C8C7BF] rounded-[2px]"
          >
            <ArrowLeft className="w-3.5 h-3.5" />
          </button>
          <button
            type="button"
            onClick={onShiftRight}
            title="Rotate pattern 1 step right"
            className="morse-dark-btn px-1.5 py-1 text-[#C8C7BF] rounded-[2px]"
          >
            <ArrowRight className="w-3.5 h-3.5" />
          </button>
          <button
            type="button"
            onClick={onReverse}
            title="Reverse pattern temporally (preserves ties)"
            className="morse-dark-btn px-2 py-1 text-[10px] morse-silkscreen text-[#C8C7BF] rounded-[2px] flex items-center gap-1 whitespace-nowrap"
          >
            <FlipHorizontal2 className="w-3 h-3" /> REV
          </button>
          <button
            type="button"
            onClick={onDuplicate}
            title="Duplicate pattern (up to 32 steps)"
            className="morse-dark-btn px-2 py-1 text-[10px] morse-silkscreen text-[#C8C7BF] rounded-[2px] flex items-center gap-1 whitespace-nowrap"
          >
            <CopyPlus className="w-3 h-3" /> DUP
          </button>
          <button
            type="button"
            onClick={onQuickRandomize}
            title="Quick musical randomize"
            className="morse-dark-btn px-2 py-1 text-[10px] morse-silkscreen text-[#FFB45C] rounded-[2px] flex items-center gap-1 whitespace-nowrap"
          >
            <Dices className="w-3 h-3" /> RND
          </button>

          <div className="w-[1px] h-4 bg-[#383A37] mx-0.5" />

          <button
            type="button"
            onClick={onUndo}
            disabled={!canUndo}
            title="Undo (Ctrl+Z)"
            className="morse-dark-btn px-1.5 py-1 text-[#C8C7BF] rounded-[2px] disabled:opacity-35"
          >
            <Undo2 className="w-3.5 h-3.5" />
          </button>
          <button
            type="button"
            onClick={onRedo}
            disabled={!canRedo}
            title="Redo (Ctrl+Y)"
            className="morse-dark-btn px-1.5 py-1 text-[#C8C7BF] rounded-[2px] disabled:opacity-35"
          >
            <Redo2 className="w-3.5 h-3.5" />
          </button>

          <button
            type="button"
            onClick={() => setShowInspector((v) => !v)}
            title="Toggle selected step editor"
            className={`px-2 py-1 text-[10px] morse-silkscreen rounded-[2px] border flex items-center gap-1 whitespace-nowrap transition-colors ${
              showInspector
                ? 'bg-[#F27332] text-[#171918] border-[#FF914D]'
                : 'morse-dark-btn text-[#C8C7BF]'
            }`}
          >
            <SlidersHorizontal className="w-3 h-3" /> STEP {safeSelected + 1}
          </button>
        </div>
      </div>

      {/* Main Step Grid Rows */}
      <div className="flex flex-col gap-2">
        {rows.map((rowIndices, rowIdx) => (
          <div key={rowIdx} className="w-full overflow-x-auto pb-1">
            {/* Beat-of-4 grouping markers */}
            <div className="min-w-[620px] flex items-center">
              {rowIndices.map((stepIdx, posInRow) => {
                const step = steps[stepIdx];
                const nextIdx = (stepIdx + 1) % length;
                const nextStep = steps[nextIdx];
                const isLastInPattern = stepIdx === length - 1;
                const isEndOfFirstRow = rowIdx === 0 && rows.length > 1 && posInRow === rowIndices.length - 1;
                const canTieForward = Boolean(step.enabled && nextStep?.enabled);
                const tiedOut = isTiedOutValid(stepIdx);
                const tiedIn = isTiedInValid(stepIdx);
                const addBeatGap = posInRow > 0 && stepIdx % 4 === 0 && !tiedIn;

                return (
                  <React.Fragment key={stepIdx}>
                    {addBeatGap && <div className="w-1.5 shrink-0" />}
                    <StepCell
                      index={stepIdx}
                      step={step}
                      globalGate={globalGate}
                      tiedIn={tiedIn}
                      tiedOut={tiedOut}
                      isCurrentPlayhead={isPlayheadVisible && currentPlayheadStep === stepIdx}
                      isSelected={safeSelected === stepIdx}
                      editMode={editMode}
                      onSelect={onSelectStep}
                      onPaintStart={handlePaintStart}
                      onPaintEnter={handlePaintEnter}
                      onToggleTie={onToggleTie}
                      onChangeLevel={onChangeLevel}
                      onCycleRatchet={handleCycleRatchet}
                      onChangeGateOverride={onChangeGateOverride}
                      onOpenInspector={() => setShowInspector(true)}
                    />
                    {!isLastInPattern && !isEndOfFirstRow && (
                      <TieConnector
                        stepIndex={stepIdx}
                        tied={tiedOut}
                        canTie={canTieForward}
                        heightPct={Math.min(step.level, nextStep?.level ?? 1) * 100}
                        onToggle={onToggleTie}
                      />
                    )}
                    {isEndOfFirstRow && (
                      <TieConnector
                        stepIndex={stepIdx}
                        tied={tiedOut}
                        canTie={canTieForward}
                        isWrap
                        heightPct={Math.min(step.level, nextStep?.level ?? 1) * 100}
                        onToggle={onToggleTie}
                      />
                    )}
                    {isLastInPattern && (
                      <TieConnector
                        stepIndex={stepIdx}
                        tied={tiedOut}
                        canTie={canTieForward}
                        isWrap
                        heightPct={Math.min(step.level, steps[0]?.level ?? 1) * 100}
                        onToggle={onToggleTie}
                      />
                    )}
                  </React.Fragment>
                );
              })}
            </div>
          </div>
        ))}
      </div>

      {/* Contextual Hint + Selected Step Precision Inspector */}
      <div className="flex flex-wrap items-center justify-between gap-2 text-[11px] text-[#9A9C94] px-0.5">
        <span>{activeModeMeta.hint}</span>
        <span className="font-mono-num text-[10px] text-[#787A73]">
          Right-click any step or press STEP {safeSelected + 1} for precision inspector
        </span>
      </div>

      {showInspector && selStep && (
        <div className="bg-[#1A1C1B] border border-[#363835] rounded-[2px] p-2.5 flex flex-wrap items-center gap-4 text-xs text-[#E9E7DF]">
          <div className="flex items-center gap-2">
            <span className="morse-silkscreen text-[11px] text-[#FFB45C]">
              STEP {safeSelected + 1} INSPECTOR
            </span>
            <button
              type="button"
              onClick={() => onToggleStepEnabled(safeSelected, !selStep.enabled)}
              className={`px-2.5 py-1 text-[10px] morse-silkscreen rounded-[2px] border ${
                selStep.enabled
                  ? 'bg-[#F27332] text-[#171918] border-[#FF914D]'
                  : 'bg-[#262826] text-[#A6A79F] border-[#3C3E3B]'
              }`}
            >
              {selStep.enabled ? 'ACTIVE' : 'MUTED'}
            </button>

            <button
              type="button"
              disabled={!selCanTie && !selStep.tieToNext}
              onClick={() => onToggleTie(safeSelected)}
              className={`px-2.5 py-1 text-[10px] morse-silkscreen rounded-[2px] border disabled:opacity-35 ${
                isTiedOutValid(safeSelected)
                  ? 'bg-[#FF914D] text-[#171918] border-[#FFB45C]'
                  : 'bg-[#262826] text-[#A6A79F] border-[#3C3E3B]'
              }`}
            >
              {isTiedOutValid(safeSelected)
                ? `TIED → ${selNextIdx + 1}`
                : `TIE → ${selNextIdx + 1}`}
            </button>
          </div>

          {/* Level precision slider */}
          <label className="flex items-center gap-2 text-[11px]">
            <span className="morse-silkscreen text-[#A6A79F]">LEVEL</span>
            <input
              type="range"
              min={5}
              max={100}
              value={Math.round(selStep.level * 100)}
              onChange={(e) => onChangeLevel(safeSelected, Number(e.target.value) / 100)}
              className="w-24 accent-[#F27332]"
            />
            <span className="font-mono-num w-9 text-right">
              {Math.round(selStep.level * 100)}%
            </span>
          </label>

          {/* Ratchet buttons */}
          <div className="flex items-center gap-1">
            <span className="morse-silkscreen text-[#A6A79F] mr-1">RATCHET</span>
            {[1, 2, 3, 4].map((r) => (
              <button
                key={r}
                type="button"
                onClick={() => onChangeRatchet(safeSelected, r)}
                className={`px-2 py-0.5 text-[10px] font-mono-num rounded-[2px] border ${
                  selStep.ratchet === r
                    ? 'bg-[#F27332] text-[#171918] border-[#FF914D] font-semibold'
                    : 'bg-[#252725] text-[#A6A79F] border-[#383A37]'
                }`}
              >
                x{r}
              </button>
            ))}
          </div>

          {/* Individual Gate Override */}
          <div className="flex items-center gap-2">
            <span className="morse-silkscreen text-[#A6A79F]">GATE</span>
            <button
              type="button"
              onClick={() =>
                onChangeGateOverride(
                  safeSelected,
                  selStep.gateOverride === null ? globalGate : null
                )
              }
              className={`px-2 py-0.5 text-[10px] morse-silkscreen rounded-[2px] border ${
                selStep.gateOverride === null
                  ? 'bg-[#30322F] text-[#E9E7DF] border-[#4A4C48]'
                  : 'bg-[#FFB45C] text-[#171918] border-[#FFB45C]'
              }`}
            >
              {selStep.gateOverride === null ? 'GLOBAL' : 'CUSTOM'}
            </button>
            {selStep.gateOverride !== null && (
              <>
                <input
                  type="range"
                  min={5}
                  max={100}
                  value={Math.round(selStep.gateOverride * 100)}
                  onChange={(e) =>
                    onChangeGateOverride(safeSelected, Number(e.target.value) / 100)
                  }
                  className="w-24 accent-[#F27332]"
                />
                <span className="font-mono-num w-9 text-right">
                  {Math.round(selStep.gateOverride * 100)}%
                </span>
              </>
            )}
          </div>
        </div>
      )}
    </div>
  );
};
