# MORSE M3.1 — Segurança de Interação, Ponteiro, Foco e Teclado

Esta especificação documenta as garantias de estabilidade de entrada introduzidas na M3.1 (`v0.3.1 experimental`) na camada canônica TypeScript (`PointerState.ts`, `MorseMiniController.ts`), na ponte C++ (`morse_ui_bridge.{h,cpp}`), na view VSTGUI (`MorseVstguiView.{h,cpp}`) e no preview Web (`NativeEditorPreview.tsx`).

---

## 1. Eliminação do Bug de Sentinela `(-1000, -1000)` durante Arraste

### Problema na M3.0
Na M3.0, tanto `MorseVstguiView::onMouseExitEvent` quanto o preview Web chamavam `pointerMove(-1000.0, -1000.0)` quando o cursor saía da janela. Caso o usuário estivesse arrastando um knob (por exemplo `DEPTH` ou `OUTPUT`) ou arrastando o nível de um passo e o cursor cruzasse a borda da janela, o controlador interpretava `y = -1000` como um deslocamento vertical abrupto, saltando o parâmetro para o extremo (`100%` ou `+12 dB`) e potencialmente gravando picos indesejados na automação da DAW.

### Solução M3.1
1. **Eventos dedicados `pointerLeave()` e `pointerEnter()`**:
   - `MorseVstguiView::onMouseExitEvent()` chama exclusivamente `ui_->pointerLeave()` (nunca mais injeta coordenadas sintéticas `-1000`).
   - `MorseVstguiView::onMouseEnterEvent()` chama `ui_->pointerEnter()`.
   - `NativeEditorPreview.tsx` utiliza `onPointerLeave` -> `uiPointerLeave()` e `onPointerEnter` -> `uiPointerEnter()`.
2. **Continuidade segura de arraste fora da janela**:
   - Se `pointerLeave()` ocorre **sem** gesto ativo, apenas limpa o estado visual de hover (`hoveredControl = NONE`, `hoveredStep = -1`) e marca a área afetada como suja.
   - Se `pointerLeave()` ocorre **durante** um arraste ativo (`knob`, `step level`, `step paint`, `selection drag`), o estado de captura permanece preservado sem alterar o valor do parâmetro e sem disparar `endEdit` prematuro até que `pointerUp()` ou `captureLost()` aconteça.
3. **Validação defensiva de coordenadas (`isValidPointerCoord`)**:
   - `PointerState.ts` rejeita `NaN`, `±Infinity`, valores absurdos (`|x| > 8192` ou `|y| > 8192`) e explicitamente a sentinela legada `(x <= -999 && y <= -999)`. Qualquer entrada inválida é descartada sem mutar parâmetros.

---

## 2. Perda de Captura e Foco (`captureLost()`)

Quando o sistema operacional ou a DAW rouba o foco da janela do plugin (ex.: `Alt+Tab`, diálogo modal do host, cancelamento de mouse via `onMouseCancelEvent`, `looseFocus()` no VSTGUI ou `blur` / `lostpointercapture` no navegador):

- `captureLost()` encerra com segurança qualquer gesto ativo:
  - Para arraste de knob: emite exatamente **um** evento `UI_EVENT_END_EDIT` correspondente ao parâmetro ativo, prevenindo gestos "pendurados" na automação Touch/Latch da DAW.
  - Para pintura/nível/seleção de passos: limpa flags de arraste sem gerar edições fantasmas adicionais.
  - Reseta hover e fecha qualquer estado transitório pendente.
- Idempotente: chamadas repetidas de `captureLost()` ou `pointerUp()` sem gesto ativo emitem `0` eventos.

---

## 3. Segurança de Hover e Automação Touch/Latch

- Mover o mouse livremente sobre knobs, passos, pontes Tie, botões ou barras de ferramenta **nunca** gera eventos `BEGIN_EDIT`, `CHANGE_PARAM`, `END_EDIT` ou `STEP_EDIT`.
- Somente cliques ou arrastes intencionais iniciam edição de parâmetros, mantendo o indicador "dirty" do projeto da DAW limpo ao simplesmente abrir ou inspecionar a interface.

---

## 4. Política de Teclado Segura para DAW (Zero Roubo de Atalhos)

Em plugins VST3 incorporados a DAWs como REAPER, teclas globais (`Space` para Play/Stop, `R` para gravar, `Ctrl+S` para salvar projeto, `M` para mute de faixa) pertencem ao host.

Na M3.1:
- **Estado normal (sem entrada numérica aberta)**:
  - `MorseVstguiView::onKeyboardEvent()` verifica `ui_->getOpenOverlay() == 7` (`OVERLAY_NUMERIC_EDIT`). Quando falso, retorna imediatamente sem marcar `event.consumed = true`, garantindo que **100% dos atalhos sejam propagados à DAW**.
  - No `MorseMiniController.ts`, `handleKeyDown()` retorna `0` (não consumido) para qualquer tecla fora do modal de edição numérica.
- **Somente quando o modal `OVERLAY_NUMERIC_EDIT` está aberto**:
  - Consome exclusivamente dígitos `0–9`, `.`, `-`, `+`, `Backspace`, `Delete`, `Enter` (confirma com clamp ao range válido) e `Escape` (cancela sem emitir eventos de parâmetro).
  - Teclas fora desse conjunto (ex.: `Space`) não corrompem o campo e não ficam presas.

---

## 5. Verificação Automatizada

| ID | Cenário Verificado | Camada | Resultado |
|---|---|---|---|
| `S01` | `pointerLeave` durante arraste de `DEPTH` não provoca salto de parâmetro | Vitest + C++20 (`m31_capture_and_verify`) + X11 test | **PASS** |
| `S02` | `pointerLeave` sem arraste limpa hover sem emitir eventos de edição | Vitest + C++20 | **PASS** |
| `S03` | Sentinela legada `(-1000,-1000)` e `NaN`/`Infinity` ignorados durante arraste | Vitest + C++20 | **PASS** |
| `S04` | `captureLost` durante arraste de knob emite exatamente 1 `END_EDIT` e limpa estado | Vitest + C++20 | **PASS** |
| `S05` | Atalhos da DAW (`Space`, `R`, `Ctrl+S`) retornam não-consumidos fora do modal numérico | Vitest + C++20 | **PASS** |
| `S06` | `OVERLAY_NUMERIC_EDIT` consome dígitos/`Enter`/`Escape` com clamp e cancelamento limpo | Vitest + C++20 | **PASS** |
