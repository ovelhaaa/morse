# GeaDSP Compiler & Runtime Opportunities — Arquitetura para Compilação DSP de Classe Nativa

Esta análise identifica oportunidades concretas de evolução no compilador `@geastack/compiler@1.0.101`, no runtime `gea_runtime.h` e em um futuro plugin **GeaDSP** (construído sobre a API real de plugins do GeaStack em `node_modules/@geastack/compiler/dist/plugins/model.d.ts`). Todos os pontos abaixo são fundamentados diretamente nos dados medidos em E01–E10 e na auditoria de símbolos ELF (`tools/parity/reports/m15-runtime-audit.json`).

---

## 1. Onde Estão os Gargalos Restantes Hoje (Resumo Quantitativo)
Após as otimizações TypeScript da M1.5, o MORSE atingiu **`4,70 µs` (`1,79×` Manual)** e **`0` alocações RT**. Os gargalos remanescentes **não podem mais ser eliminados apenas editando TypeScript** — residem no codegen e no runtime `gea_runtime.h`:

| Gargalo Remanescente | Evidência Medida em M1.5 | Impacto Principal |
|---|---|---|
| 1. Bounds-check + indireção `TypedArray` em loops | E10 `K01/K02/K03/K09/K14`: **`1,94×–2,23×`** vs ponteiro bruto C++ | Explica quase todo o gap restante de `1,79×–1,93×` + bloqueia SIMD |
| 2. `Number.isFinite` lento no codegen | E10 `K16`: **`3,70×`** vs `std::isfinite` (`5,60` vs `1,51 ns/op`) | Penaliza sanitização de entrada de áudio |
| 3. `nativeClassMethodValue` em chamadas de método multi-TU | E03-B: **`2,86×` speedup** + eliminação de allocs ao reescrever métodos em free functions | Obriga estilo não-idiomático em TS para obter velocidade e zero-alloc |
| 4. Bloat do runtime dinâmico no binário (`gea::Value`, `DynamicObject`, `regex`) | Auditoria ELF (`m15-runtime-audit.json`): **`530.595 B` (35,5%)** + `regex::Pattern::matchAt` (`7.573 B`) linkados mesmo com 0 uso dinâmico | Impede `.text < 50 KiB` (bloqueia MCUs) |
| 5. Dependência obrigatória de `-fexceptions` | Auditoria ELF: `.gcc_except_table` (`211.490 B`) + `.eh_frame` (`146.004 B`) + `.eh_frame_hdr` (`22.852 B`) = **`380.346 B`** | Bloqueia bare-metal/MCU e infla binários |
| 6. `gea::record::makeViewWithOrigin` + `AllocationPool` TLS | E01: **`196.608 B`** alocados por thread ao indexar Record constante | Armadilha silenciosa de hard-RT em callbacks multi-thread |
| 7. Símbolos globais AST-mangled (`gea_global_decl_*`) | `generate.mjs` precisa extrair símbolos via regex; `single TU` coloca em namespace anônimo | Fragiliza integração C/VST3 e impede múltiplos módulos isolados |

---

## 2. Oportunidades de Alto Impacto no Compilador (`geatsc`)

### Oportunidade C1 — Desvirtualização Direta de Métodos de Classes Fechadas (Eliminação de `nativeClassMethodValue`)
- **Situação atual**: Em `per-file`, chamar `this.clock.advance()` gera `nativeClassMethodValue` + `CallableObject::callArgumentFrame`, mesmo quando a classe não é herdada, não escapa como valor dinâmico e tem certificado `certified: true` (`0` boxed).
- **Solução no compilador**: Quando o analisador semântico certifica que o receiver tem tipo exato de classe fechada (`final`) e o método não é sobrescrito, baixar a chamada diretamente para `gea_method_fn(self, args...)` em vez de empacotar em `nativeClassMethodValue`.
- **Impacto esperado**: Entrega os **`~2,9×` de ganho de E03-B e zero-alloc automaticamente**, sem exigir que autores de DSP refatorem todas as suas classes em free functions!

### Oportunidade C2 — Hoisting de Ponteiro Bruto de `TypedArray` + Eliminação de Bounds-Check em Loops Contados
- **Situação atual**: Em `for (let i = 0; i < n; i++) { out[i] = in[i] * gain; }`, cada acesso consulta comprimento/wrapper do `gea::Ref<gea::TypedArray<float>>`.
- **Solução no compilador**: Se `n <= arr.length` (provado por `Math.min(n, out.length, in.length)` ou guarda única antes do loop) e o buffer não escapa/não sofre `detach` dentro do loop, extrair `float* __restrict outPtr = out->data()` antes do loop.
- **Impacto esperado**: Fecha a lacuna de **`1,94×–2,23×`** medida em `K01/K02/K03/K09/K14`, habilita auto-vetorização SSE2/AVX2/NEON pelo GCC/Clang mesmo sob `-fno-fast-math` e aproxima o MORSE GeaStack de **`~1,05×–1,15×` do C++20 manual (`~2,8–3,2 µs`)**!

### Oportunidade C3 — Lowering Intrínseco de `Number.isFinite(x)` para `std::isfinite(x)`
- **Situação atual**: `K16` mostrou `5,60 ns/op` vs `1,51 ns/op` (`3,70×`).
- **Solução**: Quando o operando já tem carrier nativo `double` (certificado), emitir diretamente `std::isfinite(x)` (ou `__builtin_isfinite(x)`).
- **Impacto**: Ganho imediato de **`3,7×`** em `K16` e redução direta no hot path de sanitização do MORSE.

### Oportunidade C4 — Const-Folding / Static Switch para Lookups em `const Record` Imutáveis
- **Situação atual**: Indexar `const TABLE: Record<Key, readonly number[]> = { ... }` dispara `makeViewWithOrigin` + `AllocationPool<192,8>` (`196 KiB` por thread!).
- **Solução**: Reconhecer `Record` imutável de chaves finitas (`as const`) e baixar para `static constexpr` / `switch` sem criar views em heap.

### Oportunidade C5 — Anotação / Export C Estável (`@exportC` ou Manifesto de Símbolos)
- **Situação atual**: Bindings C precisam fazer regex sobre `gea_record_type_\d+` e `gea_global_decl_*`.
- **Solução**: Permitir emitir um header C estável (ou nomes determinísticos para funções exportadas no entrypoint), compatível inclusive com `--translation-units single`.

---

## 3. Oportunidades no Runtime (`gea_runtime.h`) — Perfil `GEA_RUNTIME_DSP_MINIMAL`

A auditoria de símbolos (`m15-runtime-audit.json`) e a descoberta de E09 (`-DGEA_RUNTIME_SINGLE_THREADED=1 -DGEA_RUNTIME_COMPACT_ALLOCATION=1`) provaram que o heap já caiu **`49,7×–133×`** (`5,05 MiB -> 38–101 KiB`). O próximo salto — viabilizar **microcontroladores (STM32H743 / ESP32 / RP2350)** e **plugins ultraleves** — depende de um perfil de runtime modular:

| Macro / Perfil Proposto | O que Remove de `gea_runtime.h` | Economia Direta Medida na Auditoria |
|---|---|---|
| `GEA_RUNTIME_NO_DYNAMIC_VALUE=1` | `gea::Value`, `DynamicObject`, `PropertyKey` + `std::sort/merge` de chaves, `dynamicStringPrototypeGet`, `dynamicArrayPrototypeGet` | **`~530 KiB`–`700 KiB`** de `.text` (elimina 35%+ do binário!) |
| `GEA_RUNTIME_NO_REGEX=1` | `gea::runtime::regex::Pattern::matchAt` e parser de RegExp | **`~15–25 KiB`** (hoje linkado com 0 uso!) |
| `GEA_RUNTIME_NO_CYCLE_COLLECTOR=1` | `collectReferenceCycles` (`6.179 B`), `dipCacheCell` (`8.272 B` BSS/TLS) e filas de ciclo (DSP tem grafos acíclicos!) | **`~100 KiB`** de `.text` + elimina risco de pausa de coleta |
| `GEA_RUNTIME_NO_EXCEPTIONS=1` | Substitui os `110` `throw` por `abort()` / `trap` / retorno de erro (habilita `-fno-exceptions`) | **`~380 KiB`** (`.gcc_except_table` + `.eh_frame` + `.eh_frame_hdr`) |
| `GEA_RUNTIME_FLOAT32_MODE` *(opcional)* | Suporte a tipo/anotação `f32` para FPU single-precision (ESP32-S3/P4, RP2350) | Elimina emulação software de `double` em MCUs `f32` |

> **Projeção realista**: combinando essas 4 guardas de pré-processador em um **`GEA_RUNTIME_DSP_MINIMAL`** sobre código certificado sem `--dynamic-fallback`, um binário DSP como o MORSE cairia de `1,19 MiB` `.text` para **`~50–120 KiB` `.text`** e **`~38 KiB` RAM**, destravando STM32H743 e aproximando-se da ordem de grandeza de C++ embarcado!

---

## 4. Viabilidade de um Plugin Oficial **GeaDSP** sobre a API de Plugins do GeaStack
Inspecionando `node_modules/@geastack/compiler/dist/plugins/model.d.ts`, confirmamos que o GeaStack já possui uma costura de extensão arquitetural real e limpa (usada internamente pelos plugins `gea`, `apple` e `webgl`):
- **`producers`**: executa durante a normalização com acesso ao TypeScript `checker` — permite reconhecer tipos e anotações DSP (ex.: `AudioBufferView`, `@dspHot`, `@noAlloc`, `f32`) e rejeitar em tempo de compilação qualquer violação de hard-RT (`new`, alocação de closure, acesso dinâmico a `Record`, exceção implícita)!
- **`lower`**: executa **antes** do lowering padrão do core para cada operação semântica — permite baixar loops de `TypedArray` para ponteiros `__restrict`, `Number.isFinite` para `std::isfinite`, e métodos de classes DSP para chamadas diretas sem `nativeClassMethodValue`!
- **`capabilities`**: funde-se ao manifesto de pré-voo (`preflight census`), permitindo declarar um alvo/runtime **`geadsp-minimal`** que garante em tempo de compilação que o módulo DSP **não** depende de `gea::Value`, `regex`, `Date`, `JSON`, `std::mutex` ou exceções!

**Conclusão arquitetural**: A ideia de um projeto **GeaDSP** não precisa ser um compilador escrito do zero — pode nascer como:
1. Um **verificador estático de subconjunto DSP** (`geadsp-check`) sobre o TypeScript Compiler API (aplicando as 10 regras de `GEADSP_TYPESCRIPT_GUIDELINES.md`), seguido por
2. Um **plugin de compilador + perfil de runtime mínimo** sobre a própria arquitetura de plugins do GeaStack (`model.d.ts`), se/quando a API de plugins externos for estabilizada upstream.
