# MORSE v0.3.2.1 (Experimental) — Guia Rápido para REAPER (PT-BR)

Se o pacote estiver disponível, instale apenas uma variante. No Windows, se faltarem `VCRUNTIME140` ou `MSVCP140`, instale o Microsoft Visual C++ Redistributable x64 atualizado (`https://aka.ms/vs/17/release/vc_redist.x64.exe`).

---

## 1. Qual arquivo baixar? (ATENÇÃO — não instale os dois juntos!)

Cada release gera **duas variantes mutuamente exclusivas**:

| Arquivo ZIP | O que inclui | Quando usar |
|---|---|---|
| `MORSE-v0.3.2.1-Windows-x64-GUI.zip` | **Editor visual nativo M3.2.1** (`1080×620` escalável `80%–200%`, **Modo Performance / Palco**, **MIDI CC / Learn / Expressão / Footswitches / Program Change**, **Performance Lock**, **User Presets em disco**, `RHYTHM ENVELOPE` 512 pts e sequenciador 32 passos) | **Recomendado** para uso musical e palco no REAPER |
| `MORSE-v0.3.2.1-Windows-x64-Generic.zip` | Apenas sliders genéricos do REAPER (sem interface gráfica própria, com engine MIDI VST3 completa) | Fallback de diagnóstico ou comparação A/B |

> **IMPORTANTE**: **NUNCA instale a versão `GUI` e a versão `Generic` ao mesmo tempo** na pasta VST3. Ambas compartilham o mesmo identificador interno (FUID) para que seus projetos `.rpp` funcionem de forma 100% compatível caso você troque de variante. Antes de trocar, apague a pasta `MORSE.vst3` anterior.

---

## 2. Instalação em 3 passos (Windows x64)

1. Baixe `MORSE-v0.3.2.1-Windows-x64-GUI.zip` (e opcionalmente `MORSE-v0.3.2.1-Audio-Demos.zip` para ter o pad estéreo de teste `01_Dry.wav` e referências sonoras prontas).
2. Extraia o ZIP e copie a pasta **`MORSE.vst3`** inteira para:
   ```text
   C:\Program Files\Common Files\VST3\MORSE.vst3
   ```
3. Abra o **REAPER** -> **Options -> Preferences -> Plug-ins -> VST -> Re-scan**.
   *(Se o REAPER ainda não listar o plugin, use "Re-scan -> Clear cache and re-scan VST paths".)*

*(No Linux x64, copie `MORSE.vst3` para `~/.vst3/MORSE.vst3` e faça o mesmo Re-scan.)*

---

### Guitarra e primeiro teste

Conecte a guitarra à entrada de instrumento da interface. No REAPER, escolha o driver ASIO da interface, crie uma pista e selecione a entrada mono correspondente. Arme a pista, ligue a monitoração e comece com volume baixo. Desative a monitoração direta para ouvir somente o sinal processado.

Em **FX**, procure **VST3: MORSE**. Selecione **HOST SYNC**, 120 BPM no projeto e divisão `1/16` no efeito. Pressione Play e sustente uma nota. Alterne o bypass do efeito para comparar. Teste os bancos **A** e **B**, observe a curva **RHYTHM ENVELOPE** acompanhando o playhead e salve com `Ctrl+S`.

Para remover, feche a DAW e exclua apenas a pasta `MORSE.vst3`. Para substituir, copie a nova pasta inteira e repita o Re-scan. Guarde uma cópia do projeto antes de trocar de versão experimental.

## 3. Controles Rápidos do Editor Nativo (`v0.3.2.1`)

| Gesto no Editor | Ação Musical |
|---|---|
| **Botão `PERFORM / EDIT`** (rodapé) | Alterna entre o editor completo e o **Modo Performance (Palco)** de alto contraste com leitura à distância (`PRESET`, `BPM`, `BANK A/B`, `BYPASS`, `TAP`, `LOCK GRID`) — **zero impacto no áudio ou relógio** |
| **Botões `MIDI`, `LOCK`, `USER`** (rodapé) | Abre **MIDI Settings** (`24 slots`, `Mappings`, `Learn`, `Expression`, `Footswitches`, `Profiles`, `Monitor`), **Performance Lock** (protege `BPM / Division / Depth / Mix / Output / Sync / Bypass / MIDI` em trocas de preset) e **User Presets** (`.morsepreset` persistidos em disco) — veja [`MORSE_MIDI_PT_BR.md`](MORSE_MIDI_PT_BR.md) e [`M3_2_1_REAPER_TEST_GUIDE.md`](M3_2_1_REAPER_TEST_GUIDE.md) |
| **Clique simples no passo** | Alterna **ON / OFF** preservando nível e articulações salvas do passo |
| **Arrastar horizontalmente nos passos** | **Paint** contínuo — pinta múltiplos passos ligados ou desligados em um único gesto |
| **Arrastar verticalmente no passo** | Ajusta **Level** (`0%–100%`) diretamente com leitura ao vivo |
| **`Shift` + Arrastar sobre passos** | **Seleção Multi-Passo** — abre a barra de lote (**COPY / PASTE / MUTE / ACCENT / STACC / CLEAR**) |
| **`Shift` + Clique no passo** | Alterna **Accent** (`100%`) |
| **`Alt` + Clique no passo** (ou faixa inferior) | Liga/desliga **Staccato** (`25%` de Gate; limpa automaticamente Tie de saída) |
| **Clique na ponte entre dois passos** | Liga/desliga **Tie (Ligadura)** — une passos continuamente sem corte de envelope (inclusive `16 → 17` e loop `último → 1`) |
| **Botão Direito (ou `Ctrl` + Clique) no passo** | Abre o **Step Inspector** (`Level`, `Ratchet 1×–4×`, `Gate Override`, `Staccato`, `Tie`, `Reset`) |
| **Clique no valor numérico do knob / BPM** | Abre **Edição Numérica Direta** (`Enter` confirma com clamp, `Esc` cancela; fora desse campo, `Space` e atalhos vão 100% para o REAPER) |
| **`Shift` + Arrastar knob / Duplo Clique** | Ajuste fino (`4×`) e reset para padrão (`OUTPUT` possui detent suave em **`0.0 dB`**; sair da janela durante arraste não gera saltos) |
| **Botão `FOLLOW`** + **BANK A / B** | Acompanha o banco ativo em `CHAIN` ou permite editar o banco inativo com badge **`EDITING B · PLAYING A`** |
| **Botão `TOOLS`**, **`UNDO` / `REDO`** e **`A→B`** | **Euclidiano configurável** (`Steps/Pulses/Rotation` + Undo de comprimento), **`MUTATE` controlado** (`Keep Tie Groups` rigorosamente preservado + `Keep Density / Accents / Downbeat`), Invert, Shift L/R, Clear e histórico de 32 níveis |
| **Setas `◀ / ▶` e menu de Presets** | Navegação direta pelos 16 presets de fábrica (veja [`MORSE_MANUAL_PT_BR.md`](MORSE_MANUAL_PT_BR.md) e [`MORSE_MIDI_PT_BR.md`](MORSE_MIDI_PT_BR.md)) |

---

## 4. Roteiro de Teste Musical em 5 Minutos no REAPER

1. **Minuto 1 — Som, Carregamento e `RHYTHM ENVELOPE`**:
   Crie uma pista estéreo, arraste `01_Dry.wav` (ou insira um sintetizador/pad sustentado em loop) e adicione **VST3: MORSE** no FX da pista. Pressione **Play** — você deve ouvir imediatamente o padrão `03. MORSE CODE` pulsando no tempo do projeto enquanto o playhead percorre a curva **RHYTHM ENVELOPE** e os passos.
2. **Minuto 2 — Paint, Level, Tie e Staccato**:
   Arraste horizontalmente pelos passos para pintar um padrão; arraste verticalmente em um passo para moldar a dinâmica; clique nas pontes entre passos `1–2–3–4` (**Tie**) para sustentar uma frase contínua e faça **Alt + Clique** nos passos `9–12` (**Staccato**) para comparar o contraste percussivo seco tanto no áudio quanto no envelope visual.
3. **Minuto 3 — Step Inspector, Pattern Tools, Undo e Bancos A/B**:
   Clique com o **botão direito** no passo `5` para abrir o **Step Inspector** e aplicar **Ratchet `x3`** ou **Gate `50%`**. Abra **`TOOLS`**, teste **Euclid** ou **Shift R**, e volte atrás com **`UNDO`**. Troque para **BANK B**, edite outro ritmo, selecione **CHAIN `AB`** e confirme a alternância automática no início do compasso.
4. **Minuto 4 — Estéreo, Automação e Sync**:
   Altere **STEREO MODE** para `OFFSET`, `INVERSE` ou `INDEP` e observe as curvas L/R simultâneas no **RHYTHM ENVELOPE**. Altere o BPM do REAPER (ex.: `137 BPM`) e confirme o BPM efetivo acompanhando o host. Ative modo **Touch** na automação da pista, passe o mouse sobre os controles sem clicar (nenhum ponto deve ser gravado), depois arraste **DEPTH** para gravar uma curva limpa.
5. **Minuto 5 — Salvar, Reabrir e Multi-Instância**:
   Salve o projeto `.rpp`, feche o REAPER completamente, abra novamente e confirme que o som e todos os passos/Ties/Staccatos/Ratchets voltaram idênticos. Duplique a pista `4×` com presets diferentes e abra as 4 janelas ao mesmo tempo.

---

## 5. Checklist de Validação de 16 Itens

- [ ] **01.** Plugin reconhecido no Re-scan VST3 sem erros ou avisos de duplicidade.
- [ ] **02.** Janela gráfica `1080×620` abre nítida, sem texto cortado ou sobreposto, em `100% / 125% / 150% / 200%` DPI do Windows.
- [ ] **03.** Redimensionamento da janela FX (`80%–200%`) funciona suavemente mantendo proporção e sem travar o áudio.
- [ ] **04.** `03. MORSE CODE` soa imediatamente sincronizado com o metrônomo do REAPER (`HOST SYNC`) e o playhead acompanha a curva **RHYTHM ENVELOPE**.
- [ ] **05.** Troca para `SYNC OFF` permite ajustar BPM livremente e usar **TAP** sem travar o playhead.
- [ ] **06.** Clicar, arrastar horizontalmente (paint) e arrastar verticalmente (level) nos passos altera o ritmo no áudio instantaneamente (sem cliques/estalos).
- [ ] **07.** **Tie** entre 2–4 passos sustenta o som continuamente sem silêncio interno e exibe barra contínua no sequenciador e no envelope.
- [ ] **08.** **Alt + Clique** (ou faixa inferior do passo) aplica **Staccato**, produzindo pulsos curtos visivelmente e audivelmente mais secos que Tie.
- [ ] **09.** **Tie** aplicado em passo Staccato remove o Staccato do passo de origem e preserva Staccato no último passo da frase.
- [ ] **10.** **Botão Direito** abre o **Step Inspector**; selecionar **Ratchet `x2 / x3 / x4`** ou **Gate Override** gera o padrão exato no áudio e no envelope.
- [ ] **11.** **Shift + Arrastar** em `DEPTH` / `GATE` / `SWING` oferece ajuste fino sem saltos, e **Duplo Clique** reseta o knob.
- [ ] **12.** **`TOOLS`** (Euclid/Shift/Invert/Random), **`UNDO`/`REDO`**, **Copy A→B** e troca **`BANK A / B`** funcionam instantaneamente preservando `CHAIN` (ex.: `AABB`).
- [ ] **13.** Salvar e reabrir projeto `.rpp` restaura 100% dos parâmetros e passos editados (e não marca o projeto como alterado ao apenas abrir a janela).
- [ ] **14.** Passar o mouse (hover) sobre knobs e passos **não** grava pontos de automação em modo Touch/Latch.
- [ ] **15.** Fechar e reabrir a janela FX 10 vezes seguidas durante a reprodução mantém o áudio intacto e CPU mínima quando fechada.
- [ ] **16.** 4 instâncias simultâneas em pistas diferentes rodam sem dropouts nem interferência entre janelas.

---

## 6. Como Reportar Problemas

Se encontrar qualquer comportamento inesperado no REAPER, informe:
- Versão do Windows / REAPER, taxa de amostragem (`44.1 / 48 / 96 kHz`), tamanho do buffer (ex.: `128` samples) e escala DPI do monitor.
- Variante instalada (`GUI` ou `Generic`) e versão (`v0.3.2.1`).
- Passo exato do checklist acima que divergiu do esperado.
