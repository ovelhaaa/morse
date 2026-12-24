import React, { useCallback, useEffect, useRef, useState } from 'react';
import { AudioEngine } from '../audio/AudioEngine';
import {
  DspParameters,
  EnvelopeShape,
  StereoMode,
  Step,
  idToChainMode,
  indexToDivision,
} from '../dsp/DspTypes';
import { DEFAULT_INITIAL_PRESET_INDEX } from '../presets/factoryPresets';
import {
  MorseMiniState,
  OVERLAY_NONE,
} from '../../experiments/geastack-ui/src/core/MorseMiniState';
import { ENVELOPE_CURVE_POINTS } from '../../experiments/geastack-ui/src/core/MorseEnvelopePreview';
import { MorseMiniController } from '../../experiments/geastack-ui/src/interaction/MorseMiniController';
import { MorseMiniRenderer } from '../../experiments/geastack-ui/src/controls/MorseMiniRenderer';
import { RenderCommandBuffer } from '../../experiments/geastack-ui/src/geapanel/RenderCommandBuffer';
import { renderCommandBufferToCanvas2D } from '../../experiments/geastack-ui/src/rendering/Canvas2DRenderer';
import {
  EDITOR_BASE_HEIGHT,
  EDITOR_BASE_WIDTH,
} from '../../experiments/geastack-ui/src/layout/MorseLayout';
import {
  KEY_BACKSPACE,
  KEY_ENTER,
  KEY_ESCAPE,
  POINTER_MOD_ALT,
  POINTER_MOD_DOUBLE_CLICK,
  POINTER_MOD_RIGHT_OR_CTRL,
  POINTER_MOD_SHIFT,
} from '../../experiments/geastack-ui/src/geapanel/PointerState';
import {
  UI_EVENT_CHANGE_PARAM,
  UI_EVENT_MIDI_CONFIG_CHANGED,
  UI_EVENT_MIDI_LEARN_CMD,
  UI_EVENT_PERF_LOCK_CHANGED,
  UI_EVENT_SELECT_BANK,
  UI_EVENT_SELECT_PRESET,
  UI_EVENT_SET_PARAM_INSTANT,
  UI_EVENT_STEP_EDIT,
  UI_EVENT_UI_FLAGS_CHANGED,
  UI_EVENT_USER_PRESET_ACTION,
} from '../../experiments/geastack-ui/src/geapanel/UiEvents';
import {
  MIDI_PROFILE_DEFAULT,
  MIDI_PROFILE_EMPTY,
  MIDI_PROFILE_EXPRESSION,
  MIDI_PROFILE_FOUR_FOOT,
  MIDI_PROFILE_KEYBOARD,
  MIDI_PROFILE_TWO_FOOT,
  getMidiProfileName,
} from '../../experiments/geastack-ui/src/midi/MorseMidiModel';
import {
  WebMidiRouterRuntime,
  createWebMidiRouterRuntime,
  exportMorseMidiProfileJson,
  exportMorseUserPresetJson,
  importMorseMidiProfileJson,
  importMorseUserPresetJson,
  processWebPreviewMidiCc,
  processWebPreviewProgramChange,
  resetWebMidiPickupRuntime,
  syncFactoryPresetWithPerfLock,
} from '../utils/webMidiPreview';

const SCALE_OPTIONS = [0.8, 1.0, 1.25, 1.5, 1.75, 2.0] as const;
const SCALE_CANVAS_CLASSES: Record<number, string> = {
  0.8: 'w-[864px] h-[496px]',
  1.0: 'w-[1080px] h-[620px]',
  1.25: 'w-[1350px] h-[775px]',
  1.5: 'w-[1620px] h-[930px]',
  1.75: 'w-[1890px] h-[1085px]',
  2.0: 'w-[2160px] h-[1240px]',
};

const SHAPE_NAMES: EnvelopeShape[] = ['linear', 'smooth', 'exponential', 'optical'];
const STEREO_NAMES: StereoMode[] = ['linked', 'offset', 'inverse', 'independent'];

interface WebMidiInputInfo {
  id: string;
  name: string;
  manufacturer: string;
}

type BrowserMidiAccessLike = MIDIAccess;

function buildDspParamsFromUi(uiState: MorseMiniState): Partial<DspParameters> {
  return {
    bpm: uiState.bpm,
    division: indexToDivision(uiState.divisionIndex),
    length: uiState.activeLength,
    swing: uiState.getSwingPlain(),
    gate: uiState.getGatePlain(),
    attackMs: uiState.getAttackMs(),
    releaseMs: uiState.getReleaseMs(),
    depth: uiState.depth,
    shape: SHAPE_NAMES[uiState.shapeId] ?? 'smooth',
    mix: uiState.mix,
    outputDb: uiState.getOutputDb(),
    stereoMode: STEREO_NAMES[uiState.stereoMode] ?? 'linked',
    stereoOffset: uiState.stereoOffset,
    bypass: uiState.bypass !== 0,
    chainMode: idToChainMode(uiState.chainMode),
    quantizeBankSwitch: uiState.quantize !== 0,
  };
}

function extractStepsFromUi(uiState: MorseMiniState, bank: number, ch: number): Step[] {
  const out: Step[] = new Array(32);
  const base = uiState.channelBaseOffset(bank, ch);
  for (let i = 0; i < 32; i++) {
    const idx = base + i;
    const go = uiState.stepGateOverride[idx];
    out[i] = {
      enabled: uiState.stepEnabled[idx] !== 0,
      tieToNext: uiState.stepTie[idx] !== 0,
      level: uiState.stepLevel[idx],
      ratchet: uiState.stepRatchet[idx],
      gateOverride: go < 0 ? null : go,
    };
  }
  return out;
}

function triggerTextDownload(filename: string, text: string): void {
  const blob = new Blob([text], { type: 'application/json' });
  const url = URL.createObjectURL(blob);
  const a = document.createElement('a');
  a.href = url;
  a.download = filename;
  document.body.appendChild(a);
  a.click();
  document.body.removeChild(a);
  URL.revokeObjectURL(url);
}

export const NativeEditorPreview: React.FC = () => {
  const canvasRef = useRef<HTMLCanvasElement | null>(null);
  const uiStateRef = useRef<MorseMiniState | null>(null);
  const controllerRef = useRef<MorseMiniController | null>(null);
  const rendererRef = useRef<MorseMiniRenderer | null>(null);
  const cmdBufRef = useRef<RenderCommandBuffer | null>(null);
  const midiRuntimeRef = useRef<WebMidiRouterRuntime>(createWebMidiRouterRuntime());
  const midiAccessRef = useRef<BrowserMidiAccessLike | null>(null);
  const userPresetSnapshotsRef = useRef<Record<number, string>>({});

  const [scale, setScale] = useState<number>(1.0);
  const [driveMode, setDriveMode] = useState<'simulated' | 'live'>('live');
  const [isPlaying, setIsPlaying] = useState<boolean>(false);
  const [synthHold, setSynthHold] = useState<boolean>(false);
  const [audioReady, setAudioReady] = useState<boolean>(false);
  const [audioError, setAudioError] = useState<string | null>(null);

  // Web MIDI API (explicitly user-triggered; browser preview only)
  const [webMidiStatus, setWebMidiStatus] = useState<'idle' | 'connected' | 'unsupported' | 'denied'>('idle');
  const [webMidiError, setWebMidiError] = useState<string | null>(null);
  const [midiInputs, setMidiInputs] = useState<WebMidiInputInfo[]>([]);
  const [selectedMidiInputId, setSelectedMidiInputId] = useState<string>('all');

  // Separate Virtual MIDI Controller (Diagnostic Drawer)
  const [showVirtualMidi, setShowVirtualMidi] = useState<boolean>(false);
  const [virtCh, setVirtCh] = useState<number>(1);
  const [virtCc, setVirtCc] = useState<number>(11);
  const [virtVal, setVirtVal] = useState<number>(64);
  const [virtExpr, setVirtExpr] = useState<number>(96);
  const [virtPgm, setVirtPgm] = useState<number>(2);
  const [virtFootCc, setVirtFootCc] = useState<number>(80);
  const [virtLog, setVirtLog] = useState<string>('Virtual MIDI Controller ready (diagnostic preview).');
  const [activeProfileUi, setActiveProfileUi] = useState<number>(MIDI_PROFILE_DEFAULT);

  const presetFileInputRef = useRef<HTMLInputElement | null>(null);
  const midiFileInputRef = useRef<HTMLInputElement | null>(null);

  const simPhaseRef = useRef<number>(0);
  const simLastMsRef = useRef<number>(0);
  const simPlayingRef = useRef<boolean>(true);
  const driveModeRef = useRef<'simulated' | 'live'>(driveMode);
  driveModeRef.current = driveMode;

  if (!uiStateRef.current) {
    const s = new MorseMiniState();
    syncFactoryPresetWithPerfLock(s, DEFAULT_INITIAL_PRESET_INDEX, false);
    uiStateRef.current = s;
    controllerRef.current = new MorseMiniController();
    rendererRef.current = new MorseMiniRenderer();
    cmdBufRef.current = new RenderCommandBuffer();
  }

  const pushFullUiToAudioEngine = useCallback(() => {
    const uiState = uiStateRef.current;
    if (!uiState) return;
    const engine = AudioEngine.getInstance();
    engine.updateParameters(buildDspParamsFromUi(uiState));
    engine.updatePattern('A', 'L', extractStepsFromUi(uiState, 0, 0));
    engine.updatePattern('A', 'R', extractStepsFromUi(uiState, 0, 1));
    engine.updatePattern('B', 'L', extractStepsFromUi(uiState, 1, 0));
    engine.updatePattern('B', 'R', extractStepsFromUi(uiState, 1, 1));
    engine.selectPlayingBank(uiState.selectedBank === 1 ? 'B' : 'A', true);
  }, []);

  const paintNow = useCallback(() => {
    const canvas = canvasRef.current;
    const uiState = uiStateRef.current;
    const renderer = rendererRef.current;
    const buf = cmdBufRef.current;
    if (!canvas || !uiState || !renderer || !buf) return;
    const ctx = canvas.getContext('2d');
    if (!ctx) return;

    const dpr = window.devicePixelRatio || 1;
    const targetW = Math.round(EDITOR_BASE_WIDTH * scale * dpr);
    const targetH = Math.round(EDITOR_BASE_HEIGHT * scale * dpr);
    if (canvas.width !== targetW || canvas.height !== targetH) {
      canvas.width = targetW;
      canvas.height = targetH;
      uiState.markFullDirty();
    }

    if (uiState.dirty !== 0) {
      renderer.render(uiState, buf);
      renderCommandBufferToCanvas2D(ctx, buf, scale * dpr);
    }
  }, [scale]);

  const applyMidiResultToAudio = useCallback(
    (res: ReturnType<typeof processWebPreviewMidiCc>) => {
      const uiState = uiStateRef.current;
      if (!uiState) return;
      if (res.statusNote) {
        setVirtLog(res.statusNote);
      }
      if (driveModeRef.current === 'live') {
        const engine = AudioEngine.getInstance();
        if (res.presetLoaded) {
          pushFullUiToAudioEngine();
        } else if (res.paramsChanged) {
          engine.updateParameters(buildDspParamsFromUi(uiState));
        }
        if (res.bankSelected >= 0) {
          engine.selectPlayingBank(res.bankSelected === 1 ? 'B' : 'A', uiState.quantize === 0);
        }
        if (res.restartRequested) {
          engine.restartPattern();
        }
      } else if (res.restartRequested) {
        simPhaseRef.current = 0;
      }
      paintNow();
    },
    [paintNow, pushFullUiToAudioEngine]
  );

  const drainUiEventsToAudio = useCallback(() => {
    const uiState = uiStateRef.current;
    if (!uiState) return;
    const q = uiState.events;
    if (q.count === 0) return;

    let paramsDirty = false;
    let presetSelected = -1;
    let bankSelected = -1;
    let userPresetLoadIdx = -1;
    const dirtyBanks = new Set<string>();

    for (let i = 0; i < q.count; i++) {
      const t = q.types[i];
      if (t === UI_EVENT_CHANGE_PARAM || t === UI_EVENT_SET_PARAM_INSTANT) {
        paramsDirty = true;
      } else if (t === UI_EVENT_SELECT_PRESET) {
        presetSelected = q.idA[i];
      } else if (t === UI_EVENT_SELECT_BANK) {
        bankSelected = q.idA[i];
      } else if (t === UI_EVENT_STEP_EDIT) {
        const b = q.idA[i] === 1 ? 'B' : 'A';
        const ch = q.idB[i];
        if (ch === 2) {
          dirtyBanks.add(`${b}:L`);
          dirtyBanks.add(`${b}:R`);
        } else {
          dirtyBanks.add(`${b}:${ch === 1 ? 'R' : 'L'}`);
        }
      } else if (t === UI_EVENT_MIDI_CONFIG_CHANGED) {
        setActiveProfileUi(uiState.midi.activeProfileId);
        resetWebMidiPickupRuntime(midiRuntimeRef.current);
      } else if (t === UI_EVENT_MIDI_LEARN_CMD) {
        const arm = (q.idA[i] >> 16) & 1;
        setVirtLog(
          arm !== 0
            ? 'MIDI Learn ARMED — move a MIDI CC (0..119) on your controller or Virtual MIDI drawer.'
            : 'MIDI Learn cancelled.'
        );
      } else if (t === UI_EVENT_PERF_LOCK_CHANGED) {
        setVirtLog(`Performance Lock updated (${uiState.midi.countPerformanceLocks()} locks active).`);
      } else if (t === UI_EVENT_UI_FLAGS_CHANGED) {
        // Pure UI view-flag change (EDIT <-> PERFORM or LOCK GRID): ZERO audio/DSP side effects!
      } else if (t === UI_EVENT_USER_PRESET_ACTION) {
        const actionCode = q.idA[i];
        const slotIdx = q.idB[i];
        if (actionCode === 1 || actionCode === 3) {
          const name = uiState.midi.userPresetNames[slotIdx] || `USER ${slotIdx + 1}`;
          userPresetSnapshotsRef.current[slotIdx] = exportMorseUserPresetJson(uiState, name);
          setVirtLog(`Saved user preset "${name}" (Web preview memory).`);
        } else if (actionCode === 2) {
          userPresetLoadIdx = slotIdx;
        } else if (actionCode === 4) {
          delete userPresetSnapshotsRef.current[slotIdx];
          setVirtLog(`Deleted user preset slot #${slotIdx + 1}.`);
        }
      }
    }
    q.clear();

    if (userPresetLoadIdx >= 0) {
      const snap = userPresetSnapshotsRef.current[userPresetLoadIdx];
      if (snap) {
        try {
          const msg = importMorseUserPresetJson(uiState, snap);
          setVirtLog(msg);
        } catch {
          syncFactoryPresetWithPerfLock(uiState, uiState.midi.userPresetBaseFactory[userPresetLoadIdx] ?? 0, true);
        }
      } else {
        syncFactoryPresetWithPerfLock(uiState, uiState.midi.userPresetBaseFactory[userPresetLoadIdx] ?? 0, true);
      }
      resetWebMidiPickupRuntime(midiRuntimeRef.current);
      if (driveModeRef.current === 'live') {
        pushFullUiToAudioEngine();
      }
      return;
    }

    if (presetSelected >= 0) {
      syncFactoryPresetWithPerfLock(uiState, presetSelected, true);
      resetWebMidiPickupRuntime(midiRuntimeRef.current);
      if (driveModeRef.current === 'live') {
        pushFullUiToAudioEngine();
      }
      return;
    }

    if (driveModeRef.current !== 'live') return;
    const engine = AudioEngine.getInstance();
    if (paramsDirty) {
      engine.updateParameters(buildDspParamsFromUi(uiState));
    }
    if (bankSelected >= 0) {
      engine.selectPlayingBank(bankSelected === 1 ? 'B' : 'A', uiState.quantize === 0);
    }
    dirtyBanks.forEach((key) => {
      const [bStr, chStr] = key.split(':') as ['A' | 'B', 'L' | 'R'];
      engine.updatePattern(
        bStr,
        chStr,
        extractStepsFromUi(uiState, bStr === 'B' ? 1 : 0, chStr === 'R' ? 1 : 0)
      );
    });
  }, [pushFullUiToAudioEngine]);

  // Attach/detach Web MIDI message listeners when connected or device selection changes
  const bindWebMidiListeners = useCallback(
    (access: BrowserMidiAccessLike, selectedId: string) => {
      const list: WebMidiInputInfo[] = [];
      access.inputs.forEach((input) => {
        list.push({
          id: input.id,
          name: input.name || 'MIDI Input',
          manufacturer: input.manufacturer || '',
        });
        const shouldListen = selectedId === 'all' || selectedId === input.id;
        input.onmidimessage = shouldListen
          ? (ev) => {
              const data = ev.data;
              if (!data || data.length < 2) return;
              const uiState = uiStateRef.current;
              if (!uiState) return;
              const status = data[0] & 0xf0;
              const channel = (data[0] & 0x0f) + 1;
              if (status === 0xb0 && data.length >= 3) {
                const res = processWebPreviewMidiCc(
                  uiState,
                  midiRuntimeRef.current,
                  channel,
                  data[1] & 0x7f,
                  data[2] & 0x7f,
                  false,
                  performance.now()
                );
                applyMidiResultToAudio(res);
              } else if (status === 0xc0 && data.length >= 2) {
                const res = processWebPreviewProgramChange(
                  uiState,
                  midiRuntimeRef.current,
                  channel,
                  data[1] & 0x7f
                );
                applyMidiResultToAudio(res);
              }
            }
          : null;
      });
      setMidiInputs(list);
    },
    [applyMidiResultToAudio]
  );

  const handleConnectWebMidi = async () => {
    setWebMidiError(null);
    const nav = navigator as Navigator & {
      requestMIDIAccess?: (opts?: { sysex?: boolean }) => Promise<BrowserMidiAccessLike>;
    };
    if (typeof nav.requestMIDIAccess !== 'function') {
      setWebMidiStatus('unsupported');
      setWebMidiError('Web MIDI API is not supported in this browser. Use the Virtual MIDI Controller below or REAPER VST3.');
      return;
    }
    try {
      const access = await nav.requestMIDIAccess({ sysex: false });
      midiAccessRef.current = access;
      setWebMidiStatus('connected');
      bindWebMidiListeners(access, selectedMidiInputId);
      access.onstatechange = () => {
        if (midiAccessRef.current) {
          bindWebMidiListeners(midiAccessRef.current, selectedMidiInputId);
        }
      };
      setVirtLog('Web MIDI API connected (browser preview only — REAPER uses Steinberg VST3 MIDI).');
    } catch (err) {
      setWebMidiStatus('denied');
      setWebMidiError(err instanceof Error ? err.message : 'Web MIDI permission denied.');
    }
  };

  useEffect(() => {
    if (midiAccessRef.current && webMidiStatus === 'connected') {
      bindWebMidiListeners(midiAccessRef.current, selectedMidiInputId);
    }
  }, [bindWebMidiListeners, selectedMidiInputId, webMidiStatus]);

  // Cleanup Web MIDI listeners on unmount
  useEffect(() => {
    return () => {
      const access = midiAccessRef.current;
      if (access) {
        access.onstatechange = null;
        access.inputs.forEach((inp) => {
          inp.onmidimessage = null;
        });
      }
    };
  }, []);

  // Subscribe to real Web AudioEngine telemetry & run animation loop
  useEffect(() => {
    const engine = AudioEngine.getInstance();
    const unsubTelemetry = engine.subscribeTelemetry((tel) => {
      if (driveModeRef.current !== 'live') return;
      const uiState = uiStateRef.current;
      if (!uiState) return;
      uiState.updateTelemetry(
        tel.stepIndex,
        tel.stepPhase,
        tel.cycleProgress,
        tel.playingBank === 'B' ? 1 : 0,
        tel.pendingBank === 'A' ? 0 : tel.pendingBank === 'B' ? 1 : -1,
        0,
        tel.transportState === 'playing' ? 1 : 0,
        uiState.bpm,
        tel.envL,
        tel.envR
      );
    });
    const unsubStatus = engine.subscribeStatus((info) => {
      setAudioReady(info.status === 'ready');
      setAudioError(info.errorMessage);
    });

    let rafId = 0;
    const tick = (nowMs: number) => {
      const uiState = uiStateRef.current;
      if (uiState && driveModeRef.current === 'simulated' && simPlayingRef.current) {
        if (simLastMsRef.current === 0) simLastMsRef.current = nowMs;
        const dtSec = Math.min(0.1, (nowMs - simLastMsRef.current) / 1000);
        simLastMsRef.current = nowMs;
        const stepsPerSec = (uiState.bpm / 60) * 4;
        const cycleSteps = Math.max(1, uiState.activeLength);
        simPhaseRef.current = (simPhaseRef.current + dtSec * stepsPerSec) % cycleSteps;
        const stepIdx = Math.floor(simPhaseRef.current) % cycleSteps;
        const stepPhase = simPhaseRef.current - Math.floor(simPhaseRef.current);
        const cycleProg = simPhaseRef.current / cycleSteps;
        uiState.ensureEnvelopePreviewUpToDate();
        const maxIdx = ENVELOPE_CURVE_POINTS - 1;
        const curveIdx = Math.min(maxIdx, Math.max(0, Math.floor(cycleProg * maxIdx)));
        const envL = uiState.envelopeCache.curveL[curveIdx];
        const envR = uiState.stereoMode !== 0 ? uiState.envelopeCache.curveR[curveIdx] : envL;
        uiState.updateTelemetry(
          stepIdx,
          stepPhase,
          cycleProg,
          uiState.selectedBank,
          -1,
          0,
          1,
          uiState.bpm,
          envL,
          envR
        );
      }
      paintNow();
      rafId = requestAnimationFrame(tick);
    };
    rafId = requestAnimationFrame(tick);

    return () => {
      cancelAnimationFrame(rafId);
      unsubTelemetry();
      unsubStatus();
      engine.stop();
      void engine.setSynthHold(false);
    };
  }, [paintNow]);

  // Window blur (capture safety) & overlay-only keyboard forwarding
  useEffect(() => {
    const handleWindowBlur = () => {
      const uiState = uiStateRef.current;
      const ctrl = controllerRef.current;
      if (!uiState || !ctrl) return;
      ctrl.onCaptureLost(uiState);
      drainUiEventsToAudio();
      paintNow();
    };
    const handleKeyDown = (ev: KeyboardEvent) => {
      const uiState = uiStateRef.current;
      const ctrl = controllerRef.current;
      if (!uiState || !ctrl) return;
      if (uiState.openOverlay === OVERLAY_NONE) return;
      let keyCode = 0;
      let charCode = 0;
      if (ev.key === 'Enter') keyCode = KEY_ENTER;
      else if (ev.key === 'Escape') keyCode = KEY_ESCAPE;
      else if (ev.key === 'Backspace') keyCode = KEY_BACKSPACE;
      else if (ev.key === 'Delete') keyCode = 127;
      else if (ev.key.length === 1) charCode = ev.key.charCodeAt(0);
      if (keyCode === 0 && charCode === 0) return;
      const consumed = ctrl.onKeyDown(uiState, keyCode, charCode);
      if (consumed !== 0) {
        ev.preventDefault();
        drainUiEventsToAudio();
        paintNow();
      }
    };
    window.addEventListener('blur', handleWindowBlur);
    window.addEventListener('keydown', handleKeyDown);
    return () => {
      window.removeEventListener('blur', handleWindowBlur);
      window.removeEventListener('keydown', handleKeyDown);
    };
  }, [drainUiEventsToAudio, paintNow]);

  // Non-passive wheel listener for knobs & divisions
  useEffect(() => {
    const canvas = canvasRef.current;
    if (!canvas) return;
    const handleWheel = (ev: WheelEvent) => {
      ev.preventDefault();
      const uiState = uiStateRef.current;
      const ctrl = controllerRef.current;
      if (!uiState || !ctrl) return;
      const rect = canvas.getBoundingClientRect();
      const lx = ((ev.clientX - rect.left) / Math.max(1, rect.width)) * EDITOR_BASE_WIDTH;
      const ly = ((ev.clientY - rect.top) / Math.max(1, rect.height)) * EDITOR_BASE_HEIGHT;
      ctrl.onWheel(uiState, lx, ly, ev.deltaY);
      drainUiEventsToAudio();
      paintNow();
    };
    canvas.addEventListener('wheel', handleWheel, { passive: false });
    return () => canvas.removeEventListener('wheel', handleWheel);
  }, [drainUiEventsToAudio, paintNow]);

  const toLogical = (ev: React.PointerEvent<HTMLCanvasElement>) => {
    const rect = ev.currentTarget.getBoundingClientRect();
    return {
      x: ((ev.clientX - rect.left) / Math.max(1, rect.width)) * EDITOR_BASE_WIDTH,
      y: ((ev.clientY - rect.top) / Math.max(1, rect.height)) * EDITOR_BASE_HEIGHT,
    };
  };

  const handlePointerDown = (ev: React.PointerEvent<HTMLCanvasElement>) => {
    const uiState = uiStateRef.current;
    const ctrl = controllerRef.current;
    if (!uiState || !ctrl) return;
    ev.currentTarget.setPointerCapture(ev.pointerId);
    const pt = toLogical(ev);
    let mods = 0;
    if (ev.shiftKey) mods |= POINTER_MOD_SHIFT;
    if (ev.altKey) mods |= POINTER_MOD_ALT;
    if (ev.button === 2 || ev.ctrlKey || ev.metaKey) mods |= POINTER_MOD_RIGHT_OR_CTRL;
    if (ev.button === 0 && ev.detail >= 2) mods |= POINTER_MOD_DOUBLE_CLICK;
    uiState.setUiTimeMs(performance.now());
    ctrl.onPointerDown(uiState, pt.x, pt.y, mods);
    drainUiEventsToAudio();
    paintNow();
  };

  const handlePointerMove = (ev: React.PointerEvent<HTMLCanvasElement>) => {
    const uiState = uiStateRef.current;
    const ctrl = controllerRef.current;
    if (!uiState || !ctrl) return;
    const pt = toLogical(ev);
    let mods = 0;
    if (ev.shiftKey) mods |= POINTER_MOD_SHIFT;
    if (ev.altKey) mods |= POINTER_MOD_ALT;
    ctrl.onPointerMove(uiState, pt.x, pt.y, mods);
    drainUiEventsToAudio();
    paintNow();
  };

  const handlePointerUp = (ev: React.PointerEvent<HTMLCanvasElement>) => {
    const uiState = uiStateRef.current;
    const ctrl = controllerRef.current;
    if (!uiState || !ctrl) return;
    if (ev.currentTarget.hasPointerCapture(ev.pointerId)) {
      ev.currentTarget.releasePointerCapture(ev.pointerId);
    }
    ctrl.onPointerUp(uiState);
    drainUiEventsToAudio();
    paintNow();
  };

  const handlePointerCancel = () => {
    const uiState = uiStateRef.current;
    const ctrl = controllerRef.current;
    if (!uiState || !ctrl) return;
    ctrl.onCaptureLost(uiState);
    drainUiEventsToAudio();
    paintNow();
  };

  const handleLostPointerCapture = () => {
    const uiState = uiStateRef.current;
    const ctrl = controllerRef.current;
    if (!uiState || !ctrl) return;
    ctrl.onCaptureLost(uiState);
    drainUiEventsToAudio();
    paintNow();
  };

  const handlePointerEnter = (ev: React.PointerEvent<HTMLCanvasElement>) => {
    const uiState = uiStateRef.current;
    const ctrl = controllerRef.current;
    if (!uiState || !ctrl) return;
    const pt = toLogical(ev);
    ctrl.onPointerEnter(uiState, pt.x, pt.y);
    paintNow();
  };

  const handlePointerLeave = () => {
    const uiState = uiStateRef.current;
    const ctrl = controllerRef.current;
    if (!uiState || !ctrl) return;
    ctrl.onPointerLeave(uiState);
    paintNow();
  };

  const handleTogglePlay = async () => {
    if (driveMode === 'simulated') {
      simPlayingRef.current = !simPlayingRef.current;
      setIsPlaying(simPlayingRef.current);
      return;
    }
    const engine = AudioEngine.getInstance();
    if (!isPlaying) {
      await engine.ensureInitialized();
      await engine.setAudioSource('synth');
      pushFullUiToAudioEngine();
      await engine.play();
      if (!synthHold) {
        await engine.setSynthHold(true);
        setSynthHold(true);
      }
      setIsPlaying(true);
    } else {
      engine.stop();
      await engine.setSynthHold(false);
      setSynthHold(false);
      setIsPlaying(false);
    }
  };

  const handleToggleSynth = async () => {
    const engine = AudioEngine.getInstance();
    const next = !synthHold;
    if (next) {
      await engine.ensureInitialized();
      await engine.setAudioSource('synth');
      pushFullUiToAudioEngine();
    }
    await engine.setSynthHold(next);
    setSynthHold(next);
  };

  const handleModeSwitch = (nextMode: 'simulated' | 'live') => {
    setDriveMode(nextMode);
    if (nextMode === 'simulated') {
      simLastMsRef.current = performance.now();
      simPlayingRef.current = true;
      setIsPlaying(true);
    } else {
      setIsPlaying(false);
    }
  };

  // Virtual MIDI Controller dispatchers
  const sendVirtualCc = (cc: number, val: number) => {
    const uiState = uiStateRef.current;
    if (!uiState) return;
    const res = processWebPreviewMidiCc(
      uiState,
      midiRuntimeRef.current,
      virtCh,
      cc,
      val,
      true,
      performance.now()
    );
    applyMidiResultToAudio(res);
  };

  const sendVirtualDuplicateBurst = () => {
    sendVirtualCc(virtFootCc, 127);
    sendVirtualCc(virtFootCc, 127);
    sendVirtualCc(virtFootCc, 127);
    sendVirtualCc(virtFootCc, 0);
    setVirtLog(`Sent duplicate burst CC ${virtFootCc}: 127, 127, 127, 0 (must toggle/trigger ONCE).`);
  };

  const sendVirtualProgramChange = (pgm: number) => {
    const uiState = uiStateRef.current;
    if (!uiState) return;
    const res = processWebPreviewProgramChange(uiState, midiRuntimeRef.current, virtCh, pgm);
    applyMidiResultToAudio(res);
  };

  const handleSelectProfile = (profileId: number) => {
    const uiState = uiStateRef.current;
    if (!uiState) return;
    uiState.midi.loadBuiltinProfile(profileId);
    resetWebMidiPickupRuntime(midiRuntimeRef.current);
    uiState.markFullDirty();
    setActiveProfileUi(profileId);
    setVirtLog(`Loaded MIDI profile: ${getMidiProfileName(profileId)}.`);
    paintNow();
  };

  const handleExportPreset = () => {
    const uiState = uiStateRef.current;
    if (!uiState) return;
    const json = exportMorseUserPresetJson(uiState, `MORSE User ${uiState.presetIndex + 1}`);
    triggerTextDownload('morse-user-preset.morsepreset', json);
    setVirtLog('Exported current pattern as .morsepreset JSON.');
  };

  const handleImportPresetFile = async (ev: React.ChangeEvent<HTMLInputElement>) => {
    const file = ev.target.files?.[0];
    const uiState = uiStateRef.current;
    if (!file || !uiState) return;
    try {
      const txt = await file.text();
      const msg = importMorseUserPresetJson(uiState, txt);
      if (driveModeRef.current === 'live') pushFullUiToAudioEngine();
      setVirtLog(msg);
      paintNow();
    } catch (err) {
      setVirtLog(err instanceof Error ? err.message : 'Failed to import .morsepreset.');
    }
    ev.target.value = '';
  };

  const handleExportMidiProfile = () => {
    const uiState = uiStateRef.current;
    if (!uiState) return;
    const json = exportMorseMidiProfileJson(uiState);
    triggerTextDownload('morse-midi-profile.morsemidi', json);
    setVirtLog('Exported active MIDI profile as .morsemidi JSON.');
  };

  const handleImportMidiProfileFile = async (ev: React.ChangeEvent<HTMLInputElement>) => {
    const file = ev.target.files?.[0];
    const uiState = uiStateRef.current;
    if (!file || !uiState) return;
    try {
      const txt = await file.text();
      const msg = importMorseMidiProfileJson(uiState, txt);
      resetWebMidiPickupRuntime(midiRuntimeRef.current);
      setActiveProfileUi(uiState.midi.activeProfileId);
      setVirtLog(msg);
      paintNow();
    } catch (err) {
      setVirtLog(err instanceof Error ? err.message : 'Failed to import .morsemidi.');
    }
    ev.target.value = '';
  };

  return (
    <div className="min-h-screen bg-[#16181A] text-[#F1EFE8] flex flex-col items-center px-4 py-4 select-none">
      {/* Preview Host Harness Bar (external to the plugin faceplate) */}
      <div className="w-full max-w-[1400px] flex flex-wrap items-center justify-between gap-3 mb-4 px-4 py-2.5 rounded-lg bg-[#1F2225] border border-[#32363A]">
        <div className="flex items-center gap-3">
          <a
            href="/"
            className="text-xs font-medium px-2.5 py-1.5 rounded bg-[#2A2E32] hover:bg-[#34393E] text-[#E8E5DC] transition-colors"
          >
            Web App
          </a>
          <span className="text-xs font-semibold tracking-wider uppercase text-[#A4A6A5]">
            MORSE M3.2.1 Native Editor Preview (v0.3.2.1)
          </span>
        </div>

        <div className="flex flex-wrap items-center gap-2">
          {/* Drive Mode */}
          <div className="flex items-center rounded bg-[#151719] p-0.5 border border-[#32363A]">
            <button
              type="button"
              onClick={() => handleModeSwitch('live')}
              className={`px-2.5 py-1 text-xs font-semibold rounded transition-colors ${
                driveMode === 'live'
                  ? 'bg-[#F36A21] text-[#1A1D1F]'
                  : 'text-[#A4A6A5] hover:text-[#F1EFE8]'
              }`}
            >
              Live Web DSP
            </button>
            <button
              type="button"
              onClick={() => handleModeSwitch('simulated')}
              className={`px-2.5 py-1 text-xs font-semibold rounded transition-colors ${
                driveMode === 'simulated'
                  ? 'bg-[#F36A21] text-[#1A1D1F]'
                  : 'text-[#A4A6A5] hover:text-[#F1EFE8]'
              }`}
            >
              Simulated Transport
            </button>
          </div>

          <button
            type="button"
            onClick={handleTogglePlay}
            className={`px-3 py-1 text-xs font-semibold rounded transition-colors ${
              isPlaying
                ? 'bg-[#72A875] text-[#151719]'
                : 'bg-[#2A2E32] hover:bg-[#363A3D] text-[#F1EFE8]'
            }`}
          >
            {isPlaying ? 'Stop' : 'Play'}
          </button>

          {driveMode === 'live' && (
            <button
              type="button"
              onClick={handleToggleSynth}
              className={`px-3 py-1 text-xs font-semibold rounded transition-colors ${
                synthHold
                  ? 'bg-[#F2AD42] text-[#151719]'
                  : 'bg-[#2A2E32] hover:bg-[#363A3D] text-[#F1EFE8]'
              }`}
            >
              {synthHold ? 'Synth On' : 'Demo Synth'}
            </button>
          )}

          {/* Explicit Web MIDI API Connect (browser preview only, NEVER auto-requested) */}
          <div className="flex items-center gap-1.5 pl-2 border-l border-[#32363A]">
            <button
              type="button"
              onClick={() => void handleConnectWebMidi()}
              className={`px-2.5 py-1 text-xs font-semibold rounded transition-colors ${
                webMidiStatus === 'connected'
                  ? 'bg-[#72A875] text-[#151719]'
                  : 'bg-[#2A2E32] hover:bg-[#363A3D] text-[#E8E5DC]'
              }`}
            >
              {webMidiStatus === 'connected' ? `Web MIDI (${midiInputs.length})` : 'Connect Web MIDI'}
            </button>
            {webMidiStatus === 'connected' && midiInputs.length > 0 && (
              <select
                value={selectedMidiInputId}
                onChange={(e) => setSelectedMidiInputId(e.target.value)}
                className="px-2 py-1 text-xs rounded bg-[#151719] border border-[#32363A] text-[#E8E5DC]"
                aria-label="Web MIDI Input Device"
              >
                <option value="all">All Web MIDI Inputs</option>
                {midiInputs.map((inp) => (
                  <option key={inp.id} value={inp.id}>
                    {inp.name}
                  </option>
                ))}
              </select>
            )}
            <button
              type="button"
              onClick={() => setShowVirtualMidi((v) => !v)}
              className={`px-2.5 py-1 text-xs font-semibold rounded transition-colors ${
                showVirtualMidi
                  ? 'bg-[#F36A21] text-[#1A1D1F]'
                  : 'bg-[#25282A] hover:bg-[#34393E] text-[#D2D4D2]'
              }`}
            >
              Virtual MIDI
            </button>
          </div>

          {/* Scale selector 80%..200% */}
          <div className="flex items-center gap-1 ml-1 pl-2 border-l border-[#32363A]">
            {SCALE_OPTIONS.map((sc) => (
              <button
                key={sc}
                type="button"
                onClick={() => setScale(sc)}
                className={`px-2 py-1 text-xs font-mono rounded transition-colors ${
                  scale === sc
                    ? 'bg-[#E8E5DC] text-[#1A1D1F] font-bold'
                    : 'bg-[#25282A] text-[#A4A6A5] hover:text-[#F1EFE8]'
                }`}
              >
                {Math.round(sc * 100)}%
              </button>
            ))}
          </div>
        </div>
      </div>

      {audioError && driveMode === 'live' && (
        <div className="mb-3 px-3 py-1.5 rounded bg-[#3B1E1A] border border-[#D65745] text-xs text-[#F1EFE8]">
          Audio error: {audioError}
        </div>
      )}

      {webMidiError && (
        <div className="mb-3 px-3 py-1.5 rounded bg-[#2B2418] border border-[#F2AD42] text-xs text-[#F2D59B]">
          Web MIDI Preview: {webMidiError}
        </div>
      )}

      {/* Plugin Hardware Faceplate Canvas (1080x620 * scale) */}
      <div className="overflow-auto max-w-full rounded-xl shadow-[0_24px_60px_rgba(0,0,0,0.65)] border border-[#32363A]">
        <canvas
          ref={canvasRef}
          className={`block cursor-default ${SCALE_CANVAS_CLASSES[scale] ?? 'w-[1080px] h-[620px]'}`}
          onPointerDown={handlePointerDown}
          onPointerMove={handlePointerMove}
          onPointerUp={handlePointerUp}
          onPointerCancel={handlePointerCancel}
          onLostPointerCapture={handleLostPointerCapture}
          onPointerEnter={handlePointerEnter}
          onPointerLeave={handlePointerLeave}
          onContextMenu={(e) => e.preventDefault()}
        />
      </div>

      <div className="mt-3 text-[11px] text-[#8E9190] flex flex-wrap items-center justify-center gap-4">
        <span>
          Canvas: {Math.round(EDITOR_BASE_WIDTH * scale)} x {Math.round(EDITOR_BASE_HEIGHT * scale)} px ({Math.round(scale * 100)}%)
        </span>
        <span>
          Source: {driveMode === 'live' ? (audioReady ? 'Real Web AudioWorklet DSP' : 'Web AudioWorklet (click Play to start)') : 'Simulated Transport Clock'}
        </span>
        <span>
          Web MIDI Preview (browser-only; REAPER VST3 uses Steinberg IMidiMapping/IMidiLearn)
        </span>
      </div>

      {/* Clearly Separated Diagnostic Drawer: Virtual MIDI Controller & JSON Preset/Profile I/O */}
      {showVirtualMidi && (
        <div className="w-full max-w-[1080px] mt-4 p-4 rounded-lg bg-[#1D2023] border border-[#353A40] text-xs">
          <div className="flex flex-wrap items-center justify-between gap-2 pb-3 mb-3 border-b border-[#2F343A]">
            <div>
              <h2 className="text-xs font-bold tracking-wider uppercase text-[#F36A21]">
                Virtual MIDI Controller (Diagnostic Preview — External to Plugin Faceplate)
              </h2>
              <p className="text-[11px] text-[#9A9E9C] mt-0.5">
                Simulates USB-MIDI footswitches, expression pedal, CC knobs &amp; Program Change against the canonical M3.2 UI model. Does not replace real REAPER VST3 hardware validation.
              </p>
            </div>
            <div className="flex flex-wrap items-center gap-1.5">
              <button
                type="button"
                onClick={handleExportPreset}
                className="px-2 py-1 rounded bg-[#282C31] hover:bg-[#343940] text-[#E8E5DC] font-mono text-[11px]"
              >
                Export .morsepreset
              </button>
              <button
                type="button"
                onClick={() => presetFileInputRef.current?.click()}
                className="px-2 py-1 rounded bg-[#282C31] hover:bg-[#343940] text-[#E8E5DC] font-mono text-[11px]"
              >
                Import .morsepreset
              </button>
              <button
                type="button"
                onClick={handleExportMidiProfile}
                className="px-2 py-1 rounded bg-[#282C31] hover:bg-[#343940] text-[#E8E5DC] font-mono text-[11px]"
              >
                Export .morsemidi
              </button>
              <button
                type="button"
                onClick={() => midiFileInputRef.current?.click()}
                className="px-2 py-1 rounded bg-[#282C31] hover:bg-[#343940] text-[#E8E5DC] font-mono text-[11px]"
              >
                Import .morsemidi
              </button>
              <input
                ref={presetFileInputRef}
                type="file"
                accept=".morsepreset,.json"
                onChange={(e) => void handleImportPresetFile(e)}
                className="hidden"
              />
              <input
                ref={midiFileInputRef}
                type="file"
                accept=".morsemidi,.json"
                onChange={(e) => void handleImportMidiProfileFile(e)}
                className="hidden"
              />
            </div>
          </div>

          <div className="grid grid-cols-1 md:grid-cols-3 gap-4">
            {/* Column 1: General CC & Reserved CC Guard */}
            <div className="p-3 rounded bg-[#16181B] border border-[#2C3136] flex flex-col gap-2">
              <div className="font-semibold text-[#D6D8D6] uppercase tracking-wide text-[11px]">
                MIDI CC Transmitter
              </div>
              <div className="flex items-center gap-2">
                <label className="text-[#9A9E9C] w-12">CH</label>
                <input
                  type="number"
                  min={1}
                  max={16}
                  value={virtCh}
                  onChange={(e) => setVirtCh(Math.max(1, Math.min(16, Number(e.target.value) || 1)))}
                  className="w-16 px-2 py-1 rounded bg-[#23272C] border border-[#383D43] font-mono text-[#F1EFE8]"
                />
                <label className="text-[#9A9E9C] w-8 text-right">CC</label>
                <input
                  type="number"
                  min={0}
                  max={127}
                  value={virtCc}
                  onChange={(e) => setVirtCc(Math.max(0, Math.min(127, Number(e.target.value) || 0)))}
                  className="w-16 px-2 py-1 rounded bg-[#23272C] border border-[#383D43] font-mono text-[#F1EFE8]"
                />
              </div>
              <div className="flex items-center gap-2">
                <label className="text-[#9A9E9C] w-12">VAL</label>
                <input
                  type="range"
                  min={0}
                  max={127}
                  value={virtVal}
                  onChange={(e) => {
                    const v = Number(e.target.value);
                    setVirtVal(v);
                    sendVirtualCc(virtCc, v);
                  }}
                  className="flex-1 accent-[#F36A21]"
                />
                <span className="font-mono w-8 text-right">{virtVal}</span>
              </div>
              <div className="flex flex-wrap gap-1.5 mt-1">
                <button
                  type="button"
                  onClick={() => sendVirtualCc(virtCc, virtVal)}
                  className="px-2.5 py-1 rounded bg-[#F36A21] text-[#151719] font-semibold"
                >
                  Send CC
                </button>
                <button
                  type="button"
                  onClick={() => sendVirtualCc(120, 127)}
                  className="px-2 py-1 rounded bg-[#3B1E1A] border border-[#D65745] text-[#F1EFE8]"
                  title="Tests reserved CC 120..127 rejection in Learn and Router"
                >
                  Test Reserved CC 120
                </button>
              </div>
            </div>

            {/* Column 2: Expression Pedal (CC 11) & Footswitch Simulator */}
            <div className="p-3 rounded bg-[#16181B] border border-[#2C3136] flex flex-col gap-2">
              <div className="font-semibold text-[#D6D8D6] uppercase tracking-wide text-[11px]">
                Expression Pedal &amp; Footswitch
              </div>
              <div className="flex items-center gap-2">
                <span className="text-[#9A9E9C] w-20">EXPR CC11</span>
                <input
                  type="range"
                  min={0}
                  max={127}
                  value={virtExpr}
                  onChange={(e) => {
                    const v = Number(e.target.value);
                    setVirtExpr(v);
                    sendVirtualCc(11, v);
                  }}
                  className="flex-1 accent-[#72A875]"
                />
                <span className="font-mono w-8 text-right">{virtExpr}</span>
              </div>
              <div className="flex items-center gap-2 mt-1">
                <span className="text-[#9A9E9C] w-14">FS CC</span>
                <select
                  value={virtFootCc}
                  onChange={(e) => setVirtFootCc(Number(e.target.value))}
                  className="flex-1 px-2 py-1 rounded bg-[#23272C] border border-[#383D43] text-[#F1EFE8]"
                >
                  <option value={80}>CC 80 — Bypass Toggle</option>
                  <option value={81}>CC 81 — Bank A/B Toggle</option>
                  <option value={82}>CC 82 — Prev Preset</option>
                  <option value={83}>CC 83 — Next Preset</option>
                  <option value={88}>CC 88 — Tap Tempo</option>
                  <option value={89}>CC 89 — Restart Pattern</option>
                </select>
              </div>
              <div className="flex flex-wrap gap-1.5">
                <button
                  type="button"
                  onClick={() => sendVirtualCc(virtFootCc, 127)}
                  className="px-2.5 py-1 rounded bg-[#2A2E32] hover:bg-[#3A4046] text-[#F1EFE8] font-semibold"
                >
                  Press (127)
                </button>
                <button
                  type="button"
                  onClick={() => sendVirtualCc(virtFootCc, 0)}
                  className="px-2.5 py-1 rounded bg-[#23272B] hover:bg-[#31363C] text-[#B8BCB9]"
                >
                  Release (0)
                </button>
                <button
                  type="button"
                  onClick={sendVirtualDuplicateBurst}
                  className="px-2 py-1 rounded bg-[#252B32] border border-[#47607A] text-[#C8DEF5]"
                  title="Sends 127, 127, 127, 0 to verify duplicate-message deduplication"
                >
                  Dup 127x3
                </button>
              </div>
            </div>

            {/* Column 3: Program Change & Built-in Profiles */}
            <div className="p-3 rounded bg-[#16181B] border border-[#2C3136] flex flex-col gap-2">
              <div className="font-semibold text-[#D6D8D6] uppercase tracking-wide text-[11px]">
                Program Change &amp; Profiles
              </div>
              <div className="flex items-center gap-1.5">
                <label className="text-[#9A9E9C] w-10">PGM</label>
                <input
                  type="number"
                  min={0}
                  max={127}
                  value={virtPgm}
                  onChange={(e) => setVirtPgm(Math.max(0, Math.min(127, Number(e.target.value) || 0)))}
                  className="w-16 px-2 py-1 rounded bg-[#23272C] border border-[#383D43] font-mono text-[#F1EFE8]"
                />
                <button
                  type="button"
                  onClick={() => sendVirtualProgramChange(virtPgm)}
                  className="px-2.5 py-1 rounded bg-[#2A2E32] hover:bg-[#3A4046] text-[#F1EFE8] font-semibold"
                >
                  Send PC
                </button>
                <button
                  type="button"
                  onClick={() => sendVirtualProgramChange(16)}
                  className="px-2 py-1 rounded bg-[#2B2418] border border-[#8A6D3B] text-[#F2D59B]"
                  title="Tests out-of-range Program Change 16 (ignored safely)"
                >
                  Test PC 16
                </button>
              </div>
              <div className="flex flex-wrap gap-1 mt-1">
                {[
                  MIDI_PROFILE_EMPTY,
                  MIDI_PROFILE_DEFAULT,
                  MIDI_PROFILE_TWO_FOOT,
                  MIDI_PROFILE_FOUR_FOOT,
                  MIDI_PROFILE_EXPRESSION,
                  MIDI_PROFILE_KEYBOARD,
                ].map((pid) => (
                  <button
                    key={pid}
                    type="button"
                    onClick={() => handleSelectProfile(pid)}
                    className={`px-2 py-1 rounded text-[10px] font-semibold ${
                      activeProfileUi === pid
                        ? 'bg-[#F36A21] text-[#151719]'
                        : 'bg-[#25282A] text-[#B0B3B1] hover:text-[#F1EFE8]'
                    }`}
                  >
                    {getMidiProfileName(pid)}
                  </button>
                ))}
              </div>
            </div>
          </div>

          <div className="mt-3 pt-2 border-t border-[#2C3136] font-mono text-[11px] text-[#A4A8A6]">
            {virtLog}
          </div>
        </div>
      )}
    </div>
  );
};

export default NativeEditorPreview;
