import React from 'react';

/**
 * MORSE geometric wordmark paired with authentic Morse code silkscreen glyph:
 *   M = --   O = ---   R = .-.   S = ...   E = .
 */
export const MorseLogo: React.FC = () => {
  return (
    <div className="flex items-center gap-3.5 select-none shrink-0">
      <div className="flex flex-col">
        <div className="flex items-baseline gap-2.5">
          <h1 className="font-brand text-[26px] leading-none tracking-[0.14em] text-[#272825]">
            MORSE
          </h1>
          {/* Authentic Morse code silkscreen: -- / --- / .-. / ... / . */}
          <svg
            width="108"
            height="10"
            viewBox="0 0 108 10"
            className="shrink-0 opacity-90"
            aria-label="MORSE in Morse code"
            role="img"
          >
            {/* M: -- */}
            <rect x="0" y="3.5" width="7" height="3" rx="0.6" fill="#F27332" />
            <rect x="9" y="3.5" width="7" height="3" rx="0.6" fill="#F27332" />
            {/* O: --- */}
            <rect x="22" y="3.5" width="7" height="3" rx="0.6" fill="#272825" />
            <rect x="31" y="3.5" width="7" height="3" rx="0.6" fill="#272825" />
            <rect x="40" y="3.5" width="7" height="3" rx="0.6" fill="#272825" />
            {/* R: .-. */}
            <circle cx="54.5" cy="5" r="1.6" fill="#272825" />
            <rect x="58" y="3.5" width="7" height="3" rx="0.6" fill="#272825" />
            <circle cx="68.5" cy="5" r="1.6" fill="#272825" />
            {/* S: ... */}
            <circle cx="76.5" cy="5" r="1.6" fill="#272825" />
            <circle cx="81.5" cy="5" r="1.6" fill="#272825" />
            <circle cx="86.5" cy="5" r="1.6" fill="#272825" />
            {/* E: . */}
            <circle cx="94.5" cy="5" r="1.7" fill="#F27332" />
          </svg>
        </div>
        <span className="morse-silkscreen text-[10px] tracking-[0.26em] text-[#575852] mt-1">
          RHYTHMIC TREMOLO
        </span>
      </div>
    </div>
  );
};

export const ChassisScrew: React.FC<{ className?: string }> = ({ className = '' }) => (
  <svg
    width="12"
    height="12"
    viewBox="0 0 12 12"
    className={`pointer-events-none select-none opacity-75 ${className}`}
    aria-hidden="true"
  >
    <circle cx="6" cy="6" r="5.2" fill="#D5D1C6" stroke="#9B978B" strokeWidth="0.9" />
    <circle cx="6" cy="6" r="3.8" fill="#E3DFD4" />
    <line x1="3.1" y1="4.4" x2="8.9" y2="7.6" stroke="#858177" strokeWidth="1.2" strokeLinecap="round" />
  </svg>
);
