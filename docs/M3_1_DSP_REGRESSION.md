# MORSE M3.1 — Regressão de DSP e Garantia de Sonoridade Congelada

A sonoridade da versão M3.0 foi aprovada pelo usuário em avaliação auditiva real. Portanto, um requisito bloqueante da M3.1 (`v0.3.1 experimental`) foi **congelamento absoluto do DSP**: zero alterações em algoritmos de áudio, ganho, curvas de envelope, smoothing, clock, swing, articulações, presets de fábrica, IDs de parâmetros ou FUIDs.

---

## 1. Escopo Congelado (Não Modificado na M3.1)

Os seguintes arquivos e contratos permaneceram **100% intactos**:
- `src/dsp/*.ts` (`MorseProcessor.ts`, `Clock.ts`, `Envelope.ts`, `PatternEngine.ts`, `Smoother.ts`, `types.ts`, `constants.ts`)
- `src/presets/factoryPresets.ts` e `plugin/common/MorseFactoryPresets.h` (`sha256:a112c92db52a`, 16 presets)
- `plugin/common/MorsePluginParameters.h` (19 parâmetros estáveis `100..118`)
- `plugin/vst3/MorseVersion.h` FUIDs determinísticos (`kProcessorUid0..3`, `kControllerUid0..3`)
- `native/generated/*` (DSP C++20 compilado com `@geastack/compiler@1.0.101`, sem `--dynamic-fallback`)

---

## 2. Comprovação Bit-a-Bit dos 9 Demos WAV (M3.0 vs M3.1)

Todos os 9 arquivos WAV estéreo (`48 kHz / 24-bit`, 8,0 segundos cada, 120 BPM) foram regerados na M3.1 via `npm run demo:render` e comparados por **SHA-256** contra o baseline congelado da M3.0:

| Arquivo WAV | Duração | Peak (dBFS) | RMS (dBFS) | Clips | SHA-256 (M3.0 Baseline = M3.1 Atual) | Status |
|---|---:|---:|---:|---:|---|---|
| `01_Dry.wav` | 8.0s | -9.32 | -20.32 | 0 | `c95bde89c7665e6cc05c2c15bea46df930c91482e26603f503dd709e2e9fb7c8` | **BIT_EXACT** |
| `02_ClassicChop.wav` | 8.0s | -10.54 | -26.36 | 0 | `19e7957af79f23de2c53d3291078d533b50da720f750debee527915d090e9732` | **BIT_EXACT** |
| `03_MorseCode.wav` | 8.0s | -9.32 | -24.38 | 0 | `d374e536d7cf3df6483a4854f50d981ea165ea7e23080e24e26de91dd95d08bb` | **BIT_EXACT** |
| `04_TiePhrase.wav` | 8.0s | -9.32 | -22.46 | 0 | `a98cd51112bf8fda782672dcf45b3d3f05ebe731ff851cf3cac44cd3c6cc1495` | **BIT_EXACT** |
| `05_Staccato.wav` | 8.0s | -9.93 | -28.30 | 0 | `6b8ccbd3fea114479e98197850fb949f0dc986d58175cdf0851247c8d40548f6` | **BIT_EXACT** |
| `06_TieVsStaccatoCompare.wav` | 8.0s | -9.68 | -24.45 | 0 | `684e75e77d849883a5c5e33eae0f0dcd8742d834006feccf54af1ba432fcc11f` | **BIT_EXACT** |
| `07_StereoPingPong.wav` | 8.0s | -9.32 | -23.47 | 0 | `2a3118c14bbf855f40b16dcf4711490033b8f64e7059c0f2a0f666c1f22792cf` | **BIT_EXACT** |
| `08_BankABChain.wav` | 8.0s | -9.68 | -25.13 | 0 | `885f20d0d9b8ed824b5b81434c0c7e9a581395310835f5b76dbd8ef2ee3a2443` | **BIT_EXACT** |
| `09_Ratchet.wav` | 8.0s | -9.94 | -22.84 | 0 | `5c38dbf242565d0f4636538ecfb8cdaa60e6d9bbd0fc6a9796fdda9300774b50` | **BIT_EXACT** |

- **Relação RMS Tie vs Staccato:** `1.96x` (idêntica à M3.0).
- **Clipping total:** `0` samples em todos os 9 clipes.

---

## 3. Verificação de Paridade TS vs C++20 e Testes de Áudio Nativos

| Suíte | Cobertura | Resultado |
|---|---|---|
| `npm run parity:full` | 69 cenários Layer A + 69 Layer B (`4,480,926` frames), 16 presets, SRs `44.1/48/96 kHz`, blocos irregulares, NaN/Inf, drift 10 min (`28.8M` samples) | **69/69 BIT_EXACT** (`0` falhas, `0.000e+0` drift) |
| `npm run m2:presets:check` | Integridade `MorseFactoryPresets.h` vs `src/presets/factoryPresets.ts` | **PASS** (`sha256:a112c92db52a`) |
| `morse_plugin_host_tests` | 85 cenários (lifecycle, 19 params, Host Sync, automação densa até 4096 ev/blk, bancos A/B, save/restore, `0` RT allocs) | **85/85 PASS** |
| `morse_m271_articulation_tests` | Matriz nativa `M01–M25` (Tie, Staccato, Mute, Accent, Ratchet, cross-page `16→17`, wrap circular, L/R independente) | **4/4 grupos PASS** |
| `morse_m271_e2e_audio_tests` | Caminho completo GUI C++20 → `MorsePluginEngine` → Áudio (`E01–E15`) | **3/3 grupos PASS** |
| `morse_m27_gui_concurrency_tests` | Concorrência 1/2/4/8 instâncias + mesma instância `C01–C12` + `G01–G25` | **52/52 PASS** (`BIT_EXACT diff=0`, `rtAllocs=0`, `nonFinite=0`) |
| `src/tests/dsp.test.ts` + `morse-articulation.test.ts` + `articulation-parity.test.ts` | 56 testes unitários DSP/articulação no Vitest | **56/56 PASS** |

**Conclusão:** A sonoridade da M3.1 é matematicamente e auditivamente idêntica à M3.0 (`BIT_EXACT`).
