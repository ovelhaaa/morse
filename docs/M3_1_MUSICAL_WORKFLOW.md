# MORSE M3.1 — Fluxo Musical, Precisão e Produtividade

A M3.1 (`v0.3.1 experimental`) aprofunda a ergonomia de programação rítmica e performance ao vivo mantendo o mesmo chassi hardware `1080×620` (escalável `80%–200%`), a paleta alumínio/grafite/laranja e **zero alterações no DSP**.

---

## 1. Hierarquia Visual e Precisão dos Knobs

- **Separação visual primários vs secundários**:
  - Controles musicais primários (**DEPTH**, **GATE**, **MIX**) destacam-se com raio maior e anel/ponteiro de alto contraste para ajuste imediato durante performance.
  - Controles de modelagem (**ATTACK**, **RELEASE**, **SWING**, **OUTPUT**) mantêm proporção secundária equilibrada e legível em `100%–200%` DPI.
- **Zona de precisão / detent em `0.0 dB` no `OUTPUT`**:
  - O knob `OUTPUT` (`-24.0 dB` a `+12.0 dB`, normalizado `0.0 dB = 2/3 ≈ 0.6667`) possui marca física de `0 dB` no arco e resistência suave (*precision detent*) ao cruzar `0.0 dB` via `computeDetentDragDeltaNorm` em `PointerState.ts`.
  - Facilita retornar ao ganho unitário exato durante arraste contínuo sem travar o ajuste fino com `Shift + Arrastar` nem alterar a resposta de áudio.
- **Edição Numérica Direta (`OVERLAY_NUMERIC_EDIT`)**:
  - Clicar no rótulo de valor abaixo de qualquer um dos 7 knobs (`DEPTH`, `GATE`, `ATTACK`, `RELEASE`, `SWING`, `MIX`, `OUTPUT`) ou no visor de `BPM` (quando `SYNC OFF`) abre o campo de entrada numérica direta.
  - Aceita valores decimais e sinais (ex.: `-6.5`, `0`, `72`, `128.5`), aplica *clamp* automático ao intervalo oficial do parâmetro e confirma em `Enter` (emitindo `BEGIN_EDIT` → `CHANGE_PARAM` → `END_EDIT`) ou cancela sem efeitos em `Escape`.

---

## 2. Clareza de Bancos A / B, `FOLLOW` e Playhead em Passos Mudos

- **Botão `FOLLOW` no cabeçalho do sequenciador**:
  - Quando **`FOLLOW` está ativo** (padrão em performance/Chain), o editor acompanha automaticamente o banco em reprodução (`A` ou `B`) em modos `CHAIN AB / AABB / AAAB / ABBA`.
  - Quando **`FOLLOW` está desativado** (ou quando o músico seleciona manualmente o outro banco para editar enquanto o atual toca), o sequenciador permanece no banco em edição e exibe o badge claro **`EDITING B · PLAYING A`** (ou `EDITING A · PLAYING B`).
  - Ao editar o banco diferente do que está tocando, o playhead de áudio aparece como indicador secundário discreto sem confundir qual passo está soando.
- **Contraste do Playhead em passos desativados (Mute)**:
  - Quando o playhead percorre um passo desligado, um contorno/barra âmbar-branco de alta visibilidade mantém a referência rítmica do compasso clara mesmo em padrões esparsos.

---

## 3. Seleção Multi-Passo e Operações em Lote (`OVERLAY_SELECTION_TOOLS`)

- **Como selecionar**: `Shift + Arrastar` (ou arraste de seleção sobre a régua/passos) seleciona um intervalo contíguo `[selStart..selEnd]` dentro do comprimento ativo do padrão.
- **Barra de ações em lote** (exibida acima da grade quando há seleção):
  - **COPY**: copia os passos selecionados para a área de transferência interna (preservando `enabled`, `level`, `tieToNext`, `ratchet`, `gateOverride`).
  - **PASTE**: cola a partir do início da seleção atual respeitando `activeLength` e regras canônicas de Tie/Staccato/Ratchet (renderizado em grafite escuro desabilitado quando o clipboard está vazio).
  - **MUTE**: silencia todos os passos selecionados de forma atômica (limpando Ties dependentes conforme regras canônicas).
  - **ACCENT**: eleva o nível dos passos selecionados para `100%` e ativa passos desligados.
  - **STACC**: aplica Staccato (`gateOverride = 0.25`, limpando Tie de saída) em todos os passos do intervalo.
  - **CLEAR**: limpa seleção (`Escape` ou clique no botão `×`).
- Todas as operações em lote gravam um único ponto no histórico **Undo/Redo** (32 níveis) e emitem atualizações atômicas para o engine de áudio.

---

## 4. Gerador Euclidiano Configurável e `MUTATE` Controlado

### Euclidiano Configurável (`TOOLS → EUCLID`)
- Substitui o preset fixo único da M3.0 por painel interativo com controles:
  - **STEPS** (`1–32`)
  - **PULSES** (`0–STEPS`, ajustado automaticamente se `STEPS` diminuir)
  - **ROTATION** (`0–STEPS-1`)
- Usa o algoritmo canônico de Bjorklund (`generateEuclideanPattern` em `MorsePatternTools.ts`).
- **Undo integral**: o snapshot de Undo da M3.1 agora armazena `undoLength` além dos 32 passos, garantindo que `UNDO` após aplicar um padrão Euclidiano com comprimento diferente restaure **tanto os passos quanto o comprimento `STEPS` anterior** (emitindo `VST3_PARAM_STEPS` de volta ao host).

### `MUTATE` Controlado (`TOOLS → MUTATE`)
- Substitui aleatoriedade destrutiva por variação musical parametrizada (`applyControlledMutate` em `MorsePatternTools.ts`) com:
  - **Intensidade (`AMOUNT`)**: `LOW` (`15%`), `MED` (`35%`), `HIGH` (`60%`)
  - **Preservações selecionáveis**:
    - `KEEP TIES` (preserva ligaduras existentes)
    - `KEEP ACCENTS` (mantém acentos ≥ 95%)
    - `KEEP DOWNBEAT` (protege o passo 1)
  - **Semente determinística** incremental (garantindo reprodutibilidade entre TS Web e C++20 nativo sem `Math.random()` não-determinístico).
- Totalmente reversível via `UNDO`.

---

## 5. `RHYTHM ENVELOPE` de Alta Resolução (512 Pontos)

- Dobrou a resolução da curva de `256` para **512 pontos** (`ENVELOPE_PREVIEW_POINTS = 512`), com alocação fixa estática em `Float32Array` (`0` alocações por frame).
- **Preservação de pico para gates estreitos e ratchets**: em padrões de `32` passos com `gate` baixo (`1–10%`) ou `ratchet 4x`, cada amostra de pixel avalia o pico local do sub-intervalo, evitando que pulsos curtos "desapareçam" por aliasing visual.
- **Grade de Swing fiel**: as linhas verticais de passo refletem visualmente o deslocamento de `SWING` (`50%–75%`) usando `mapFractionToStepIndex`, alinhando perfeitamente a posição visual do playhead com a curva desenhada.
- **Destaque de seleção**: quando há um intervalo multi-passo selecionado, a região correspondente aparece sutilmente sombreada diretamente no visor `RHYTHM ENVELOPE`.

---

## 6. Paridade Web Preview vs Plugin Nativo

- O preview nativo no navegador (`?view=native-editor` ou botão discreto `PLUGIN UI` no cabeçalho do app Web) executa **exatamente o mesmo código TypeScript** compilado pelo GeaStack para o plugin VST3, com os mesmos 512 pontos de curva, `pointerLeave`/`captureLost`, política de teclado segura e `AudioEngine` limpo ao desmontar.
- O teste `U24` valida equivalência numérica e de comandos entre o runtime TypeScript no navegador e o snapshot C++20 nativo (`m31_native_snapshot.json`).
