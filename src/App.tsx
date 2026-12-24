import React, { useCallback, useEffect, useMemo, useRef, useState } from 'react';
import { ChevronDown, ChevronUp, Power, Settings, ShieldAlert } from 'lucide-react';
import { AudioEngine, EngineStatusInfo } from './audio/AudioEngine';
import { AudioFileMetadata } from './audio/AudioFilePlayer';
import { AudioInputDevice, LiveChannelMode } from './audio/AudioInput';
import { AudioSourceType } from './audio/AudioRouting';
import { SynthChord, SynthTimbre } from './audio/DemoSynth';
import { AudioSourcePanel } from './components/AudioSourcePanel';
import { DisplayViewMode, EnvelopeDisplay } from './components/EnvelopeDisplay';
import { LevelMeter } from './components/LevelMeter';
import { MainSequencer } from './components/MainSequencer';
import { ChassisScrew, MorseLogo } from './components/MorseLogo';
import { PatternPanel } from './components/PatternPanel';
import { PresetBrowser } from './components/PresetBrowser';
import { RotaryKnob } from './components/RotaryKnob';
import { SettingsPanel } from './components/SettingsPanel';
import { StereoPanel } from './components/StereoPanel';
import { Transport } from './components/Transport';
import {
  ChainMode,
  DivisionId,
  DspParameters,
  EnvelopeShape,
  MAX_STEPS,
  PatternBankId,
  Step,
  StereoMode,
  TelemetrySnapshot,
  TransportState,
  clamp,
} from './dsp/DspTypes';
import { SCOPE_SIZE } from './dsp/MorseProcessor';
import {
  RandomizeOptions,
  generateEuclideanRhythm,
  normalizeSteps,
  randomizePatternSteps,
  reversePatternSteps,
  setStepEnabled,
  setStepGateOverride,
  setStepRatchet,
  setStepTie,
  shiftPatternSteps,
} from './dsp/PatternEngine';
import {
  FACTORY_PRESETS,
  MorsePreset,
  PRESET_FORMAT_VERSION,
} from './presets/factoryPresets';
import { DEFAULT_DSP_PARAMETERS, VALID_SHAPES } from './state/parameters';
import {
  resolveBankButtonClick,
  resolveExplicitPlaybackBankAction,
  resolvePresetLoadBankState,
} from './state/bankControl';
import {
  DualPatternState,
  SequencerEditMode,
  StereoEditChannel,
  cloneDualPatterns,
  cloneSteps,
  createEmptySteps,
} from './state/pattern';
import {
  clearSessionState,
  createInitialSessionState,
  loadSessionState,
  loadUserPresets,
  parseImportedPresetsJson,
  saveSessionState,
  saveUserPresets,
  serializePresetBankToJson,
  serializePresetToJson,
} from './state/persistence';
import { TapTempoCalculator } from './utils/tapTempo';

interface HistoryEntry {
  patterns: DualPatternState;
  length: number;
}

const MAX_UNDO_LEVELS = 64;

function triggerJsonDownload(filename: string, content: string): void {
  const blob = new Blob([content], { type: 'application/json' });
  const url = URL.createObjectURL(blob);
  const a = document.createElement('a');
  a.href = url;
  a.download = filename;
  document.body.appendChild(a);
  a.click();
  document.body.removeChild(a);
  URL.revokeObjectURL(url);
}

export default function App() {
  const engine = useMemo(() => AudioEngine.getInstance(), []);
  const tapTempoRef = useRef(new TapTempoCalculator());

  // Initialize from saved localStorage session or default showcase preset (03. MORSE CODE)
  const initialSession = useMemo(
    () => loadSessionState() ?? createInitialSessionState(),
    []
  );

  const [params, setParams] = useState<DspParameters>(initialSession.params);
  const [patterns, setPatterns] = useState<DualPatternState>(initialSession.patterns);
  const [editingBank, setEditingBank] = useState<PatternBankId>(initialSession.editingBank);
  const [activePresetId, setActivePresetId] = useState<string>(initialSession.activePresetId);
  const [bpmLock, setBpmLock] = useState<boolean>(initialSession.bpmLock);
  const [userPresets, setUserPresets] = useState<MorsePreset[]>(() => loadUserPresets());
  const [isDirty, setIsDirty] = useState<boolean>(false);
  const [importError, setImportError] = useState<string | null>(null);

  // Sequencer UI state
  const [editMode, setEditMode] = useState<SequencerEditMode>('gate');
  const [selectedStep, setSelectedStep] = useState<number>(0);
  const [stereoEditChannel, setStereoEditChannel] = useState<StereoEditChannel>('L');
  const [displayViewMode, setDisplayViewMode] = useState<DisplayViewMode>('envelope');
  const [showPatternTools, setShowPatternTools] = useState<boolean>(false);
  const [showSettings, setShowSettings] = useState<boolean>(false);

  // Undo / Redo stacks (64 levels)
  const [undoStack, setUndoStack] = useState<HistoryEntry[]>([]);
  const [redoStack, setRedoStack] = useState<HistoryEntry[]>([]);

  // Audio source states (intentionally excluded from presets)
  const [source, setSource] = useState<AudioSourceType>('synth');
  const [inputGainDb, setInputGainDb] = useState<number>(0);
  const [transportState, setTransportState] = useState<TransportState>('stopped');

  // Demo Synth state
  const [synthTimbre, setSynthTimbre] = useState<SynthTimbre>('warm-pad');
  const [synthChord, setSynthChord] = useState<SynthChord>('Am7');
  const [synthHold, setSynthHold] = useState<boolean>(false);
  const [synthAutoProgression, setSynthAutoProgression] = useState<boolean>(false);

  // Audio File Player state
  const [fileMetadata, setFileMetadata] = useState<AudioFileMetadata | null>(null);
  const [filePlaying, setFilePlaying] = useState<boolean>(false);
  const [fileLoop, setFileLoop] = useState<boolean>(true);
  const [fileGain, setFileGain] = useState<number>(1.0);
  const [fileError, setFileError] = useState<string | null>(null);
  const [restartPatternOnFilePlay, setRestartPatternOnFilePlay] = useState<boolean>(true);

  // Live Input state
  const [liveActive, setLiveActive] = useState<boolean>(false);
  const [liveMonitoring, setLiveMonitoring] = useState<boolean>(false);
  const [liveChannelMode, setLiveChannelMode] = useState<LiveChannelMode>('mono-left');
  const [liveDevices, setLiveDevices] = useState<AudioInputDevice[]>([]);
  const [liveSelectedDeviceId, setLiveSelectedDeviceId] = useState<string>('');
  const [liveGain, setLiveGain] = useState<number>(1.0);
  const [liveError, setLiveError] = useState<string | null>(null);

  // Real-time worklet telemetry (ref for 60fps canvas + light React state for step LED & bank)
  const telemetryRef = useRef<TelemetrySnapshot>({
    stepIndex: 0,
    stepPhase: 0,
    cycleProgress: 0,
    playingBank: 'A',
    pendingBank: null,
    chainPosition: 0,
    cycleCount: 0,
    transportState: 'stopped',
    inPeakL: 0,
    inPeakR: 0,
    inRmsL: 0,
    inRmsR: 0,
    outPeakL: 0,
    outPeakR: 0,
    outRmsL: 0,
    outRmsR: 0,
    envL: 0,
    envR: 0,
    scopeL: new Float32Array(SCOPE_SIZE),
    scopeR: new Float32Array(SCOPE_SIZE),
  });

  const [playheadStep, setPlayheadStep] = useState<number>(0);
  const [playingBank, setPlayingBank] = useState<PatternBankId>(initialSession.editingBank);
  const [pendingBank, setPendingBank] = useState<PatternBankId | null>(null);
  const [chainPosition, setChainPosition] = useState<number>(0);
  const [audioSignalActive, setAudioSignalActive] = useState<boolean>(false);
  const [engineStatus, setEngineStatus] = useState<EngineStatusInfo>(() =>
    engine.getStatusInfo()
  );

  const allPresets = useMemo(
    () => [...FACTORY_PRESETS, ...userPresets],
    [userPresets]
  );

  // Subscribe to AudioEngine telemetry, status, and clock-synced synth chord progression
  useEffect(() => {
    const unsubTelemetry = engine.subscribeTelemetry((snap) => {
      telemetryRef.current = snap;
      setPlayheadStep((prev) => (prev === snap.stepIndex ? prev : snap.stepIndex));
      setPlayingBank((prev) => (prev === snap.playingBank ? prev : snap.playingBank));
      setPendingBank((prev) => (prev === snap.pendingBank ? prev : snap.pendingBank));
      setChainPosition((prev) => (prev === snap.chainPosition ? prev : snap.chainPosition));
      const hasSig = snap.outPeakL > 0.002 || snap.outPeakR > 0.002;
      setAudioSignalActive((prev) => (prev === hasSig ? prev : hasSig));
    });

    const unsubStatus = engine.subscribeStatus((info) => {
      setEngineStatus(info);
    });

    const unsubChord = engine.subscribeSynthChord((nextChord) => {
      setSynthChord(nextChord);
    });

    engine.setAudioFileOnEnded(() => {
      setFilePlaying(false);
    });

    return () => {
      unsubTelemetry();
      unsubStatus();
      unsubChord();
    };
  }, [engine]);

  // Sync parameters and patterns to the AudioWorklet whenever they change
  useEffect(() => {
    engine.updateParameters(params);
  }, [engine, params]);

  useEffect(() => {
    engine.updatePattern('A', 'L', patterns.A.L);
    engine.updatePattern('A', 'R', patterns.A.R);
    engine.updatePattern('B', 'L', patterns.B.L);
    engine.updatePattern('B', 'R', patterns.B.R);
  }, [engine, patterns]);

  useEffect(() => {
    engine.setInputGainDb(inputGainDb);
  }, [engine, inputGainDb]);

  // Auto-save valid session state to localStorage (debounced)
  useEffect(() => {
    const id = window.setTimeout(() => {
      saveSessionState({
        version: PRESET_FORMAT_VERSION,
        activePresetId,
        bpmLock,
        editingBank,
        params,
        patterns,
      });
    }, 250);
    return () => window.clearTimeout(id);
  }, [activePresetId, bpmLock, editingBank, params, patterns]);

  // Push snapshot onto Undo stack before pattern mutations
  const pushUndoSnapshot = useCallback(() => {
    setUndoStack((prev) => {
      const next = [
        ...prev,
        { patterns: cloneDualPatterns(patterns), length: params.length },
      ];
      return next.length > MAX_UNDO_LEVELS ? next.slice(next.length - MAX_UNDO_LEVELS) : next;
    });
    setRedoStack([]);
  }, [patterns, params.length]);

  const handleUndo = useCallback(() => {
    setUndoStack((prev) => {
      if (prev.length === 0) return prev;
      const last = prev[prev.length - 1];
      setRedoStack((r) => [
        ...r,
        { patterns: cloneDualPatterns(patterns), length: params.length },
      ]);
      setPatterns(cloneDualPatterns(last.patterns));
      setParams((p) => ({ ...p, length: last.length }));
      setIsDirty(true);
      return prev.slice(0, -1);
    });
  }, [patterns, params.length]);

  const handleRedo = useCallback(() => {
    setRedoStack((prev) => {
      if (prev.length === 0) return prev;
      const nextEntry = prev[prev.length - 1];
      setUndoStack((u) => [
        ...u,
        { patterns: cloneDualPatterns(patterns), length: params.length },
      ]);
      setPatterns(cloneDualPatterns(nextEntry.patterns));
      setParams((p) => ({ ...p, length: nextEntry.length }));
      setIsDirty(true);
      return prev.slice(0, -1);
    });
  }, [patterns, params.length]);

  // Parameter patch helper
  const patchParams = useCallback((patch: Partial<DspParameters>) => {
    setParams((prev) => ({ ...prev, ...patch }));
    if (!('bypass' in patch && Object.keys(patch).length === 1)) {
      setIsDirty(true);
    }
  }, []);

  // Active channel(s) affected by sequencer edits
  const activeEditChannel: 'L' | 'R' =
    params.stereoMode === 'independent' && stereoEditChannel === 'R' ? 'R' : 'L';
  const displayedSteps = patterns[editingBank][activeEditChannel];

  const mutateActiveChannels = useCallback(
    (updater: (steps: Step[]) => Step[], recordHistory = true) => {
      if (recordHistory) pushUndoSnapshot();
      setPatterns((prev) => {
        const next = cloneDualPatterns(prev);
        const targetBank = next[editingBank];
        if (params.stereoMode === 'independent') {
          if (stereoEditChannel === 'L' || stereoEditChannel === 'BOTH') {
            targetBank.L = updater(targetBank.L);
          }
          if (stereoEditChannel === 'R' || stereoEditChannel === 'BOTH') {
            targetBank.R = updater(targetBank.R);
          }
        } else {
          targetBank.L = updater(targetBank.L);
        }
        return next;
      });
      setIsDirty(true);
    },
    [editingBank, params.stereoMode, pushUndoSnapshot, stereoEditChannel]
  );

  // Sequencer step handlers
  const handleToggleStepEnabled = useCallback(
    (index: number, enabled: boolean) => {
      mutateActiveChannels((s) => setStepEnabled(s, index, enabled, params.length));
    },
    [mutateActiveChannels, params.length]
  );

  const handleToggleTie = useCallback(
    (index: number) => {
      mutateActiveChannels((s) => {
        const currentlyTied = s[index]?.tieToNext ?? false;
        return setStepTie(s, index, !currentlyTied, params.length);
      });
    },
    [mutateActiveChannels, params.length]
  );

  const handleChangeLevel = useCallback(
    (index: number, level: number) => {
      mutateActiveChannels(
        (s) => {
          const out = cloneSteps(s);
          out[index] = { ...out[index], level: clamp(level, 0.05, 1.0) };
          return out;
        },
        false
      );
    },
    [mutateActiveChannels]
  );

  const handleChangeRatchet = useCallback(
    (index: number, ratchet: number) => {
      mutateActiveChannels((s) => setStepRatchet(s, index, ratchet, params.length));
    },
    [mutateActiveChannels, params.length]
  );

  const handleChangeGateOverride = useCallback(
    (index: number, gate: number | null) => {
      mutateActiveChannels(
        (s) => setStepGateOverride(s, index, gate, params.length),
        false
      );
    },
    [mutateActiveChannels, params.length]
  );

  // Pattern toolbar operations
  const handleClear = useCallback(() => {
    mutateActiveChannels((s) => {
      const out = cloneSteps(s);
      for (let i = 0; i < params.length; i++) {
        out[i] = { ...out[i], enabled: false, tieToNext: false, ratchet: 1 };
      }
      return normalizeSteps(out, params.length);
    });
  }, [mutateActiveChannels, params.length]);

  const handleFill = useCallback(() => {
    mutateActiveChannels((s) => {
      const out = cloneSteps(s);
      for (let i = 0; i < params.length; i++) {
        out[i] = { ...out[i], enabled: true };
      }
      return normalizeSteps(out, params.length);
    });
  }, [mutateActiveChannels, params.length]);

  const handleInvert = useCallback(() => {
    mutateActiveChannels((s) => {
      const out = cloneSteps(s);
      for (let i = 0; i < params.length; i++) {
        out[i] = {
          ...out[i],
          enabled: !out[i].enabled,
          tieToNext: false,
        };
      }
      return normalizeSteps(out, params.length);
    });
  }, [mutateActiveChannels, params.length]);

  const handleShiftLeft = useCallback(() => {
    mutateActiveChannels((s) => shiftPatternSteps(s, -1, params.length));
  }, [mutateActiveChannels, params.length]);

  const handleShiftRight = useCallback(() => {
    mutateActiveChannels((s) => shiftPatternSteps(s, 1, params.length));
  }, [mutateActiveChannels, params.length]);

  const handleReverse = useCallback(() => {
    mutateActiveChannels((s) => reversePatternSteps(s, params.length));
  }, [mutateActiveChannels, params.length]);

  const handleDuplicate = useCallback(() => {
    pushUndoSnapshot();
    const curLen = params.length;
    const nextLen = Math.min(MAX_STEPS, curLen * 2);
    setPatterns((prev) => {
      const next = cloneDualPatterns(prev);
      const dupArr = (src: Step[]) => {
        const out = cloneSteps(src);
        for (let i = 0; i < curLen && curLen + i < MAX_STEPS; i++) {
          out[curLen + i] = { ...src[i] };
        }
        return normalizeSteps(out, nextLen);
      };
      next[editingBank].L = dupArr(next[editingBank].L);
      if (params.stereoMode === 'independent') {
        next[editingBank].R = dupArr(next[editingBank].R);
      }
      return next;
    });
    if (nextLen !== curLen) {
      setParams((p) => ({ ...p, length: nextLen }));
    }
    setIsDirty(true);
  }, [editingBank, params.length, params.stereoMode, pushUndoSnapshot]);

  const handleApplyRandomize = useCallback(
    (options: RandomizeOptions) => {
      mutateActiveChannels((s) => randomizePatternSteps(s, params.length, options));
    },
    [mutateActiveChannels, params.length]
  );

  const handleQuickRandomize = useCallback(() => {
    handleApplyRandomize({
      density: 0.62,
      tieProbability: 0.3,
      accentVariation: 0.45,
      ratchetProbability: 0.12,
      preserveFirstStep: true,
      preserveDownbeats: false,
      preserveLevels: false,
    });
  }, [handleApplyRandomize]);

  const handleApplyEuclidean = useCallback(
    (stepsCount: number, pulses: number, rotation: number) => {
      pushUndoSnapshot();
      const mask = generateEuclideanRhythm(stepsCount, pulses, rotation);
      setParams((p) => ({ ...p, length: stepsCount }));
      setPatterns((prev) => {
        const next = cloneDualPatterns(prev);
        const applyMask = (orig: Step[]) => {
          const out = cloneSteps(orig);
          for (let i = 0; i < stepsCount; i++) {
            out[i] = {
              ...out[i],
              enabled: mask[i],
              tieToNext: false,
              ratchet: 1,
              level: i === 0 ? 1.0 : mask[i] ? 0.85 : out[i].level,
            };
          }
          return normalizeSteps(out, stepsCount);
        };
        if (params.stereoMode === 'independent') {
          if (stereoEditChannel === 'L' || stereoEditChannel === 'BOTH') {
            next[editingBank].L = applyMask(next[editingBank].L);
          }
          if (stereoEditChannel === 'R' || stereoEditChannel === 'BOTH') {
            next[editingBank].R = applyMask(next[editingBank].R);
          }
        } else {
          next[editingBank].L = applyMask(next[editingBank].L);
        }
        return next;
      });
      setIsDirty(true);
    },
    [editingBank, params.stereoMode, pushUndoSnapshot, stereoEditChannel]
  );

  // Stereo L/R copy & swap
  const handleCopyLToR = useCallback(() => {
    pushUndoSnapshot();
    setPatterns((prev) => {
      const next = cloneDualPatterns(prev);
      next[editingBank].R = cloneSteps(next[editingBank].L);
      return next;
    });
    setIsDirty(true);
  }, [editingBank, pushUndoSnapshot]);

  const handleCopyRToL = useCallback(() => {
    pushUndoSnapshot();
    setPatterns((prev) => {
      const next = cloneDualPatterns(prev);
      next[editingBank].L = cloneSteps(next[editingBank].R);
      return next;
    });
    setIsDirty(true);
  }, [editingBank, pushUndoSnapshot]);

  const handleSwapLR = useCallback(() => {
    pushUndoSnapshot();
    setPatterns((prev) => {
      const next = cloneDualPatterns(prev);
      const tmp = next[editingBank].L;
      next[editingBank].L = next[editingBank].R;
      next[editingBank].R = tmp;
      return next;
    });
    setIsDirty(true);
  }, [editingBank, pushUndoSnapshot]);

  // Bank A/B management (editingBank separated from playingBank / pendingBank / chainPosition)
  const handleSelectBank = useCallback(
    (bank: PatternBankId) => {
      const res = resolveBankButtonClick(params.chainMode, bank, false);
      setEditingBank(res.editingBank);
      if (res.nextChainMode !== null) {
        setParams((p) => ({ ...p, chainMode: res.nextChainMode! }));
      }
      if (res.playbackSwitchTarget !== null) {
        engine.selectPlayingBank(res.playbackSwitchTarget, res.forceImmediate);
      }
    },
    [engine, params.chainMode]
  );

  const handleEditBankOnly = useCallback((bank: PatternBankId) => {
    setEditingBank(bank);
  }, []);

  const handleRequestPlaybackBank = useCallback(
    (bank: PatternBankId, forceImmediate = false) => {
      const res = resolveExplicitPlaybackBankAction(
        bank,
        params.quantizeBankSwitch,
        forceImmediate
      );
      engine.selectPlayingBank(res.playbackSwitchTarget, res.forceImmediate);
    },
    [engine, params.quantizeBankSwitch]
  );

  const handleCopyAToB = useCallback(() => {
    pushUndoSnapshot();
    setPatterns((prev) => {
      const next = cloneDualPatterns(prev);
      next.B = { L: cloneSteps(next.A.L), R: cloneSteps(next.A.R) };
      return next;
    });
    setIsDirty(true);
  }, [pushUndoSnapshot]);

  const handleCopyBToA = useCallback(() => {
    pushUndoSnapshot();
    setPatterns((prev) => {
      const next = cloneDualPatterns(prev);
      next.A = { L: cloneSteps(next.B.L), R: cloneSteps(next.B.R) };
      return next;
    });
    setIsDirty(true);
  }, [pushUndoSnapshot]);

  const handleSwapAB = useCallback(() => {
    pushUndoSnapshot();
    setPatterns((prev) => {
      const next = cloneDualPatterns(prev);
      const tmp = next.A;
      next.A = next.B;
      next.B = tmp;
      return next;
    });
    setIsDirty(true);
  }, [pushUndoSnapshot]);

  const handleClearBank = useCallback(() => {
    pushUndoSnapshot();
    setPatterns((prev) => {
      const next = cloneDualPatterns(prev);
      next[editingBank] = { L: createEmptySteps(false), R: createEmptySteps(false) };
      return next;
    });
    setIsDirty(true);
  }, [editingBank, pushUndoSnapshot]);

  // Transport actions
  const handlePlayPause = useCallback(async () => {
    if (transportState === 'playing') {
      engine.pause();
      setTransportState('paused');
    } else {
      try {
        await engine.play();
        setTransportState('playing');
        // Immediate musical feedback: if Demo Synth is selected and not yet holding, engage HOLD automatically
        if (source === 'synth' && !synthHold) {
          engine.setSynthTimbre(synthTimbre);
          engine.setSynthChord(synthChord);
          engine.setSynthAutoProgression(synthAutoProgression);
          await engine.setSynthHold(true);
          setSynthHold(true);
        }
      } catch {
        // Error surfaced in engineStatus
      }
    }
  }, [
    engine,
    source,
    synthAutoProgression,
    synthChord,
    synthHold,
    synthTimbre,
    transportState,
  ]);

  const handleStop = useCallback(() => {
    engine.stop();
    setTransportState('stopped');
    setPlayheadStep(0);
    if (source === 'synth' && synthHold) {
      engine.setSynthHold(false);
      setSynthHold(false);
    }
  }, [engine, source, synthHold]);

  const handleRestart = useCallback(() => {
    engine.restartPattern();
  }, [engine]);

  const handleReset = useCallback(() => {
    engine.resetSequencer();
  }, [engine]);

  const handlePanic = useCallback(() => {
    engine.panic();
    setTransportState('stopped');
    setSynthHold(false);
    setFilePlaying(false);
    setLiveActive(false);
    setLiveMonitoring(false);
  }, [engine]);

  const handleTapTempo = useCallback(() => {
    const estimated = tapTempoRef.current.tap();
    if (estimated !== null) {
      patchParams({ bpm: estimated });
    }
  }, [patchParams]);

  // Source switching
  const handleSelectSource = useCallback(
    async (nextSource: AudioSourceType) => {
      setSource(nextSource);
      await engine.setAudioSource(nextSource);
      if (nextSource !== 'synth') setSynthHold(false);
      if (nextSource !== 'file') setFilePlaying(false);
      if (nextSource !== 'live') {
        setLiveActive(false);
        setLiveMonitoring(false);
      } else {
        const devices = await engine.listInputDevices();
        setLiveDevices(devices);
      }
    },
    [engine]
  );

  // Demo Synth handlers
  const handleToggleSynthHold = useCallback(async () => {
    const next = !synthHold;
    engine.setSynthTimbre(synthTimbre);
    engine.setSynthChord(synthChord);
    engine.setSynthAutoProgression(synthAutoProgression);
    await engine.setSynthHold(next);
    setSynthHold(next);
  }, [engine, synthAutoProgression, synthChord, synthHold, synthTimbre]);

  const handleChangeSynthTimbre = useCallback(
    (t: SynthTimbre) => {
      setSynthTimbre(t);
      engine.setSynthTimbre(t);
    },
    [engine]
  );

  const handleChangeSynthChord = useCallback(
    (c: SynthChord) => {
      setSynthChord(c);
      engine.setSynthChord(c);
    },
    [engine]
  );

  const handleToggleSynthAutoProgression = useCallback(() => {
    const next = !synthAutoProgression;
    setSynthAutoProgression(next);
    engine.setSynthAutoProgression(next);
  }, [engine, synthAutoProgression]);

  // Audio File Player handlers
  const handleLoadAudioFile = useCallback(
    async (file: File) => {
      setFileError(null);
      try {
        const meta = await engine.loadAudioFile(file);
        setFileMetadata(meta);
        setFilePlaying(false);
        engine.setAudioFileLoop(fileLoop);
        engine.setAudioFileGain(fileGain);
      } catch (err) {
        setFileError(err instanceof Error ? err.message : 'Failed to decode audio file.');
      }
    },
    [engine, fileGain, fileLoop]
  );

  const handleFilePlayPause = useCallback(async () => {
    if (!fileMetadata) return;
    if (filePlaying) {
      engine.pauseAudioFile();
      setFilePlaying(false);
    } else {
      await engine.playAudioFile(restartPatternOnFilePlay);
      setFilePlaying(true);
    }
  }, [engine, fileMetadata, filePlaying, restartPatternOnFilePlay]);

  const handleFileStop = useCallback(() => {
    engine.stopAudioFile();
    setFilePlaying(false);
  }, [engine]);

  const handleFileSeek = useCallback(
    (posSec: number) => {
      engine.seekAudioFile(posSec);
    },
    [engine]
  );

  const handleToggleFileLoop = useCallback(() => {
    const next = !fileLoop;
    setFileLoop(next);
    engine.setAudioFileLoop(next);
  }, [engine, fileLoop]);

  const handleChangeFileGain = useCallback(
    (g: number) => {
      setFileGain(g);
      engine.setAudioFileGain(g);
    },
    [engine]
  );

  // Live Input handlers
  const handleToggleLiveInput = useCallback(async () => {
    setLiveError(null);
    if (liveActive) {
      engine.disableLiveInput();
      setLiveActive(false);
      setLiveMonitoring(false);
    } else {
      try {
        const devices = await engine.enableLiveInput(liveSelectedDeviceId || undefined);
        setLiveDevices(devices);
        engine.setLiveChannelMode(liveChannelMode);
        engine.setLiveGain(liveGain);
        engine.setLiveMonitoring(false); // Always start muted for safety
        setLiveMonitoring(false);
        setLiveActive(true);
      } catch (err) {
        setLiveError(err instanceof Error ? err.message : 'Failed to enable live input.');
      }
    }
  }, [engine, liveActive, liveChannelMode, liveGain, liveSelectedDeviceId]);

  const handleSelectLiveDevice = useCallback(
    async (deviceId: string) => {
      setLiveSelectedDeviceId(deviceId);
      if (liveActive) {
        setLiveError(null);
        try {
          const devices = await engine.enableLiveInput(deviceId || undefined);
          setLiveDevices(devices);
          engine.setLiveChannelMode(liveChannelMode);
          engine.setLiveGain(liveGain);
          engine.setLiveMonitoring(liveMonitoring);
        } catch (err) {
          setLiveError(err instanceof Error ? err.message : 'Failed to switch input device.');
        }
      }
    },
    [engine, liveActive, liveChannelMode, liveGain, liveMonitoring]
  );

  const handleToggleLiveMonitoring = useCallback(() => {
    const next = !liveMonitoring;
    setLiveMonitoring(next);
    engine.setLiveMonitoring(next);
  }, [engine, liveMonitoring]);

  const handleChangeLiveChannelMode = useCallback(
    (mode: LiveChannelMode) => {
      setLiveChannelMode(mode);
      engine.setLiveChannelMode(mode);
    },
    [engine]
  );

  const handleChangeLiveGain = useCallback(
    (g: number) => {
      setLiveGain(g);
      engine.setLiveGain(g);
    },
    [engine]
  );

  // Preset handlers
  const loadPreset = useCallback(
    (preset: MorsePreset) => {
      pushUndoSnapshot();
      setActivePresetId(preset.id);
      setParams((prev) => ({
        ...preset.params,
        bpm: bpmLock ? prev.bpm : preset.params.bpm,
        bypass: prev.bypass,
      }));
      setPatterns(cloneDualPatterns(preset.patterns));
      const bankRes = resolvePresetLoadBankState(
        preset.params.chainMode,
        transportState === 'playing'
      );
      setEditingBank(bankRes.editingBank);
      if (bankRes.playbackSwitchTarget !== null) {
        engine.selectPlayingBank(bankRes.playbackSwitchTarget, bankRes.forceImmediate);
      }
      setIsDirty(false);
      setImportError(null);
    },
    [bpmLock, engine, pushUndoSnapshot, transportState]
  );

  const handleSelectPresetById = useCallback(
    (id: string) => {
      const found = allPresets.find((p) => p.id === id);
      if (found) loadPreset(found);
    },
    [allPresets, loadPreset]
  );

  const handlePrevPreset = useCallback(() => {
    const idx = allPresets.findIndex((p) => p.id === activePresetId);
    const nextIdx = idx <= 0 ? allPresets.length - 1 : idx - 1;
    loadPreset(allPresets[nextIdx]);
  }, [activePresetId, allPresets, loadPreset]);

  const handleNextPreset = useCallback(() => {
    const idx = allPresets.findIndex((p) => p.id === activePresetId);
    const nextIdx = idx < 0 || idx >= allPresets.length - 1 ? 0 : idx + 1;
    loadPreset(allPresets[nextIdx]);
  }, [activePresetId, allPresets, loadPreset]);

  const handleSaveUserPreset = useCallback(
    (name: string) => {
      const { bypass: _b, ...cleanParams } = params;
      const newPreset: MorsePreset = {
        id: `user-${Date.now()}`,
        name,
        category: 'User',
        description: 'Saved user rhythmic preset.',
        isFactory: false,
        version: PRESET_FORMAT_VERSION,
        params: cleanParams,
        patterns: cloneDualPatterns(patterns),
      };
      const updated = [...userPresets, newPreset];
      setUserPresets(updated);
      saveUserPresets(updated);
      setActivePresetId(newPreset.id);
      setIsDirty(false);
    },
    [params, patterns, userPresets]
  );

  const handleRenameUserPreset = useCallback(
    (id: string, newName: string) => {
      const updated = userPresets.map((p) =>
        p.id === id ? { ...p, name: newName } : p
      );
      setUserPresets(updated);
      saveUserPresets(updated);
    },
    [userPresets]
  );

  const handleDuplicatePreset = useCallback(() => {
    const cur = allPresets.find((p) => p.id === activePresetId);
    const baseName = cur ? cur.name.replace(/^\d+\.\s*/, '') : 'CUSTOM';
    handleSaveUserPreset(`${baseName} COPY`);
  }, [activePresetId, allPresets, handleSaveUserPreset]);

  const handleDeleteUserPreset = useCallback(
    (id: string) => {
      const updated = userPresets.filter((p) => p.id !== id);
      setUserPresets(updated);
      saveUserPresets(updated);
      if (activePresetId === id) {
        loadPreset(FACTORY_PRESETS[2]);
      }
    },
    [activePresetId, loadPreset, userPresets]
  );

  const handleExportCurrentPreset = useCallback(() => {
    const cur = allPresets.find((p) => p.id === activePresetId);
    const { bypass: _b, ...cleanParams } = params;
    const presetObj: MorsePreset = {
      id: cur?.id ?? `export-${Date.now()}`,
      name: cur?.name ?? 'MORSE Preset',
      category: cur?.category ?? 'User',
      description: cur?.description ?? '',
      isFactory: false,
      version: PRESET_FORMAT_VERSION,
      params: cleanParams,
      patterns: cloneDualPatterns(patterns),
    };
    const slug = presetObj.name.toLowerCase().replace(/[^a-z0-9]+/g, '-');
    triggerJsonDownload(`morse-preset-${slug}.json`, serializePresetToJson(presetObj));
  }, [activePresetId, allPresets, params, patterns]);

  const handleExportBank = useCallback(() => {
    triggerJsonDownload(
      'morse-preset-bank.json',
      serializePresetBankToJson(allPresets)
    );
  }, [allPresets]);

  const handleImportJsonText = useCallback(
    (jsonText: string) => {
      setImportError(null);
      try {
        const imported = parseImportedPresetsJson(jsonText);
        const withUniqueIds = imported.map((p, i) => ({
          ...p,
          id: `user-imp-${Date.now()}-${i}`,
          isFactory: false,
        }));
        const updated = [...userPresets, ...withUniqueIds];
        setUserPresets(updated);
        saveUserPresets(updated);
        loadPreset(withUniqueIds[0]);
      } catch (err) {
        setImportError(err instanceof Error ? err.message : 'Invalid preset file.');
      }
    },
    [loadPreset, userPresets]
  );

  const handleResetFactoryDefaults = useCallback(() => {
    clearSessionState();
    const fresh = createInitialSessionState();
    setParams(fresh.params);
    setPatterns(fresh.patterns);
    setEditingBank(fresh.editingBank);
    setActivePresetId(fresh.activePresetId);
    setBpmLock(false);
    setUndoStack([]);
    setRedoStack([]);
    setIsDirty(false);
    engine.selectPlayingBank('A', true);
  }, [engine]);

  // Global keyboard shortcuts (Space = Play/Pause, Ctrl+Z = Undo, Ctrl+Y = Redo)
  useEffect(() => {
    const onKeyDown = (e: KeyboardEvent) => {
      const target = e.target as HTMLElement | null;
      if (
        target &&
        (target.tagName === 'INPUT' ||
          target.tagName === 'SELECT' ||
          target.tagName === 'TEXTAREA')
      ) {
        return;
      }

      if (e.code === 'Space') {
        e.preventDefault();
        void handlePlayPause();
      } else if ((e.metaKey || e.ctrlKey) && e.key.toLowerCase() === 'z') {
        e.preventDefault();
        if (e.shiftKey) handleRedo();
        else handleUndo();
      } else if ((e.metaKey || e.ctrlKey) && e.key.toLowerCase() === 'y') {
        e.preventDefault();
        handleRedo();
      }
    };

    window.addEventListener('keydown', onKeyDown);
    return () => window.removeEventListener('keydown', onKeyDown);
  }, [handlePlayPause, handleRedo, handleUndo]);

  return (
    <div className="min-h-screen w-full bg-[#191A18] py-3 sm:py-5 px-2 sm:px-4 flex flex-col items-center justify-center">
      {/* Main Physical Hardware Chassis (1180–1300px studio plugin frame) */}
      <div className="relative w-full max-w-[1260px] morse-chassis-surface rounded-[4px] border border-[#B0ACA0] overflow-visible">
        {/* Corner machined hardware screws */}
        <ChassisScrew className="absolute top-2 left-2 z-20" />
        <ChassisScrew className="absolute top-2 right-2 z-20" />
        <ChassisScrew className="absolute bottom-2 left-2 z-20" />
        <ChassisScrew className="absolute bottom-2 right-2 z-20" />

        {/* ==================== TOP STRIP ==================== */}
        <header className="px-6 py-3 flex flex-wrap items-center justify-between gap-3 border-b border-[#CBC7BB]">
          <MorseLogo />

          <PresetBrowser
            presets={allPresets}
            activePresetId={activePresetId}
            isDirty={isDirty}
            bpmLock={bpmLock}
            onToggleBpmLock={() => setBpmLock((v) => !v)}
            onSelectPreset={handleSelectPresetById}
            onPrevPreset={handlePrevPreset}
            onNextPreset={handleNextPreset}
            onSaveUserPreset={handleSaveUserPreset}
            onRenameUserPreset={handleRenameUserPreset}
            onDuplicatePreset={handleDuplicatePreset}
            onDeleteUserPreset={handleDeleteUserPreset}
            onExportCurrentPreset={handleExportCurrentPreset}
            onExportBank={handleExportBank}
            onImportJsonText={handleImportJsonText}
            importError={importError}
          />

          <div className="flex items-center gap-2.5">
            {/* Real live audio activity LED */}
            <div
              className="flex items-center gap-1.5 px-2 py-1 bg-[#DFDCD2] border border-[#C4C0B4] rounded-[2px]"
              title="Audio output activity indicator"
            >
              <span
                className={`w-2 h-2 rounded-full transition-colors ${
                  audioSignalActive
                    ? 'bg-[#F27332] shadow-[0_0_6px_#F27332]'
                    : 'bg-[#949288]'
                }`}
              />
              <span className="morse-silkscreen text-[10px] text-[#4B4C47]">SIGNAL</span>
            </div>

            {/* Hardware Bypass Switch */}
            <button
              type="button"
              onClick={() => patchParams({ bypass: !params.bypass })}
              title="True click-free bypass (sequencer clock continues running internally)"
              className={`px-3 py-1.5 rounded-[2px] border text-[10px] morse-silkscreen flex items-center gap-1.5 transition-colors ${
                params.bypass
                  ? 'bg-[#242524] border-[#FFB45C] text-[#FFB45C]'
                  : 'morse-hardware-btn text-[#272825]'
              }`}
            >
              <Power className="w-3.5 h-3.5" />
              {params.bypass ? 'BYPASSED' : 'ACTIVE'}
            </button>

            {/* Discrete Native Plugin Editor Preview link */}
            <a
              href="?view=native-editor"
              title="Open MORSE M3.2 Native Plugin Editor Preview (1080x620 GeaPanel)"
              className="px-2.5 py-1.5 rounded-[2px] border morse-hardware-btn text-[10px] morse-silkscreen text-[#4B4C47] hover:text-[#272825] transition-colors"
            >
              PLUGIN UI
            </a>

            {/* Settings Drawer Button */}
            <button
              type="button"
              onClick={() => setShowSettings((v) => !v)}
              title="Advanced audio settings and linear dry/wet mix"
              aria-label="Settings"
              className={`p-1.5 rounded-[2px] border transition-colors ${
                showSettings
                  ? 'bg-[#242524] border-[#F27332] text-[#FF914D]'
                  : 'morse-hardware-btn text-[#272825]'
              }`}
            >
              <Settings className="w-4 h-4" />
            </button>
          </div>
        </header>

        {/* Expandable Settings Drawer */}
        <SettingsPanel
          open={showSettings}
          onClose={() => setShowSettings(false)}
          mix={params.mix}
          onChangeMix={(mix) => patchParams({ mix })}
          restartPatternOnFilePlay={restartPatternOnFilePlay}
          onToggleRestartPatternOnFilePlay={() =>
            setRestartPatternOnFilePlay((v) => !v)
          }
          onResetFactoryDefaults={handleResetFactoryDefaults}
          engineStatus={engineStatus}
        />

        {/* ==================== SECOND STRIP: TRANSPORT & CLOCK ==================== */}
        <Transport
          source={source}
          onSelectSource={(s) => void handleSelectSource(s)}
          transportState={transportState}
          onPlayPause={() => void handlePlayPause()}
          onStop={handleStop}
          onRestart={handleRestart}
          onReset={handleReset}
          bpm={params.bpm}
          onChangeBpm={(bpm) => patchParams({ bpm })}
          onTapTempo={handleTapTempo}
          division={params.division}
          onChangeDivision={(division: DivisionId) => patchParams({ division })}
          length={params.length}
          onChangeLength={(length) => {
            pushUndoSnapshot();
            patchParams({ length });
          }}
          swing={params.swing}
          onChangeSwing={(swing) => patchParams({ swing })}
          editingBank={editingBank}
          playingBank={playingBank}
          pendingBank={pendingBank}
          chainMode={params.chainMode}
          chainPosition={chainPosition}
          quantizeBankSwitch={params.quantizeBankSwitch}
          onSelectBank={handleSelectBank}
          onEditBankOnly={handleEditBankOnly}
          onRequestPlaybackBank={handleRequestPlaybackBank}
        />

        {/* ==================== AUDIO SOURCE PANEL ==================== */}
        <AudioSourcePanel
          source={source}
          synthTimbre={synthTimbre}
          synthChord={synthChord}
          synthHold={synthHold}
          synthAutoProgression={synthAutoProgression}
          onChangeSynthTimbre={handleChangeSynthTimbre}
          onChangeSynthChord={handleChangeSynthChord}
          onToggleSynthHold={() => void handleToggleSynthHold()}
          onToggleSynthAutoProgression={handleToggleSynthAutoProgression}
          fileMetadata={fileMetadata}
          filePlaying={filePlaying}
          fileLoop={fileLoop}
          fileGain={fileGain}
          fileError={fileError}
          restartPatternOnFilePlay={restartPatternOnFilePlay}
          getFilePosition={() => engine.getAudioFilePosition()}
          onLoadAudioFile={(f) => void handleLoadAudioFile(f)}
          onFilePlayPause={() => void handleFilePlayPause()}
          onFileStop={handleFileStop}
          onFileSeek={handleFileSeek}
          onToggleFileLoop={handleToggleFileLoop}
          onChangeFileGain={handleChangeFileGain}
          onToggleRestartPatternOnFilePlay={() =>
            setRestartPatternOnFilePlay((v) => !v)
          }
          liveActive={liveActive}
          liveMonitoring={liveMonitoring}
          liveChannelMode={liveChannelMode}
          liveDevices={liveDevices}
          liveSelectedDeviceId={liveSelectedDeviceId}
          liveGain={liveGain}
          liveError={liveError}
          onToggleLiveInput={() => void handleToggleLiveInput()}
          onSelectLiveDevice={(id) => void handleSelectLiveDevice(id)}
          onToggleLiveMonitoring={handleToggleLiveMonitoring}
          onChangeLiveChannelMode={handleChangeLiveChannelMode}
          onChangeLiveGain={handleChangeLiveGain}
        />

        {/* ==================== CENTRAL DARK RECESSED WORKSPACE ==================== */}
        <main className="p-3 sm:p-4">
          <div className="morse-recess-panel rounded-[3px] p-3 sm:p-3.5 flex flex-col gap-3">
            {/* Real-time Envelope Function & Audio Scope */}
            <EnvelopeDisplay
              stepsL={patterns[editingBank].L}
              stepsR={patterns[editingBank].R}
              params={params}
              viewMode={displayViewMode}
              onChangeViewMode={setDisplayViewMode}
              telemetryRef={telemetryRef}
              editingBank={editingBank}
              playingBank={playingBank}
              pendingBank={pendingBank}
            />

            {/* Main 1–32 Step Rhythmic Sequencer */}
            <MainSequencer
              steps={displayedSteps}
              length={params.length}
              globalGate={params.gate}
              editMode={editMode}
              onChangeEditMode={setEditMode}
              currentPlayheadStep={playheadStep}
              isPlayheadVisible={
                transportState !== 'stopped' && editingBank === playingBank
              }
              selectedStep={selectedStep}
              onSelectStep={setSelectedStep}
              onToggleStepEnabled={handleToggleStepEnabled}
              onToggleTie={handleToggleTie}
              onChangeLevel={handleChangeLevel}
              onChangeRatchet={handleChangeRatchet}
              onChangeGateOverride={handleChangeGateOverride}
              onClear={handleClear}
              onFill={handleFill}
              onInvert={handleInvert}
              onShiftLeft={handleShiftLeft}
              onShiftRight={handleShiftRight}
              onReverse={handleReverse}
              onDuplicate={handleDuplicate}
              onQuickRandomize={handleQuickRandomize}
              onUndo={handleUndo}
              onRedo={handleRedo}
              canUndo={undoStack.length > 0}
              canRedo={redoStack.length > 0}
              isIndependentStereo={params.stereoMode === 'independent'}
              stereoEditChannel={stereoEditChannel}
              onChangeStereoEditChannel={setStereoEditChannel}
            />

            {/* Expandable Drawer Trigger: Pattern A/B Chaining, Euclidean & Randomizer */}
            <div className="border-t border-[#323431] pt-2 -mx-3 sm:-mx-3.5 px-3 sm:px-3.5">
              <button
                type="button"
                onClick={() => setShowPatternTools((v) => !v)}
                className="w-full flex items-center justify-between py-1 text-[10px] morse-silkscreen text-[#A6A79F] hover:text-[#FFB45C] transition-colors"
              >
                <span className="flex items-center gap-2">
                  <span>PATTERN TOOLS — BANK A/B CHAINING · EUCLIDEAN GENERATOR · RANDOMIZER</span>
                  {params.chainMode !== 'A' && params.chainMode !== 'B' && (
                    <span className="font-mono-num text-[#F27332]">
                      CHAIN: {params.chainMode}
                    </span>
                  )}
                </span>
                {showPatternTools ? (
                  <ChevronUp className="w-4 h-4" />
                ) : (
                  <ChevronDown className="w-4 h-4" />
                )}
              </button>
            </div>

            {showPatternTools && (
              <div className="-mx-3 sm:-mx-3.5 -mb-3 sm:-mb-3.5">
                <PatternPanel
                  length={params.length}
                  editingBank={editingBank}
                  playingBank={playingBank}
                  chainMode={params.chainMode}
                  quantizeBankSwitch={params.quantizeBankSwitch}
                  onChangeChainMode={(chainMode: ChainMode) =>
                    patchParams({ chainMode })
                  }
                  onToggleQuantizeSwitch={() =>
                    patchParams({ quantizeBankSwitch: !params.quantizeBankSwitch })
                  }
                  onCopyAToB={handleCopyAToB}
                  onCopyBToA={handleCopyBToA}
                  onSwapAB={handleSwapAB}
                  onClearBank={handleClearBank}
                  onApplyEuclidean={handleApplyEuclidean}
                  onApplyRandomize={handleApplyRandomize}
                />
              </div>
            )}
          </div>
        </main>

        {/* ==================== BOTTOM HARDWARE CONTROL STRIP ==================== */}
        <section className="px-4 sm:px-6 pb-4 pt-1 grid grid-cols-1 lg:grid-cols-12 gap-3.5">
          {/* GROUP 1: ENVELOPE (5 cols) */}
          <div className="lg:col-span-5 bg-[#F1EEE6] border border-[#CBC7BB] rounded-[3px] p-3.5 flex flex-col justify-between">
            <div className="flex items-center justify-between border-b border-[#D8D4C9] pb-1.5 mb-3">
              <span className="morse-silkscreen text-[11px] text-[#272825] tracking-[0.16em]">
                ENVELOPE
              </span>
              <span className="font-mono-num text-[10px] text-[#6B6C66]">
                AMPLITUDE SHAPER
              </span>
            </div>

            <div className="flex flex-wrap items-center justify-around gap-3">
              <RotaryKnob
                label="ATTACK"
                value={params.attackMs}
                min={0.1}
                max={150}
                defaultValue={DEFAULT_DSP_PARAMETERS.attackMs}
                logarithmic
                size={66}
                formatValue={(v) => (v < 10 ? `${v.toFixed(1)} ms` : `${Math.round(v)} ms`)}
                onChange={(attackMs) => patchParams({ attackMs })}
              />

              <RotaryKnob
                label="GATE"
                value={params.gate * 100}
                min={1}
                max={100}
                defaultValue={75}
                step={1}
                size={72}
                formatValue={(v) => `${Math.round(v)}%`}
                onChange={(v) => patchParams({ gate: v / 100 })}
              />

              <RotaryKnob
                label="RELEASE"
                value={params.releaseMs}
                min={0.1}
                max={250}
                defaultValue={DEFAULT_DSP_PARAMETERS.releaseMs}
                logarithmic
                size={66}
                formatValue={(v) => (v < 10 ? `${v.toFixed(1)} ms` : `${Math.round(v)} ms`)}
                onChange={(releaseMs) => patchParams({ releaseMs })}
              />
            </div>

            {/* Shape tactile selector */}
            <div className="mt-3 pt-2.5 border-t border-[#DFDCD2] flex items-center justify-between gap-2">
              <span className="morse-silkscreen text-[10px] text-[#575852]">SHAPE</span>
              <div className="flex-1 grid grid-cols-4 gap-1">
                {VALID_SHAPES.map((shape: EnvelopeShape) => (
                  <button
                    key={shape}
                    type="button"
                    onClick={() => patchParams({ shape })}
                    className={`py-1 text-[10px] morse-silkscreen rounded-[2px] border transition-colors ${
                      params.shape === shape
                        ? 'bg-[#242524] border-[#F27332] text-[#FF914D]'
                        : 'morse-hardware-btn text-[#4C4D48]'
                    }`}
                  >
                    {shape === 'exponential' ? 'EXP' : shape.toUpperCase()}
                  </button>
                ))}
              </div>
            </div>
          </div>

          {/* GROUP 2: MODULATION & STEREO (4 cols) */}
          <div className="lg:col-span-4 bg-[#F1EEE6] border border-[#CBC7BB] rounded-[3px] p-3.5 flex flex-col justify-between">
            <div className="flex items-center justify-between border-b border-[#D8D4C9] pb-1.5 mb-3">
              <span className="morse-silkscreen text-[11px] text-[#272825] tracking-[0.16em]">
                MODULATION & STEREO
              </span>
              <span className="font-mono-num text-[10px] text-[#6B6C66]">
                {params.stereoMode.toUpperCase()}
              </span>
            </div>

            <div className="grid grid-cols-1 sm:grid-cols-2 gap-3 items-center">
              <div className="flex items-center justify-around gap-2">
                <RotaryKnob
                  label="DEPTH"
                  value={params.depth * 100}
                  min={0}
                  max={100}
                  defaultValue={100}
                  step={1}
                  size={68}
                  formatValue={(v) => `${Math.round(v)}%`}
                  onChange={(v) => patchParams({ depth: v / 100 })}
                />

                <RotaryKnob
                  label="SWING"
                  value={params.swing * 100}
                  min={50}
                  max={75}
                  defaultValue={50}
                  step={0.5}
                  size={60}
                  formatValue={(v) => `${v.toFixed(1)}%`}
                  onChange={(v) => patchParams({ swing: v / 100 })}
                />
              </div>

              <StereoPanel
                stereoMode={params.stereoMode}
                stereoOffset={params.stereoOffset}
                length={params.length}
                monoToStereo={params.monoToStereo}
                onChangeStereoMode={(stereoMode: StereoMode) =>
                  patchParams({ stereoMode })
                }
                onChangeStereoOffset={(stereoOffset) =>
                  patchParams({ stereoOffset })
                }
                onToggleMonoToStereo={() =>
                  patchParams({ monoToStereo: !params.monoToStereo })
                }
                onCopyLToR={handleCopyLToR}
                onCopyRToL={handleCopyRToL}
                onSwapLR={handleSwapLR}
              />
            </div>
          </div>

          {/* GROUP 3: OUTPUT & METERING (3 cols) */}
          <div className="lg:col-span-3 bg-[#F1EEE6] border border-[#CBC7BB] rounded-[3px] p-3.5 flex flex-col justify-between">
            <div className="flex items-center justify-between border-b border-[#D8D4C9] pb-1.5 mb-3">
              <span className="morse-silkscreen text-[11px] text-[#272825] tracking-[0.16em]">
                I/O & METERS
              </span>
              <span className="font-mono-num text-[10px] text-[#6B6C66]">
                STEREO dBFS
              </span>
            </div>

            <div className="flex items-center justify-between gap-2">
              <LevelMeter label="IN" source="input" telemetryRef={telemetryRef} />

              <div className="flex items-center gap-2">
                <RotaryKnob
                  label="INPUT"
                  value={inputGainDb}
                  min={-24}
                  max={18}
                  defaultValue={0}
                  step={0.5}
                  size={58}
                  formatValue={(v) => `${v > 0 ? '+' : ''}${v.toFixed(1)} dB`}
                  onChange={setInputGainDb}
                />

                <RotaryKnob
                  label="OUTPUT"
                  value={params.outputDb}
                  min={-24}
                  max={12}
                  defaultValue={0}
                  step={0.5}
                  size={58}
                  formatValue={(v) => `${v > 0 ? '+' : ''}${v.toFixed(1)} dB`}
                  onChange={(outputDb) => patchParams({ outputDb })}
                />
              </div>

              <LevelMeter label="OUT" source="output" telemetryRef={telemetryRef} />
            </div>
          </div>
        </section>

        {/* ==================== DISCREET HARDWARE FOOTER ==================== */}
        <footer className="bg-[#DCD8CD] border-t border-[#C4C0B4] px-6 py-2 flex flex-wrap items-center justify-between gap-2 text-[10px] font-mono-num text-[#5A5B55] rounded-b-[4px]">
          <div className="flex flex-wrap items-center gap-3">
            <span>{engineStatus.sampleRate} Hz</span>
            <span aria-hidden="true">·</span>
            <span>
              WORKLET: <strong className="text-[#272825] uppercase">{engineStatus.status}</strong>
            </span>
            {engineStatus.baseLatencyMs !== null && (
              <>
                <span aria-hidden="true">·</span>
                <span>LATENCY: {engineStatus.baseLatencyMs.toFixed(1)} ms</span>
              </>
            )}
            <span aria-hidden="true">·</span>
            <span>MORSE LAB v1.0.0</span>
          </div>

          <button
            type="button"
            onClick={handlePanic}
            title="Emergency stop: mute audio immediately and release all active audio sources"
            className="px-2.5 py-1 bg-[#3A211E] hover:bg-[#522924] border border-[#6E342E] text-[#F5BDB6] rounded-[2px] text-[10px] morse-silkscreen flex items-center gap-1.5 transition-colors"
          >
            <ShieldAlert className="w-3.5 h-3.5 text-[#F27332]" /> PANIC
          </button>
        </footer>
      </div>
    </div>
  );
}
