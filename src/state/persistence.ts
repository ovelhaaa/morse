import { DspParameters, PatternBankId } from '../dsp/DspTypes';
import {
  DEFAULT_INITIAL_PRESET_INDEX,
  FACTORY_PRESETS,
  MorsePreset,
  PRESET_FORMAT_VERSION,
} from '../presets/factoryPresets';
import { DEFAULT_DSP_PARAMETERS, sanitizeDspParameters } from './parameters';
import { DualPatternState, cloneDualPatterns, sanitizeStepsArray } from './pattern';

const USER_PRESETS_KEY = 'morse_user_presets_v1';
const SESSION_STATE_KEY = 'morse_last_session_v1';

export interface PersistedSessionState {
  version: number;
  activePresetId: string;
  bpmLock: boolean;
  editingBank: PatternBankId;
  params: DspParameters;
  patterns: DualPatternState;
}

export interface PresetExportEnvelope {
  format: 'morse-preset';
  version: number;
  exportedAt: string;
  preset: MorsePreset;
}

export interface PresetBankExportEnvelope {
  format: 'morse-preset-bank';
  version: number;
  exportedAt: string;
  presets: MorsePreset[];
}

/**
 * Strictly validates and clamps an untrusted preset object, discarding any non-musical
 * fields (such as microphone permissions, audio files, or monitoring flags).
 */
export function validateAndSanitizePreset(
  raw: unknown,
  forceUser = true
): MorsePreset | null {
  if (!raw || typeof raw !== 'object') return null;
  const obj = raw as Record<string, unknown>;

  const name =
    typeof obj.name === 'string' && obj.name.trim().length > 0
      ? obj.name.trim().slice(0, 48)
      : 'Untitled Preset';

  const id =
    typeof obj.id === 'string' && obj.id.trim().length > 0
      ? obj.id.trim().slice(0, 64)
      : `user-${Date.now()}-${Math.random().toString(36).slice(2, 7)}`;

  const category =
    typeof obj.category === 'string' && obj.category.trim().length > 0
      ? obj.category.trim().slice(0, 24)
      : 'User';

  const description =
    typeof obj.description === 'string'
      ? obj.description.trim().slice(0, 140)
      : '';

  const rawParams =
    obj.params && typeof obj.params === 'object'
      ? (obj.params as Partial<Record<keyof DspParameters, unknown>>)
      : {};
  const sanitizedFull = sanitizeDspParameters(rawParams, DEFAULT_DSP_PARAMETERS);
  const { bypass: _bypass, ...params } = sanitizedFull;

  const rawPatterns =
    obj.patterns && typeof obj.patterns === 'object'
      ? (obj.patterns as Record<string, unknown>)
      : {};

  const parseBank = (bankRaw: unknown, fallback?: { L: unknown; R: unknown }) => {
    const b =
      bankRaw && typeof bankRaw === 'object'
        ? (bankRaw as Record<string, unknown>)
        : {};
    const L = sanitizeStepsArray(b.L ?? fallback?.L, params.length);
    const R = sanitizeStepsArray(b.R ?? b.L ?? fallback?.R, params.length);
    return { L, R };
  };

  const bankA = parseBank(rawPatterns.A);
  const bankB = parseBank(rawPatterns.B, bankA);

  return {
    id,
    name,
    category,
    description,
    isFactory: forceUser ? false : Boolean(obj.isFactory),
    version: PRESET_FORMAT_VERSION,
    params,
    patterns: {
      A: bankA,
      B: bankB,
    },
  };
}

export function serializePresetToJson(preset: MorsePreset): string {
  const envelope: PresetExportEnvelope = {
    format: 'morse-preset',
    version: PRESET_FORMAT_VERSION,
    exportedAt: new Date().toISOString(),
    preset: {
      ...preset,
      isFactory: false,
      version: PRESET_FORMAT_VERSION,
    },
  };
  return JSON.stringify(envelope, null, 2);
}

export function serializePresetBankToJson(presets: readonly MorsePreset[]): string {
  const envelope: PresetBankExportEnvelope = {
    format: 'morse-preset-bank',
    version: PRESET_FORMAT_VERSION,
    exportedAt: new Date().toISOString(),
    presets: presets.map((p) => ({
      ...p,
      version: PRESET_FORMAT_VERSION,
    })),
  };
  return JSON.stringify(envelope, null, 2);
}

/**
 * Parses either a single MORSE preset JSON or a MORSE preset bank JSON.
 * Returns an array of strictly validated presets, or throws a clear error message.
 */
export function parseImportedPresetsJson(jsonText: string): MorsePreset[] {
  let parsed: unknown;
  try {
    parsed = JSON.parse(jsonText);
  } catch {
    throw new Error('Invalid JSON file. Could not parse preset data.');
  }

  if (!parsed || typeof parsed !== 'object') {
    throw new Error('JSON root must be an object.');
  }

  const obj = parsed as Record<string, unknown>;

  if (obj.format === 'morse-preset-bank' && Array.isArray(obj.presets)) {
    const valid = obj.presets
      .map((item) => validateAndSanitizePreset(item, true))
      .filter((p): p is MorsePreset => p !== null);
    if (valid.length === 0) {
      throw new Error('No valid MORSE presets found inside preset bank.');
    }
    return valid;
  }

  if (obj.format === 'morse-preset' && obj.preset) {
    const single = validateAndSanitizePreset(obj.preset, true);
    if (!single) {
      throw new Error('Preset payload failed schema validation.');
    }
    return [single];
  }

  // Fallback: direct preset object
  const direct = validateAndSanitizePreset(obj, true);
  if (direct) {
    return [direct];
  }

  throw new Error('Unrecognized MORSE preset format.');
}

export function loadUserPresets(): MorsePreset[] {
  try {
    const raw = localStorage.getItem(USER_PRESETS_KEY);
    if (!raw) return [];
    const parsed = JSON.parse(raw);
    if (!Array.isArray(parsed)) return [];
    return parsed
      .map((item) => validateAndSanitizePreset(item, true))
      .filter((p): p is MorsePreset => p !== null);
  } catch {
    return [];
  }
}

export function saveUserPresets(presets: readonly MorsePreset[]): void {
  try {
    const userOnly = presets.filter((p) => !p.isFactory);
    localStorage.setItem(USER_PRESETS_KEY, JSON.stringify(userOnly));
  } catch {
    // Ignore storage quota issues cleanly
  }
}

export function saveSessionState(state: PersistedSessionState): void {
  try {
    localStorage.setItem(SESSION_STATE_KEY, JSON.stringify(state));
  } catch {
    // Ignore storage quota issues cleanly
  }
}

export function loadSessionState(): PersistedSessionState | null {
  try {
    const raw = localStorage.getItem(SESSION_STATE_KEY);
    if (!raw) return null;
    const parsed = JSON.parse(raw) as Record<string, unknown>;
    if (!parsed || typeof parsed !== 'object') return null;

    const params = sanitizeDspParameters(
      (parsed.params as Partial<Record<keyof DspParameters, unknown>>) ?? {},
      DEFAULT_DSP_PARAMETERS
    );

    const rawPatterns = (parsed.patterns as Record<string, unknown>) ?? {};
    const bankAObj = (rawPatterns.A as Record<string, unknown>) ?? {};
    const bankBObj = (rawPatterns.B as Record<string, unknown>) ?? bankAObj;

    const patterns: DualPatternState = {
      A: {
        L: sanitizeStepsArray(bankAObj.L, params.length),
        R: sanitizeStepsArray(bankAObj.R ?? bankAObj.L, params.length),
      },
      B: {
        L: sanitizeStepsArray(bankBObj.L, params.length),
        R: sanitizeStepsArray(bankBObj.R ?? bankBObj.L, params.length),
      },
    };

    return {
      version: PRESET_FORMAT_VERSION,
      activePresetId:
        typeof parsed.activePresetId === 'string'
          ? parsed.activePresetId
          : FACTORY_PRESETS[DEFAULT_INITIAL_PRESET_INDEX].id,
      bpmLock: Boolean(parsed.bpmLock),
      editingBank: parsed.editingBank === 'B' ? 'B' : 'A',
      params,
      patterns,
    };
  } catch {
    return null;
  }
}

export function clearSessionState(): void {
  try {
    localStorage.removeItem(SESSION_STATE_KEY);
  } catch {
    // Ignore
  }
}

export function createInitialSessionState(): PersistedSessionState {
  const initialPreset = FACTORY_PRESETS[DEFAULT_INITIAL_PRESET_INDEX];
  return {
    version: PRESET_FORMAT_VERSION,
    activePresetId: initialPreset.id,
    bpmLock: false,
    editingBank: 'A',
    params: { ...initialPreset.params, bypass: false },
    patterns: cloneDualPatterns(initialPreset.patterns),
  };
}
