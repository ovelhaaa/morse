import React, { useRef, useState } from 'react';
import {
  Pause,
  Play,
  RotateCcw,
  SkipBack,
  Square,
} from 'lucide-react';
import { AudioSourceType } from '../audio/AudioRouting';
import {
  ChainMode,
  DIVISION_LIST,
  DivisionId,
  MAX_STEPS,
  PatternBankId,
  TransportState,
  clamp,
} from '../dsp/DspTypes';
import { getChainSequence, isActiveChainMode } from '../state/bankControl';

export interface TransportProps {
  source: AudioSourceType;
  onSelectSource: (source: AudioSourceType) => void;
  transportState: TransportState;
  onPlayPause: () => void;
  onStop: () => void;
  onRestart: () => void;
  onReset: () => void;
  bpm: number;
  onChangeBpm: (bpm: number) => void;
  onTapTempo: () => void;
  division: DivisionId;
  onChangeDivision: (div: DivisionId) => void;
  length: number;
  onChangeLength: (len: number) => void;
  swing: number;
  onChangeSwing: (swing: number) => void;
  editingBank: PatternBankId;
  playingBank: PatternBankId;
  pendingBank: PatternBankId | null;
  chainMode: ChainMode;
  chainPosition: number;
  quantizeBankSwitch: boolean;
  onSelectBank: (bank: PatternBankId) => void;
  onEditBankOnly: (bank: PatternBankId) => void;
  onRequestPlaybackBank: (bank: PatternBankId, forceImmediate?: boolean) => void;
}

export const Transport: React.FC<TransportProps> = ({
  source,
  onSelectSource,
  transportState,
  onPlayPause,
  onStop,
  onRestart,
  onReset,
  bpm,
  onChangeBpm,
  onTapTempo,
  division,
  onChangeDivision,
  length,
  onChangeLength,
  swing,
  onChangeSwing,
  editingBank,
  playingBank,
  pendingBank,
  chainMode,
  chainPosition,
  quantizeBankSwitch,
  onSelectBank,
  onEditBankOnly,
  onRequestPlaybackBank,
}) => {
  const [editingBpm, setEditingBpm] = useState(false);
  const [bpmDraft, setBpmDraft] = useState('');
  const [tapFlash, setTapFlash] = useState(false);
  const bpmDragRef = useRef<{ startY: number; startBpm: number } | null>(null);

  const handleBpmPointerDown = (e: React.PointerEvent<HTMLDivElement>) => {
    if (editingBpm || e.button !== 0) return;
    e.currentTarget.setPointerCapture(e.pointerId);
    bpmDragRef.current = { startY: e.clientY, startBpm: bpm };
  };

  const handleBpmPointerMove = (e: React.PointerEvent<HTMLDivElement>) => {
    if (!bpmDragRef.current) return;
    const dy = bpmDragRef.current.startY - e.clientY;
    const step = e.shiftKey ? 0.1 : 0.5;
    const next = clamp(bpmDragRef.current.startBpm + dy * step, 30, 300);
    onChangeBpm(Math.round(next * 10) / 10);
  };

  const handleBpmPointerUp = (e: React.PointerEvent<HTMLDivElement>) => {
    if (bpmDragRef.current) {
      bpmDragRef.current = null;
      if (e.currentTarget.hasPointerCapture(e.pointerId)) {
        e.currentTarget.releasePointerCapture(e.pointerId);
      }
    }
  };

  const commitBpm = () => {
    setEditingBpm(false);
    const parsed = parseFloat(bpmDraft);
    if (Number.isFinite(parsed)) {
      onChangeBpm(Math.round(clamp(parsed, 30, 300) * 10) / 10);
    }
  };

  const triggerTap = () => {
    setTapFlash(true);
    onTapTempo();
    window.setTimeout(() => setTapFlash(false), 110);
  };

  return (
    <div className="bg-[#DFDCD2] border-y border-[#C5C1B5] px-4 py-2.5 flex flex-wrap items-center justify-between gap-3">
      {/* Group 1: Audio Source Selector */}
      <div className="flex items-center gap-2">
        <span className="morse-silkscreen text-[10px] text-[#5B5C56] hidden xl:inline">
          SOURCE
        </span>
        <div className="inline-flex bg-[#CCC8BC] p-0.5 rounded-[2px] border border-[#B5B1A4]">
          {(
            [
              { id: 'synth', label: 'DEMO SYNTH' },
              { id: 'file', label: 'AUDIO FILE' },
              { id: 'live', label: 'LIVE INPUT' },
            ] as const
          ).map((item) => (
            <button
              key={item.id}
              type="button"
              onClick={() => onSelectSource(item.id)}
              className={`px-2.5 py-1.5 text-[10px] morse-silkscreen rounded-[1px] transition-colors whitespace-nowrap ${
                source === item.id
                  ? 'bg-[#242524] text-[#FF914D] shadow-sm'
                  : 'text-[#444540] hover:text-[#1D1E1C]'
              }`}
            >
              {item.label}
            </button>
          ))}
        </div>
      </div>

      {/* Group 2: Transport Controls */}
      <div className="flex items-center gap-1.5">
        <button
          type="button"
          onClick={onPlayPause}
          title={transportState === 'playing' ? 'Pause sequencer' : 'Play sequencer (Space)'}
          className={`px-3.5 py-1.5 rounded-[2px] border flex items-center gap-1.5 text-[11px] morse-silkscreen transition-colors whitespace-nowrap ${
            transportState === 'playing'
              ? 'bg-[#F27332] border-[#C9551B] text-[#171918] shadow-[inset_0_1px_0_rgba(255,255,255,0.35)]'
              : 'bg-[#242524] border-[#151615] text-[#E9E7DF] hover:bg-[#313330]'
          }`}
        >
          {transportState === 'playing' ? (
            <>
              <Pause className="w-3.5 h-3.5 fill-current" /> PAUSE
            </>
          ) : (
            <>
              <Play className="w-3.5 h-3.5 fill-current" /> PLAY
            </>
          )}
        </button>

        <button
          type="button"
          onClick={onStop}
          title="Stop and reset playhead to step 1"
          className="morse-hardware-btn px-2.5 py-1.5 rounded-[2px] text-[#272825] flex items-center gap-1 text-[10px] morse-silkscreen"
        >
          <Square className="w-3 h-3 fill-current" />
        </button>

        <button
          type="button"
          onClick={onRestart}
          title="Restart pattern immediately from step 1"
          className="morse-hardware-btn px-2.5 py-1.5 rounded-[2px] text-[#272825] flex items-center gap-1 text-[10px] morse-silkscreen"
        >
          <SkipBack className="w-3.5 h-3.5" />
        </button>

        <button
          type="button"
          onClick={onReset}
          title="Reset cycle counter and step position"
          className="morse-hardware-btn px-2 py-1.5 rounded-[2px] text-[#4C4D48] flex items-center text-[10px] morse-silkscreen"
        >
          <RotateCcw className="w-3.5 h-3.5" />
        </button>
      </div>

      {/* Group 3: Clock — BPM, Tap, Division, Steps, Swing */}
      <div className="flex flex-wrap items-center gap-2.5">
        {/* BPM LED Readout + Drag + Direct Edit */}
        <div className="flex items-center gap-1">
          <div className="flex flex-col">
            <span className="morse-silkscreen text-[9px] text-[#5B5C56] leading-none mb-0.5">
              BPM
            </span>
            <div
              onPointerDown={handleBpmPointerDown}
              onPointerMove={handleBpmPointerMove}
              onPointerUp={handleBpmPointerUp}
              onDoubleClick={() => {
                setBpmDraft(bpm.toFixed(1));
                setEditingBpm(true);
              }}
              title="Drag vertically to adjust BPM (Shift: 0.1 fine) or double-click to type"
              className="bg-[#171918] border border-[#3B3D39] rounded-[2px] px-2 py-1 min-w-[68px] text-center cursor-ns-resize select-none"
            >
              {editingBpm ? (
                <input
                  type="text"
                  autoFocus
                  value={bpmDraft}
                  onChange={(e) => setBpmDraft(e.target.value)}
                  onBlur={commitBpm}
                  onKeyDown={(e) => {
                    if (e.key === 'Enter') commitBpm();
                    if (e.key === 'Escape') setEditingBpm(false);
                  }}
                  className="w-[52px] bg-transparent text-center font-mono-num text-[13px] font-semibold text-[#FF914D] outline-none"
                />
              ) : (
                <span className="font-mono-num text-[13px] font-semibold text-[#FF914D]">
                  {bpm.toFixed(1)}
                </span>
              )}
            </div>
          </div>

          <button
            type="button"
            onClick={triggerTap}
            title="Tap repeatedly to set tempo"
            className={`mt-3 px-2.5 py-1.5 text-[10px] morse-silkscreen rounded-[2px] border transition-colors ${
              tapFlash
                ? 'bg-[#F27332] border-[#C9551B] text-[#171918]'
                : 'morse-hardware-btn text-[#272825]'
            }`}
          >
            TAP
          </button>
        </div>

        {/* Division Selector */}
        <label className="flex flex-col">
          <span className="morse-silkscreen text-[9px] text-[#5B5C56] leading-none mb-0.5">
            DIV
          </span>
          <select
            value={division}
            onChange={(e) => onChangeDivision(e.target.value as DivisionId)}
            className="bg-[#171918] text-[#E9E7DF] border border-[#3B3D39] rounded-[2px] px-2 py-1 font-mono-num text-[12px] outline-none focus:border-[#F27332]"
          >
            {DIVISION_LIST.map((div) => (
              <option key={div} value={div}>
                {div}
              </option>
            ))}
          </select>
        </label>

        {/* Pattern Length (1..32) */}
        <div className="flex flex-col">
          <span className="morse-silkscreen text-[9px] text-[#5B5C56] leading-none mb-0.5">
            STEPS
          </span>
          <div className="flex items-center bg-[#171918] border border-[#3B3D39] rounded-[2px] overflow-hidden">
            <button
              type="button"
              onClick={() => onChangeLength(Math.max(1, length - 1))}
              className="px-1.5 py-1 text-[#A6A79F] hover:text-[#E9E7DF] hover:bg-[#2A2C2A] font-mono-num text-xs"
              aria-label="Decrease steps"
            >
              −
            </button>
            <span className="px-1.5 font-mono-num text-[12px] text-[#E9E7DF] min-w-[26px] text-center">
              {length}
            </span>
            <button
              type="button"
              onClick={() => onChangeLength(Math.min(MAX_STEPS, length + 1))}
              className="px-1.5 py-1 text-[#A6A79F] hover:text-[#E9E7DF] hover:bg-[#2A2C2A] font-mono-num text-xs"
              aria-label="Increase steps"
            >
              +
            </button>
          </div>
        </div>

        {/* Swing Quick Readout */}
        <label className="flex flex-col">
          <span className="morse-silkscreen text-[9px] text-[#5B5C56] leading-none mb-0.5">
            SWING
          </span>
          <select
            value={Math.round(swing * 100)}
            onChange={(e) => onChangeSwing(Number(e.target.value) / 100)}
            className="bg-[#171918] text-[#E9E7DF] border border-[#3B3D39] rounded-[2px] px-1.5 py-1 font-mono-num text-[12px] outline-none focus:border-[#F27332]"
            title="Global swing (50% straight, 67% triplet swing)"
          >
            {[50, 52, 54, 56, 58, 60, 62, 64, 67, 70, 72, 75].map((pct) => (
              <option key={pct} value={pct}>
                {pct}%
              </option>
            ))}
          </select>
        </label>
      </div>

      {/* Group 4: Bank A / B Selection */}
      <div className="flex items-center gap-1.5">
        <span className="morse-silkscreen text-[9px] text-[#5B5C56]">
          {isActiveChainMode(chainMode) ? 'EDIT' : 'BANK'}
        </span>
        {(['A', 'B'] as const).map((bank) => {
          const isEditing = editingBank === bank;
          const isPlaying = playingBank === bank;
          const isPending = pendingBank === bank;
          const chainActive = isActiveChainMode(chainMode);
          return (
            <button
              key={bank}
              type="button"
              onClick={(e) => {
                if (e.altKey || e.shiftKey) {
                  onEditBankOnly(bank);
                } else {
                  onSelectBank(bank);
                }
              }}
              title={
                chainActive
                  ? `Inspect / edit Bank ${bank} without interrupting ${chainMode} chain`
                  : `Bank ${bank} — Click to play & edit (Shift+Click to edit without switching playback)`
              }
              className={`relative px-2.5 py-1 rounded-[2px] border font-mono-num text-[11px] font-semibold transition-colors flex items-center gap-1.5 ${
                isEditing
                  ? 'bg-[#242524] border-[#F27332] text-[#E9E7DF]'
                  : 'bg-[#D3CFC4] border-[#B4B0A4] text-[#4C4D48] hover:bg-[#DBD8CE]'
              }`}
            >
              <span
                className={`w-1.5 h-1.5 rounded-full ${
                  isPlaying
                    ? 'bg-[#F27332] shadow-[0_0_5px_#F27332]'
                    : isPending
                      ? 'bg-[#FFB45C]'
                      : 'bg-[#74756F]/50'
                }`}
              />
              {bank}
            </button>
          );
        })}
        {isActiveChainMode(chainMode) && (
          <>
            <span
              className="font-mono-num text-[10px] px-1.5 py-1 rounded-[2px] bg-[#171918] border border-[#3B3D39] text-[#A8A9A1]"
              title={`Active chain ${chainMode} slot ${chainPosition + 1} of ${getChainSequence(chainMode).length}`}
            >
              {chainMode}:{chainPosition + 1}/{getChainSequence(chainMode).length}
            </span>
            {editingBank !== playingBank && (
              <button
                type="button"
                onClick={(e) => onRequestPlaybackBank(editingBank, e.shiftKey)}
                title={
                  quantizeBankSwitch
                    ? `Cue Bank ${editingBank} at next cycle boundary (Shift+Click for immediate switch)`
                    : `Switch playback to Bank ${editingBank} immediately`
                }
                className="px-2 py-1 rounded-[2px] border border-[#F27332]/70 bg-[#242524] hover:bg-[#2F312F] text-[#FFB45C] font-mono-num text-[10px] font-semibold transition-colors"
              >
                {pendingBank === editingBank
                  ? `QUEUED ${editingBank}`
                  : quantizeBankSwitch
                    ? `CUE ${editingBank}`
                    : `PLAY ${editingBank}`}
              </button>
            )}
          </>
        )}
      </div>
    </div>
  );
};
