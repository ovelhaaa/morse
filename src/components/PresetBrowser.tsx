import React, { useRef, useState } from 'react';
import {
  ChevronLeft,
  ChevronRight,
  Copy,
  Download,
  Lock,
  Save,
  Trash2,
  Unlock,
  Upload,
} from 'lucide-react';
import { MorsePreset } from '../presets/factoryPresets';

export interface PresetBrowserProps {
  presets: readonly MorsePreset[];
  activePresetId: string;
  isDirty: boolean;
  bpmLock: boolean;
  onToggleBpmLock: () => void;
  onSelectPreset: (id: string) => void;
  onPrevPreset: () => void;
  onNextPreset: () => void;
  onSaveUserPreset: (name: string) => void;
  onRenameUserPreset: (id: string, newName: string) => void;
  onDuplicatePreset: () => void;
  onDeleteUserPreset: (id: string) => void;
  onExportCurrentPreset: () => void;
  onExportBank: () => void;
  onImportJsonText: (json: string) => void;
  importError: string | null;
}

export const PresetBrowser: React.FC<PresetBrowserProps> = ({
  presets,
  activePresetId,
  isDirty,
  bpmLock,
  onToggleBpmLock,
  onSelectPreset,
  onPrevPreset,
  onNextPreset,
  onSaveUserPreset,
  onRenameUserPreset,
  onDuplicatePreset,
  onDeleteUserPreset,
  onExportCurrentPreset,
  onExportBank,
  onImportJsonText,
  importError,
}) => {
  const [showManage, setShowManage] = useState(false);
  const [saveName, setSaveName] = useState('');
  const [renameMode, setRenameMode] = useState(false);
  const fileInputRef = useRef<HTMLInputElement | null>(null);

  const activePreset =
    presets.find((p) => p.id === activePresetId) ?? presets[0];

  const handleOpenSave = () => {
    setSaveName(
      activePreset && !activePreset.isFactory
        ? activePreset.name
        : `${activePreset?.name.replace(/^\d+\.\s*/, '') ?? 'CUSTOM'} USER`
    );
    setRenameMode(false);
    setShowManage((prev) => !prev);
  };

  const handleFileChange = async (e: React.ChangeEvent<HTMLInputElement>) => {
    const file = e.target.files?.[0];
    if (!file) return;
    const text = await file.text();
    onImportJsonText(text);
    e.target.value = '';
  };

  return (
    <div className="relative flex items-center gap-1.5">
      {/* Prev / Select / Next */}
      <button
        type="button"
        onClick={onPrevPreset}
        title="Previous preset"
        className="morse-hardware-btn p-1.5 rounded-[2px] text-[#272825]"
        aria-label="Previous preset"
      >
        <ChevronLeft className="w-4 h-4" />
      </button>

      <div className="relative flex items-center bg-[#171918] border border-[#3B3D39] rounded-[2px] px-2.5 py-1 min-w-[200px] sm:min-w-[248px]">
        <select
          value={activePreset?.id ?? ''}
          onChange={(e) => onSelectPreset(e.target.value)}
          aria-label="Select preset"
          className="w-full bg-transparent text-[#E9E7DF] font-mono-num text-[12px] outline-none cursor-pointer pr-4 truncate"
        >
          <optgroup label="Factory Presets" className="bg-[#1D1F1E] text-[#E9E7DF]">
            {presets
              .filter((p) => p.isFactory)
              .map((p) => (
                <option key={p.id} value={p.id}>
                  {p.name}
                </option>
              ))}
          </optgroup>
          {presets.some((p) => !p.isFactory) && (
            <optgroup label="User Presets" className="bg-[#1D1F1E] text-[#FFB45C]">
              {presets
                .filter((p) => !p.isFactory)
                .map((p) => (
                  <option key={p.id} value={p.id}>
                    ★ {p.name}
                  </option>
                ))}
            </optgroup>
          )}
        </select>
        {isDirty && (
          <span
            title="Modified from saved preset"
            className="ml-1 text-[#F27332] font-mono-num text-xs shrink-0"
          >
            *
          </span>
        )}
      </div>

      <button
        type="button"
        onClick={onNextPreset}
        title="Next preset"
        className="morse-hardware-btn p-1.5 rounded-[2px] text-[#272825]"
        aria-label="Next preset"
      >
        <ChevronRight className="w-4 h-4" />
      </button>

      {/* BPM Lock Toggle */}
      <button
        type="button"
        onClick={onToggleBpmLock}
        title={
          bpmLock
            ? 'BPM Lock ON — Tempo stays fixed when switching presets'
            : 'BPM Lock OFF — Presets recall their stored tempo'
        }
        className={`px-2 py-1.5 rounded-[2px] border text-[10px] morse-silkscreen flex items-center gap-1 whitespace-nowrap transition-colors ${
          bpmLock
            ? 'bg-[#242524] border-[#F27332] text-[#FF914D]'
            : 'morse-hardware-btn text-[#4C4D48]'
        }`}
      >
        {bpmLock ? <Lock className="w-3 h-3" /> : <Unlock className="w-3 h-3" />}
        BPM
      </button>

      {/* Save / Preset Manager Popover Button */}
      <button
        type="button"
        onClick={handleOpenSave}
        title="Save, rename, import, or export presets"
        className={`px-2.5 py-1.5 rounded-[2px] border text-[10px] morse-silkscreen flex items-center gap-1 whitespace-nowrap transition-colors ${
          showManage
            ? 'bg-[#F27332] border-[#C9551B] text-[#171918]'
            : 'morse-hardware-btn text-[#272825]'
        }`}
      >
        <Save className="w-3.5 h-3.5" /> SAVE
      </button>

      {/* Preset Management Popover */}
      {showManage && (
        <div className="absolute right-0 top-full mt-2 z-50 w-[310px] bg-[#242524] border border-[#454743] rounded-[3px] shadow-2xl p-3 text-[#E9E7DF]">
          <div className="flex items-center justify-between mb-2 pb-1.5 border-b border-[#343633]">
            <span className="morse-silkscreen text-[11px] text-[#FFB45C]">
              PRESET MANAGER
            </span>
            <button
              type="button"
              onClick={() => setShowManage(false)}
              className="text-xs text-[#A6A79F] hover:text-white"
            >
              ✕
            </button>
          </div>

          {activePreset?.description && (
            <p className="text-[11px] text-[#A6A79F] mb-2.5 leading-snug">
              {activePreset.description}
            </p>
          )}

          {/* Save New / Rename form */}
          <div className="flex gap-1.5 mb-2.5">
            <input
              type="text"
              value={saveName}
              onChange={(e) => setSaveName(e.target.value)}
              placeholder="Preset name..."
              maxLength={48}
              className="flex-1 bg-[#171918] border border-[#3E403C] rounded-[2px] px-2 py-1 text-xs font-mono-num text-[#E9E7DF] outline-none focus:border-[#F27332]"
            />
            <button
              type="button"
              onClick={() => {
                if (!saveName.trim()) return;
                if (renameMode && activePreset && !activePreset.isFactory) {
                  onRenameUserPreset(activePreset.id, saveName.trim());
                  setRenameMode(false);
                } else {
                  onSaveUserPreset(saveName.trim());
                }
                setShowManage(false);
              }}
              className="px-2.5 py-1 bg-[#F27332] hover:bg-[#FF914D] text-[#171918] text-[10px] morse-silkscreen rounded-[2px]"
            >
              {renameMode ? 'RENAME' : 'STORE'}
            </button>
          </div>

          {/* Preset actions */}
          <div className="grid grid-cols-2 gap-1.5 mb-2.5">
            <button
              type="button"
              onClick={() => {
                onDuplicatePreset();
                setShowManage(false);
              }}
              className="morse-dark-btn px-2 py-1.5 text-[10px] morse-silkscreen text-[#E9E7DF] rounded-[2px] flex items-center justify-center gap-1"
            >
              <Copy className="w-3 h-3" /> DUPLICATE
            </button>

            <button
              type="button"
              disabled={!activePreset || activePreset.isFactory}
              onClick={() => {
                if (activePreset && !activePreset.isFactory) {
                  setSaveName(activePreset.name);
                  setRenameMode(true);
                }
              }}
              className="morse-dark-btn px-2 py-1.5 text-[10px] morse-silkscreen text-[#E9E7DF] rounded-[2px] disabled:opacity-35"
            >
              RENAME USER
            </button>

            <button
              type="button"
              onClick={onExportCurrentPreset}
              className="morse-dark-btn px-2 py-1.5 text-[10px] morse-silkscreen text-[#E9E7DF] rounded-[2px] flex items-center justify-center gap-1"
            >
              <Download className="w-3 h-3" /> EXPORT JSON
            </button>

            <button
              type="button"
              onClick={onExportBank}
              className="morse-dark-btn px-2 py-1.5 text-[10px] morse-silkscreen text-[#E9E7DF] rounded-[2px] flex items-center justify-center gap-1"
            >
              <Download className="w-3 h-3" /> EXPORT BANK
            </button>

            <button
              type="button"
              onClick={() => fileInputRef.current?.click()}
              className="morse-dark-btn px-2 py-1.5 text-[10px] morse-silkscreen text-[#FFB45C] rounded-[2px] flex items-center justify-center gap-1 col-span-2"
            >
              <Upload className="w-3 h-3" /> IMPORT PRESET / BANK JSON
            </button>

            {activePreset && !activePreset.isFactory && (
              <button
                type="button"
                onClick={() => {
                  onDeleteUserPreset(activePreset.id);
                  setShowManage(false);
                }}
                className="px-2 py-1.5 text-[10px] morse-silkscreen bg-[#3A2220] hover:bg-[#4F2926] border border-[#6E342E] text-[#F2A096] rounded-[2px] flex items-center justify-center gap-1 col-span-2"
              >
                <Trash2 className="w-3 h-3" /> DELETE USER PRESET
              </button>
            )}
          </div>

          <input
            ref={fileInputRef}
            type="file"
            accept=".json,application/json"
            onChange={handleFileChange}
            className="hidden"
          />

          {importError && (
            <div className="text-[11px] text-[#F2A096] bg-[#361F1D] border border-[#6E342E] rounded-[2px] px-2 py-1.5">
              {importError}
            </div>
          )}
        </div>
      )}
    </div>
  );
};
