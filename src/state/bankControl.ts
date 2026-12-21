import { ChainMode, PatternBankId } from '../dsp/DspTypes';

/**
 * Pure controller helpers separating UI bank editing (`editingBank`) from
 * DSP playback state (`playingBank`, `pendingBank`, `chainPosition`).
 *
 * In single-bank modes (`A` or `B`), clicking a bank tab updates both the
 * edited bank and the playback bank.
 * In active chain modes (`AB`, `AABB`, `AAAB`, `ABBA`), clicking a bank tab
 * switches ONLY `editingBank` so the user can inspect and edit the inactive
 * bank without interrupting the running chain. Playback overrides require an
 * explicit playback switch request (`resolveExplicitPlaybackBankAction`).
 */

export interface BankClickResolution {
  editingBank: PatternBankId;
  nextChainMode: ChainMode | null;
  playbackSwitchTarget: PatternBankId | null;
  forceImmediate: boolean;
}

export interface PresetBankResolution {
  editingBank: PatternBankId;
  playbackSwitchTarget: PatternBankId | null;
  forceImmediate: boolean;
}

export function isActiveChainMode(mode: ChainMode): boolean {
  return mode !== 'A' && mode !== 'B';
}

export function getChainSequence(mode: ChainMode): readonly PatternBankId[] {
  switch (mode) {
    case 'A':
      return ['A'];
    case 'B':
      return ['B'];
    case 'AB':
      return ['A', 'B'];
    case 'AABB':
      return ['A', 'A', 'B', 'B'];
    case 'AAAB':
      return ['A', 'A', 'A', 'B'];
    case 'ABBA':
      return ['A', 'B', 'B', 'A'];
  }
}

export function resolveBankButtonClick(
  chainMode: ChainMode,
  clickedBank: PatternBankId,
  editOnly = false
): BankClickResolution {
  if (editOnly || isActiveChainMode(chainMode)) {
    return {
      editingBank: clickedBank,
      nextChainMode: null,
      playbackSwitchTarget: null,
      forceImmediate: false,
    };
  }

  return {
    editingBank: clickedBank,
    nextChainMode: clickedBank,
    playbackSwitchTarget: clickedBank,
    forceImmediate: false,
  };
}

export function resolveExplicitPlaybackBankAction(
  targetBank: PatternBankId,
  quantizeBankSwitch: boolean,
  forceImmediate = false
): {
  playbackSwitchTarget: PatternBankId;
  forceImmediate: boolean;
} {
  return {
    playbackSwitchTarget: targetBank,
    forceImmediate: forceImmediate || !quantizeBankSwitch,
  };
}

export function resolvePresetLoadBankState(
  presetChainMode: ChainMode,
  isPlaying: boolean
): PresetBankResolution {
  const initialBank: PatternBankId = presetChainMode === 'B' ? 'B' : 'A';
  // Active chain modes initialize their own sequence starting at chainPosition 0
  // when chainMode is applied, or follow explicit reset when stopped.
  if (isActiveChainMode(presetChainMode)) {
    return {
      editingBank: initialBank,
      playbackSwitchTarget: isPlaying ? null : initialBank,
      forceImmediate: !isPlaying,
    };
  }

  return {
    editingBank: initialBank,
    playbackSwitchTarget: initialBank,
    forceImmediate: !isPlaying,
  };
}
