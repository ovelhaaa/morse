# MORSE v0.2.7 (Experimental) — REAPER Quickstart & DAW Verification Guide

## 1. Choosing Your Variant

MORSE v0.2.7 ships two mutually exclusive builds per platform:

| Package | UI Mode | When to Use |
|---|---|---|
| `MORSE-v0.2.7-{OS}-x64-GUI.zip` | Native VSTGUI vector editor (900×420 scalable 75%–200%) | Full interactive sequencer, bank/chain/swing/staccato/tie editing inside REAPER |
| `MORSE-v0.2.7-{OS}-x64-Generic.zip` | DAW host generic parameter sliders (zero GUI/X11 libs) | Minimal fallback, headless testing, or A/B comparison |

> **IMPORTANT — DO NOT INSTALL BOTH VARIANTS SIMULTANEOUSLY**: Both `Generic` and `GUI` share the exact same VST3 Class FUID so REAPER projects remain 100% compatible when switching between them. Installing both in the same VST3 folder causes duplicate plugin scan conflicts.

## 2. Installation

### Linux (x86_64)
1. Extract the chosen ZIP (`MORSE-v0.2.7-Linux-x64-GUI.zip` or `Generic`).
2. Copy `MORSE.vst3` into `~/.vst3/MORSE.vst3` (or `/usr/local/lib/vst3/MORSE.vst3`).
3. Verify SHA-256 against the accompanying `.sha256` file (`sha256sum -c MORSE-v0.2.7-Linux-x64-GUI.zip.sha256`).
4. In REAPER: **Options -> Preferences -> Plug-ins -> VST -> Re-scan**.

### Windows (x64)
1. Extract the chosen ZIP (`MORSE-v0.2.7-Windows-x64-GUI.zip` or `Generic`).
2. Copy the entire `MORSE.vst3` folder into `C:\Program Files\Common Files\VST3\MORSE.vst3`.
3. Verify SHA-256 (`Get-FileHash MORSE-v0.2.7-Windows-x64-GUI.zip -Algorithm SHA256`).
4. In REAPER: **Options -> Preferences -> Plug-ins -> VST -> Re-scan**.

## 3. Manual DAW Verification Checklist (REAPER)

Because automated tests ran inside headless Linux/Xvfb, please verify the following on a physical REAPER session:

1. **Load & Initial Paint**: Insert `MORSE` on a stereo audio track with a sustained synth/pad; confirm the 900×420 dark studio faceplate opens cleanly with crisp typography.
2. **Transport Sync & Telemetry**: Press Play at 137 BPM with `SYNC ON`; confirm the playhead sweeps in sync with the REAPER grid, `137.0` displays as effective BPM, and toggling `SYNC OFF` restores internal BPM (`122.0`).
3. **Bank A/B vs Chain Independence**: Click `CHAIN` until `CHAIN AABB` appears, then click `BANK B`. Confirm `CHAIN AABB` remains unchanged while Bank B steps appear and become active.
4. **Swing Accuracy**: Drag `SWING` to 0%, 50%, 100% and verify REAPER's generic UI readout / envelope lane matches `0.50` / `0.625` / `0.75` (`0%` / `50%` / `100%`).
5. **Step / Tie / Staccato Editing & Save/Recall**: Toggle steps (including steps 17–32 after increasing Pattern Length > 16 and switching to page `17-32`), click a tie connector and `STAC` badge, save the `.rpp` project, close REAPER, reopen, and verify exact audio and visual recall.
6. **Automation & Hover Hygiene**: Arm Touch/Latch automation in REAPER, move the mouse over knobs and pads without clicking (confirm **0** stray automation points), then drag `DEPTH` (confirm clean `Begin -> Change -> End` gesture).
7. **Window Resize, HiDPI & Close/Reopen Stability**: Resize the FX window proportionally (75%–200%), close and reopen the FX window 10+ times, and verify 0 crashes and minimal CPU when closed.
8. **Multi-Instance**: Duplicate the track 4× with independent presets/patterns and open all 4 editor windows simultaneously.
