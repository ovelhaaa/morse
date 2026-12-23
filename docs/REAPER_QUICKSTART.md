# MORSE v0.2.7.2 (Experimental) — REAPER Quickstart & DAW Verification Guide

Install only one variant. Windows builds use the shared MSVC runtime. If missing, install the Microsoft Visual C++ Redistributable x64 from Microsoft.

## 1. Choosing Your Variant

MORSE v0.2.7.2 ships two mutually exclusive builds per platform from GitHub Actions:

| Package | UI Mode | When to Use |
|---|---|---|
| `MORSE-v0.2.7.2-{OS}-x64-GUI.zip` | Native VSTGUI vector editor (900×420 scalable 75%–200%) | Full interactive sequencer, Tie bridges, Staccato, Accent, Ratchet, Bank A/B & Chain editing inside REAPER |
| `MORSE-v0.2.7.2-{OS}-x64-Generic.zip` | DAW host generic parameter sliders (zero GUI/X11 libs) | Minimal fallback, headless testing, or A/B comparison |

> **CRITICAL — DO NOT INSTALL BOTH VARIANTS SIMULTANEOUSLY**: Both `Generic` and `GUI` share the exact same VST3 Class FUID so REAPER `.rpp` projects remain 100% compatible when switching between them. Installing both in the same VST3 folder causes duplicate plugin scan conflicts.

## 2. Installation

### Windows (x64)
1. Download `MORSE-v0.2.7.2-Windows-x64-GUI.zip` (recommended) or `Generic.zip` and verify SHA-256:
   ```powershell
   Get-FileHash MORSE-v0.2.7.2-Windows-x64-GUI.zip -Algorithm SHA256
   ```
2. Extract the ZIP and copy the entire `MORSE.vst3` folder into:
   ```
   C:\Program Files\Common Files\VST3\MORSE.vst3
   ```
3. In REAPER: **Options -> Preferences -> Plug-ins -> VST -> Re-scan**.

### Linux (x86_64)
1. Verify checksum (`sha256sum -c MORSE-v0.2.7.2-Linux-x64-GUI.zip.sha256`) and extract.
2. Copy `MORSE.vst3` into `~/.vst3/MORSE.vst3` (or `/usr/local/lib/vst3/MORSE.vst3`).
3. In REAPER: **Options -> Preferences -> Plug-ins -> VST -> Re-scan**.

## 3. Native Editor Shortcuts (v0.2.7.2)

- **Click step pad**: Toggle step Mute / Active (preserves previous Accent/Staccato/Ratchet when re-enabled).
- **Click bridge between two steps**: Toggle **Tie** (automatically activates both steps, clears Staccato on the left step, and preserves Staccato on the final step of the phrase; works across `16 -> 17` and circular wrap `last -> 1`).
- **Alt + Click step**: Toggle **Staccato** (`25%` gate override; automatically clears outgoing Tie).
- **Shift + Click step**: Toggle **Accent** (`100%` vs `85%` level).
- **Right-Click (or Ctrl + Click) step**: Cycle **Ratchet** (`1x -> 2x -> 3x -> 4x`).
- **Shift + Drag knob**: `4×` fine-precision control with live value readout.
- **Double-Click knob or step**: Reset to default value.

## 4. Manual DAW Verification Checklist (REAPER)

1. **Load & Initial Paint**: Insert `MORSE` on a stereo audio track playing a sustained pad/chord (`01_Dry.wav` from `MORSE-v0.2.7.2-Audio-Demos.zip` works great). Confirm crisp 900×420 rendering.
2. **Tie vs Staccato Audition**: Clear a few steps, tie steps 1–4 by clicking the bridges between them (continuous legato sustain with zero clicks/gaps), then Alt+Click steps 9–12 for Staccato (crisp percussive pulses).
3. **Ratchet & Accent**: Right-click step 5 to cycle `x2/x3/x4` and Shift+Click step 1 for Accent; verify immediate audible subdivision and level boost.
4. **Transport Sync & Telemetry**: Play REAPER at `137 BPM` with `SYNC ON`; confirm playhead locks to grid and displays `137.0 BPM`, then toggle `SYNC OFF` to verify internal BPM (`122.0`).
5. **Bank A/B vs Chain Independence**: Set `CHAIN AABB`, switch to `BANK B`, and confirm `CHAIN AABB` stays intact while Bank B steps appear and play.
6. **Save/Recall & Zero-Dirty Hygiene**: Save `.rpp`, close and reopen REAPER; verify exact audio/visual recall and that reopening without touching controls does not mark the project dirty.
7. **Automation & Hover Hygiene**: Arm Touch/Latch automation, hover over knobs/steps without clicking (`0` stray points), then drag `DEPTH` (clean `Begin -> Change -> End`).
8. **Resize, HiDPI, Close/Reopen & Multi-Instance**: Resize `75%–200%`, close/reopen FX window 10+ times, and duplicate track `4×` with all 4 editors open.
