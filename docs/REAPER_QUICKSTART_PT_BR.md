# MORSE v0.2.7.2 (Experimental) — Guia Rápido para REAPER (PT-BR)

Se o pacote estiver disponível, instale apenas uma variante. No Windows, se faltarem VCRUNTIME140 ou MSVCP140, instale o Microsoft Visual C++ Redistributable x64 atualizado (https://aka.ms/vs/17/release/vc_redist.x64.exe).

---

## 1. Qual arquivo baixar? (ATENÇÃO — não instale os dois juntos!)

Cada release gera **duas variantes mutuamente exclusivas**:

| Arquivo ZIP | O que inclui | Quando usar |
|---|---|---|
| `MORSE-v0.2.7.2-Windows-x64-GUI.zip` | **Editor visual nativo** (sequenciador 32 passos, Tie, Staccato, Ratchet, Bancos A/B, playhead ao vivo) | **Recomendado** para uso musical no REAPER |
| `MORSE-v0.2.7.2-Windows-x64-Generic.zip` | Apenas sliders genéricos do REAPER (sem interface gráfica própria) | Fallback de diagnóstico ou comparação A/B |

> **IMPORTANTE**: **NUNCA instale a versão `GUI` e a versão `Generic` ao mesmo tempo** na pasta VST3. Ambas compartilham o mesmo identificador interno (FUID) para que seus projetos `.rpp` funcionem de forma 100% compatível caso você troque de variante. Antes de trocar, apague a pasta `MORSE.vst3` anterior.

---

## 2. Instalação em 3 passos (Windows x64)

1. Baixe `MORSE-v0.2.7.2-Windows-x64-GUI.zip` (e opcionalmente `MORSE-v0.2.7.2-Audio-Demos.zip` para ter o pad estéreo de teste `01_Dry.wav` e referências sonoras prontas).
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

Em **FX**, procure **VST3: MORSE**. Selecione **Host Sync**, 120 BPM no projeto e divisão 1/16 no efeito. Pressione Play e sustente uma nota. Alterne o bypass do efeito para comparar. Teste os bancos A e B e salve com Ctrl+S.

Para remover, feche a DAW e exclua apenas a pasta MORSE.vst3. Para substituir, copie a nova pasta inteira e repita o Re-scan. Guarde uma cópia do projeto antes de trocar de versão experimental.

## 3. Controles Rápidos do Editor Nativo

| Gesto no Editor | Ação Musical |
|---|---|
| **Clique simples no passo** | Alterna entre desligado, ligado (85%), Accent (100%) e desligado |
| **Clique na ponte entre dois passos** | Liga/desliga **Tie (Ligadura)** — une passos continuamente sem corte de envelope (funciona inclusive entre passo `16 -> 17` e no loop `último -> 1`) |
| **Alt + Clique no passo** | Liga/desliga **Staccato** (corte curto de `25%` de Gate; limpa automaticamente Tie de saída) |
| **Shift + Clique no passo** | Alterna a ligação Tie com o próximo passo |
| **Botão Direito (ou Ctrl + Clique) no passo** | Alterna **Ratchet** (`1x -> 2x -> 3x -> 4x`) |
| **Shift + Arrastar knob** | Ajuste fino (`4×` mais preciso) com leitura ao vivo do valor |
| **Duplo clique no knob ou passo** | Restaura valor padrão |

---

## 4. Roteiro de Teste Musical em 5 Minutos no REAPER

1. **Minuto 1 — Som e Carregamento**:
   Crie uma pista estéreo, arraste `01_Dry.wav` (ou insira um sintetizador/pad sustentado em loop) e adicione **VST3: MORSE** no FX da pista. Pressione **Play** — você deve ouvir imediatamente o padrão `03. MORSE CODE` pulsando no tempo do projeto.
2. **Minuto 2 — Tie vs Staccato**:
   Clique nas pontes entre os passos `1–2–3–4` para criar uma frase ligada (**Tie**) e escute a nota sustentada contínua sem cortes ou estalos. Em seguida, faça **Alt + Clique** nos passos `9–12` (**Staccato**) e compare o contraste percussivo seco.
3. **Minuto 3 — Ratchet, Accent e Bancos A/B**:
   Clique com o **botão direito** no passo `5` para ouvir subdivisões `x2 / x3 / x4`. Troque para **BANK B**, edite um padrão diferente, selecione **CHAIN AB** e confirme a alternância automática no início do compasso.
4. **Minuto 4 — Automação e Sync**:
   Altere o BPM do REAPER (ex.: `137 BPM`) e confirme o BPM efetivo acompanhando o host. Ative modo **Touch** na automação da pista, passe o mouse sobre os controles sem clicar (nenhum ponto deve ser gravado), depois arraste **DEPTH** para gravar uma curva limpa.
5. **Minuto 5 — Salvar, Reabrir e Multi-Instância**:
   Salve o projeto `.rpp`, feche o REAPER completamente, abra novamente e confirme que o som e todos os passos/Ties/Staccatos voltaram idênticos. Duplique a pista `4×` com presets diferentes e abra as 4 janelas ao mesmo tempo.

---

## 5. Checklist de Validação de 16 Itens

- [ ] **01.** Plugin reconhecido no Re-scan VST3 sem erros ou avisos de duplicidade.
- [ ] **02.** Janela gráfica `900×420` abre nítida e sem artefatos em 100% / 125% / 150% DPI do Windows.
- [ ] **03.** Redimensionamento da janela FX funciona suavemente sem travar o áudio.
- [ ] **04.** `03. MORSE CODE` soa imediatamente sincronizado com o metrônomo do REAPER (`SYNC ON`).
- [ ] **05.** Troca de `SYNC OFF` volta ao BPM interno sem travar o playhead.
- [ ] **06.** Clicar em passos altera o ritmo no áudio instantaneamente (sem cliques/estalos).
- [ ] **07.** **Tie** entre 2–4 passos sustenta o som continuamente sem silêncio interno.
- [ ] **08.** **Alt + Clique (Staccato)** produz pulsos curtos visivelmente e audivelmente mais secos que Tie.
- [ ] **09.** **Tie** aplicado em passo Staccato remove o Staccato do passo de origem e preserva Staccato no último passo da frase.
- [ ] **10.** **Botão Direito (Ratchet)** gera subdivisões claras `x2 / x3 / x4` e limpa Ties adjacentes.
- [ ] **11.** **Shift + Arrastar** em `DEPTH` / `GATE` / `SWING` oferece ajuste fino sem saltos, e **Duplo Clique** reseta o knob.
- [ ] **12.** Trocar `BANK A / B` mantém `CHAIN` (ex.: `AABB`) intacto e respeita a troca quantizada.
- [ ] **13.** Salvar e reabrir projeto `.rpp` restaura 100% dos parâmetros e passos editados (e não marca o projeto como alterado ao apenas abrir a janela).
- [ ] **14.** Passar o mouse (hover) sobre knobs e passos **não** grava pontos de automação em modo Touch/Latch.
- [ ] **15.** Fechar e reabrir a janela FX 10 vezes seguidas durante a reprodução mantém o áudio intacto e CPU mínima quando fechada.
- [ ] **16.** 4 instâncias simultâneas em pistas diferentes rodam sem dropouts nem interferência entre janelas.

---

## 6. Como Reportar Problemas

Se encontrar qualquer comportamento inesperado no REAPER, informe:
- Versão do Windows / REAPER, taxa de amostragem (`44.1 / 48 / 96 kHz`), tamanho do buffer (ex.: `128` samples) e escala DPI do monitor.
- Variante instalada (`GUI` ou `Generic`) e versão (`v0.2.7.2`).
- Passo exato do checklist acima que divergiu do esperado.
