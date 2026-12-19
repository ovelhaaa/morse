import React, { useMemo, useState } from 'react';
import { ArrowLeftRight, Copy, Dices, Sparkles, Trash2 } from 'lucide-react';
import { ChainMode, MAX_STEPS, PatternBankId } from '../dsp/DspTypes';
import { RandomizeOptions, generateEuclideanRhythm } from '../dsp/PatternEngine';
import { VALID_CHAIN_MODES } from '../state/parameters';

export interface PatternPanelProps {
  length: number;
  editingBank: PatternBankId;
  playingBank: PatternBankId;
  chainMode: ChainMode;
  quantizeBankSwitch: boolean;
  onChangeChainMode: (mode: ChainMode) => void;
  onToggleQuantizeSwitch: () => void;
  onCopyAToB: () => void;
  onCopyBToA: () => void;
  onSwapAB: () => void;
  onClearBank: () => void;
  onApplyEuclidean: (steps: number, pulses: number, rotation: number) => void;
  onApplyRandomize: (options: RandomizeOptions) => void;
}

export const PatternPanel: React.FC<PatternPanelProps> = ({
  length,
  editingBank,
  playingBank,
  chainMode,
  quantizeBankSwitch,
  onChangeChainMode,
  onToggleQuantizeSwitch,
  onCopyAToB,
  onCopyBToA,
  onSwapAB,
  onClearBank,
  onApplyEuclidean,
  onApplyRandomize,
}) => {
  // Euclidean generator state
  const [eucSteps, setEucSteps] = useState(length);
  const [eucPulses, setEucPulses] = useState(Math.min(5, length));
  const [eucRotation, setEucRotation] = useState(0);

  // Musical randomizer state
  const [density, setDensity] = useState(0.62);
  const [tieProb, setTieProb] = useState(0.32);
  const [accentVar, setAccentVar] = useState(0.45);
  const [ratchetProb, setRatchetProb] = useState(0.12);
  const [seedText, setSeedText] = useState('');
  const [preserveFirst, setPreserveFirst] = useState(true);
  const [preserveDownbeats, setPreserveDownbeats] = useState(false);
  const [preserveLevels, setPreserveLevels] = useState(false);

  const clampedPulses = Math.min(eucPulses, eucSteps);

  const euclideanPreview = useMemo(
    () => generateEuclideanRhythm(eucSteps, clampedPulses, eucRotation),
    [eucSteps, clampedPulses, eucRotation]
  );

  return (
    <div className="bg-[#242524] border-t border-[#161716] px-4 py-3 text-[#E9E7DF] grid grid-cols-1 lg:grid-cols-3 gap-4">
      {/* Column 1: Pattern A/B & Chaining */}
      <div className="bg-[#1C1E1D] border border-[#323431] rounded-[2px] p-3 flex flex-col gap-2.5">
        <div className="flex items-center justify-between">
          <span className="morse-silkscreen text-[11px] text-[#FFB45C]">
            BANKS A / B & CHAINING
          </span>
          <span className="font-mono-num text-[10px] text-[#A6A79F]">
            EDIT {editingBank} · PLAY {playingBank}
          </span>
        </div>

        <div className="flex flex-wrap gap-1">
          {VALID_CHAIN_MODES.map((m) => (
            <button
              key={m}
              type="button"
              onClick={() => onChangeChainMode(m)}
              className={`px-2.5 py-1 text-[10px] font-mono-num rounded-[2px] border transition-colors ${
                chainMode === m
                  ? 'bg-[#F27332] border-[#FF914D] text-[#171918] font-semibold'
                  : 'morse-dark-btn text-[#C8C7BF]'
              }`}
            >
              {m}
            </button>
          ))}
        </div>

        <button
          type="button"
          onClick={onToggleQuantizeSwitch}
          className={`px-2.5 py-1.5 text-[10px] morse-silkscreen rounded-[2px] border flex items-center justify-between ${
            quantizeBankSwitch
              ? 'bg-[#332B23] border-[#F27332] text-[#FFB45C]'
              : 'morse-dark-btn text-[#A6A79F]'
          }`}
        >
          <span>QUANTIZED CYCLE SWITCH</span>
          <span className="font-mono-num">{quantizeBankSwitch ? 'ON' : 'OFF'}</span>
        </button>

        <div className="grid grid-cols-2 gap-1.5 mt-auto">
          <button
            type="button"
            onClick={onCopyAToB}
            className="morse-dark-btn px-2 py-1 text-[10px] morse-silkscreen rounded-[2px] flex items-center justify-center gap-1"
          >
            <Copy className="w-3 h-3" /> COPY A → B
          </button>
          <button
            type="button"
            onClick={onCopyBToA}
            className="morse-dark-btn px-2 py-1 text-[10px] morse-silkscreen rounded-[2px] flex items-center justify-center gap-1"
          >
            <Copy className="w-3 h-3" /> COPY B → A
          </button>
          <button
            type="button"
            onClick={onSwapAB}
            className="morse-dark-btn px-2 py-1 text-[10px] morse-silkscreen rounded-[2px] flex items-center justify-center gap-1"
          >
            <ArrowLeftRight className="w-3 h-3" /> SWAP A/B
          </button>
          <button
            type="button"
            onClick={onClearBank}
            className="morse-dark-btn px-2 py-1 text-[10px] morse-silkscreen text-[#F2A096] rounded-[2px] flex items-center justify-center gap-1"
          >
            <Trash2 className="w-3 h-3" /> CLEAR {editingBank}
          </button>
        </div>
      </div>

      {/* Column 2: Euclidean Bjorklund Generator */}
      <div className="bg-[#1C1E1D] border border-[#323431] rounded-[2px] p-3 flex flex-col gap-2.5">
        <div className="flex items-center justify-between">
          <span className="morse-silkscreen text-[11px] text-[#FFB45C]">
            EUCLIDEAN GENERATOR (BJORKLUND)
          </span>
          <span className="font-mono-num text-[10px] text-[#A6A79F]">
            E({clampedPulses}, {eucSteps})
          </span>
        </div>

        <div className="grid grid-cols-3 gap-2 text-[10px]">
          <label className="flex flex-col gap-1">
            <span className="morse-silkscreen text-[#A6A79F]">STEPS ({eucSteps})</span>
            <input
              type="range"
              min={1}
              max={MAX_STEPS}
              value={eucSteps}
              onChange={(e) => setEucSteps(Number(e.target.value))}
              className="accent-[#F27332]"
            />
          </label>
          <label className="flex flex-col gap-1">
            <span className="morse-silkscreen text-[#A6A79F]">PULSES ({clampedPulses})</span>
            <input
              type="range"
              min={0}
              max={eucSteps}
              value={clampedPulses}
              onChange={(e) => setEucPulses(Number(e.target.value))}
              className="accent-[#F27332]"
            />
          </label>
          <label className="flex flex-col gap-1">
            <span className="morse-silkscreen text-[#A6A79F]">ROTATE ({eucRotation})</span>
            <input
              type="range"
              min={0}
              max={Math.max(0, eucSteps - 1)}
              value={Math.min(eucRotation, Math.max(0, eucSteps - 1))}
              onChange={(e) => setEucRotation(Number(e.target.value))}
              className="accent-[#F27332]"
            />
          </label>
        </div>

        {/* Live Euclidean Preview Bar */}
        <div className="flex items-center gap-[2px] h-7 bg-[#141615] border border-[#2C2E2B] rounded-[2px] p-1">
          {euclideanPreview.map((on, idx) => (
            <div
              key={idx}
              className={`flex-1 h-full rounded-[1px] ${
                on ? 'bg-[#F27332]' : 'bg-[#2A2C2A]'
              }`}
              title={`Step ${idx + 1}: ${on ? 'Pulse' : 'Rest'}`}
            />
          ))}
        </div>

        <button
          type="button"
          onClick={() => onApplyEuclidean(eucSteps, clampedPulses, eucRotation)}
          className="mt-auto px-3 py-1.5 bg-[#F27332] hover:bg-[#FF914D] text-[#171918] text-[10px] morse-silkscreen rounded-[2px] flex items-center justify-center gap-1.5"
        >
          <Sparkles className="w-3.5 h-3.5" /> APPLY TO BANK {editingBank}
        </button>
      </div>

      {/* Column 3: Musical Randomizer */}
      <div className="bg-[#1C1E1D] border border-[#323431] rounded-[2px] p-3 flex flex-col gap-2">
        <div className="flex items-center justify-between">
          <span className="morse-silkscreen text-[11px] text-[#FFB45C]">
            MUSICAL RANDOMIZER
          </span>
          <input
            type="text"
            value={seedText}
            onChange={(e) => setSeedText(e.target.value.replace(/[^0-9]/g, ''))}
            placeholder="Seed (auto)"
            className="w-24 bg-[#141615] border border-[#343633] rounded-[2px] px-1.5 py-0.5 text-[10px] font-mono-num text-[#E9E7DF] outline-none"
          />
        </div>

        <div className="grid grid-cols-2 gap-x-3 gap-y-1.5 text-[10px]">
          <label className="flex flex-col gap-0.5">
            <span className="morse-silkscreen text-[#A6A79F]">
              DENSITY {Math.round(density * 100)}%
            </span>
            <input
              type="range"
              min={10}
              max={100}
              value={Math.round(density * 100)}
              onChange={(e) => setDensity(Number(e.target.value) / 100)}
              className="accent-[#F27332]"
            />
          </label>

          <label className="flex flex-col gap-0.5">
            <span className="morse-silkscreen text-[#A6A79F]">
              TIE PROB {Math.round(tieProb * 100)}%
            </span>
            <input
              type="range"
              min={0}
              max={90}
              value={Math.round(tieProb * 100)}
              onChange={(e) => setTieProb(Number(e.target.value) / 100)}
              className="accent-[#F27332]"
            />
          </label>

          <label className="flex flex-col gap-0.5">
            <span className="morse-silkscreen text-[#A6A79F]">
              ACCENTS {Math.round(accentVar * 100)}%
            </span>
            <input
              type="range"
              min={0}
              max={100}
              value={Math.round(accentVar * 100)}
              onChange={(e) => setAccentVar(Number(e.target.value) / 100)}
              className="accent-[#F27332]"
            />
          </label>

          <label className="flex flex-col gap-0.5">
            <span className="morse-silkscreen text-[#A6A79F]">
              RATCHET {Math.round(ratchetProb * 100)}%
            </span>
            <input
              type="range"
              min={0}
              max={60}
              value={Math.round(ratchetProb * 100)}
              onChange={(e) => setRatchetProb(Number(e.target.value) / 100)}
              className="accent-[#F27332]"
            />
          </label>
        </div>

        <div className="flex flex-wrap gap-2 text-[10px] text-[#C8C7BF]">
          <label className="flex items-center gap-1 cursor-pointer">
            <input
              type="checkbox"
              checked={preserveFirst}
              onChange={(e) => setPreserveFirst(e.target.checked)}
              className="accent-[#F27332]"
            />
            Keep Step 1
          </label>
          <label className="flex items-center gap-1 cursor-pointer">
            <input
              type="checkbox"
              checked={preserveDownbeats}
              onChange={(e) => setPreserveDownbeats(e.target.checked)}
              className="accent-[#F27332]"
            />
            Keep 1/5/9/13
          </label>
          <label className="flex items-center gap-1 cursor-pointer">
            <input
              type="checkbox"
              checked={preserveLevels}
              onChange={(e) => setPreserveLevels(e.target.checked)}
              className="accent-[#F27332]"
            />
            Keep Levels
          </label>
        </div>

        <button
          type="button"
          onClick={() =>
            onApplyRandomize({
              density,
              tieProbability: tieProb,
              accentVariation: accentVar,
              ratchetProbability: ratchetProb,
              preserveFirstStep: preserveFirst,
              preserveDownbeats,
              preserveLevels,
              seed: seedText.length > 0 ? Number(seedText) : undefined,
            })
          }
          className="mt-auto px-3 py-1.5 bg-[#F27332] hover:bg-[#FF914D] text-[#171918] text-[10px] morse-silkscreen rounded-[2px] flex items-center justify-center gap-1.5"
        >
          <Dices className="w-3.5 h-3.5" /> GENERATE RANDOM PATTERN
        </button>
      </div>
    </div>
  );
};
