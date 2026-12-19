import React, { useEffect, useRef, useState } from 'react';
import {
  AlertTriangle,
  Headphones,
  Mic,
  MicOff,
  Pause,
  Play,
  Repeat,
  Square,
  Upload,
} from 'lucide-react';
import { AudioFileMetadata } from '../audio/AudioFilePlayer';
import { AudioInputDevice, LiveChannelMode } from '../audio/AudioInput';
import { AudioSourceType } from '../audio/AudioRouting';
import {
  SYNTH_CHORDS,
  SYNTH_TIMBRES,
  SynthChord,
  SynthTimbre,
} from '../audio/DemoSynth';

export interface AudioSourcePanelProps {
  source: AudioSourceType;
  // Demo Synth
  synthTimbre: SynthTimbre;
  synthChord: SynthChord;
  synthHold: boolean;
  synthAutoProgression: boolean;
  onChangeSynthTimbre: (t: SynthTimbre) => void;
  onChangeSynthChord: (c: SynthChord) => void;
  onToggleSynthHold: () => void;
  onToggleSynthAutoProgression: () => void;
  // Audio File
  fileMetadata: AudioFileMetadata | null;
  filePlaying: boolean;
  fileLoop: boolean;
  fileGain: number;
  fileError: string | null;
  restartPatternOnFilePlay: boolean;
  getFilePosition: () => number;
  onLoadAudioFile: (file: File) => void;
  onFilePlayPause: () => void;
  onFileStop: () => void;
  onFileSeek: (posSec: number) => void;
  onToggleFileLoop: () => void;
  onChangeFileGain: (gain: number) => void;
  onToggleRestartPatternOnFilePlay: () => void;
  // Live Input
  liveActive: boolean;
  liveMonitoring: boolean;
  liveChannelMode: LiveChannelMode;
  liveDevices: AudioInputDevice[];
  liveSelectedDeviceId: string;
  liveGain: number;
  liveError: string | null;
  onToggleLiveInput: () => void;
  onSelectLiveDevice: (deviceId: string) => void;
  onToggleLiveMonitoring: () => void;
  onChangeLiveChannelMode: (mode: LiveChannelMode) => void;
  onChangeLiveGain: (gain: number) => void;
}

function formatTime(sec: number): string {
  if (!Number.isFinite(sec) || sec < 0) return '0:00';
  const mins = Math.floor(sec / 60);
  const rem = Math.floor(sec % 60);
  return `${mins}:${rem.toString().padStart(2, '0')}`;
}

export const AudioSourcePanel: React.FC<AudioSourcePanelProps> = ({
  source,
  synthTimbre,
  synthChord,
  synthHold,
  synthAutoProgression,
  onChangeSynthTimbre,
  onChangeSynthChord,
  onToggleSynthHold,
  onToggleSynthAutoProgression,
  fileMetadata,
  filePlaying,
  fileLoop,
  fileGain,
  fileError,
  restartPatternOnFilePlay,
  getFilePosition,
  onLoadAudioFile,
  onFilePlayPause,
  onFileStop,
  onFileSeek,
  onToggleFileLoop,
  onChangeFileGain,
  onToggleRestartPatternOnFilePlay,
  liveActive,
  liveMonitoring,
  liveChannelMode,
  liveDevices,
  liveSelectedDeviceId,
  liveGain,
  liveError,
  onToggleLiveInput,
  onSelectLiveDevice,
  onToggleLiveMonitoring,
  onChangeLiveChannelMode,
  onChangeLiveGain,
}) => {
  const fileInputRef = useRef<HTMLInputElement | null>(null);
  const waveCanvasRef = useRef<HTMLCanvasElement | null>(null);
  const [dragOver, setDragOver] = useState(false);
  const [displayPos, setDisplayPos] = useState(0);

  // Waveform display + live playback scrubber for Audio File source
  useEffect(() => {
    if (source !== 'file' || !fileMetadata) return;
    let rafId = 0;

    const drawWave = () => {
      const pos = getFilePosition();
      setDisplayPos(pos);

      const canvas = waveCanvasRef.current;
      if (canvas) {
        const ctx = canvas.getContext('2d');
        if (ctx) {
          const w = canvas.width;
          const h = canvas.height;
          ctx.fillStyle = '#141615';
          ctx.fillRect(0, 0, w, h);

          const peaks = fileMetadata.peaks;
          const barW = w / peaks.length;
          const progressX =
            fileMetadata.duration > 0 ? (pos / fileMetadata.duration) * w : 0;

          for (let i = 0; i < peaks.length; i++) {
            const amp = Math.max(0.05, Math.min(1, peaks[i]));
            const barH = amp * (h - 6);
            const x = i * barW;
            const y = (h - barH) / 2;
            ctx.fillStyle = x <= progressX ? '#F27332' : '#575953';
            ctx.fillRect(x, y, Math.max(1, barW - 0.6), barH);
          }

          // Playhead hairline
          ctx.fillStyle = '#FFFFFF';
          ctx.fillRect(Math.min(w - 2, progressX), 0, 1.5, h);
        }
      }
      rafId = requestAnimationFrame(drawWave);
    };

    rafId = requestAnimationFrame(drawWave);
    return () => cancelAnimationFrame(rafId);
  }, [source, fileMetadata, getFilePosition]);

  const handleDrop = (e: React.DragEvent) => {
    e.preventDefault();
    setDragOver(false);
    const file = e.dataTransfer.files?.[0];
    if (file) onLoadAudioFile(file);
  };

  if (source === 'synth') {
    return (
      <div className="bg-[#2B2C2A] border-b border-[#1A1B1A] px-4 py-2 flex flex-wrap items-center justify-between gap-3 text-[#E9E7DF]">
        <div className="flex flex-wrap items-center gap-3">
          <span className="morse-silkscreen text-[10px] text-[#FFB45C]">
            INTERNAL DEMO SYNTH
          </span>

          {/* Timbres */}
          <div className="inline-flex bg-[#191B1A] border border-[#3B3D3A] rounded-[2px] p-0.5">
            {SYNTH_TIMBRES.map((t) => (
              <button
                key={t.id}
                type="button"
                onClick={() => onChangeSynthTimbre(t.id)}
                className={`px-2 py-0.5 text-[10px] morse-silkscreen rounded-[1px] transition-colors whitespace-nowrap ${
                  synthTimbre === t.id
                    ? 'bg-[#F27332] text-[#171918]'
                    : 'text-[#A6A79F] hover:text-[#E9E7DF]'
                }`}
              >
                {t.label}
              </button>
            ))}
          </div>

          {/* Chords */}
          <div className="inline-flex bg-[#191B1A] border border-[#3B3D3A] rounded-[2px] p-0.5">
            {SYNTH_CHORDS.map((ch) => (
              <button
                key={ch}
                type="button"
                onClick={() => onChangeSynthChord(ch)}
                className={`px-2 py-0.5 text-[10px] font-mono-num rounded-[1px] transition-colors ${
                  synthChord === ch
                    ? 'bg-[#E9E7DF] text-[#171918] font-semibold'
                    : 'text-[#A6A79F] hover:text-[#E9E7DF]'
                }`}
              >
                {ch}
              </button>
            ))}
          </div>
        </div>

        {/* HOLD + Clock-Synced Auto Progression */}
        <div className="flex items-center gap-2">
          <button
            type="button"
            onClick={onToggleSynthHold}
            className={`px-3 py-1 text-[10px] morse-silkscreen rounded-[2px] border transition-colors whitespace-nowrap ${
              synthHold
                ? 'bg-[#F27332] border-[#FF914D] text-[#171918] shadow-[0_0_8px_rgba(242,115,50,0.4)]'
                : 'morse-dark-btn text-[#E9E7DF]'
            }`}
          >
            {synthHold ? '● HOLD ON' : '○ HOLD'}
          </button>

          <button
            type="button"
            onClick={onToggleSynthAutoProgression}
            title="Automatically cycle Am7 → Fmaj7 → Cmaj7 → Gmaj7 synced to each pattern cycle"
            className={`px-2.5 py-1 text-[10px] morse-silkscreen rounded-[2px] border transition-colors whitespace-nowrap ${
              synthAutoProgression
                ? 'bg-[#FFB45C] border-[#FFB45C] text-[#171918]'
                : 'morse-dark-btn text-[#A6A79F]'
            }`}
          >
            AUTO PROGRESSION
          </button>
        </div>
      </div>
    );
  }

  if (source === 'file') {
    return (
      <div
        onDragOver={(e) => {
          e.preventDefault();
          setDragOver(true);
        }}
        onDragLeave={() => setDragOver(false)}
        onDrop={handleDrop}
        className={`bg-[#2B2C2A] border-b border-[#1A1B1A] px-4 py-2.5 text-[#E9E7DF] transition-colors ${
          dragOver ? 'ring-2 ring-inset ring-[#F27332] bg-[#332E29]' : ''
        }`}
      >
        <div className="flex flex-wrap items-center justify-between gap-3">
          <div className="flex items-center gap-2">
            <span className="morse-silkscreen text-[10px] text-[#FFB45C]">
              AUDIO FILE PLAYER
            </span>
            <button
              type="button"
              onClick={() => fileInputRef.current?.click()}
              className="morse-dark-btn px-2.5 py-1 text-[10px] morse-silkscreen text-[#E9E7DF] rounded-[2px] flex items-center gap-1.5"
            >
              <Upload className="w-3 h-3 text-[#F27332]" /> LOAD WAV / MP3
            </button>
            <input
              ref={fileInputRef}
              type="file"
              accept="audio/*,.wav,.mp3,.ogg,.flac,.m4a"
              onChange={(e) => {
                const f = e.target.files?.[0];
                if (f) onLoadAudioFile(f);
                e.target.value = '';
              }}
              className="hidden"
            />
            {fileMetadata ? (
              <span className="font-mono-num text-[11px] text-[#E9E7DF] max-w-[200px] truncate">
                {fileMetadata.name}
              </span>
            ) : (
              <span className="text-[11px] text-[#9A9C94]">
                Drop a WAV, MP3, or OGG file anywhere in this bar
              </span>
            )}
          </div>

          {fileMetadata && (
            <div className="flex flex-wrap items-center gap-2">
              <button
                type="button"
                onClick={onFilePlayPause}
                className={`px-2.5 py-1 text-[10px] morse-silkscreen rounded-[2px] border flex items-center gap-1 ${
                  filePlaying
                    ? 'bg-[#F27332] border-[#FF914D] text-[#171918]'
                    : 'morse-dark-btn text-[#E9E7DF]'
                }`}
              >
                {filePlaying ? (
                  <>
                    <Pause className="w-3 h-3 fill-current" /> PAUSE
                  </>
                ) : (
                  <>
                    <Play className="w-3 h-3 fill-current" /> PLAY FILE
                  </>
                )}
              </button>

              <button
                type="button"
                onClick={onFileStop}
                className="morse-dark-btn p-1.5 rounded-[2px] text-[#E9E7DF]"
                title="Stop audio file"
              >
                <Square className="w-3 h-3 fill-current" />
              </button>

              <button
                type="button"
                onClick={onToggleFileLoop}
                className={`px-2 py-1 text-[10px] morse-silkscreen rounded-[2px] border flex items-center gap-1 ${
                  fileLoop
                    ? 'bg-[#FFB45C] border-[#FFB45C] text-[#171918]'
                    : 'morse-dark-btn text-[#A6A79F]'
                }`}
              >
                <Repeat className="w-3 h-3" /> LOOP
              </button>

              <button
                type="button"
                onClick={onToggleRestartPatternOnFilePlay}
                title="Restart MORSE rhythmic pattern when file playback begins"
                className={`px-2 py-1 text-[10px] morse-silkscreen rounded-[2px] border whitespace-nowrap ${
                  restartPatternOnFilePlay
                    ? 'bg-[#3D362D] border-[#F27332] text-[#FFB45C]'
                    : 'morse-dark-btn text-[#A6A79F]'
                }`}
              >
                SYNC START
              </button>

              <label className="flex items-center gap-1.5 text-[10px] font-mono-num text-[#A6A79F]">
                VOL
                <input
                  type="range"
                  min={0}
                  max={150}
                  value={Math.round(fileGain * 100)}
                  onChange={(e) => onChangeFileGain(Number(e.target.value) / 100)}
                  className="w-16 accent-[#F27332]"
                />
              </label>

              <span className="font-mono-num text-[11px] text-[#A6A79F]">
                {formatTime(displayPos)} / {formatTime(fileMetadata.duration)}
              </span>
            </div>
          )}
        </div>

        {fileMetadata && (
          <div className="mt-2">
            <canvas
              ref={waveCanvasRef}
              width={640}
              height={34}
              onClick={(e) => {
                const rect = e.currentTarget.getBoundingClientRect();
                const frac = Math.max(0, Math.min(1, (e.clientX - rect.left) / rect.width));
                onFileSeek(frac * fileMetadata.duration);
              }}
              title="Click waveform to seek"
              className="w-full h-[34px] rounded-[2px] border border-[#3B3D3A] cursor-pointer block"
            />
          </div>
        )}

        {fileError && (
          <div className="mt-2 text-[11px] text-[#F2A096] bg-[#361F1D] border border-[#6E342E] rounded-[2px] px-2.5 py-1.5">
            {fileError}
          </div>
        )}
      </div>
    );
  }

  // Live Input Source Panel
  return (
    <div className="bg-[#2B2C2A] border-b border-[#1A1B1A] px-4 py-2.5 text-[#E9E7DF]">
      <div className="flex flex-wrap items-center justify-between gap-3">
        <div className="flex flex-wrap items-center gap-2.5">
          <span className="morse-silkscreen text-[10px] text-[#FFB45C]">
            LIVE INSTRUMENT / MIC INPUT
          </span>

          <button
            type="button"
            onClick={onToggleLiveInput}
            className={`px-3 py-1 text-[10px] morse-silkscreen rounded-[2px] border flex items-center gap-1.5 ${
              liveActive
                ? 'bg-[#F27332] border-[#FF914D] text-[#171918]'
                : 'morse-dark-btn text-[#E9E7DF]'
            }`}
          >
            {liveActive ? (
              <>
                <Mic className="w-3.5 h-3.5" /> DISABLE INPUT
              </>
            ) : (
              <>
                <MicOff className="w-3.5 h-3.5" /> ENABLE INPUT
              </>
            )}
          </button>

          <select
            value={liveSelectedDeviceId}
            onChange={(e) => onSelectLiveDevice(e.target.value)}
            aria-label="Audio input device"
            className="bg-[#171918] border border-[#3B3D3A] rounded-[2px] px-2 py-1 text-[11px] font-mono-num text-[#E9E7DF] max-w-[220px] outline-none"
          >
            <option value="">Default Audio Interface</option>
            {liveDevices.map((dev) => (
              <option key={dev.deviceId} value={dev.deviceId}>
                {dev.label}
              </option>
            ))}
          </select>

          {/* Channel selection */}
          <div className="inline-flex bg-[#171918] border border-[#3B3D3A] rounded-[2px] p-0.5">
            {(
              [
                { id: 'mono-left', label: 'MONO IN 1' },
                { id: 'mono-right', label: 'MONO IN 2' },
                { id: 'stereo', label: 'STEREO 1/2' },
              ] as const
            ).map((ch) => (
              <button
                key={ch.id}
                type="button"
                onClick={() => onChangeLiveChannelMode(ch.id)}
                className={`px-2 py-0.5 text-[10px] morse-silkscreen rounded-[1px] ${
                  liveChannelMode === ch.id
                    ? 'bg-[#F27332] text-[#171918]'
                    : 'text-[#A6A79F] hover:text-[#E9E7DF]'
                }`}
              >
                {ch.label}
              </button>
            ))}
          </div>
        </div>

        <div className="flex flex-wrap items-center gap-3">
          <label className="flex items-center gap-1.5 text-[10px] font-mono-num text-[#A6A79F]">
            TRIM
            <input
              type="range"
              min={0}
              max={200}
              value={Math.round(liveGain * 100)}
              onChange={(e) => onChangeLiveGain(Number(e.target.value) / 100)}
              className="w-16 accent-[#F27332]"
            />
          </label>

          <button
            type="button"
            disabled={!liveActive}
            onClick={onToggleLiveMonitoring}
            title="Enable live audio monitoring through MORSE (use headphones to prevent feedback)"
            className={`px-2.5 py-1 text-[10px] morse-silkscreen rounded-[2px] border flex items-center gap-1.5 disabled:opacity-40 ${
              liveMonitoring
                ? 'bg-[#FFB45C] border-[#FFB45C] text-[#171918]'
                : 'morse-dark-btn text-[#E9E7DF]'
            }`}
          >
            <Headphones className="w-3.5 h-3.5" />
            {liveMonitoring ? 'MONITOR ON' : 'MONITOR OFF'}
          </button>
        </div>
      </div>

      <div className="mt-1.5 flex items-center gap-2 text-[11px] text-[#A6A79F]">
        <AlertTriangle className="w-3.5 h-3.5 text-[#FFB45C] shrink-0" />
        <span>
          Monitoring starts muted to prevent acoustic feedback. Use headphones or a direct audio interface before enabling Monitor.
        </span>
      </div>

      {liveError && (
        <div className="mt-2 text-[11px] text-[#F2A096] bg-[#361F1D] border border-[#6E342E] rounded-[2px] px-2.5 py-1.5">
          {liveError}
        </div>
      )}
    </div>
  );
};
