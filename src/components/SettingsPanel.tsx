import React from 'react';
import { RotateCcw, X } from 'lucide-react';
import { EngineStatusInfo } from '../audio/AudioEngine';
import { RotaryKnob } from './RotaryKnob';

export interface SettingsPanelProps {
  open: boolean;
  onClose: () => void;
  mix: number;
  onChangeMix: (mix: number) => void;
  restartPatternOnFilePlay: boolean;
  onToggleRestartPatternOnFilePlay: () => void;
  onResetFactoryDefaults: () => void;
  engineStatus: EngineStatusInfo;
}

export const SettingsPanel: React.FC<SettingsPanelProps> = ({
  open,
  onClose,
  mix,
  onChangeMix,
  restartPatternOnFilePlay,
  onToggleRestartPatternOnFilePlay,
  onResetFactoryDefaults,
  engineStatus,
}) => {
  if (!open) return null;

  return (
    <div className="bg-[#242524] border-b border-[#141514] px-5 py-3.5 text-[#E9E7DF]">
      <div className="flex items-center justify-between mb-3 pb-2 border-b border-[#343633]">
        <span className="morse-silkscreen text-[11px] text-[#FFB45C]">
          ADVANCED AUDIO & ENGINE SETTINGS
        </span>
        <button
          type="button"
          onClick={onClose}
          className="text-[#A6A79F] hover:text-white p-1"
          aria-label="Close settings"
        >
          <X className="w-4 h-4" />
        </button>
      </div>

      <div className="grid grid-cols-1 md:grid-cols-3 gap-4 items-center">
        {/* Advanced Dry/Wet Mix (linear phase-correlated blend) */}
        <div className="flex items-center gap-4 bg-[#1B1D1C] border border-[#323431] rounded-[2px] p-3">
          <RotaryKnob
            label="DRY / WET MIX"
            value={mix * 100}
            min={0}
            max={100}
            defaultValue={100}
            step={1}
            size={56}
            unit="%"
            darkSurface
            formatValue={(v) => `${Math.round(v)}%`}
            onChange={(v) => onChangeMix(v / 100)}
          />
          <div className="text-[11px] text-[#A6A79F] leading-snug">
            <div className="text-[#E9E7DF] font-medium mb-0.5">Linear Dry/Wet Mix</div>
            Linear interpolation for phase-correlated tremolo blending. Use alongside Depth or keep at 100% for direct Depth control.
          </div>
        </div>

        {/* Transport & Clock behavior */}
        <div className="flex flex-col gap-2 bg-[#1B1D1C] border border-[#323431] rounded-[2px] p-3 text-xs">
          <label className="flex items-center justify-between gap-2 cursor-pointer">
            <span className="text-[#E9E7DF]">Restart pattern on file play</span>
            <input
              type="checkbox"
              checked={restartPatternOnFilePlay}
              onChange={onToggleRestartPatternOnFilePlay}
              className="accent-[#F27332] w-4 h-4"
            />
          </label>
          <div className="text-[11px] text-[#9A9C94]">
            Clock Architecture: Internal sample-accurate accumulator (external PPQ clock hook prepared for VST3 / WASM port).
          </div>
          <button
            type="button"
            onClick={onResetFactoryDefaults}
            className="mt-1 px-2.5 py-1.5 bg-[#36201E] hover:bg-[#492724] border border-[#6E342E] text-[#F2A096] rounded-[2px] text-[10px] morse-silkscreen flex items-center justify-center gap-1.5"
          >
            <RotateCcw className="w-3 h-3" /> RESTORE INITIAL STATE
          </button>
        </div>

        {/* Engine info */}
        <div className="bg-[#1B1D1C] border border-[#323431] rounded-[2px] p-3 font-mono-num text-[11px] flex flex-col gap-1 text-[#A6A79F]">
          <div className="flex justify-between">
            <span>AudioWorklet</span>
            <span className="text-[#E9E7DF] uppercase">{engineStatus.status}</span>
          </div>
          <div className="flex justify-between">
            <span>Context State</span>
            <span className="text-[#E9E7DF] uppercase">{engineStatus.contextState}</span>
          </div>
          <div className="flex justify-between">
            <span>Sample Rate</span>
            <span className="text-[#E9E7DF]">{engineStatus.sampleRate} Hz</span>
          </div>
          <div className="flex justify-between">
            <span>Base Latency</span>
            <span className="text-[#E9E7DF]">
              {engineStatus.baseLatencyMs !== null
                ? `${engineStatus.baseLatencyMs.toFixed(1)} ms`
                : 'N/A'}
            </span>
          </div>
          {engineStatus.errorMessage && (
            <div className="text-[#F2A096] mt-1">{engineStatus.errorMessage}</div>
          )}
        </div>
      </div>
    </div>
  );
};
