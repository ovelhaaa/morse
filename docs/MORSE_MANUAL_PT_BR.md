# MORSE (`v0.3.1 experimental`) — Manual do Usuário (PT-BR)

**MORSE** é um sequenciador de amplitude rítmica e efeito de tremolo estéreo programável. Ele transforma sinais contínuos (guitarras, sintetizadores, pads, cordas, loops) em frases rítmicas expressivas com pausas, ligaduras (*Ties*), acentos, *staccato*, *ratchets*, *swing* e modulação estéreo.

---

## 1. Instalação e Primeiro Uso

### Windows (x64)
1. Baixe **`MORSE-v0.3.1-Windows-x64-GUI.zip`** (recomendado) **ou** `Generic` — **nunca instale as duas variantes juntas**, pois compartilham o mesmo ID VST3.
2. Copie a pasta `MORSE.vst3` inteira para:
   ```text
   C:\Program Files\Common Files\VST3\MORSE.vst3
   ```
3. Se o Windows informar falta de `VCRUNTIME140.dll`, instale o *Microsoft Visual C++ Redistributable x64*.
4. No **REAPER**, abra `Options → Preferences → Plug-ins → VST → Re-scan`.

### Linux (x64)
1. Copie `MORSE.vst3` para `~/.vst3/MORSE.vst3`.
2. Faça o **Re-scan** na DAW.

### Uso no Navegador (Preview Web)
- O aplicativo Web roda com o mesmo DSP canônico via `AudioWorklet`.
- Para testar no navegador a interface exata do plugin nativo VST3 (`1080×620`), clique no botão discreto **`PLUGIN UI`** no cabeçalho (ou abra `?view=native-editor`).

---

## 2. Visão Geral do Painel (`1080 × 620`)

A janela do plugin pode ser redimensionada livremente mantendo proporção (`80%` a `200%`) e adapta-se automaticamente a telas HiDPI (`100%`, `125%`, `150%`, `175%`, `200%`).

1. **Barra Superior (Header)**:
   - **Logo MORSE**, seletor de **Presets de Fábrica** (16 presets com setas `◀ / ▶` e lista), **HOST SYNC / FREE**, visor de **BPM** (clicável para digitação em modo Free), botão **`TAP`** (Tap Tempo), **BYPASS**, botão **`?`** (Sobre) e leitura em tempo real do estado.
2. **Área Central — Controles & `RHYTHM ENVELOPE`**:
   - **Knobs Primários** (destaque visual maior): **DEPTH**, **GATE**, **MIX**.
   - **Knobs Secundários**: **ATTACK**, **RELEASE**, **SWING**, **OUTPUT** (com marca e detent de precisão em **`0.0 dB`**).
   - **Seletores de Curva e Estéreo**: **SHAPE** (`LINEAR`, `SMOOTH`, `EXP`, `OPTICAL`), **STEREO MODE** (`LINKED`, `OFFSET`, `INVERSE`, `INDEP`) e controle de **OFFSET** quando aplicável.
   - **Visor `RHYTHM ENVELOPE` (512 pontos)**: mostra a curva exata de amplitude do ciclo inteiro em tempo real, com grade de *swing*, curvas L (laranja) e R (verde-azulado) em modos estéreo, destaque de seleção multi-passo e playhead sincronizado.
3. **Barra do Sequenciador**:
   - **DIV** (14 divisões musicais: retas, tercinas e pontuadas), **STEPS** (`1–32`, com página `1–16` / `17–32`), **BANK A / B**, botão **`FOLLOW`**, **CHAIN** (`A`, `B`, `AB`, `AABB`, `AAAB`, `ABBA`), **QUANTIZE**, **Copy `A→B` / `B→A`**, **`UNDO` / `REDO`** (32 níveis) e **`TOOLS`**.
4. **Grade de Passos (Step Sequencer)**:
   - 16 passos visíveis por página (até 32 passos no total), com barras de nível, pontes de **Tie**, indicadores de **Staccato** (`ST`), **Ratchet** (`×2`/`×3`/`×4`) e número do passo.

---

## 3. Guia Completo de Controles e Gestos

### Knobs e Parâmetros
- **Arrastar verticalmente**: ajusta o valor suavemente. Sair da borda da janela durante o arraste é seguro — o valor nunca dá saltos inesperados.
- **`Shift` + Arrastar**: ajuste fino (`4×` mais preciso).
- **Duplo Clique**: restaura o valor padrão do knob.
- **Clique no número (readout) abaixo do knob** (ou no BPM em modo `FREE`): abre a **Edição Numérica Direta**. Digite o valor desejado (ex.: `-3.5`, `0`, `75`), aperte **`Enter`** para aplicar ou **`Esc`** para cancelar.
- **Detent `0.0 dB` no `OUTPUT`**: ao arrastar `OUTPUT` próximo de `0.0 dB`, o controle suaviza a sensibilidade para facilitar o retorno exato ao ganho unitário.

### Grade de Passos e Articulações
| Gesto | Ação |
|---|---|
| **Clique no passo** | Liga ou desliga (`ON / OFF`) preservando nível, ratchet e gate salvos |
| **Arrastar horizontalmente** | **Paint** — liga ou desliga vários passos em sequência |
| **Arrastar verticalmente no passo** | Ajusta o **Level** (`0%–100%`) daquele passo |
| **`Shift` + Clique no passo** | Alterna **Accent** (`100%`) |
| **`Alt` + Clique** (ou clique na faixa inferior) | Alterna **Staccato** (`25%` de gate; remove Tie de saída) |
| **Clique na ponte entre dois passos** | Alterna **Tie (Ligadura)** — une passos continuamente sem queda de envelope (funciona entre `16 → 17` e no loop `último → 1`) |
| **Botão Direito (ou `Ctrl` + Clique)** | Abre o **Step Inspector** (Level, Ratchet `1×–4×`, Gate Override, Staccato, Tie, Reset) |

### Seleção Multi-Passo (Novo na M3.1)
1. Segure **`Shift` + arraste** sobre múltiplos passos para selecionar um trecho (ex.: passos `5–8`).
2. Use a barra de seleção exibida acima da grade:
   - **`COPY`** / **`PASTE`**: copia e cola frases completas preservando níveis e articulações.
   - **`MUTE`**: silencia o trecho inteiro de uma vez.
   - **`ACCENT`**: ativa e acentua todos os passos selecionados (`100%`).
   - **`STACC`**: aplica Staccato ao trecho inteiro.
   - **`×` (ou `Esc`)**: limpa a seleção.

### Bancos A / B e `FOLLOW`
- Use **BANK A** e **BANK B** para criar variações (ex.: verso e refrão) e alterne manualmente (instantâneo ou quantizado com **QUANTIZE**) ou automaticamente via **CHAIN** (`AB`, `AABB`, `AAAB`, `ABBA`).
- Com **`FOLLOW` ligado**, a tela acompanha automaticamente o banco que está tocando durante a cadeia.
- Com **`FOLLOW` desligado** (ou ao clicar no outro banco enquanto toca), você pode editar livremente o banco inativo; o cabeçalho indica claramente **`EDITING B · PLAYING A`** (ou vice-versa).

### Ferramentas de Padrão (`TOOLS`)
- **Invert**, **Shift L / Shift R**, **Clear**: transformações rápidas reversíveis com **`UNDO`**.
- **Euclidiano Configurável (`EUCLID`)**: defina **STEPS** (`1–32`), **PULSES** (`0–STEPS`) e **ROTATION** (`0–STEPS-1`) e clique em **APPLY**. Um clique em **`UNDO`** restaura tanto os passos quanto o comprimento anterior.
- **Mutate Controlado (`MUTATE`)**: gera variações musicais escolhendo intensidade (**LOW / MED / HIGH**) e regras de proteção (**KEEP TIES**, **KEEP ACCENTS**, **KEEP DOWNBEAT**).

---

## 4. Integração com DAW (REAPER e outros hosts VST3)

- **Atalhos da DAW sempre livres**: fora da caixa de digitação numérica, todas as teclas (`Space`, `R`, `Ctrl+S`, etc.) vão diretamente para o REAPER.
- **Automação limpa**: passar o mouse sobre controles (hover) nunca grava pontos em modos Touch/Latch; perder o foco da janela durante um arraste fecha o gesto de automação com segurança.
- **Latência zero (`0` samples)** e **alocação zero** na thread de áudio em tempo real.
- **Projetos salvos**: 100% dos 19 parâmetros, ambos os bancos A/B (L e R), articulações e modo de cadeia são salvos no estado VST3 do projeto `.rpp`.
