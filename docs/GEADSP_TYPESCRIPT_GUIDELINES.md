# GeaDSP TypeScript Guidelines — Regras Empíricas para DSP em Tempo Real com GeaStack

Este guia reúne as regras práticas, reutilizáveis e **comprovadas experimentalmente (E01–E10)** para escrever motores DSP em TypeScript que compilam via GeaStack (`@geastack/compiler@1.0.101`) para C++20 com **zero alocações em tempo real** e desempenho **~1,5×–1,9× do C++20 escrito à mão**.

---

## Regra 1 — Nunca chame métodos de classe no hot path (use Free Functions)
- **Evidência**: **E03-B** reduziu `B01` de `78,16 µs` para `27,34 µs` (**`2,86×`**) e eliminou `144 B`, `256 B`, `96 B` e `512 B` de alocações RT ao zerar `nativeClassMethodValue` nos 6 módulos DSP.
- **Por quê**: Em compilação `per-file`, cada chamada `obj.method(...)` gera `gea::nativeClassMethodValue` + `CallableObject::callArgumentFrame`, bloqueando inlining e alocando metadados sob demanda.
- **Padrão GeaDSP**: Mantenha a classe pública para ergonomia/UI, mas delegue toda lógica de áudio, controle e telemetria a funções livres exportadas que recebem a instância como primeiro argumento:
```ts
// RUIM (gera nativeClassMethodValue em multi-TU):
const g = this.smoother.process();

// BOM (chamada estática direta, zero alocação):
export function smootherProcess(s: GainSmoother): number { ... }
const g = smootherProcess(p.depthSmoother);
```

## Regra 2 — Nunca indexe `Record<UnionString, T>` dinamicamente no hot path
- **Evidência**: **E01** eliminou uma alocação thread-local de **`196.608 B`** (`AllocationPool<192,8>::takeFresh` via `gea::record::makeViewWithOrigin`) acionada por `CHAIN_SEQUENCES[chainMode]`. **E10 (`K18` vs `K19`)** provou que lookup por string em `Record` custa **`13,81 ns/op`** vs **`1,81 ns/op`** em dispatch numérico (**`7,6×` mais lento**; **`9,15×`** vs C++ manual).
- **Padrão GeaDSP**: Converta strings de UI na borda (setter público) para `const enum` / inteiros (`0..N`) ou campos escalares pré-resolvidos (`_chainSeq0..3`).

## Regra 3 — Faça Hoisting de Estado de Objetos para Variáveis Locais Escalares no Loop de Bloco
- **Evidência**: **E03-C+D** reduziu `B02` de `12,72 µs` para **`4,50 µs`** (**`2,83×` adicional**, acumulando **`16,3×–17,0×`** sobre M1).
- **Por quê**: Campos dentro de `gea::Ref<T>` vivem na heap atrás de ponteiros que o GCC precisa recarregar/regravar a cada iteração devido a aliasing conservador e chamadas entre TUs.
- **Padrão GeaDSP**: No início de `processBlock(p, ..., frameCount)`, copie smoothers, cursores de relógio, acumuladores de metering e parâmetros do passo ativo para `let` locais (`number`); escreva de volta na struct apenas **1 vez ao final do bloco** (e recarregue parâmetros do passo somente no evento raro de `stepWrap`).

## Regra 4 — Pré-compute Estruturas Derivadas em Arrays Tipados Planos (`PreparedPattern`) com Dirty Flag
- **Evidência**: **E04+E05** reduziu `B01` de `27,34 µs` para **`13,91 µs`** (**`1,97×`**) com apenas `+9,8 KiB` por instância.
- **Padrão GeaDSP**: Sempre que um parâmetro de configuração mudar (BPM, divisão, passos, shape, attack/release), marque `dirty = true`. Na borda do bloco (`ensurePrepared`), recalcule em `Float64Array`/`Uint8Array` pré-alocados tudo o que depende da configuração (durações, recíprocos, curvas, flags de tie/ratchet) para que o loop por amostra execute apenas multiplicações, somas e comparações simples.

## Regra 5 — Isole Eventos Raros (Step Wrap / Cycle Boundary) do Fast-Path por Amostra
- **Evidência**: **E05** (`Clock.ts`) + **E10 (`K15`)** atingiram **`1,63 ns/op` (`0,99×` do C++20 manual!)** no acumulador de relógio por amostra.
- **Padrão GeaDSP**: O corpo do loop por amostra deve conter apenas o caminho comum (`cursor += 1.0; if (cursor >= stepDuration) { handleWrap(...); }`). Toda lógica de wrap, troca quantizada de banco e avanço de encadeamento A/B deve ficar fora do caminho rápido.

## Regra 6 — Mantenha Helpers de Hot-Path na Mesma Translation Unit (ou Compile com `--translation-units single`)
- **Evidência**: **E03-D** + **E09** mostraram que funções pequenas chamadas por amostra em outro `.ts` não sofrem inlining em `--translation-units per-file`. Colocá-las na mesma TU (ou usar `--translation-units single`, que também reduz build em `3,6×` e `.text` em `-37,5%`) libera o otimizador interprocedural do GCC.

## Regra 7 — Evite `Float32Array` Temporário por Amostra; Use `Math.fround()` Apenas Onde Paridade `f32` Exigir
- **Evidência**: **E10 (`K01/K02/K03/K09`)** mostrou que cada leitura/escrita em `TypedArray` custa `~1,8 ns` extras sobre ponteiros C++ brutos (checagem de limites + bloqueio de SIMD). Na E03-C, eliminar o buffer `envBuf = Float32Array(2)` economizou 4 acessos de `TypedArray`/amostra; quando a paridade bitwise com M1 exigiu arredondamento `float32`, `Math.fround(x)` (`K20`, `~0,2 µs`/bloco) restaurou **`69/69 BIT_EXACT`**.
- **Padrão GeaDSP**: Prefira escalares locais para intermediários; nunca crie `new Float32Array(...)` dentro de `process()` e minimize o número de leituras/escritas em `TypedArray` por amostra (leia `inL[i]` uma única vez para uma variável local).

## Regra 8 — Atenção ao Custo de `Number.isFinite()` em Loops Apertados
- **Evidência**: **E10 (`K16`)** revelou que `Number.isFinite(x)` no GeaStack custa **`5,60 ns/op` (`3,70×` mais lento que `std::isfinite` em C++ manual: `1,51 ns/op`)**.
- **Padrão GeaDSP**: Em DSP de alta densidade de canais onde sanitização de `NaN`/`Inf` seja crítica, teste `x === x && x > -1e20 && x < 1e20` (ou sanitize apenas na borda de entrada de áudio, nunca em sinais internos já garantidamente finitos). *Nota: no MORSE mantivemos `Number.isFinite` na borda de entrada para preservar `BIT_EXACT` no cenário P37 (`NaN/+Inf/-Inf`), pois o ganho total já atingiu `0,18%` CPU.*

## Regra 9 — Torne Telemetria e Medição Escalonáveis (`MeteringModeId`) e Zero-Alloc
- **Evidência**: **E06** mostrou economia progressiva de **`1,46 µs`/bloco** (`6,16 -> 5,71 -> 5,45 -> 4,70 µs`, até **`-23,7%`**) entre `FullWithScope`, `PeakAndRms`, `PeakOnly` e `Off`, enquanto o pull de telemetria (`morse_fill_telemetry`) custa apenas `1,21 µs` com `0 B` alocados.
- **Padrão GeaDSP**: Nunca retorne objetos literais `{ peakL, rmsL, ... }` em métodos de telemetria; escreva em campos escalares / `Float32Array` pré-alocados que a camada nativa copia para uma `struct` C plana.

## Regra 10 — Use `maxBlockFrames` Configurável + Flags de Runtime Apropriadas ao Alvo
- **Evidência**: **E07** reduziu a memória por instância em **`4,90×`** (`79,7 KiB -> 16,3 KiB` @ 128 fr). **E09** mostrou que `-DGEA_RUNTIME_SINGLE_THREADED=1 -DGEA_RUNTIME_COMPACT_ALLOCATION=1` (para alvos single-owner/embedded/standalone) reduz o heap inicial em **`172,6×`** (`3,77 MiB -> 21,8 KiB`).
- **Checklist Automatizável (`geadsp-check` futuro)**:
  1. Zero `new` / array literal `[...]` / object literal `{...}` dentro de funções anotadas `@dsp-hot`.
  2. Zero chamadas `this.foo()` ou `dep.bar()` em `@dsp-hot` (somente free functions).
  3. Zero indexação dinâmica de `Record<string, ...>` em `@dsp-hot`.
  4. Zero `string` comparisons (`=== '...'`) em `@dsp-hot`.
  5. Todos os buffers dimensionados na construção (`maxBlockFrames`), nunca redimensionados em `process()`.
