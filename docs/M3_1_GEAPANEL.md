# MORSE M3.1 — Evolução do GeaPanel e Compilação Estrita GeaStack

O **GeaPanel** (`experiments/geastack-ui/src/geapanel/`) é o toolkit vetorial experimental em TypeScript canônico compilado para C++20 pelo `@geastack/compiler@1.0.101` (**sem `--dynamic-fallback`**) que alimenta tanto o editor VSTGUI nativo quanto o preview Web Canvas 2D do MORSE.

---

## 1. Primitivas e Contratos Evoluídos na M3.1

| Módulo GeaPanel | Evolução M3.1 | Benefício |
|---|---|---|
| `PointerState.ts` | Adicionadas `isValidPointerCoord()` (rejeita `NaN`, `±Inf`, `|coord| > 8192` e sentinela `(-1000,-1000)`), separação limpa `pointerLeave` / `pointerEnter` / `captureLost`, e `computeDetentDragDeltaNorm()` para zona de precisão `0.0 dB` | Elimina saltos de parâmetro ao sair da janela e oferece detent tátil preciso sem alterar o DSP |
| `RotaryKnob.ts` | Suporte a marca física de detent (`detentNorm`, usada em `0.0 dB` no `OUTPUT`), diferenciação de escala entre knobs primários (`DEPTH`, `GATE`, `MIX`) e secundários (`ATTACK`, `RELEASE`, `SWING`, `OUTPUT`) | Hierarquia visual imediata durante performance em `100%–200%` DPI |
| `EnvelopePlot.ts` | Suporte a curvas de **512 pontos** (`Float32Array` fixo sem alocações), linhas de grade com `SWING` geométrico fiel e região de destaque para seleção multi-passo | Precisão visual em padrões de 32 passos, gates estreitos e ratchets 4× |
| `MorsePatternTools.ts` | Novo módulo puro determinístico: Bjorklund Euclidiano (`steps/pulses/rotation`), `MUTATE` controlado com PRNG determinístico (`seed`) e preservação de Ties/Accents/Downbeat, e operações em lote multi-passo | 100% idêntico entre Web TypeScript e C++20 nativo sem `Math.random()` |

---

## 2. Disciplina de Compilação Estrita GeaStack `1.0.101`

Durante a M3.1 foram mantidas integralmente as restrições de compilação nativa sem fallback dinâmico:
- **Zero `--dynamic-fallback`**: `npm run ui:generate` gera `experiments/geastack-ui/native/generated/morse_ui_entry.cpp` (`26,193` linhas C++20, `0` refusals).
- **Idempotência de ABI / ODR (`gea_runtime.h`)**:
  - `diff -q native/generated/gea_runtime.h experiments/geastack-ui/native/generated/gea_runtime.h` confirmado **`ODR_IDENTICAL`**.
  - **Descoberta importante de ABI em linkagem manual**: todas as unidades de tradução GeaStack (DSP + UI + ponte) ligadas no mesmo executável **devem** concordar quanto à macro `GEA_RUNTIME_COMPACT_ALLOCATION` (`0` ou `1`). No `plugin/CMakeLists.txt`, `morse_geastack` exporta `PUBLIC GEA_RUNTIME_COMPACT_ALLOCATION=1` quando `MORSE_RUNTIME_COMPACT=ON`, garantindo consistência automática em todos os alvos VST3 e testes no CI.
- **Padrões TypeScript compatíveis com GeaStack estrito verificados na M3.1**:
  - Evitar `String.fromCharCode()` em caminhos compilados pelo `geatsc` (substituído por lookup em tabela fixa de caracteres `"0123456789.-+"` em `MorseMiniController.ts`).
  - Usar aritmética inteira/float explícita e buffers `Float32Array`/`Int32Array` pré-alocados no `MorseMiniState` (garantindo `0` alocações por frame em `renderFrame()`).
  - Separar claramente constantes inteiras de overlay (`OVERLAY_NUMERIC_EDIT = 7`, `OVERLAY_SELECTION_TOOLS = 8`) e expor getters inteiros diretos na ponte C++ (`getOpenOverlay()`, `getActiveDragKnob()`, `getFollowPlayback()`, `getSelStart()`, `getSelEnd()`).

---

## 3. Verificação da Arquitetura Compartilhada

- **Comandos por frame (estado padrão M3.1):** `485` comandos vetoriais, `581` bytes de arena de texto, `514` pontos de polilinha (ou `1028` em estéreo L/R), **`0` overflows** (`kMaxCommands=2048`, `kMaxPolyPoints=4096`, `kMaxTextArena=16384`).
- **Equivalência Web vs Nativo (`U24`):** verificada automaticamente no Vitest contra `experiments/geastack-ui/artifacts/m31_native_snapshot.json`.
