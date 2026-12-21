# M1.5 Real-Time Audit — Auditoria Estrita de Alocações, Determinismo e Fronteira Web/Nativa

## 1. Metodologia da Auditoria (M1 vs M1.5)
A auditoria de tempo real foi reforçada na etapa M1.5 com um binário dedicado (`native/tests/morse_native_alloc_trace.cpp`) que intercepta **todas** as primitivas de alocação do processo (`operator new`, `operator new[]`, `operator delete`, `operator delete[]`, `--wrap=malloc`, `--wrap=calloc`, `--wrap=realloc`, `--wrap=free`), registra stack traces simbolizados via `backtrace()`/`dladdr()` e executa **11 fases distintas** cobrindo 5 categorias de risco em tempo real:

1. **`COLD`**: primeiro bloco absoluto de áudio (sem warmup prévio) + primeiros 1.000 blocos cruzando múltiplas fronteiras de ciclo.
2. **`WARM`**: 1.000 blocos em regime permanente.
3. **`TRANSITION`**: troca por todos os 6 modos de chain + 100 fronteiras de ciclo, todas as 4 curvas de envelope, todos os 4 modos estéreo, `reset()`/`restart()`, e 100 chamadas de `morse_fill_telemetry()`.
4. **`LONG_RUN`**: 5.000 blocos contínuos (`640.000` frames estéreo).
5. **`CROSS_THREAD`**: criação da instância na Thread 0 (UI/controle) seguida de processamento de áudio em Threads 1 e 2 (`std::thread` simulando callback de áudio do SO/DAW).

No modo `--strict` (`npm run m15:allocations`), **uma única alocação ou desalocação em qualquer das 11 fases causa falha imediata (exit code != 0)**.

---

## 2. Comparação Direta: M1 Intacto vs M1.5 Otimizado

Artefatos: `tools/parity/reports/m1-baseline-alloc-trace.json` vs `tools/parity/reports/m15-alloc-trace.json`.

| # | Categoria | Fase Testada | M1 Allocs / Deallocs | M1 Bytes | M1.5 Allocs / Deallocs (`--strict`) | M1.5 Bytes | Causa Eliminada em M1.5 |
|---|---|---|---:|---:|---:|---:|---|
| 1 | `COLD` | `cold_first_block_128` | 2 / 1 | 144 B | **0 / 0** | **0 B** | E03-B (`nativeClassMethodValue`) |
| 2 | `COLD` | `cold_1000_blocks_crossing_cycle_boundary` | 1 / 0 | **196.608 B** | **0 / 0** | **0 B** | E01 (`CHAIN_SEQUENCES` -> escalares) |
| 3 | `WARM` | `warm_1000_blocks_steady` | 0 / 0 | 0 B | **0 / 0** | **0 B** | — |
| 4 | `TRANSITION` | `transition_all_chain_modes_and_100_boundaries` | 1 / 1 | 256 B | **0 / 0** | **0 B** | E03-B (`nativeClassMethodValue`) |
| 5 | `TRANSITION` | `transition_all_envelope_shapes` | 0 / 0 | 0 B | **0 / 0** | **0 B** | — |
| 6 | `TRANSITION` | `transition_all_stereo_modes` | 2 / 2 | 96 B | **0 / 0** | **0 B** | E03-B (`nativeClassMethodValue`) |
| 7 | `TRANSITION` | `transition_reset_and_restart` | 0 / 0 | 0 B | **0 / 0** | **0 B** | — |
| 8 | `TRANSITION` | `transition_telemetry_fill_100` | 1 / 1 | 512 B | **0 / 0** | **0 B** | E03-B (`fillTelemetry` free-fn) |
| 9 | `LONG_RUN` | `long_run_5000_blocks` | 0 / 0 | 0 B | **0 / 0** | **0 B** | — |
| 10 | `CROSS_THREAD` | `cross_thread_sequential_audio_thread` | 2 / 1 | **196.624 B** | **0 / 0** | **0 B** | E01 (sem `AllocationPool<192,8>` TLS) |
| 11 | `CROSS_THREAD` | `cross_thread_worker_warm_check` | 2 / 1 | **196.624 B** | **0 / 0** | **0 B** | E01 (sem `AllocationPool<192,8>` TLS) |
| | **TOTAL** | **Todas as 11 fases** | **11 / 7** | **590.864 B** | **0 / 0** | **0 B** | **100% Zero-Alloc em Tempo Real** |

> **Nota de rigor metodológico sobre `CROSS_THREAD`**: na primeira versão do harness, `std::thread` alocava 16 B de control block na Thread 0 ao criar a thread antes da execução do lambda. O harness foi corrigido para ativar `g_tracking` estritamente dentro da thread de áudio (envolvendo apenas as chamadas `morse_process_*` / `morse_set_*` / `morse_fill_telemetry`), refletindo exatamente o contrato real de um callback de áudio em DAW/hardware.

---

## 3. Verificação Adicional (`morse_native_allocation_test`)
O teste original de alocações da M1 (`morse_native_allocation_test`, via `--wrap=malloc/calloc/realloc/free`) também foi reexecutado na M1.5 (`tools/parity/reports/m15-allocations.json`) e passou com **`0` alocações e `0 B`** em todos os cenários (`first_block_128`, `steady_state_1000_blocks_metering_on_run1`, `steady_state_1000_blocks_metering_on_run2`, `steady_state_1000_blocks_metering_off`, `live_param_changes`, `reset_and_restart`, `telemetry_fill_100`).

---

## 4. Auditoria Estática do Código Gerado e de `gea_runtime.h`

### 4.1 Código Gerado pelo MORSE (`native/generated/*.cpp`)
- **`nativeClassMethodValue` nos 6 módulos DSP** (`Clock`, `Envelope`, `GainSmoother`, `MorseProcessor`, `PatternEngine`, `Sequencer`): reduzido de dezenas de sites na M1 para **`0`** na M1.5.
- **`gea::record::makeViewWithOrigin` no hot path**: **`0`** ocorrências.
- **Alocações de heap (`new` / `makeRef` / `TypedArray::create`) no caminho de `process` / `setParam` / `fillTelemetry`**: **`0`** ocorrências.

### 4.2 Riscos Residuais em `gea_runtime.h` (Camada de Runtime, Fora do Hot Path do MORSE)
Mesmo com o hot path do MORSE 100% livre de alocações em runtime, a auditoria estática de `gea_runtime.h` (`56.492` linhas) aponta três riscos estruturais do runtime geral do GeaStack que ainda precisam ser considerados antes de produção hard-RT / embarcada:

1. **Sincronização (`std::mutex` / `std::atomic`)**: no build default (multi-thread), `gea_runtime.h` contém `12` sites de `std::mutex` e contagem atômica em `Ref<T>` para o coletor de ciclos.
   - **Mitigação validada em E09**: compilar com `-DGEA_RUNTIME_SINGLE_THREADED=1` remove a sincronização por mutex/atômicos do runtime interno — válido quando cada instância ou processo de áudio opera em modelo single-owner (ou em instâncias isoladas com controle lock-free externo), mas **inadequado** se múltiplos threads de áudio em um DAW compartilharem o mesmo `gea_runtime` global em um único plugin DLL sem isolamento!
2. **Exceções C++ (`110` sites `throw` + `371 KiB` de `.gcc_except_table`/`.eh_frame`)**: o hot path do MORSE nunca dispara exceções (todos os acessos a `TypedArray` estão dentro de limites garantidos e entradas são sanitizadas), mas o binário ainda depende de `-fexceptions` porque `gea_runtime.h` não compila com `-fno-exceptions`.
3. **Estado global compartilhado (`gSlots[16]` e `gea_global_decl_*`)**: a ABI C experimental atual guarda instâncias em um array global do módulo GeaStack. Para VST3 multi-instância em DAWs que processam trilhas em paralelo em múltiplas threads simultâneas, o modelo de estado global + refcounting compartilhado do `gea_runtime.h` exige validação explícita de concorrência paralela (multi-thread simultâneo) ou compilação de instâncias sem estado global compartilhado.

---

## 5. Fronteira Honesta: Nativo C++20 vs Web `AudioWorklet`
- **Nativo C++20 (ABI C M1.5)**: **`0` alocações / `0 B`** no caminho de áudio, incluindo `morse_fill_telemetry()` (que preenche uma struct C plana pré-alocada pelo caller).
- **Aplicação Web (`src/worklets/morse.worklet.ts`)**: o núcleo DSP (`MorseProcessor`) dentro do `AudioWorklet` executa sem alocações por amostra após inicialização, beneficiando-se das mesmas otimizações E01–E06 (free functions, `PreparedPattern`, hoisting escalar, `MeteringModeId`). Entretanto, a comunicação periódica de telemetria (`~20–30 Hz`) entre o `AudioWorkletProcessor` e a thread principal da UI utiliza `this.port.postMessage(...)` (structured clone do navegador), que é inerentemente gerenciada pelo runtime Web Audio do browser e não constitui hard-RT determinístico sem GC. Essa distinção é documentada explicitamente para não superestimar garantias de tempo real no navegador.
