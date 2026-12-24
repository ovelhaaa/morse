# MORSE M3.1 — Stability, Interaction & Musical Workflow (`v0.3.1 experimental`)

**Baseline M3.0:** commit `bf75255283dc7b211ffced375154c8cc3be08330` · CI run `51457327046`  
**Versão entregue:** `0.3.1` experimental  
**Princípio central:** **DSP congelado (`BIT_EXACT`)** — a sonoridade aprovada na M3.0 foi preservada bit-a-bit em todos os 16 presets de fábrica, 19 parâmetros VST3 (`100..118`), FUIDs determinísticos e nos 9 WAVs de referência.

---

## 1. Resumo Executivo

| Frente M3.1 | Escopo | Status Local | Observação Honesta |
|---|---|---|---|
| **DSP Freeze & Paridade** | `src/dsp/*.ts`, `factoryPresets.ts`, 9 WAVs SHA-256, `parity:full` (69/69 + drift 10 min) | **PASS** | 9/9 WAVs idênticos em SHA-256 à M3.0; 69/69 `BIT_EXACT`; `0.000e+0` drift em 10 min |
| **P0 Linux X11 `BadMatch`** | `VstguiHostWindowTest.cpp` + `.github/workflows/plugin.yml` (`xvfb-run 2560x1440x24`) | **PARTIAL** | Correção implementada e revisada; validação com `xvfb-run` + `MORSE.so` aguarda CI (`linux-x64-gui`) |
| **P0 Legado M1 `morse_native_runner`** | Correção de `use-after-free` (`SIGSEGV`) em `native/runner/morse_native_runner.cpp` | **PASS** | Compilado e executado em Debug e Release com `0` falhas |
| **Segurança de Interação** | `pointerLeave()`, rejeição explícita de sentinela `(-1000,-1000)`, `captureLost()`, atalhos DAW preservados | **PASS** | Coberto por `S01–S06` (Vitest) e asserções C++20 em `m31_capture_and_verify` |
| **Ergonomia & Precisão** | Zona de precisão / detent `0.0 dB` no `OUTPUT`, edição numérica direta (clique no readout), hierarquia visual primários/secundários | **PASS** | Coberto por `S07–S09`, `S20–S22` e captura `08_Morse_M31_NumericEdit.png` |
| **Fluxo Musical** | `FOLLOW` Bank A/B + badge `EDITING B · PLAYING A`, seleção multi-passo (Copy/Paste/Mute/Accent/Staccato/Clear), Euclidiano configurável (`Steps/Pulses/Rotation` + Undo de `length`), Mutate controlado, `RHYTHM ENVELOPE` 512 pontos com preservação de pico | **PASS** | Coberto por `S10–S19`, `S23–S25` e 10 capturas C++20 offscreen inspecionadas |
| **Compilação GeaStack Estrita** | `@geastack/compiler@1.0.101`, **sem `--dynamic-fallback`**, ODR `gea_runtime.h` idêntico entre DSP e UI | **PASS** | `26,193` linhas C++20 geradas; `diff -q` `ODR_IDENTICAL` |
| **Suítes Nativas C++20 & Benchmarks** | `host_tests` (85/85), `M01–M25`, `E01–E15`, `G01–G25` + `C01–C12` (52/52), Benchmarks A–G + UI_B/UI_C | **PASS** | `0` falhas, `0` alocações RT no áudio e no `renderFrame`, `BIT_EXACT diff=0` |
| **Web Preview & Vitest** | `npm test` (7 arquivos / 116 testes), `NativeEditorPreview.tsx`, link discreto `PLUGIN UI` no Web app | **PASS** | `116/116 PASS` (incluindo `U24` equivalência Web vs C++20 512 pts e `S01–S25`) |
| **Windows x64 CI (`clang-cl`)** | `.github/workflows/plugin.yml` (`v0.3.1`), `tools/windows/build.ps1`, `tools/package-plugin.py` | **UNVERIFIED (Local)** | Ambiente local Linux sem MSVC/Windows SDK; coberto por `windows-x64-generic` e `windows-x64-gui` no CI |
| **Linux VSTGUI Bundle + Steinberg `validator`** | `MORSE.vst3` com SDK 3.8.1 + VSTGUI + Xvfb | **UNVERIFIED (Local)** | Container local sem `cmake`, SDK VST3 ou cabeçalhos X11/Cairo; coberto por `linux-x64-gui` no CI |
| **ASan+UBSan & TSan Full GeaStack** | Job `linux-sanitizers` no CI | **UNVERIFIED (Local)** | Executado `morse_plugin_common_sanitizer_test` localmente; sanitizers multi-TU GeaStack rodam no CI (runner 16 GB) |
| **Sessão Real no REAPER (Desktop)** | Validação auditiva/visual interativa em DAW física | **UNVERIFIED (Local)** | Container headless; roteiro atualizado em `docs/REAPER_QUICKSTART_PT_BR.md` e `docs/MORSE_MANUAL_PT_BR.md` |

---

## 2. Evidências Quantitativas Verificadas Localmente

- **Vitest (`npm test`):** `7/7` arquivos, **`116/116` testes PASS** (incluindo `m31-stability-workflow.test.ts` com 20 blocos cobrindo `S01–S25` e `m3-ui.test.ts` `U01–U25`).
- **Presets Determinísticos (`npm run m2:presets:check`):** **PASS** (`16 presets, sha256:a112c92db52a`).
- **Paridade Completa DSP (`npm run parity:full`):** **`69/69 BIT_EXACT`** (Layer A e Layer B, `4,480,926` frames, `0` falhas) + auditoria de drift de 10 minutos (`28,800,000` samples, `0.000e+0` drift).
- **Demos WAV (`npm run demo:render`):** `9/9` arquivos gerados sem clipping (`Tie vs Staccato RMS ratio: 1.96x`), **9/9 SHA-256 bit-a-bit idênticos à M3.0**.
- **Suítes Nativas C++20 (`g++ 12.2.0`, `-std=c++20 -O2/-O3`):**
  - `morse_plugin_host_tests`: **85/85 PASS** (`kPluginVersion == "0.3.1"`, `0` allocs RT)
  - `morse_plugin_common_sanitizer_test`: **PASS**
  - `morse_m271_articulation_tests` (`M01–M25`): **4/4 grupos PASS**
  - `morse_m271_e2e_audio_tests` (`E01–E15`): **3/3 grupos PASS**
  - `morse_m27_gui_concurrency_tests` (`G01–G25` + `C01–C12` + 1/2/4/8 instâncias): **52/52 PASS**, `rtAllocs=0`, `nonFinite=0`, `BIT_EXACT diff=0`, `allocs/frame=0` (100%–200% DPI)
  - `morse_m271_benchmarks`: áudio `p50=7.18 µs` (fechado), `p50=7.18 µs` (GUI ociosa), `p50=7.26 µs` (GUI editando), `p50=7.50 µs` (8 instâncias); UI `renderFrame` 512 pts `p50=243.34 µs` (ociosa) / `289.62 µs` (arraste ativo); **`0` alocações** em todos os cenários.
- **Capturas Visuais C++20 Offscreen (`experiments/geastack-ui/artifacts/m31_captures/`):** 10 PNGs gerados pelo executável nativo `m31_capture_and_verify` e inspecionados visualmente (incluindo correção de contraste do botão `PASTE` desabilitado na captura `05_Morse_M31_MultiSelect.png`).

---

## 3. Documentação M3.1

- [`M3_1_INTERACTION_SAFETY.md`](M3_1_INTERACTION_SAFETY.md) — Segurança de ponteiro, arraste, foco e atalhos de DAW
- [`M3_1_MUSICAL_WORKFLOW.md`](M3_1_MUSICAL_WORKFLOW.md) — Fluxo musical, Bank A/B + Follow, seleção multi-passo, Euclidiano, Mutate, entrada numérica e envelope 512 pts
- [`M3_1_DSP_REGRESSION.md`](M3_1_DSP_REGRESSION.md) — Comprovação de DSP congelado e hashes SHA-256 bit-a-bit dos 9 WAVs
- [`M3_1_GUI_BENCHMARKS.md`](M3_1_GUI_BENCHMARKS.md) — Benchmarks de áudio, renderização 512 pts e pegada de memória
- [`M3_1_GEAPANEL.md`](M3_1_GEAPANEL.md) — Evolução do toolkit GeaPanel e restrições estritas do GeaStack 1.0.101
- [`M3_1_LINUX_RECOVERY.md`](M3_1_LINUX_RECOVERY.md) — Diagnóstico e correção do crash X11 `BadMatch` (200% DPI) e do `SIGSEGV` legado do `morse_native_runner`
- [`MORSE_MANUAL_PT_BR.md`](MORSE_MANUAL_PT_BR.md) — Manual completo do usuário em português (PT-BR)
- [`REAPER_QUICKSTART_PT_BR.md`](REAPER_QUICKSTART_PT_BR.md) — Guia rápido atualizado para `v0.3.1 experimental`
