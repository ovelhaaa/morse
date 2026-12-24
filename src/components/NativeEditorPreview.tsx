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
import {
  DEFAULT_INITIAL_PRESET_INDEX,
  FACTORY_PRESETS,
} from '../presets/factoryPresets';
import {
  MorseMiniState,
  OVERLAY_NONE,
  VST3_PARAM_ATTACK_MS,
  VST3_PARAM_BPM,
  VST3_PARAM_CHAIN,
  VST3_PARAM_DEPTH,
  VST3_PARAM_DIVISION,
  VST3_PARAM_FACTORY_PRESET,
  VST3_PARAM_GATE,
  VST3_PARAM_MIX,
  VST3_PARAM_OUTPUT_DB,
  VST3_PARAM_QUANTIZE,
  VST3_PARAM_RELEASE_MS,
  VST3_PARAM_SHAPE,
  VST3_PARAM_STEPS,
  VST3_PARAM_STEREO_MODE,
  VST3_PARAM_STEREO_OFFSET,
  VST3_PARAM_SWING,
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
  UI_EVENT_SELECT_BANK,
  UI_EVENT_SELECT_PRESET,
  UI_EVENT_SET_PARAM_INSTANT,
  UI_EVENT_STEP_EDIT,
} from '../../experiments/geastack-ui/src/geapanel/UiEvents';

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

function syncFactoryPresetToUiState(uiState: MorseMiniState, presetIdx: number): void {
  const safeIdx = Math.max(0, Math.min(FACTORY_PRESETS.length - 1, presetIdx));
  const preset = FACTORY_PRESETS[safeIdx];
  const p = preset.params;

  uiState.setHostParameter(VST3_PARAM_BPM, (p.bpm - 30) / 270);
  uiState.setHostParameter(VST3_PARAM_DIVISION, Math.max(0, ['1/1','1/2','1/4','1/8','1/16','1/32','1/64','1/4T','1/8T','1/16T','1/32T','1/4D','1/8D','1/16D'].indexOf(p.division)) / 13);
  uiState.setHostParameter(VST3_PARAM_STEPS, (p.length - 1) / 31);
  uiState.setHostParameter(VST3_PARAM_SWING, (p.swing - 0.5) / 0.25);
  uiState.setHostParameter(VST3_PARAM_GATE, (p.gate - 0.01) / 0.99);
  uiState.setHostParameter(VST3_PARAM_ATTACK_MS, Math.log(p.attackMs / 0.1) / Math.log(150 / 0.1));
  uiState.setHostParameter(VST3_PARAM_RELEASE_MS, Math.log(p.releaseMs / 0.1) / Math.log(250 / 0.1));
  uiState.setHostParameter(VST3_PARAM_DEPTH, p.depth);
  uiState.setHostParameter(VST3_PARAM_SHAPE, Math.max(0, SHAPE_NAMES.indexOf(p.shape)) / 3);
  uiState.setHostParameter(VST3_PARAM_MIX, p.mix);
  uiState.setHostParameter(VST3_PARAM_OUTPUT_DB, (p.outputDb + 24) / 36);
  uiState.setHostParameter(VST3_PARAM_STEREO_MODE, Math.max(0, STEREO_NAMES.indexOf(p.stereoMode)) / 3);
  uiState.setHostParameter(VST3_PARAM_STEREO_OFFSET, p.stereoOffset / 31);
  uiState.setHostParameter(VST3_PARAM_CHAIN, Math.max(0, ['A','B','AB','AABB','AAAB','ABBA'].indexOf(p.chainMode)) / 5);
  uiState.setHostParameter(VST3_PARAM_QUANTIZE, p.quantizeBankSwitch ? 1 : 0);
  uiState.setHostParameter(VST3_PARAM_FACTORY_PRESET, safeIdx / 15);

  const syncArr = (bank: number, ch: number, steps: Step[]) => {
    for (let i = 0; i < 32; i++) {
      const s = steps[i];
      if (!s) continue;
      uiState.syncStepRaw(
        bank,
        ch,
        i,
        s.enabled ? 1 : 0,
        s.tieToNext ? 1 : 0,
        s.ratchet,
        s.level,
        s.gateOverride === null ? -1 : s.gateOverride
      );
    }
  };
  syncArr(0, 0, preset.patterns.A.L);
  syncArr(0, 1, preset.patterns.A.R);
  syncArr(1, 0, preset.patterns.B.L);
  syncArr(1, 1, preset.patterns.B.R);
}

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

export const NativeEditorPreview: React.FC = () => {
  const canvasRef = useRef<HTMLCanvasElement | null>(null);
  const uiStateRef = useRef<MorseMiniState | null>(null);
  const controllerRef = useRef<MorseMiniController | null>(null);
  const rendererRef = useRef<MorseMiniRenderer | null>(null);
  const cmdBufRef = useRef<RenderCommandBuffer | null>(null);

  const [scale, setScale] = useState<number>(1.0);
  const [driveMode, setDriveMode] = useState<'simulated' | 'live'>('live');
  const [isPlaying, setIsPlaying] = useState<boolean>(false);
  const [synthHold, setSynthHold] = useState<boolean>(false);
  const [audioReady, setAudioReady] = useState<boolean>(false);
  const [audioError, setAudioError] = useState<string | null>(null);

  const simPhaseRef = useRef<number>(0);
  const simLastMsRef = useRef<number>(0);
  const simPlayingRef = useRef<boolean>(true);
  const driveModeRef = useRef<'simulated' | 'live'>(driveMode);
  driveModeRef.current = driveMode;

  if (!uiStateRef.current) {
    const s = new MorseMiniState();
    syncFactoryPresetToUiState(s, DEFAULT_INITIAL_PRESET_INDEX);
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

  const drainUiEventsToAudio = useCallback(() => {
    const uiState = uiStateRef.current;
    if (!uiState) return;
    const q = uiState.events;
    if (q.count === 0) return;

    let paramsDirty = false;
    let presetSelected = -1;
    let bankSelected = -1;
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
      }
    }
    q.clear();

    if (presetSelected >= 0) {
      syncFactoryPresetToUiState(uiState, presetSelected);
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

  // Window blur (capture safety) & overlay-only keyboard forwarding (Direct Numeric Edit / Esc)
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

  // Attach non-passive wheel listener to prevent page scroll while adjusting knobs/divisions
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
    // P0 Safety Fix (M3.1): explicit onPointerLeave() — NEVER inject (-1000, -1000)!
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
            MORSE M3.1 Native Editor Preview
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

          {/* Scale selector 80%..200% */}
          <div className="flex items-center gap-1 ml-2 pl-2 border-l border-[#32363A]">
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

      <div className="mt-3 text-[11px] text-[#8E9190] flex flex-wrap items-center gap-4">
        <span>
          Canvas: {Math.round(EDITOR_BASE_WIDTH * scale)} x {Math.round(EDITOR_BASE_HEIGHT * scale)} px ({Math.round(scale * 100)}%)
        </span>
        <span>
          Source: {driveMode === 'live' ? (audioReady ? 'Real Web AudioWorklet DSP' : 'Web AudioWorklet (click Play to start)') : 'Simulated Transport Clock'}
        </span>
        <span>
          Click Value for Numeric Edit | EUCLID / MUTATE / SELECT in Toolbar | Right-Click Step for Inspector | Shift+Drag for 4x Fine
        </span>
      </div>
    </div>
  );
};

export default NativeEditorPreview;
