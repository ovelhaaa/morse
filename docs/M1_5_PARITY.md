# M1.5 Parity — Equivalência Numérica em Duas Camadas & Precisão Temporal

## 1. Arquitetura de Verificação em Duas Camadas
Na etapa M1.5 foi proibida qualquer flexibilização de tolerância (`maxAbsError <= 1e-5`, `rmsError <= 1e-6`, prioridade para `BIT_EXACT`) e qualquer alteração perceptível na sonoridade ou nos 16 presets de fábrica do MORSE. Para impedir que uma regressão introduzida simultaneamente em TypeScript e C++ passasse despercebida, o harness `tools/parity/run-parity.ts` foi expandido para validar **duas camadas independentes**:

1. **Camada A (TS M1.5 vs C++20 Nativo M1.5)**: verifica se o código C++20 gerado pelo GeaStack reproduz fielmente o DSP TypeScript canônico atual em todos os 69 cenários.
2. **Camada B (C++20 Nativo M1.5 vs Vetores Imutáveis do Baseline M1)**: compara cada amostra gerada pelo binário M1.5 contra os arquivos binários gravados antes de qualquer otimização (`tools/parity/reports/m1-baseline-vectors/`), provando que nenhuma otimização (E01–E09) alterou o áudio de saída do MORSE.

## 2. Resultado Final da Suíte Completa (69 Cenários)
Artefato canônico: `tools/parity/reports/parity-full-release-m15.json` (`-std=c++20 -O3 -DNDEBUG -fno-fast-math`, sem `--dynamic-fallback`).

| Métrica | Camada A (TS M1.5 vs C++ M1.5) | Camada B (C++ M1.5 vs M1 Imutável) |
|---|---|---|
| Cenários testados | **69 / 69** | **69 / 69** |
| Classificação `BIT_EXACT` | **69 / 69 (100%)** | **69 / 69 (100%)** |
| `PASS_WITHIN_TOL` | 0 | 0 |
| `FAIL` | **0** | **0** |
| Frames estéreo comparados | **4.480.926** (`8.961.852` amostras `float32`) | **4.480.926** (`8.961.852` amostras `float32`) |
| Diferenças bitwise | **0** | **0** |
| Pior erro absoluto máximo | **`0.00e+0`** | **`0.00e+0`** |
| Pior erro RMS | **`0.00e+0`** | **`0.00e+0`** |
| Tempo total de execução (69 cenários + 10-min drift) | **4,28 s** | *(incluído)* |

### Cobertura dos 69 Cenários
- **P01–P09**: DC, senoide, ruído, ligaduras (`ties`), acentos, todas as 4 curvas de envelope (`linear`, `smooth`, `exponential`, `optical`), ratchets `×2/×3/×4` com `gateOverride`.
- **P10–P14**: Modos estéreo (`linked`, `offset`, `inverse`, `independent`), fold mono→estéreo, padrão ímpar de 7 passos com swing de tercina (`66,67%`).
- **P15–P23**: Todos os 6 modos de encadeamento A/B (`A`, `B`, `AB`, `AABB`, `AAAB`, `ABBA`), troca quantizada e imediata de banco, ciclo completo de transporte (`Play/Pause/Restart/Stop/Panic/ReleasePanic`), automação ao vivo de BPM/passos/bypass.
- **P24_0–P24_13**: Todas as 14 divisões musicais (`1/1` até `1/64`, tercinas `T` e pontuadas `D`) a `123,4 BPM`.
- **P25–P32**: 5 BPMs não-inteiros (`73.7`, `91.3`, `123.4`, `137.9`, `179.5`) e 3 taxas de amostragem (`44.1 kHz`, `48 kHz`, `96 kHz`).
- **P33–P37**: Bloco unitário (`1` amostra), blocos primos irregulares (`16/127/257`), potências de dois (`32..1024`), blocos variáveis mistos e sanitização de `NaN/+Inf/-Inf`.
- **P38_01–P38_16**: Todos os **16 presets de fábrica** (2 ciclos completos cada).
- **P39–P40**: Rampa inicial de smoothers não-snapped e limites extremos de envelope (`0,1 ms` attack/release, gate `1%` e `100%`).

## 3. Estudo de Caso: Descoberta do 1-ULP (`Math.fround`) em E03-C+D
Durante a otimização de hoisting escalar (`E03-C`), removemos o scratch buffer `Float32Array(2)` que armazenava os envelopes `L/R` por amostra no código original da M1, mantendo `envL` e `envR` diretamente em variáveis `number` (`double` IEEE-754).

- **Observação na Camada B**: 23 de 29 cenários rápidos mudaram de `BIT_EXACT` para `PASS_WITHIN_TOL` com `maxAbsError = 1,1920929e-7` (**exatamente `2^-23 = 1 ULP` em `float32`**). A Camada A continuava `BIT_EXACT` porque TS e C++ ambos haviam perdido o truncamento intermediário!
- **Explicação matemática**: Na M1, escrever `envBuf[0] = envL` em um `Float32Array` aplicava arredondamento `float64 -> float32` antes da expressão `dry * (1 - env) + wet * env`. Em escalares `double`, esse arredondamento ocorria apenas ao gravar `outL[i]`.
- **Resolução**: Aplicar `Math.fround(envLRaw)` (e `Math.fround(1.0 - envLRaw)` no modo `inverse`) restaurou **`BIT_EXACT` (0 bit diffs)** em **69/69 cenários na Camada A e 69/69 cenários na Camada B**, ao custo irrisório de `~0,2 µs`/bloco.
- **Lição metodológica**: Sem a Camada B contra o baseline imutável, uma divergência silenciosa de 1-ULP teria passado despercebida pela Camada A.

## 4. Auditoria de Drift Temporal em 10 Minutos (28.800.000 Amostras)
Configuração adversa: `48.000 Hz`, `123,4 BPM`, divisão `1/16T`, comprimento `7 passos`, swing `57%`, duração contínua de `600 s` (`28.800.000` amostras).

| Métrica | TypeScript M1.5 | C++20 Nativo M1.5 | Analítico Independente |
|---|---:|---:|---:|
| Passo final | `4` | `4` | `4` |
| Ciclos completados | `1.057` | `1.057` | `1.057` |
| Fase final do passo | `0.8771929824572599` | `0.8771929824572599` | `0.8771929824576308` |
| Diferença TS vs C++ | **`0.000e+0`** | **`0.000e+0`** | `3.71e-13` (acúmulo normal `float64` em 28,8M passos) |
| Tempo de execução C++20 (10 min de áudio) | — | **`1,15 s`** (`521,7×` tempo real) | — |

## 5. Paridade da Referência Manual C++20 & Testes Unitários TypeScript
- **Referência Manual (`morse_manual_ref.hpp`)**: verificada automaticamente no início de cada execução de `morse_native_benchmark` ao longo de **`1.500 blocos` (`192.000 frames` = >2 ciclos completos a 120 BPM)**, alcançando **`maxAbsErr = 5,9604645e-8`** (`0,5 ULP` em `float32`).
- **Suíte Vitest (`npm test`)**: **24/24 testes aprovados** em `src/tests/dsp.test.ts`, incluindo o novo teste de regressão **`M15-REG-1`** para troca quantizada de banco A/B em fronteira de ciclo.
- **Matriz E09 (6 configurações GCC 12.2)**: todas as 6 configurações (`per-file -O3`, `single -O2`, `single -O3`, `single -O3 --gc-sections`, `single -O3 -flto`, `single -O3 SINGLE_THREADED+COMPACT_ALLOCATION`) passaram **100% `BIT_EXACT`** em Camada A e Camada B.
- **Microbenchmarks E10 (20 kernels `K01..K20`)**: **20/20 `BIT_EXACT` (`maxAbsErr = 0.0e+0`)** entre GeaStack C++20 e C++20 manual.
