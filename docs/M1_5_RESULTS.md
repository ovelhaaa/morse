# M1.5 Results — Síntese Executiva, Matriz de Viabilidade Atualizada e Decisão Estratégica para M2

## 1. Síntese das Evidências Verificadas em M1.5
A etapa **M1.5 — GeaStack DSP Optimization Lab** investigou experimentalmente até onde o código C++20 gerado pelo `@geastack/compiler@1.0.101` pode ser otimizado mantendo **100% do TypeScript (`src/dsp/`) como implementação canônica**, **sem `--dynamic-fallback`**, **sem `-ffast-math`**, **sem editar `native/generated/`** e **sem alterar a sonoridade ou os 16 presets do MORSE**.

| Eixo de Engenharia | Baseline M1 (Imutável) | Final M1.5 (Otimizado) | Melhoria Medida |
|---|---:|---:|---|
| **Desempenho `B01` (48 kHz / 128 fr, Med. ON)** | `78,26 µs` (`24,46×` Manual) | **`6,16 µs` (`1,93×` Manual)** | **`12,70×` mais rápido** (`0,23%` CPU, `432,7×` RT) |
| **Desempenho `B02` (48 kHz / 128 fr, Med. OFF)** | `76,69 µs` (`29,20×` Manual) | **`4,70 µs` (`1,79×` Manual)** | **`16,32×` mais rápido** (`0,18%` CPU, `567,4×` RT) |
| **Desempenho `96 kHz / 32 fr` (pior budget RT)** | `19,26 µs` (`5,78%` CPU) | **`1,39 µs` (`0,42%` CPU)** | **`13,86×` mais rápido** (`p99 = 2,38 µs`, `0` exc.) |
| **Alocações RT (11 fases, incl. `COLD`/`CROSS_THREAD`)** | `11` allocs (`590.864 B`) | **`0` allocs (`0 B`, `--strict`)** | **100% eliminadas** |
| **Paridade Camada A (TS vs C++ M1.5)** | `69/69 BIT_EXACT` | **`69/69 BIT_EXACT`** (`4,48M` frames) | `0` bit diffs, `0.00e+0` erro |
| **Paridade Camada B (M1.5 vs M1 Imutável)** | Referência | **`69/69 BIT_EXACT`** (`4,48M` frames) | **Identidade sonora bitwise preservada** |
| **Drift Temporal em 10 min (`28,8M` amostras)** | `0.000e+0` | **`0.000e+0`** (`1,15 s` = `522×` RT) | Determinismo exato preservado |
| **Heap Init + 1ª Instância (`4096 fr` -> `ST+Compact`)** | `5.050.374 B` (`4,82 MiB`) | **`101.568 B` (`99,2 KiB`)** | **`49,7×` menor** (`~37,2 KiB` @ `128 fr` = **`~133×`**!) |
| **Memória por Instância (`4096 fr` -> `128 fr`, E07)** | `69.992 B` | **`16.260 B`** (`0 B` leak em 100 ciclos) | **`4,30×` menor vs M1** / **`4,90×` vs M1.5 4096 fr** |
| **Tamanho `.text` e Tempo de Build (`per-file` -> `single -O2`)** | `1,87 MiB` / `261,7 s` | **`1,17 MiB` / `71,5 s`** | **`-37,5%` `.text`**, **`3,66×` build mais rápido** |
| **Suíte Unitária TypeScript (`npm test`)** | `23/23` | **`24/24`** (incl. `M15-REG-1`) | 100% verde |

---

## 2. Matriz de Viabilidade por Plataforma Atualizada (M1 -> M1.5)

| # | Plataforma Alvo | Veredito M1 | **Veredito M1.5** | Justificativa Técnica Baseada em Evidências |
|---|---|---|---|---|
| 1 | **Desktop Offline** (CLI, golden oracle, batch) | `GO` | **`STRONG GO`** | `69/69 BIT_EXACT`, `0` drift, **`433×–567×` tempo real** (10 min renderizados em `1,15 s`), `0` alocações. |
| 2 | **Desktop Real-Time** (standalone / host interativo) | `CONDITIONAL GO` | **`GO`** | `0,18%–0,23%` CPU @ 48 kHz/128 (`0,42%` @ 96 kHz/32), **`0` alocações mesmo em COLD e CROSS_THREAD**, `~38 KiB` RAM em `ST+Compact` @ 128 fr. |
| 3 | **VST3 Audio Plugin** (DAW multi-instância) | `NO-GO` | **`CONDITIONAL GO`** *(evoluiu significativamente!)* | Os 3 maiores bloqueadores de M1 caíram: CPU caiu de `~3%` para **`0,18%–0,23%`/instância** (32 instâncias = ~6–7% de 1 core!), alocações RT caíram para **`0 B`**, e RAM caiu para **`~16 KiB`/instância** (ou `~100 KiB` total em `ST+Compact`). **Pendências restantes para `GO` pleno em VST3**: (a) validar concorrência **paralela simultânea** em múltiplas threads de áudio (multi-track DAW) sem estado global `gSlots[16]` e sem `GEA_RUNTIME_SINGLE_THREADED=1`; (b) rodar ASan/UBSan + ThreadSanitizer em CI >= 16 GB RAM; (c) reduzir `.text` (`1,17 MiB` é aceitável em desktop VST3, mas pesado frente a ~20 KiB de C++ puro). |
| 4 | **WebAssembly (WASM)** | `UNVERIFIED` | **`UNVERIFIED`** | Não compilado com Emscripten em M1.5; continua desnecessário para a versão Web porque o `AudioWorklet` TypeScript já executa nativamente no V8 com as mesmas otimizações E01–E06 e zero overhead de download de `1,2 MiB`. |
| 5 | **ESP32-S3** (512 KiB SRAM, FPU `f32`, Flash) | `NO-GO` | **`NO-GO`** | Apesar da queda drástica de RAM (`~38 KiB` em `ST+Compact` caberia em SRAM!), **continua `NO-GO`** por: (a) `.text` de `1,19 MiB` + `371 KiB` de tabelas de exceção (`gea_runtime.h` não suporta `-fno-exceptions`); (b) aritmética `double` emulada por software na FPU `f32`; (c) licença GPL-3.0-only de `@geastack/chips`. |
| 6 | **ESP32-P4** (768 KiB SRAM, FPU `f32`) | `NO-GO` | **`NO-GO`** | Mesmo motivo de ESP32-S3: RAM agora caberia (`~38 KiB`), mas `.text` (`1,19 MiB`) + `-fexceptions` + `double` em FPU `f32` + runtime POSIX impedem firmware real. |
| 7 | **RP2350** (520 KiB SRAM, Cortex-M33 FPU `f32`) | `NO-GO` | **`NO-GO`** | Mesmo bloqueio de Flash/exceções/`double`/POSIX. |
| 8 | **STM32H743** (2 MiB Flash, 1 MiB SRAM, FPU `f64`) | `NO-GO` | **`NO-GO`** *(mais próximo, mas ainda bloqueado)* | Tem FPU `f64` e `38 KiB` caberia folgado na SRAM de 1 MiB, porém `.text` (`1,19 MiB`) + tabelas de exceção (`371 KiB`) + `libstdc++` ainda consomem >75% dos 2 MiB de Flash antes de HAL/FreeRTOS/USB Audio, e `gea_runtime.h` exige `-fexceptions` + headers POSIX. Só mudaria com um perfil `GEA_RUNTIME_DSP_MINIMAL` (`-fno-exceptions`, sem `gea::Value`/`regex`). |

---

## 3. Matriz de Decisão Estratégica para a Etapa M2 (Opções A / B / C / D)

| Critério | **Estratégia A**: Reescrever Núcleo em C++20 Manual | **Estratégia B**: **GeaStack + Subconjunto/Ferramental GeaDSP** *(TS Canônico)* | **Estratégia C**: Híbrida (TS Canônico + Kernel C++20 Manual para VST3/MCU, validado pelo harness M1/M1.5) | **Estratégia D**: Migrar DSP para Rust / Faust / AssemblyScript |
|---|---|---|---|---|
| **Fonte única de verdade (Web + Nativo)** | Não (duplica lógica TS Web vs C++) | **Sim (100% TypeScript `src/dsp/`)** | Não (2 implementações sincronizadas por 69 testes `BIT_EXACT`) | Parcial (exige WASM na Web ou reescrita) |
| **Desempenho Desktop / VST3 (48k/128)** | `2,6–3,2 µs` (`1,0×`) | **`4,7–6,2 µs` (`1,79×–1,93×`, `0,18%` CPU)** | `2,6–3,2 µs` (`1,0×`) | `~2,6–4,0 µs` (`1,0×–1,3×`) |
| **Zero Alocações RT** | Sim (`0 B`) | **Sim (`0 B` verificado em 11 fases)** | Sim (`0 B`) | Sim (Rust/Faust) |
| **Viabilidade VST3 Multi-Thread DAW** | Imediata (`GO`) | `CONDITIONAL GO` (requer validação TSan/multi-thread de `gea_runtime.h` e remoção de `gSlots[16]`) | **Imediata (`GO`)** | Alta, mas exige reescrever DSP inteiro |
| **Viabilidade Microcontroladores (MCU)** | **Imediata (`GO`, <20 KiB Flash, ~4 KiB RAM)** | **`NO-GO` hoje** (bloqueado por `1,19 MiB` `.text` + `-fexceptions` em `gea_runtime.h`) | **Imediata (`GO` via kernel C++20)** | Alta (Rust `no_std` / Faust C++), mas alto custo de reescrita |
| **Custo de Engenharia / Risco em M2** | Médio-Alto (manter paridade manual contínua) | **Muito Baixo para VST3/Desktop**, Alto para MCU (depende de mudanças no GeaStack upstream) | **Baixo-Médio** (reaproveita `morse_manual_ref.hpp` + harness de 69 cenários já pronto!) | Alto (nova linguagem/toolchain, quebra fluxo TS atual) |

---

## 4. Recomendação Objetiva para M2

**Recomendação Principal**: **Adotar Estratégia B (`GeaStack + GeaDSP`) como caminho primário para Desktop/VST3 experimental e laboratório de DSP em TypeScript**, combinada com **Estratégia C (núcleo C++20 mínimo validado pelo harness de 69 cenários)** **exclusivamente se/quando o alvo imediato incluir firmware de microcontroladores (ESP32/RP2350/STM32) ou certificação comercial VST3 multi-thread antes da existência de um `GEA_RUNTIME_DSP_MINIMAL` upstream.**

### Por quê?
1. **A M1.5 provou que o GeaStack NÃO é lento para DSP**: uma vez aplicadas as regras do subconjunto **GeaDSP** (E01–E06), o código gerado caiu de **`29,2×`** para **`1,79×`** da velocidade de C++20 escrito à mão (`0,18%` de CPU, **`0` alocações RT**, **`69/69 BIT_EXACT`**), mantendo uma única base de código TypeScript para Web `AudioWorklet` e Nativo C++20!
2. **Os 2 últimos bloqueadores para VST3 comercial e MCU estão claramente isolados no runtime `gea_runtime.h`** — e NÃO no DSP do MORSE:
   - Para **VST3**: precisa apenas de um teste de estresse **multi-thread paralelo** (2+ threads de áudio simultâneas em instâncias distintas) + CI com ASan/TSan + remoção do array estático `gSlots[16]` (retornando ponteiro opaco de instância).
   - Para **Microcontroladores**: depende de o GeaStack oferecer um perfil de runtime mínimo (`-fno-exceptions`, sem `gea::Value`/`DynamicObject`/`regex`, reduzindo `.text` de `1,19 MiB` para `<40 KiB`) — uma oportunidade concreta e de altíssimo valor para o projeto **GeaDSP** (documentada em `docs/GEADSP_COMPILER_OPPORTUNITIES.md` e `docs/GEASTACK_DSP_FINDINGS.md`).
3. **Plano Prático de Entrada na M2**:
   - **Passo M2.1 (1 semana)**: Validar concorrência paralela multi-thread + ASan/TSan (em runner >= 16 GB RAM) na ABI C atual (refatorada para handles sem `gSlots[16]`). Se passar sem locks no hot path, **construir o protótipo VST3 diretamente sobre GeaStack M1.5 (Estratégia B)**!
   - **Passo M2.2 (paralelo, pesquisa GeaDSP)**: Submeter `docs/GEASTACK_DSP_FINDINGS.md` ao time do GeaStack e iniciar um linter/checker estático **GeaDSP** (`geadsp-check`) que valide automaticamente as 10 regras de `docs/GEADSP_TYPESCRIPT_GUIDELINES.md` em qualquer projeto DSP TypeScript.
   - **Passo M2.3 (somente quando iniciar hardware embarcado)**: Usar a **Estratégia C** (expandir `morse_manual_ref.hpp` em C++20 `noexcept`/`-fno-exceptions` validado contra os mesmos 69 cenários) até que o GeaStack/GeaDSP suporte perfil bare-metal `<50 KiB` Flash.
