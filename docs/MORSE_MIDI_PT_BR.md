# MORSE v0.3.2.1 — Guia de MIDI e Performance ao Vivo (PT-BR)

Este guia explica como controlar o **MORSE** sem tirar as mãos da guitarra usando controladores MIDI USB, pedaleiras com footswitches e pedais de expressão no **REAPER**.

> **Importante**: O MORSE **nunca** abre portas MIDI físicas diretamente. O **REAPER** controla seus dispositivos MIDI e envia as mensagens para a pista do MORSE, evitando conflitos de porta ou travamentos ao usar várias instâncias.

---

## 1. Configurando o MIDI no REAPER (Passo a Passo)

1. Conecte sua pedaleira MIDI, teclado ou controlador USB-MIDI antes de abrir o REAPER.
2. No REAPER, vá em **Options → Preferences → Audio → MIDI Devices**.
3. Na lista de entradas (**MIDI inputs**), clique duas vezes no seu controlador e marque:
   - **Enable input**
   - **Enable input for control messages** *(opcional, apenas se quiser usar também o Learn nativo do REAPER)*
4. Crie duas pistas (ou use uma pista com roteamento de entrada MIDI):
   - **Pista 1 — Guitarra**: entrada mono da interface de áudio, monitoração ligada, **FX: `VST3: MORSE`**.
   - **Pista 2 — Controle MIDI**: entrada = seu controlador MIDI (`All Channels` ou o canal da pedaleira), **Record Armed** e **Monitor Input** ligados, sem saída de áudio (**Master send desligado**).
5. Arraste o botão **ROUTE** da **Pista 2 (MIDI)** para cima da **Pista 1 (Guitarra)**:
   - Em **Audio**: selecione `None`.
   - Em **MIDI**: selecione `All → All` (ou o canal desejado).
6. Abra a janela do **MORSE**, clique em **`MIDI`** no rodapé e vá na aba **`MONITOR`**. Mexa um pedal ou knob — as mensagens `MIDI CC` devem aparecer imediatamente no monitor!

---

## 2. Perfis Prontos (`PROFILES`)

Na janela **`MIDI` → aba `PROFILES`**, você pode carregar um perfil pronto com um clique:

| Perfil | Ideal para | Principais Mapeamentos |
|---|---|---|
| **MORSE Performance Default** | Setup completo (Expressão + Knobs + 4 Footswitches) | `CC 11` Depth, `CC 20` Mix, `CC 21` Gate, `CC 28` Output (`≤ 0 dB`), `CC 80` Bypass, `CC 81` Bank A/B, `CC 85` Tap Tempo, `CC 86/87` Prev/Next Preset, `CC 88` Restart, `CC 89` Performance Mode |
| **Two Footswitches** | Pedaleira compacta de 2 botões | `CC 80` Bypass (Toggle), `CC 81` Bank A/B (Toggle) |
| **Four Footswitches** | Pedaleira de palco de 4 botões | `CC 80` Bypass, `CC 81` Bank A/B, `CC 85` Tap Tempo, `CC 87` Next Preset |
| **Expression Pedal** | Foco em expressão sem saltos (**Pickup ON**) | `CC 11` Depth (S-Curve), `CC 1` Mix, `CC 7` Output (`≤ 0 dB`, EaseOut), `CC 80` Bypass |
| **Keyboard Controller** | Teclado/Controlador com modwheel e knobs | `CC 1` Depth, `CC 74` Gate, `CC 71` Swing, `CC 73` Attack, `CC 72` Release, `CC 64` Sustain→Bypass (Momentary), `CC 81` Bank A/B |
| **Empty** | Começar do zero com MIDI Learn | Nenhum slot ativo |

---

## 3. Usando o `MIDI LEARN`

1. Abra **`MIDI`** no rodapé do MORSE.
2. Selecione um slot existente ou clique em **`+ ADD SLOT`**.
3. Escolha o parâmetro ou ação alvo (ex.: `DEPTH`, `MIX`, `BYPASS`, `BANK A/B`, `TAP TEMPO`, `NEXT PRESET`).
4. Clique em **`MIDI LEARN`**. Um banner laranja **`LEARNING — MOVE A MIDI CC (0..119)`** aparecerá.
5. Pise no footswitch ou mova o knob/pedal de expressão no seu controlador.
6. O canal e o CC serão capturados automaticamente!
   - *Segurança*: CCs reservados `120–127` (*All Sound Off*, *Reset All Controllers*, *All Notes Off*) são **sempre rejeitados** pelo Learn para proteger o equipamento.

---

## 4. Pedal de Expressão (`EXPRESSION`) e **Pickup (Soft Takeover)**

Na aba **`EXPRESSION`**, você pode ajustar:
- **Curve**: `LINEAR`, `EXP` (mais precisão no início), `LOG` (mais precisão no topo), `S-CURVE` (suave nas extremidades).
- **Min / Max Range**: Limite exatamente o percurso musical do pedal (ex.: `DEPTH` de `25%` a `85%`, ou `OUTPUT` limitado em **`0.0 dB`** para nunca dar salto de volume no PA).
- **Invert**: Inverte calcanhar ↔ ponta do pedal.
- **Pickup (Soft Takeover)**: Quando ativado, se você trocar de preset e o pedal físico estiver em outra posição, o parâmetro **não salta bruscamente** — o MORSE espera o pedal cruzar o valor atual do preset antes de assumir o controle suavemente.

---

## 5. Footswitches (`FOOTSWITCHES`)

O MORSE suporta 4 modos de footswitch para qualquer pedalera:
- **`TOGGLE`**: Cada pisada (`valor ≥ 64`) alterna Ligado/Desligado. **Proteção anti-duplicação integrada**: pedaleiras que enviam `127, 127, 127, 0` numa única pisada alternam o estado **apenas uma vez**.
- **`MOMENTARY`**: Ativa enquanto o pé segura o botão (`≥ 64`) e desativa ao soltar (`< 64`) — excelente para efeitos de *stutter* ou *bypass momentâneo* em viradas!
- **`ABSOLUTE`**: `≥ 64` força Ligado; `< 64` força Desligado.
- **`TRIGGER`**: Dispara uma ação pontual na borda de subida (`Tap Tempo`, `Prev/Next Preset`, `Restart Pattern`, `Performance Mode`).
  - No **Tap Tempo MIDI**, batidas mais rápidas que `150 ms` são ignoradas como *bounce* mecânico de chave, e o BPM final é limitado com segurança entre `30` e `300 BPM`.

---

## 6. Program Change (`PC 0..15`) e **Performance Lock (`LOCK`)**

- Quando **`PGM CHG`** está ativado (padrão), mensagens **MIDI Program Change `0..15`** (`1..16` em pedaleiras 1-based) carregam diretamente os 16 presets de fábrica do MORSE. Valores `≥ 16` são ignorados com segurança.
- Antes de tocar ao vivo, abra **`LOCK`** no rodapé e trave o que **não** pode mudar quando você pisar para trocar de preset:
  - **`BPM`**, **`DIVISION`**, **`DEPTH`**, **`MIX`**, **`OUTPUT`**, **`SYNC`**, **`BYPASS`**, **`MIDI CFG`**.
  - Exemplo prático de guitarra ao vivo: trave **`BPM`**, **`SYNC`**, **`OUTPUT`**, **`BYPASS`** e **`MIDI CFG`**. Assim você pode navegar pelos 16 presets no pé sem nunca perder o andamento da banda, sem sair do bypass nem alterar seu volume geral!

---

## 7. Modo Performance (Palco) e User Presets

- **Modo Performance**: Clique em **`PERFORM`** no rodapé (ou dispare `CC 89` no pé) para abrir a tela de alto contraste com leitura à distância (`PRESET`, `BPM`, `BANK A/B`, `BYPASS`, `TAP`). Use **`LOCK GRID`** para impedir cliques acidentais nos passos. Alternar `EDIT ↔ PERFORM` **não altera áudio, fase nem relógio**.
- **User Presets (`USER`)**: Salve seus padrões personalizados em `.morsepreset` (JSON atômico em disco em `%APPDATA%/MORSE/Presets/` no Windows ou `~/.local/share/MORSE/Presets/` no Linux), marque favoritos (`★`), duplique, renomeie ou apague com confirmação dupla (`DEL` → `YES`). Veja também o roteiro completo de validação no REAPER em [`M3_2_1_REAPER_TEST_GUIDE.md`](M3_2_1_REAPER_TEST_GUIDE.md).

---

## 8. Diagnóstico e Solução de Problemas (`MONITOR`)

Abra **`MIDI` → `MONITOR`** para ver o que realmente está chegando ao MORSE:
- **`MIDI CC`** (`Ch X · CC Y · Val Z`): Mensagem MIDI real recebida pelo barramento de entrada VST3.
- **`HOST PRM`** (`PRM 108` etc.): Automação direta da DAW ou REAPER FX Param Learn — o MORSE **nunca inventa** canal/CC falso para alterações que vieram como parâmetro do host.
- **Nada aparece no Monitor?** Verifique se a Pista MIDI no REAPER está com **Record Arm** + **Monitor Input** ligados e com o **Send MIDI (`All → All`)** apontando para a pista da guitarra onde o MORSE está inserido.
- **Nota sobre o Preview Web (`?view=native-editor`)**: A versão navegador oferece um botão opcional `Connect Web MIDI` e um controlador virtual de diagnóstico para testar o layout no navegador, mas a validação oficial no palco/estúdio deve sempre ser feita no **REAPER com o bundle `MORSE.vst3`**.
