import React from 'react';
import { ArrowLeftRight, Copy } from 'lucide-react';
import { StereoMode } from '../dsp/DspTypes';
import { VALID_STEREO_MODES } from '../state/parameters';

export interface StereoPanelProps {
  stereoMode: StereoMode;
  stereoOffset: number;
  length: number;
  monoToStereo: boolean;
  onChangeStereoMode: (mode: StereoMode) => void;
  onChangeStereoOffset: (offset: number) => void;
  onToggleMonoToStereo: () => void;
  onCopyLToR: () => void;
  onCopyRToL: () => void;
  onSwapLR: () => void;
}

export const StereoPanel: React.FC<StereoPanelProps> = ({
  stereoMode,
  stereoOffset,
  length,
  monoToStereo,
  onChangeStereoMode,
  onChangeStereoOffset,
  onToggleMonoToStereo,
  onCopyLToR,
  onCopyRToL,
  onSwapLR,
}) => {
  return (
    <div className="flex flex-col gap-2">
      {/* Mode selector */}
      <div className="grid grid-cols-2 gap-1">
        {VALID_STEREO_MODES.map((mode) => (
          <button
            key={mode}
            type="button"
            onClick={() => onChangeStereoMode(mode)}
            className={`px-2 py-1 text-[10px] morse-silkscreen rounded-[2px] border transition-colors ${
              stereoMode === mode
                ? 'bg-[#242524] border-[#F27332] text-[#FF914D]'
                : 'morse-hardware-btn text-[#4C4D48]'
            }`}
          >
            {mode.toUpperCase()}
          </button>
        ))}
      </div>

      {/* Mode-specific controls */}
      {stereoMode === 'offset' && (
        <div className="flex items-center justify-between gap-2 bg-[#DFDCD2] border border-[#C4C0B4] rounded-[2px] px-2 py-1">
          <span className="morse-silkscreen text-[9px] text-[#575852]">R OFFSET</span>
          <div className="flex items-center gap-1">
            <button
              type="button"
              onClick={() => onChangeStereoOffset(Math.max(0, stereoOffset - 1))}
              className="px-1.5 py-0.5 bg-[#242524] text-[#E9E7DF] rounded-[1px] font-mono-num text-xs"
            >
              −
            </button>
            <span className="font-mono-num text-[11px] font-semibold text-[#272825] min-w-[44px] text-center">
              +{stereoOffset % Math.max(1, length)} ST
            </span>
            <button
              type="button"
              onClick={() => onChangeStereoOffset(Math.min(31, stereoOffset + 1))}
              className="px-1.5 py-0.5 bg-[#242524] text-[#E9E7DF] rounded-[1px] font-mono-num text-xs"
            >
              +
            </button>
          </div>
        </div>
      )}

      {stereoMode === 'independent' && (
        <div className="flex items-center gap-1">
          <button
            type="button"
            onClick={onCopyLToR}
            className="flex-1 morse-hardware-btn px-1.5 py-1 text-[9px] morse-silkscreen text-[#272825] rounded-[2px] flex items-center justify-center gap-0.5"
            title="Copy Left channel pattern to Right"
          >
            <Copy className="w-2.5 h-2.5" /> L→R
          </button>
          <button
            type="button"
            onClick={onCopyRToL}
            className="flex-1 morse-hardware-btn px-1.5 py-1 text-[9px] morse-silkscreen text-[#272825] rounded-[2px] flex items-center justify-center gap-0.5"
            title="Copy Right channel pattern to Left"
          >
            <Copy className="w-2.5 h-2.5" /> R→L
          </button>
          <button
            type="button"
            onClick={onSwapLR}
            className="flex-1 morse-hardware-btn px-1.5 py-1 text-[9px] morse-silkscreen text-[#272825] rounded-[2px] flex items-center justify-center gap-0.5"
            title="Swap Left and Right channel patterns"
          >
            <ArrowLeftRight className="w-2.5 h-2.5" /> SWAP
          </button>
        </div>
      )}

      {/* Mono Input Duplication */}
      <button
        type="button"
        onClick={onToggleMonoToStereo}
        title="Duplicate mono left input to both channels before stereo envelope modulation"
        className={`px-2 py-1 text-[9px] morse-silkscreen rounded-[2px] border text-left flex items-center justify-between ${
          monoToStereo
            ? 'bg-[#242524] border-[#F27332] text-[#FFB45C]'
            : 'bg-[#DFDCD2] border-[#C4C0B4] text-[#575852]'
        }`}
      >
        <span>MONO → STEREO IN</span>
        <span className="font-mono-num">{monoToStereo ? 'ON' : 'OFF'}</span>
      </button>
    </div>
  );
};
