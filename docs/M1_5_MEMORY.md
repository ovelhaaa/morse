# M1.5 Memory — Perfil de Heap, Escalonamento por Bloco, Compact Runtime e Auditoria ELF

## 1. Resumo Executivo de Memória
Na etapa M1, o consumo de memória era o principal bloqueador para plugins multi-instância e plataformas embarcadas (`~3,91 MiB` de init global + `~932 KiB` na 1ª instância + `~68 KiB` por instância adicional). Na etapa M1.5, duas alavancas independentes transformaram completamente esse perfil:

1. **Alavanca de API/DSP (E07)**: `morse_create_with_block_size(sampleRate, maxBlockFrames)` (`32..4096` frames) reduziu a memória por instância em **`4,90×`** para blocos típicos de áudio (`16.260 B` @ 128 frames vs `79.748 B` @ 4096 frames), com **`0 B` retidos após `destroy`** e **`0 B` de vazamento em 100 ciclos**.
2. **Alavanca de Runtime GeaStack (E09)**: as macros oficiais de `gea_runtime.h` **`-DGEA_RUNTIME_SINGLE_THREADED=1 -DGEA_RUNTIME_COMPACT_ALLOCATION=1`** reduziram o heap de inicialização do runtime em **`172,6×`** (`3.765.564 B -> 21.820 B`) e eliminaram os slabs pré-alocados do `AllocationPool` na 1ª instância (**`1.578.884 B -> 79.748 B`**, `19,8×` menor).

| Cenário de Heap (Bytes Live) | M1 Default (`4096 fr`) | M1.5 Default (`4096 fr`) | M1.5 Default (`128 fr`) | M1.5 `ST+Compact` (`4096 fr`) | M1.5 `ST+Compact` (`128 fr`, proj. linear)* |
|---|---:|---:|---:|---:|---:|
| Init global do runtime (`__gea_top_level`) | 4.095.615 B (`3,91 MiB`) | 3.761.079 B (`3,59 MiB`) | 3.761.079 B | **21.820 B (`21,3 KiB`)** | **21.820 B (`21,3 KiB`)** |
| 1ª instância (com slabs / sem slabs) | 954.728 B (`932 KiB`) | 1.578.884 B (`1,51 MiB`) | *(slabs + 16,3 KiB)* | **79.748 B (`77,9 KiB`)** | **16.260 B (`15,9 KiB`)** |
| Cada instância adicional (2..16) | 69.992 B (`68,4 KiB`) | 79.748 B (`77,9 KiB`) | **16.260 B (`15,9 KiB`)** | 79.748 B (`77,9 KiB`) | **16.260 B (`15,9 KiB`)** |
| **Total Runtime + 1 instância** | **5.050.374 B (`4,82 MiB`)** | **5.339.994 B (`5,09 MiB`)** | — | **101.568 B (`99,2 KiB`)** | **`~38.080 B (~37,2 KiB)`** |
| Fator vs M1 Baseline | `1,00×` | `0,95×` | — | **`49,7×` menor** | **`~132,6×` menor** |

*\*Valores de `21.820 B` (init) e `79.748 B` (1ª instância `4096 fr`) foram medidos diretamente em `e09-compiler-matrix.json` (`gcc_single_O3_st_compact`); o delta exato de buffers I/O entre `4096 fr` (`65.536 B`) e `128 fr` (`2.048 B`) é exatamente `63.488 B` (`79.748 - 63.488 = 16.260 B`), medido diretamente em `m15-memory-profile.json`.*

---

## 2. Escalonamento Linear por Tamanho de Bloco (E07)
Artefato: `tools/parity/reports/m15-memory-profile.json`.

| `maxBlockFrames` | Buffers I/O Teóricos (`4 × N × 4 B`) | Estado DSP + Tabelas `PreparedPattern` | Total Live / Instância | Allocs na Criação | Retido Após `destroy` | Redução vs 4096 fr |
|---:|---:|---:|---:|---:|---:|---:|
| **128** | 2.048 B | 14.212 B | **16.260 B** (`15,9 KiB`) | 60 | **0 B** | **`4,90×`** |
| **256** | 4.096 B | 14.212 B | **18.308 B** (`17,9 KiB`) | 60 | **0 B** | `4,36×` |
| **512** | 8.192 B | 14.212 B | **22.404 B** (`21,9 KiB`) | 60 | **0 B** | `3,56×` |
| **1024** | 16.384 B | 14.212 B | **30.596 B** (`29,9 KiB`) | 60 | **0 B** | `2,61×` |
| **4096** | 65.536 B | 14.212 B | **79.748 B** (`77,9 KiB`) | 60 | **0 B** | `1,00×` |

- **Explicação dos `+9.756 B` de estado DSP vs M1 (`14.212 B` vs `4.456 B`)**: corresponde exatamente aos arrays pré-computados `PreparedPattern` de E04 (bancos A e B, canais L e R, 32 passos × tabelas `Float64Array`/`Uint8Array`) que viabilizaram a aceleração de `16,3×` no loop de áudio.
- **Explicação do aumento na 1ª instância no modo default (`954 KiB -> 1,51 MiB`)**: no allocator default do GeaStack (sem `COMPACT_ALLOCATION`), cada nova classe de tamanho de objeto pré-aquece um slab em `AllocationPool`. Os arrays `PreparedPattern` (mais 36 objetos na criação) ativaram slabs adicionais na 1ª instância (e um novo slab na 11ª/12ª instância). Sob `GEA_RUNTIME_COMPACT_ALLOCATION=1`, **esse custo inteiro desaparece** (`1.578.884 B -> 79.748 B`).

## 3. Estabilidade de Ciclo de Vida, Pool de 16 Instâncias e Teste de Vazamento
Artefato: `tools/parity/reports/m15-memory-profile.json`.

- **Limite do pool (`maxInstances = 16`)**: `poolLimitEnforced = true` (17ª criação rejeitada limpidamente).
- **Isolamento lógico entre instâncias**: `logicalIsolationPass = true` (instâncias simultâneas com BPMs/presets distintos não sofrem interferência cruzada).
- **Teste de 100 ciclos `create -> process -> destroy`**:
  - `liveBytesBefore`: `5.654.973 B`
  - `liveBytesAfter10`: `5.654.973 B`
  - `liveBytesAfter50`: `5.654.973 B`
  - `liveBytesAfter100`: `5.654.973 B`
  - **Vazamento detectado**: **`0 B`** (`unboundedGrowthDetected = false`).

---

## 4. Auditoria de Tamanho de Binário, Seções ELF e Símbolos (Seção 18)
Artefatos: `tools/parity/reports/m15-runtime-audit.json` (`nm -S --size-sort -C` + `readelf -S` no binário Release `per-file -O3`) e `tools/parity/reports/e09-compiler-matrix.json` (comparação de `.text` com `single TU` e `--gc-sections`).

### 4.1 Seções ELF (`morse_native_benchmark`, Release `per-file -O3`)

| Seção ELF | Tipo | Tamanho (Bytes) | Observação |
|---|---|---:|---|
| `.text` | `PROGBITS` | **1.426.136 B** (`1,36 MiB`) | Cai para **`1.169.963 B` (`1,12 MiB`, -37,5% vs `size` total)** em `single TU -O2` |
| `.strtab` | `STRTAB` | 314.432 B | Nomes mangled longos de `gea_record_type_*` / `gea_body_fn_decl_*` (removível com `strip`) |
| `.gcc_except_table` | `PROGBITS` | **211.490 B** (`206 KiB`) | Custo direto das ~110 chamadas `throw` em `gea_runtime.h` |
| `.eh_frame` | `PROGBITS` | **146.004 B** (`143 KiB`) | Tabelas de unwind de exceções C++ |
| `.symtab` | `SYMTAB` | 97.200 B | Tabela de símbolos (removível com `strip`) |
| `.rodata` | `PROGBITS` | 20.280 B | Constantes e literais |
| `.bss` / `.tdata` / `.data` | — | 13.536 / 9.168 / 6.068 B | Estado estático e thread-local (incluindo `dipCacheCell` = `8.272 B`) |

> **Impacto de exceções no binário**: `.gcc_except_table` + `.eh_frame` + `.eh_frame_hdr` somam **380.346 B (`~371 KiB`)** exclusivamente para dar suporte a exceções C++ que o DSP do MORSE nunca lança!

### 4.2 Distribuição de Símbolos por Categoria (`3.880` símbolos totais)

| Categoria de Símbolo | Bytes | % do Total Auditado | Diagnóstico |
|---|---:|---:|---|
| `gea_dynamic_string_record` (`gea::Value`, `DynamicObject`, `PropertyKey`, `StringPrototype`, `ArrayPrototype`) | **530.595 B** | **35,5%** | **Maior fonte de bloat**: runtime dinâmico JS linkado mesmo em código 100% tipado sem `--dynamic-fallback`! |
| `dsp_user_code` (`gea_program___gea_top_level::*`) | **477.103 B** | **31,9%** | Código gerado do MORSE + inicializadores de módulo (`f178_module_body` = `30.173 B` + `10.935 B .cold`) |
| `std_and_crt` (`libstdc++`, `std::sort/merge` de `PropertyKey`, `main`) | 238.251 B | 15,9% | Grande parte são instâncias de `std::__merge_adaptive`/`std::__insertion_sort` sobre `gea::PropertyKey` |
| `gea_typed_array` (`TypedArray<T>`) | 121.903 B | 8,2% | Implementação completa de `TypedArray` JS (métodos não usados como `subarray`, `set`, iteradores) |
| `gea_alloc_ref` (`AllocationPool`, `collectReferenceCycles`, `dipCacheCell`) | 102.062 B | 6,8% | Coletor de ciclos (`6.179 B`) + pools + `dipCacheCell` (`8.272 B`) |
| `gea_method_callable` (`CallableObject`) | 20.882 B | 1,4% | Muito reduzido após E03-B (restam apenas wrappers da API de entrada) |
| `gea_math_num_regex_json` (incl. `regex::Pattern::matchAt`) | 3.565 B *(+ `7.573 B` em `regex::Pattern::matchAt`)* | ~0,7% | **Motor de Regex linkado no binário mesmo com ZERO uso de RegExp no DSP!** |

### 4.3 Efeito de `--gc-sections` e `single TU` (E09)
- Passar `-ffunction-sections -fdata-sections -Wl,--gc-sections` descartou **`1.403` seções mortas**, mas o tamanho total de `.text` ainda permaneceu em **`1.194.277 B` (`1,14 MiB`)** em `gcc_single_O3_st_compact`.
- **Por que `--gc-sections` não elimina os `530 KiB` de `gea::Value`/`DynamicObject`/`regex`?** Porque `gea_runtime.h` mantém tabelas de dispatch virtual/prototype interconectadas (`dynamicStringPrototypeGet`, `dynamicArrayPrototypeGet`, `Value::getProperty`) referenciadas a partir da inicialização do runtime e dos headers de `Ref/TypedArray`. Eliminar esse bloat requer um **perfil de runtime mínimo** (`GEA_RUNTIME_DSP_MINIMAL`) ou separação de módulos no próprio GeaStack — detalhado em `docs/GEADSP_COMPILER_OPPORTUNITIES.md`.
