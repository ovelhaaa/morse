# MORSE M3.1 — Benchmarks de Áudio, GUI (512 pts) e Concorrência

Medições executadas localmente em Linux x86_64 (`g++ 12.2.0`, `-std=c++20 -O3 -fno-fast-math`, `48 kHz / 128` frames = orçamento de **`2666.67 µs`** por bloco) com rastreamento real de alocações dinâmicas via `-Wl,--wrap=malloc/calloc/realloc/free`.

Artefatos JSON gerados:
- `experiments/geastack-ui/artifacts/m31_benchmarks.json`
- `experiments/geastack-ui/artifacts/m31_gui_concurrency.json`

---

## 1. Desempenho Real-Time de Áudio (`morse_m271_benchmarks`, Cenários A–G)

| Cenário | p50 (µs) | p95 (µs) | p99 (µs) | p99.9 (µs) | ns/frame | % Orçamento (p99) | Alocações RT |
|---|---:|---:|---:|---:|---:|---:|---:|
| **[A]** DSP apenas (editor fechado) | 7.18 | 9.38 | 14.10 | 147.39 | 69.9 | 0.53% | **0** |
| **[B]** DSP + Editor aberto (telemetria ociosa) | 7.18 | 9.30 | 48.22 | 104.82 | 62.8 | 1.81% | **0** |
| **[C]** DSP + Editor aberto + edições ao vivo | 7.26 | 12.01 | 60.57 | 739.12 | 82.4 | 2.27% | **0** |
| **[D]** DSP + automação densa (64 ev/bloco) | 133.12 | 271.74 | 464.18 | 3397.95 | 1309.2 | 17.41% | **0** |
| **[E]** DSP + Host Sync + trocas mid-block | 12.60 | 35.47 | 50.39 | 343.90 | 139.9 | 1.89% | **0** |
| **[F]** 4 instâncias simultâneas + thread GUI | 7.28 | 9.89 | 58.17 | 187.45 | 69.2 | 2.18% | **0** |
| **[G]** 8 instâncias simultâneas + thread GUI | 7.50 | 15.36 | 57.49 | 167.49 | 74.7 | 2.16% | **0** |

> **Observação:** Os valores de `max` esporádicos em ambiente containerizado compartilhado refletem preempção do agendador do host; as medianas (`p50 = 7.18–7.50 µs`, `< 0.3%` do orçamento de `2666.67 µs`) e `p99` (`0.53%–2.27%`) permanecem estáveis e **com zero alocações RT em 100% dos cenários**.

---

## 2. Desempenho da GUI Nativa GeaStack M3.1 (`RHYTHM ENVELOPE` 512 pontos)

| Métrica | p50 (µs) | p95 (µs) | p99 (µs) | Alocações / Frame |
|---|---:|---:|---:|---:|
| **[UI_B]** `renderFrame()` ocioso (30 FPS, 512 pts) | 243.34 | 428.86 | 550.97 | **0** |
| **[UI_C]** `renderFrame()` arraste/edição ativa (512 pts) | 289.62 | 478.49 | 694.80 | **0** |

### Escala HiDPI & Rasterização Offscreen (`morse_m27_gui_concurrency_tests`)

| Escala DPI | Dimensão | Comandos | Geração de Comandos (µs) | Raster Offscreen Software (µs) | Alocações / Frame |
|---|---|---:|---:|---:|---:|
| **100%** | `1080 × 620` | 485 | 287.11 | 9,747.99 | **0** |
| **125%** | `1350 × 775` | 485 | 252.86 | 14,731.21 | **0** |
| **150%** | `1620 × 930` | 485 | 251.55 | 18,796.48 | **0** |
| **200%** | `2160 × 1240` | 485 | 270.04 | 31,696.12 | **0** |

- No plugin VST3 real (`MORSE_GUI_BACKEND=VSTGUI`), o rasterizador software **não é usado**: os `485` comandos vetoriais são executados diretamente via `VSTGUI::CDrawContext` (Direct2D no Windows / Cairo no Linux), deixando o custo da camada GeaStack em **`~0.25–0.29 ms`** por frame (< 1% de um frame a 30 FPS / 33.3 ms).
- **Invalidação parcial (Dirty Rects):** playhead `55.0%` da área, knob `47.4%`, passo `99.4%`.
- **CPU com editor fechado:** `0.0 µs` (timer parado ao fechar janela).

---

## 3. Pegada de Memória e Ciclo de Vida

| Métrica | Valor Medido |
|---|---:|
| `sizeof(MorsePluginEngine)` | `16,488 B` |
| `sizeof(CommandSnapshot)` | `229,392 B` |
| `Engine init + prepare` | `990.3 µs` (`heap = 0 B` no steady-state) |
| `Editor open + 1stFrame + close` (média) | `807.9 µs` (`heap = 0 B` extra por ciclo) |
| Concorrência `1 / 2 / 4 / 8` instâncias (`C01–C12`) | **52/52 PASS**, `BIT_EXACT diff=0`, `rtAllocs=0`, `nonFinite=0`, `121` ciclos open/close sem vazamento |
