import React from 'react';

export interface TieConnectorProps {
  stepIndex: number;
  tied: boolean;
  canTie: boolean;
  isWrap?: boolean;
  heightPct?: number;
  onToggle: (stepIndex: number) => void;
}

/**
 * Dedicated clickable continuity bridge between adjacent steps (and loop wrap boundary).
 * When tied, visually fuses adjacent orange step blocks into a single continuous phrase bar.
 */
export const TieConnector: React.FC<TieConnectorProps> = ({
  stepIndex,
  tied,
  canTie,
  isWrap = false,
  heightPct = 80,
  onToggle,
}) => {
  const title = !canTie
    ? 'Tie unavailable: both adjacent steps must be active (ratchet resets to x1 when tied)'
    : isWrap
      ? tied
        ? 'Loop wrap tie active (last step → step 1) — click to unlink'
        : 'Click to tie last step continuously into step 1'
      : tied
        ? `Tied step ${stepIndex + 1} → ${stepIndex + 2} — click to separate`
        : `Click to tie step ${stepIndex + 1} → ${stepIndex + 2}`;

  return (
    <button
      type="button"
      onClick={(e) => {
        e.stopPropagation();
        if (canTie) onToggle(stepIndex);
      }}
      disabled={!canTie && !tied}
      title={title}
      aria-label={title}
      aria-pressed={tied}
      className={`relative flex flex-col items-center justify-center shrink-0 h-[92px] sm:h-[104px] transition-colors focus-visible:outline-none focus-visible:ring-1 focus-visible:ring-[#FF914D] ${
        isWrap ? 'w-5 ml-0.5' : 'w-2.5 sm:w-3 -mx-[1px] z-10'
      } ${canTie ? 'cursor-pointer group' : 'cursor-not-allowed opacity-35'}`}
    >
      {/* Continuous orange bridge aligned with the active bar height when tied */}
      {tied ? (
        <div className="absolute inset-x-0 bottom-[22px] top-[24px] flex items-end pointer-events-none">
          <div
            style={{ height: `${Math.max(18, heightPct)}%` }}
            className={`w-full bg-[#F27332] border-y border-[#FF914D]/60 ${
              isWrap ? 'rounded-r-[2px]' : ''
            }`}
          />
        </div>
      ) : null}

      {/* Tactile link indicator pill/node in center */}
      <span
        className={`relative z-20 flex items-center justify-center rounded-[1px] transition-all ${
          isWrap
            ? 'w-4 h-4 text-[9px] font-mono-num border'
            : 'w-2.5 h-3.5 border'
        } ${
          tied
            ? 'bg-[#FF914D] border-[#171918] text-[#171918] shadow-[0_0_6px_rgba(242,115,50,0.55)]'
            : canTie
              ? 'bg-[#2A2C2A] border-[#454743] text-[#A6A79F] group-hover:bg-[#3D3F3C] group-hover:border-[#F27332]'
              : 'bg-[#1C1D1C] border-[#2B2D2B] text-[#555752]'
        }`}
      >
        {isWrap ? '↩' : tied ? '═' : '·'}
      </span>
    </button>
  );
};
