# M1.5 Experiments — Registro Experimental Controlado (E01–E10)

Cada experimento da etapa M1.5 seguiu um protocolo rígido:
1. Hipótese específica sobre o código C++20 gerado pelo GeaStack (`@geastack/compiler@1.0.101`).
2. Mudança controlada exclusivamente em TypeScript (`src/dsp/`, `tools/geastack/`) ou flags de compilação — **zero edições em `native/generated/`**, **sem `--dynamic-fallback`**, **sem `-ffast-math`**.
3. Verificação imediata de paridade em duas camadas (Camada A vs TS atual e Camada B vs vetores imutáveis da M1), auditoria de alocações e benchmark rápido no mesmo host (`g++ 12.2.0 -O3 -fno-fast-math`).

## 1. Linha do Tempo Quantitativa (48 kHz / 128 frames, GCC 12.2 `-O3`)

| Etapa | Mudança Principal | `B01` Med. ON (µs) | `B02` Med. OFF (µs) | `B05` Indep.+ABBA (µs) | `B06` Live Mod (µs) | `B07` Bypass (µs) | Allocs RT (11 fases) | Paridade Camada A / B |
|---|---|---:|---:|---:|---:|---:|---:|---|
| **M1 Baseline** | Estado intacto M1 | 78,16 | 76,60 | 81,02 | 76,89 | 66,25 | 11 (590.864 B) | 69/69 / 69/69 `BIT_EXACT` |
| **E01** | Eliminar `CHAIN_SEQUENCES[chainMode]` (`makeViewWithOrigin`) | 79,79 | 77,96 | 81,96 | 78,55 | 67,97 | 0 no ciclo (196 KiB eliminado) | 29/29 / 29/29 `BIT_EXACT` |
| **E02** | Enums numéricos internos (`TransportStateId`, `ChainModeId`, `divisionIndex`) | 79,00 | 77,30 | 82,09 | 77,61 | 67,09 | Structs `301 -> 279`; `B06 p99` `198 -> 89 µs` | 29/29 / 29/29 `BIT_EXACT` |
| **E03-B** | Delegação de métodos de classe para **free functions** (hot + control + telemetry) | **27,34** (`2,86×`) | **25,91** (`2,96×`) | **28,86** | **26,00** | **16,72** | **0 allocs / 0 B** em todas fases | 29/29 / 29/29 `BIT_EXACT` |
| **E04 + E05** | Tabelas pré-computadas (`PreparedPattern`) + pré-cálculo de passo no `Clock` | **13,91** (`5,62×`) | **12,72** (`6,02×`) | **15,07** | **15,38** | **11,42** | **0 allocs / 0 B** | 29/29 / 29/29 `BIT_EXACT` |
| **E03-C + D** | Hoisting escalar por bloco + inlining TU-local de envelopes em `MorseProcessor.ts` | **5,85** (`13,36×`) | **4,50** (`17,02×`) | **4,91** | **7,41** | **4,10** | **0 allocs / 0 B** | 29/29 / 29/29 `BIT_EXACT` *(após `Math.fround`)* |
| **E06** | Modos de medição (`MeteringModeId`: Off/Peak/Peak+RMS/Full+Scope) | **6,16** (`12,70×`) | **4,70** (`16,32×`) | **5,33** | **7,51** | **4,37** | **0 allocs / 0 B** | **69/69 / 69/69 `BIT_EXACT`** |
| **Manual C++20** | Referência manual (`morse_manual_ref.hpp`, mesmo host) | 3,20 | 2,63 | — | — | — | 0 | `5,96e-8` vs GeaStack |

*(Os números de E01–E06 acima são dos runs rápidos individuais por etapa; os números finais de M1 vs M1.5 vs Manual constam da comparação alternada de 5 execuções em `M1_5_BENCHMARKS.md`.)*

---

## 2. Análise Detalhada por Experimento

### E01 — Eliminação da Alocação de 196.608 B na Fronteira de Ciclo
- **Diagnóstico**: `morse_native_alloc_trace` mostrou que `CHAIN_SEQUENCES[this.chainMode]` em `src/dsp/Sequencer.ts` fazia o GeaStack emitir `gea::record::makeViewWithOrigin<gea_record_type_306, gea_record_type_311>`, instanciando sob demanda um slab thread-local `AllocationPool<192, 8>` de **196.608 B** na primeira fronteira de ciclo de **cada thread** (Thread 0 e Thread 1).
- **Mudança**: Substituído o lookup dinâmico de record por 4 campos escalares (`_chainSeq0..3`) e `_chainLength` atualizados no setter de `chainMode`.
- **Resultado**: **100% da alocação de 196.608 B eliminada** em Thread 0 e Thread 1 (`e01-alloc-trace.json`), mantendo `29/29 BIT_EXACT` em ambas as camadas.

### E02 — Substituição de Strings/Records Internos por Enums Numéricos
- **Diagnóstico**: Em caminhos de controle (`TransportState`, `ChainMode`, `Division`, `EnvelopeShape`, `StereoMode`), comparações de strings e records em TypeScript geravam ~301 tipos `gea_record_type_*` e dispatch pesado em `morse_native_entry.ts`.
- **Mudança**: Introduzidos enums numéricos internos (`TransportStateId`, `ChainModeId`, `divisionToIndex`, `divisionMultiplierFromIndex`) preservando 100% da API pública baseada em strings para a UI Web/Presets.
- **Resultado**: Redução de structs gerados (`301 -> 279`) e queda de `B06 p99` (modulação por bloco) de `198,11 µs` para `89,47 µs`, preparando o terreno para E03–E05.

### E03-B — Eliminação de `nativeClassMethodValue` via Free Functions
- **Diagnóstico**: Inspeção do C++ gerado revelou que **toda chamada a método de instância em TypeScript** (`this.clock.advance(...)`, `this.smoother.process()`, `this.sequencer.getStep(...)`) era compilada para `gea::nativeClassMethodValue(...)`, que:
  1. Impede o inlining entre métodos e gera chamadas indiretas via `CallableObject::callArgumentFrame`.
  2. Aloca dinamicamente estruturas auxiliares de método (responsáveis pelos `144 B`, `256 B`, `96 B` e `512 B` observados nas fases `COLD` e `TRANSITION`).
- **Mudança**: Extraída a lógica dos métodos de `Clock`, `GainSmoother`, `Sequencer`, `Envelope` e `MorseProcessor` para **funções livres exportadas** (`clockAdvanceSample`, `smootherProcess`, `sequencerGetStep`, etc.) recebendo a instância explicitamente; os métodos de classe permanecem como wrappers finos para manter compatibilidade total da API TypeScript.
- **Resultado**:
  - `nativeClassMethodValue = 0` nos 6 arquivos `.cpp` do DSP.
  - **Zerar completo de alocações RT**: `0 allocs / 0 deallocs / 0 B` em todas as fases (`COLD`, `WARM`, `TRANSITION`, `LONG_RUN`, `CROSS_THREAD`).
  - **Ganho de 2,86×–2,96× imediato**: `B01: 78,16 -> 27,34 µs`, `B02: 76,60 -> 25,91 µs`, `B07 (bypass): 66,25 -> 16,72 µs`.

### E04 + E05 — Pré-Cálculo de Padrões (`PreparedPattern`) e Fast-Path de Relógio (`Clock`)
- **Diagnóstico**: No loop por amostra, cada frame ainda recalculava parâmetros derivados de envelope (duração efetiva de gate, tempos de attack/release, flags de tie, coeficientes de curva) e durações de passo com swing no `Clock`.
- **Mudança**:
  - **E04 (`src/dsp/Envelope.ts`, `src/dsp/Sequencer.ts`)**: Criada estrutura `PreparedPattern` pré-computada via flag `dirty` (`sequencerEnsurePrepared`) apenas quando passos, shape, attack/release, gate ou BPM/divisão mudam — armazenando em arrays planos (`Float64Array`/`Uint8Array`) todos os parâmetros já resolvidos por passo e ratchet.
  - **E05 (`src/dsp/Clock.ts`)**: Pré-cálculo das durações de passos pares/ímpares com swing e fast-path escalar por amostra (`sampleCursor += 1`), chamando `clockHandleStepWrap` apenas nas fronteiras raras de passo (1 vez a cada ~6.000 amostras a 120 BPM / `1/16`).
- **Resultado**: Mais **~2× de aceleração** sobre E03-B (`B01: 27,34 -> 13,91 µs`, `B02: 25,91 -> 12,72 µs`), acumulando **`5,62×–6,02×`** sobre M1, com `0` alocações e `29/29 BIT_EXACT`.

### E03-C + D — Hoisting Escalar por Bloco, Inlining TU-Local e Descoberta `Math.fround`
- **Diagnóstico**: Em builds `per-file`, cada amostra ainda atravessava fronteiras de Translation Unit (TU) para chamar `smootherProcess`, `clockAdvanceSample` e `evaluateEnvelope`, além de reler repetidamente campos de objetos `gea::Ref<T>` (que impedem GCC de manter escalares em registradores devido a aliasing de ponteiros).
- **Mudança**:
  - **E03-C (Hoisting)**: Antes do loop de `frameCount` amostras em `MorseProcessor.ts`, os estados dos 5 smoothers (`depth`, `mix`, `outputGain`, `bypass`, `panic`), cursor/step do clock, parâmetros preparados do passo ativo (recarregados somente em `stepWrap`) e acumuladores de metering/scope são trazidos para variáveis locais escalares na stack e gravados de volta ao final do bloco.
  - **E03-D (Inlining TU-local)**: As curvas de envelope de hot-path foram tornadas acessíveis na própria TU de `MorseProcessor.ts` para permitir inlining direto pelo GCC `-O3` mesmo em compilação `per-file`.
- **Descoberta Crítica de Precisão (`Math.fround` / 1-ULP)**:
  - Ao substituir o buffer temporário `Float32Array(2)` de envelope da M1 por variáveis escalares locais (`double` em JS/TS), a primeira rodada de E03-C+D produziu **23/29 cenários `PASS_WITHIN_TOL` com erro de exatamente `1,192e-7` (`2^-23 = 1 ULP` em `float32`)** na Camada B vs M1 (porque na M1 o armazenamento em `Float32Array` arredondava `envL` e `1 - envL` para IEEE-754 `float32` antes da mistura final!).
  - Inserindo `Math.fround(envLRaw)` e `Math.fround(1.0 - envLRaw)` no ponto exato da fronteira de envelope, **29/29 cenários voltaram instantaneamente para `BIT_EXACT` (`0` diferenças bitwise em Camada A e Camada B)** com custo medido de apenas `~0,2 µs`/bloco.
- **Resultado**: Salto dramático para **`B01 = 5,85 µs` (`13,36×`)** e **`B02 = 4,50 µs` (`17,02×`)**!

### E06 — Modos de Medição Configuráveis (`MeteringModeId`)
- **Mudança**: Adicionado `MeteringModeId` (`Off=0`, `PeakOnly=1`, `PeakAndRms=2`, `FullWithScope=3`) em `DspTypes.ts`, `MorseProcessor.ts`, `morse_native_entry.ts` e `morse_c_api.h` (`MORSE_PARAM_METERING_MODE = 18`), mantendo compatibilidade total com `setMeteringEnabled(bool)` (`true -> FullWithScope`, `false -> Off`).
- **Resultado (5 execuções alternadas, 48 kHz / 128 frames)**:
  - `Off (B02)`: **`4,70 µs`** (`36,7 ns/fr`, `0,18%` CPU)
  - `PeakOnly (B01_PEAK)`: **`5,45 µs`** (`+0,75 µs`)
  - `PeakAndRms (B01_RMS)`: **`5,71 µs`** (`+1,01 µs`)
  - `FullWithScope (B01)`: **`6,16 µs`** (`+1,46 µs`)
  - Pull de telemetria (`B01_TELEM`, `morse_fill_telemetry` + 128 pts de scope): **`1,21 µs`** (`p99 = 1,25 µs`).

### E07 — Dimensionamento Configurável de Bloco e Auditoria de Vazamentos
- **Mudança**: Adicionadas `morse_create_with_block_size(sr, maxBlockFrames)` e `morse_instance_max_block_frames(h)` (suportando `32..4096` frames) na C API e em `morse_native_entry.ts`.
- **Resultado (`m15-memory-profile.json`)**:
  - Memória por instância escalou linearmente: **`16.260 B` @ 128 frames** (`2.048 B` I/O + `14.212 B` estado DSP) vs **`79.748 B` @ 4096 frames** (**`4,90×` menor**!).
  - **`0 B` retidos após `destroy`** para todos os tamanhos (`128/256/512/1024/4096`).
  - **`0 B` de vazamento** após 100 ciclos completos create/process/destroy (`5.654.973 B` idêntico antes, após 10, 50 e 100 ciclos).

### E08 — Auditoria Estrita de Tempo Real em 11 Fases (`--strict`)
- **Mudança**: Aprimorado `morse_native_alloc_trace.cpp` para envolver estritamente as chamadas DSP na thread de áudio durante `CROSS_THREAD` (evitando contabilizar o bloco de controle de `std::thread` na thread principal) e ativado modo `--strict` (exit code != 0 se qualquer alocação/desalocação ocorrer).
- **Resultado (`m15-alloc-trace.json`)**: **`0 allocs / 0 deallocs / 0 B`** em todas as 11 fases (`COLD`, `WARM`, `TRANSITION`, `LONG_RUN`, `CROSS_THREAD`).

### E09 — Matriz de Compilação e Flags de Runtime do GeaStack
- **Descoberta de Engenharia**:
  1. Em `--translation-units single`, `geatsc` coloca os símbolos globais em namespace anônimo — resolvido sem tocar `native/generated/` via `#include "morse_native_entry.cpp"` no adaptador gerado `native/adapter/morse_generated_binding.hpp`. Isso reduziu o tempo de build de **`261,7 s` para `71,5–75,5 s` (`3,5×` mais rápido)** e `.text` em **`-37,5%`** (`1,87 MB -> 1,17 MB`).
  2. Descobertas em `gea_runtime.h` as macros oficiais **`-DGEA_RUNTIME_SINGLE_THREADED=1 -DGEA_RUNTIME_COMPACT_ALLOCATION=1`**, que **eliminaram o aquecimento de slabs do `AllocationPool` e estruturas multi-thread**:
     - Init do runtime: **`3.765.564 B -> 21.820 B` (`172,6×` menor!!)**
     - 1ª instância (4096 fr): **`1.578.884 B -> 79.748 B` (`19,8×` menor!!)**
     - Total Runtime + 1 instância de 128 frames: cai de **`~5,34 MiB` para `~38,1 KiB`** com `0` alocações RT e `29/29 BIT_EXACT`!
  - Detalhes completos das 6 configurações GCC 12.2 em `docs/M1_5_BENCHMARKS.md` e `tools/parity/reports/e09-compiler-matrix.json`.

### E10 — 20 Microbenchmarks Isolados de Primitivas DSP (`K01`..`K20`)
- **Objetivo**: Isolar exatamente onde residem os últimos `1,79×–1,93×` de diferença entre M1.5 e C++20 manual.
- **Resultado (`tools/parity/reports/e10-microbench.json`, `20/20 BIT_EXACT`, `0` allocs)**:
  - **Paridade 1,0× com C++20 manual**: `Math.exp` (`1,00×`), `Math.pow` (`1,00×`), relógio escalar (`0,99×`), dispatch numérico (`0,91×`), chamada free-function single-TU (`1,00×`).
  - **Gargalos isolados reais do GeaStack**:
    - Lookup dinâmico por string em `Record` (`K18`): **`9,15×` mais lento** (`13,81` vs `1,51 ns/op`).
    - `Number.isFinite` em loop (`K16`): **`3,70×` mais lento** (`5,60` vs `1,51 ns/op`).
    - Indexação de `Float32Array`/`Float64Array`/`Uint8Array` (`K01/K02/K03/K09/K14`): **`1,94×–2,23×` mais lento** (`3,37–4,13` vs `1,51–2,13 ns/op`) devido à checagem de limites + indireção `data_` que bloqueia auto-vetorização SIMD sob `-fno-fast-math`.
  - **Conclusão quantitativa**: O overhead residual de `1,79×–1,93×` do MORSE M1.5 é **integralmente explicado** pela checagem de limites em `TypedArray` + `Number.isFinite` na sanitização de entrada!
