# M1.5 Benchmarks — Comparação Rigorosa M1 vs M1.5 vs C++20 Manual, Matriz E09 e Microbenchmarks E10

## 1. Protocolo Metodológico
- **Mesmo host, mesmo compilador, mesmas flags**: Linux x86_64 (2 vCPUs, 4.096 MiB RAM, 0 swap), `g++ (Debian 12.2.0-14+deb12u1) 12.2.0`, `-std=c++20 -O3 -DNDEBUG -fno-fast-math`. Nenhum número de GCC 14 ou de máquinas externas é misturado nesta tabela.
- **Execuções independentes alternadas (5 pares)**: `node tools/geastack/run-m15-comparative-bench.mjs` alternou a ordem (`M1 -> M1.5`, `M1.5 -> M1`, ...) ao longo de **5 execuções completas** (`500` blocos de warmup + `4.000` blocos medidos por cenário em cada execução = `20.000` blocos medidos por cenário no total), reportando a mediana entre as 5 execuções e o IQR.
- **Verificação de paridade embutida da referência manual**: antes de cronometrar, cada execução valida `ManualMorseLinkedRef` contra o GeaStack por `1.500 blocos` (`192.000 frames`, >2 ciclos completos), confirmando `maxAbsErr = 5,96e-8`.
- **Artefato canônico**: `tools/parity/reports/m15-comparative-benchmarks.json`.

---

## 2. Comparativo Principal (48 kHz / 128 Frames — Budget = `2.666,67 µs`)

| ID | Cenário | M1 Mediana (µs) | M1 `p99` (µs) | **M1.5 Mediana (µs)** | M1.5 IQR (µs) | M1.5 `p95` (µs) | M1.5 `p99` (µs) | M1.5 `p99.9` (µs) | M1.5 ns/fr | M1.5 CPU% | M1.5 RT× | Exceeds (/20k) | **Speedup M1→M1.5** |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| **`B01`** | GeaStack Linked 16-step Smooth+Ties (**Metering Full+Scope**) | 78,26 | 174,57 | **6,16** | 0,002 | 9,31 | 38,45 | 97,06 | 48,1 | 0,231% | **432,7×** | 0 | **`12,70×`** |
| `B01_RMS` | E06: GeaStack Metering = **Peak+RMS** (sem scope) | — | — | **5,71** | 0,015 | 7,49 | 10,88 | 63,10 | 44,6 | 0,214% | 466,7× | 0 | — |
| `B01_PEAK` | E06: GeaStack Metering = **PeakOnly** | — | — | **5,45** | 0,005 | 7,63 | 11,64 | 87,66 | 42,6 | 0,204% | 489,6× | 0 | — |
| **`B02`** | GeaStack Linked 16-step Smooth+Ties (**Metering OFF**) | 76,69 | 147,78 | **4,70** | 0,004 | 6,30 | 9,69 | 49,74 | 36,7 | 0,176% | **567,4×** | 0 | **`16,32×`** |
| `B01_TELEM` | E06: Telemetry Pull (`morse_fill_telemetry` + 128-pt scope) | — | — | **1,21** | 0,002 | 1,23 | 1,25 | 6,15 | 9,5 | 0,046% | 2.198,4× | 0 | — |
| `B03` | GeaStack Linked (Metering OFF, external `memcpy`) | 76,77 | 175,27 | **4,79** | 0,003 | 6,77 | 23,20 | 93,56 | 37,4 | 0,180% | 556,7× | 0 | **`16,03×`** |
| `B04` | GeaStack Heavy Ratchet+Swing+Optical (Metering OFF) | 76,74 | 160,47 | **4,75** | 0,001 | 10,49 | 13,02 | 71,21 | 37,1 | 0,178% | 561,4× | 0 | **`16,15×`** |
| `B05` | GeaStack Stereo Independent + Chain ABBA + Exp | 80,48 | 183,01 | **5,33** | 0,003 | 8,24 | 24,89 | 47,49 | 41,6 | 0,200% | 500,7× | 0 | **`15,11×`** |
| `B06` | GeaStack Live Param Modulation por bloco | 76,87 | 186,80 | **7,51** | 0,012 | 10,63 | 13,18 | 62,10 | 58,7 | 0,282% | 354,9× | 0 | **`10,23×`** |
| `B07` | GeaStack Bypassed Passthrough | 66,23 | 149,33 | **4,37** | 0,002 | 4,51 | 4,99 | 38,50 | 34,1 | 0,164% | 610,6× | 0 | **`15,17×`** |
| **`B08`** | **Manual C++20 Ref** Linked 16-step (**Metering ON**) | 3,10 | 7,08 | **3,20** | 0,005 | 4,27 | 6,81 | 22,26 | 25,0 | 0,120% | 833,3× | 0 | *(ref)* |
| **`B09`** | **Manual C++20 Ref** Linked 16-step (**Metering OFF**) | 2,55 | 5,87 | **2,63** | 0,004 | 3,58 | 6,01 | 39,32 | 20,5 | 0,099% | 1.015,5× | 0 | *(ref)* |

### Síntese de Fechamento de Gap vs C++20 Manual
- **Com Medidores (`B01` vs `B08`)**: caiu de **`24,46×`** mais lento (M1) para apenas **`1,93×`** (M1.5) — **`12,70×` de speedup**.
- **Sem Medidores (`B02` vs `B09`)**: caiu de **`29,20×`** mais lento (M1) para apenas **`1,79×`** (M1.5) — **`16,32×` de speedup**.
- **Repetitividade**: IQR entre as 5 execuções alternadas de `B01` e `B02` foi **`0,002 µs`** e **`0,004 µs`** (`<0,1%` de variação!).
- **Observação sobre `p99.9` / `maxUs` em container virtualizado**: picos pontuais isolados (`~50–100 µs` em `p99.9`) refletem preempção do scheduler do host em container de 2 vCPUs sem `SCHED_FIFO` (visível também no Manual C++20 `B09 p99.9 = 39,3 µs`), permanecendo >25× abaixo do budget de `2.666,7 µs`.

---

## 3. Matriz Taxa de Amostragem × Tamanho de Bloco (Metering OFF, 5 Execuções Alternadas)

| Taxa / Bloco | Budget (µs) | M1 Mediana (µs) | **M1.5 Mediana (µs)** | M1.5 `p99` (µs) | M1.5 ns/fr | M1.5 CPU% | M1.5 RT× | Exceeds (/10k) | **Speedup** |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `44.1 kHz / 32` | 725,6 | 19,23 | **1,39** | 2,37 | 43,3 | 0,191% | 523,2× | 0 | `13,87×` |
| `44.1 kHz / 64` | 1.451,2 | 38,39 | **2,49** | 4,79 | 38,9 | 0,171% | 583,5× | 0 | `15,44×` |
| `44.1 kHz / 128` | 2.902,5 | 76,73 | **4,72** | 9,08 | 36,8 | 0,163% | 615,5× | 0 | `16,27×` |
| `44.1 kHz / 256` | 5.805,0 | 156,93 | **9,20** | 43,45 | 35,9 | 0,159% | 630,8× | 0 | `17,05×` |
| `44.1 kHz / 512` | 11.610,0 | 311,57 | **18,20** | 55,65 | 35,5 | 0,157% | 638,1× | 0 | `17,12×` |
| `48 kHz / 32` | 666,7 | 19,20 | **1,39** | 2,41 | 43,4 | 0,208% | 480,3× | 0 | `13,83×` |
| `48 kHz / 64` | 1.333,3 | 38,30 | **2,49** | 4,33 | 38,8 | 0,186% | 536,6× | 0 | `15,41×` |
| `48 kHz / 128` | 2.666,7 | 76,66 | **4,71** | 9,35 | 36,8 | 0,177% | 566,4× | 0 | `16,28×` |
| `48 kHz / 256` | 5.333,3 | 155,33 | **9,15** | 15,55 | 35,8 | 0,172% | 582,7× | 0 | `16,97×` |
| `48 kHz / 512` | 10.666,7 | 310,77 | **18,23** | 59,73 | 35,6 | 0,171% | 585,2× | 0 | `17,05×` |
| **`96 kHz / 32`** | **333,3** | 19,26 | **1,39** | **2,38** | 43,4 | **0,417%** | **239,9×** | **0** | `13,86×` |
| `96 kHz / 64` | 666,7 | 38,32 | **2,50** | 4,59 | 39,0 | 0,374% | 267,1× | 0 | `15,35×` |
| `96 kHz / 128` | 1.333,3 | 76,62 | **4,71** | 18,13 | 36,8 | 0,354% | 282,9× | 1* | `16,25×` |
| `96 kHz / 256` | 2.666,7 | 153,58 | **9,20** | 19,15 | 35,9 | 0,346% | 289,9× | 0 | `16,70×` |
| `96 kHz / 512` | 5.333,3 | 309,84 | **18,15** | 60,81 | 35,5 | 0,340% | 293,8× | 0 | `17,07×` |

*\*1 único evento de preempção do container em `10.000` blocos medidos em `96 kHz / 128` (`0,01%`), enquanto o orçamento mais apertado de todos (`96 kHz / 32`, `333,3 µs`) teve `0` excedências e `p99 = 2,38 µs`.*

---

## 4. Matriz de Compilação e Runtime GeaStack (E09)
Artefato: `tools/parity/reports/e09-compiler-matrix.json` (GCC 12.2.0, sem `-ffast-math`).
- **`clang++`**: `UNVERIFIED` (não instalado no container).
- **`geatsc --translation-units balanced`**: `ABORTED_CONTAINER_TIMEOUT` (esgotou RAM/tempo do container de 4 GiB sem swap).

| Configuração | Build (s) | `.text` (B) | Binário (MB) | Init Heap (B) | 1ª Inst. 4096fr (B) | `B01` (µs) | `B02` (µs) | Razão vs Manual (ON/OFF) | Allocs RT | Paridade A / B |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `gcc_perfile_O3` | 261,7 | 1.870.746 | 2,32 | 3.765.564 | 1.578.884 | 6,12 | 4,69 | `1,92× / 1,79×` | 0 | `29/29 / 26/26 BIT_EXACT` |
| **`gcc_single_O2`** | **71,5** | **1.169.963** | 1,50 | 3.765.564 | 1.578.884 | **6,05** | **4,56** | **`1,67× / 1,52×`** | 0 | `29/29 / 26/26 BIT_EXACT` |
| `gcc_single_O3` | 75,5 | 1.237.970 | 1,56 | 3.765.564 | 1.578.884 | 6,32 | 4,73 | `2,04× / 1,87×` | 0 | `29/29 / 26/26 BIT_EXACT` |
| `gcc_single_O3_gc` | 76,9 | 1.217.492 | 1,52 | 3.765.564 | 1.578.884 | 7,21 | 5,45 | `2,01× / 1,85×` | 0 | `29/29 / 26/26 BIT_EXACT` |
| `gcc_single_O3_lto` | 97,1 | 1.224.016 | 1,58 | 3.765.564 | 1.578.884 | 6,39 | 4,74 | `2,07× / 1,89×` | 0 | `29/29 / 26/26 BIT_EXACT` |
| **`gcc_single_O3_st_compact`** | **72,9** | 1.194.277 | **1,49** | **21.820** | **79.748** | 6,34 | **4,68** | `2,01× / 1,79×` | 0 | `29/29 / 26/26 BIT_EXACT` |

> **Achados-chave de E09**: (1) `single TU` corta o build em **`3,66×`** e `.text` em **`-37,5%`**; (2) `-O2` com `single TU` produziu o menor `.text` (`1,17 MB`) e a menor latência absoluta (`4,56 µs`, apenas `1,52×` acima do Manual em `-O2`); (3) `-DGEA_RUNTIME_SINGLE_THREADED=1 -DGEA_RUNTIME_COMPACT_ALLOCATION=1` reduz o heap inicial em **`172,6×`** sem penalizar latência!

---

## 5. Microbenchmarks Isolados de Primitivas DSP (E10 — 20 Kernels)
Artefato: `tools/parity/reports/e10-microbench.json` (GeaStack `single TU` vs C++20 Manual, GCC 12.2 `-O3 -fno-fast-math`; **20/20 `BIT_EXACT`**, **0 allocs**).

| ID | Kernel Isolado | GeaStack (ns/op) | Manual C++20 (ns/op) | **Razão Gea/Man** | Erro Máx | Diagnóstico |
|---|---|---:|---:|---:|---:|---|
| `K01` | `Float32Array` ganho linear | 3,37 | 1,51 | **2,23×** | `0.0e+0` | Checagem de limites + indireção `data_` impede SIMD |
| `K02` | `Float64Array` produto escalar de energia | 3,38 | 1,51 | **2,23×** | `0.0e+0` | Mesmo overhead de indexação `TypedArray` |
| `K03` | `Uint8Array` lookup de máscara de gate | 3,38 | 1,64 | **2,06×** | `0.0e+0` | Mesmo overhead de indexação `TypedArray` |
| `K04` | Método de classe por amostra *(single-TU)* | 4,77 | 6,33 | 0,75× | `0.0e+0` | Em single-TU trivial GCC inlina; em multi-TU causava `2,9×` |
| `K05` | Free-function por amostra *(single-TU)* | 4,77 | 4,75 | **1,00×** | `0.0e+0` | Paridade exata com C++20 |
| `K06` | One-pole smoother com hoisting escalar | 6,34 | 4,72 | 1,34× | `0.0e+0` | Carregamento/gravação `Float32Array` domina |
| `K07` | One-pole smoother em campo de objeto | 4,68 | 4,73 | **0,99×** | `0.0e+0` | Em loop isolado sem aliasing externo GCC mantém em reg |
| `K08` | Filtro IIR Biquad (DF-II Transposta) | 7,82 | 6,02 | 1,30× | `0.0e+0` | Excelente para DSP stateful de 2ª ordem |
| `K09` | Ring buffer de delay (bitmask potência de 2) | 4,13 | 2,13 | 1,94× | `0.0e+0` | 2 acessos `Float32Array` por amostra (`~1,0 ns` cada) |
| `K10` | Kernel estéreo wet/dry/depth/active | 8,90 | 6,71 | 1,33× | `0.0e+0` | Próximo ao teto nativo |
| `K11` | `Math.cos` curva raised-cosine | 14,49 | 12,88 | 1,12× | `0.0e+0` | Dominado por `libm::cos` |
| `K12` | `Math.exp` curva exponencial | 8,79 | 8,81 | **1,00×** | `0.0e+0` | Chama `std::exp` diretamente — zero overhead! |
| `K13` | `Math.pow` curva óptica | 27,45 | 27,39 | **1,00×** | `0.0e+0` | Chama `std::pow` diretamente — zero overhead! |
| `K14` | Polinômio cúbico `smoothstep` | 3,38 | 1,52 | 2,22× | `0.0e+0` | Aritmética pura é rápida; `TypedArray` L/S custa `~1,8 ns` |
| `K15` | Acumulador de relógio + wrap por amostra | 1,63 | 1,64 | **0,99×** | `0.0e+0` | Aritmética escalar pura atinge velocidade C++ nativa! |
| `K16` | `Number.isFinite` sanitização de entrada | **5,60** | **1,51** | **3,70×** | `0.0e+0` | **Gargalo real**: wrapper `isFinite` muito mais lento que `std::isfinite` |
| `K17` | Medição Peak + RMS em 4 canais | 3,83 | 2,74 | 1,40× | `0.0e+0` | Muito eficiente após hoisting dos acumuladores |
| `K18` | Lookup dinâmico em `Record<string, ...>` | **13,81** | **1,51** | **9,15×** | `0.0e+0` | **Pior anti-padrão DSP**: evitar 100% no hot path! |
| `K19` | Dispatch por enum numérico / `switch` | 1,81 | 1,99 | **0,91×** | `0.0e+0` | **7,6× mais rápido** que `K18` — regra central GeaDSP |
| `K20` | `Math.fround` fronteira `float32` | 3,38 | 1,89 | 1,79× | `0.0e+0` | Custo mínimo; essencial quando exigido `BIT_EXACT` `f32` |
