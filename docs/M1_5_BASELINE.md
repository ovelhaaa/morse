# M1.5 Baseline — Estado Imutável Pré-Otimização & Inventário de Ambiente

## 1. Propósito e Protocolo de Comparação
Para garantir que todos os ganhos medidos na etapa **M1.5 — GeaStack DSP Optimization Lab** sejam cientificamente auditáveis e livres de mistura entre ambientes externos e locais, o estado intacto da etapa M1 foi congelado, compilado e arquivado **na mesma máquina e com as mesmas flags de compilação** antes de qualquer modificação no núcleo DSP (`src/dsp/`).

- **Binários imutáveis preservados**: `/native/m1-baseline/bin/` (`morse_native_runner`, `morse_native_parity`, `morse_native_allocation_test`, `morse_native_memory_profile`, `morse_native_benchmark`, `morse_native_alloc_trace`).
- **Vetores canônicos de saída M1 (Camada B)**: `/tools/parity/reports/m1-baseline-vectors/` + `/tools/parity/reports/m1-baseline-reference.json` (69 cenários completos, 4.480.926 frames estéreo).
- **Relatórios M1 preservados**: nenhum arquivo `docs/M1_*.md` foi alterado.

## 2. Inventário de Hardware e Toolchain (Ambiente Local de Execução)

| Componente | Especificação Medida |
|---|---|
| Sistema Operacional | Linux x86_64 |
| CPU | 2 vCPUs (container virtualizado) |
| Memória RAM / Swap | 4.096 MiB RAM / 0 MiB Swap |
| Compilador C++ | `g++ (Debian 12.2.0-14+deb12u1) 12.2.0` |
| Clang | **NÃO DISPONÍVEL** (`UNVERIFIED` nesta máquina) |
| CMake | Não instalado (pipeline direto em Node.js via `tools/geastack/build.mjs`) |
| Ferramentas ELF | `nm`, `size`, `readelf`, `objdump` disponíveis |
| Node.js / npm | `node v22.24.0` / `npm 10.9.9` |
| Compilador GeaStack | `@geastack/compiler@1.0.101` (sem `--dynamic-fallback`) |
| Flags Release (M1 e M1.5) | `-std=c++20 -O3 -DNDEBUG -fno-fast-math` |

> **Nota sobre restrições de ambiente**: devido ao limite rígido de 4 GiB RAM sem swap, builds `-fsanitize=address,undefined` (`--config san`) e `geatsc --translation-units balanced` excedem a memória/tempo do container e são marcados explicitamente como não verificados localmente (`UNVERIFIED` / `ABORTED_CONTAINER_TIMEOUT`), nunca simulados.

## 3. Métricas do Baseline Intacto M1 (Capturadas Localmente)

### 3.1 Paridade Numérica M1 (`parity-full-release-m1-baseline.json`)
- **Suíte completa**: **69/69 `BIT_EXACT`** (`0` falhas, `0` diferenças bitwise).
- **Frames estéreo comparados**: **4.480.926** (`8.961.852` amostras `float32`).
- **Erro máximo absoluto / RMS**: `0.00e+0` / `0.00e+0`.
- **Drift temporal em 10 minutos** (28.800.000 amostras @ 48 kHz, 123,4 BPM, `1/16T`, 7 passos, swing 57%): `0.000e+0` (`step=4`, `cycles=1057`).

### 3.2 Alocações em Tempo Real M1 (`m1-baseline-alloc-trace.json`)
O novo harness de rastreamento com stack traces (`morse_native_alloc_trace`, interceptando `operator new/delete` e `malloc/calloc/realloc/free`) identificou **11 alocações de heap (590.864 B no total)** nas fases de áudio/transição do código M1:

| Fase | Categoria | Allocs | Deallocs | Bytes | Causa Raiz (Stack Trace) |
|---|---|---:|---:|---:|---|
| `cold_first_block_128` | COLD | 2 | 1 | 144 B | `nativeClassMethodValue` em `Sequencer` (128 B + 16 B) |
| `cold_1000_blocks_crossing_cycle_boundary` | COLD | 1 | 0 | **196.608 B** | `AllocationPool<192,8>::takeFresh` via `record::makeViewWithOrigin` ao indexar `CHAIN_SEQUENCES[chainMode]` |
| `warm_1000_blocks_steady` | WARM | 0 | 0 | 0 B | — |
| `transition_all_chain_modes_and_100_boundaries` | TRANSITION | 1 | 1 | 256 B | `nativeClassMethodValue` em setter de `Sequencer` |
| `transition_all_envelope_shapes` | TRANSITION | 0 | 0 | 0 B | — |
| `transition_all_stereo_modes` | TRANSITION | 2 | 2 | 96 B | `nativeClassMethodValue` em setters de `Sequencer` (32 B + 64 B) |
| `transition_reset_and_restart` | TRANSITION | 0 | 0 | 0 B | — |
| `transition_telemetry_fill_100` | TRANSITION | 1 | 1 | 512 B | `nativeClassMethodValue` / tabela de método em `fillTelemetry` |
| `long_run_5000_blocks` | LONG_RUN | 0 | 0 | 0 B | — |
| `cross_thread_sequential_audio_thread` | CROSS_THREAD | 2 | 1 | **196.624 B** | Thread-local `AllocationPool<192,8>` (`196.608 B`) na nova thread + `16 B` |
| `cross_thread_worker_warm_check` | CROSS_THREAD | 2 | 1 | **196.624 B** | Thread-local `AllocationPool<192,8>` (`196.608 B`) em worker thread + `16 B` |

> **Descoberta crítica de M1.5 logo no baseline**: na M1 havia-se presumido que o pico de `196.608 B` era um `CycleState`/`DipCache` genérico. O stack trace real de `morse_native_alloc_trace` provou a causa exata: `gea::record::makeViewWithOrigin` acionado por `CHAIN_SEQUENCES[chainMode]` no `Sequencer`, que alocava um slab **thread-local** de 192 KiB em **toda thread nova** que cruzasse uma fronteira de ciclo!

### 3.3 Perfil de Memória M1 (`m1-baseline-memory-profile.json`)
- **Init global do runtime GeaStack**: **4.095.615 B** (`~3,91 MiB` live; `RSS = 13.316 KiB`).
- **1ª instância (4096 frames)**: **+954.728 B** (`~932 KiB`, incluindo aquecimento de `AllocationPool`).
- **Instâncias 2..16 (4096 frames)**: **+69.992 B/instância** (`65.536 B` de buffers I/O + `4.456 B` de estado).
- **Pico com 16 instâncias + processamento**: **6.499.602 B** (`~6,20 MiB`).
- **Vazamento em 100 ciclos create/process/destroy**: `0 B` (`5.378.493 B` constante).

### 3.4 Desempenho M1 (`m15-comparative-benchmarks.json`, 5 execuções alternadas, 48 kHz / 128 frames)
- **GeaStack M1 com medidores (`B01`)**: mediana **78,26 µs** (`p99 = 174,57 µs`, `611,4 ns/frame`, `2,93%` CPU, `34,08×` RT) — **24,46×** mais lento que a referência manual C++20 (`3,20 µs`).
- **GeaStack M1 sem medidores (`B02`)**: mediana **76,69 µs** (`p99 = 147,78 µs`, `599,1 ns/frame`, `2,88%` CPU, `34,77×` RT) — **29,20×** mais lento que a referência manual C++20 (`2,63 µs`).

## 4. Correção de Regressão Pré-Otimização (`M15-REG-1`)
Durante a inspeção do estado inicial do repositório foi corrigido o comportamento de **troca quantizada de banco A/B** em fronteira de ciclo quando um novo banco é enfileirado durante o playback, acompanhado pelo teste unitário dedicado **`M15-REG-1`** em `src/tests/dsp.test.ts` (elevando a suíte TypeScript para **24/24 testes Vitest aprovados**).
