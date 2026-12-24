# MORSE v0.3.2.1 — Guia Prático de Testes no REAPER (PT-BR)

Este guia foi escrito para músicos e guitarristas validarem o **MORSE v0.3.2.1 (experimental)** no **REAPER** com guitarra, pedaleira MIDI, pedal de expressão e presets de usuário salvos em disco.

> **Aviso de transparência**: A validação neste guia depende do **REAPER desktop** e do seu **controlador MIDI físico** (ou MIDI virtual no REAPER). Estes testes manuais complementam os testes automatizados de compilação, paridade DSP e segurança real-time.

---

## 1. Instalação Segura no REAPER

1. Baixe o pacote **`MORSE-v0.3.2.1-Windows-x64-GUI.zip`** (Windows) ou **`MORSE-v0.3.2.1-Linux-x64-GUI.zip`** (Linux) gerado no GitHub Actions.
2. **Remova qualquer pasta `MORSE.vst3` antiga** antes de copiar a nova (nunca deixe as variantes `GUI` e `Generic` instaladas ao mesmo tempo).
3. Copie a pasta `MORSE.vst3` completa para:
   - **Windows**: `C:\Program Files\Common Files\VST3\MORSE.vst3`
   - **Linux**: `~/.vst3/MORSE.vst3`
4. Abra o REAPER → **Options → Preferences → Plug-ins → VST → Re-scan → Clear cache and re-scan VST paths**.
5. Onde ficam seus **User Presets** salvos em disco (`.morsepreset`):
   - **Windows**: `%APPDATA%\MORSE\Presets\`
   - **Linux**: `~/.local/share/MORSE/Presets/`

---

## 2. Roteamento de Guitarra + Controlador MIDI no REAPER

1. Conecte sua interface de áudio e sua pedaleira/controlador USB-MIDI antes de abrir o REAPER.
2. Em **Options → Preferences → Audio → MIDI Devices**, ative sua entrada MIDI com **Enable input**.
3. Crie **duas pistas**:
   - **Pista 1 (`GUITARRA + MORSE`)**: entrada mono da interface, monitoração ligada, insira **`VST3: MORSE`** no FX.
   - **Pista 2 (`PEDALEIRA MIDI`)**: entrada = seu controlador MIDI (`All Channels`), **Record Armed** e **Monitor Input** ligados, **Master Send desligado**.
4. Arraste **ROUTE** da **Pista 2** para a **Pista 1**:
   - **Audio**: `None`
   - **MIDI**: `All → All`
5. Abra o **MORSE**, clique em **`MIDI`** → aba **`MONITOR`** e acione um pedal/knob. Você deverá ver `MIDI CC` com o canal, número do CC e valor em tempo real.

> **Não tem pedaleira conectada agora?** Você pode testar 100% do MIDI no REAPER inserindo um **item MIDI** na Pista 2 com curvas de CC (ex.: `CC11`, `CC80`, `CC81`, `CC85`, `CC88`, `CC89` e `Program Change 0..15`) ou usando o **JS: MIDI CC Mapper / Virtual MIDI Keyboard**.

---

## 3. Tabela Canônica de CCs — Perfil `MORSE Performance Default` (v0.3.2.1)

O MORSE v0.3.2.1 utiliza um contrato canônico unificado de **24 slots** e **6 perfis prontos** (`Empty`, `MORSE Performance Default`, `Two Footswitches`, `Four Footswitches`, `Expression Pedal`, `Keyboard Controller`).

| CC | Alvo no MORSE | Modo Padrão | Observação Musical / Segurança |
|---:|---|---|---|
| **11** | `Depth` (`108`) | `Direct` | Pedal de expressão principal (`0%..100%`) |
| **20** | `Mix` (`111`) | `Direct` | Dry / Wet (`0%..100%`) |
| **21** | `Gate` (`105`) | `Direct` | Abertura do pulso (`1%..100%`) |
| **22** | `Attack` (`106`) | `Direct` | Ataque do envelope (`0.1..150 ms`) |
| **23** | `Release` (`107`) | `Direct` | Release do envelope (`0.1..250 ms`) |
| **24** | `Swing` (`110`) | `Direct` | Swing (`50%..75%`) |
| **25** | `Steps` (`104`) | `Direct` | Comprimento do padrão (`1..32`) |
| **26** | `Division` (`103`) | `Direct` | Divisão rítmica (`1/1` até `1/16D`) |
| **27** | `Shape` (`109`) | `Direct` | Curva (`Linear / Smooth / Exp / Optical`) |
| **28** | `Output` (`112`) | `Direct` | **Teto seguro em `0.0 dB`** (`-18 dB .. 0.0 dB`) |
| **29** | `Stereo Offset` (`114`) | `Direct` | Deslocamento estéreo L/R (`0..31`) |
| **80** | `Bypass` (`100`) | `Toggle` | Footswitch Liga/Desliga (anti-duplicação `127,127,0`) |
| **81** | `Bank A/B` (`115`) | `Toggle` | Alterna Banco A ↔ Banco B |
| **82** | `Chain Mode` (`116`) | `Direct` | `A / B / AB / AABB / AAAB / ABBA` |
| **83** | `Quantize` (`117`) | `Toggle` | Troca de banco quantizada ON/OFF |
| **85** | `Tap Tempo` | `Trigger` | Batida no pé (ignora bounce `<150 ms`, `30–300 BPM`, só com `Sync OFF`) |
| **86** | `Prev Preset` | `Trigger` | Preset anterior (respeita **Performance Lock**) |
| **87** | `Next Preset` | `Trigger` | Próximo preset (respeita **Performance Lock**) |
| **88** | `Restart Pattern` | `Trigger` | Reinicia fase no passo 1 com precisão de sample (`sampleOffset`) |
| **89** | `Performance Mode` | `Trigger` | Alterna vista `EDIT ↔ PERFORM` sem afetar áudio |
| **PC `0..15`** | `Factory Preset 01..16` | Program Change | Carrega presets `01..16` respeitando **Performance Lock** (`PC >= 16` ignorado) |
| **CC `120..127`** | *Reservados MIDI* | **Bloqueados** | Sempre rejeitados por segurança (All Sound Off / Reset All Controllers) |

### Outros Perfis Prontos (aba `MIDI → PROFILES`)
- **Two Footswitches (2 slots)**: `CC80` Bypass (`Toggle`), `CC81` Bank A/B (`Toggle`).
- **Four Footswitches (4 slots)**: `CC80` Bypass, `CC81` Bank A/B, `CC85` Tap Tempo, `CC87` Next Preset.
- **Expression Pedal (4 slots, Pickup ON)**: `CC11` Depth (`S-Curve`), `CC1` Mix, `CC7` Output (`<= 0 dB`, `Log`), `CC80` Bypass.
- **Keyboard Controller (7 slots)**: `CC1` Depth, `CC74` Gate, `CC71` Swing, `CC73` Attack, `CC72` Release, `CC64` Bypass (`Momentary`), `CC81` Bank A/B.
- **Empty (0 slots)**: Limpo para mapear tudo do zero via **MIDI Learn**.

---

## 4. Checklist de Validação Manual no REAPER (18 Itens)

Marque cada item durante a sessão prática com guitarra ou áudio contínuo:

### A. Áudio, Interface e Estabilidade Básica
- [ ] **01.** Plugin aparece como `VST3: MORSE` e a tela `About` (`?`) mostra **`v0.3.2.1`**.
- [ ] **02.** Com `HOST SYNC` ligado e Play no REAPER, o padrão `03. MORSE CODE` pulsa sincronizado e sem cliques/estalos.
- [ ] **03.** Alternar **`PERFORM ↔ EDIT`** pelo botão da interface **e** via **`CC89`** não causa nenhum corte, clique ou perda de fase no áudio.

### B. Perfis MIDI, Expressão e Pickup (Soft Takeover)
- [ ] **04.** Em `MIDI → PROFILES`, selecionar **`Two Footswitches`** e depois voltar para **`MORSE Performance Default`** mantém todos os 20 slots intactos (sem zerar o mapa).
- [ ] **05.** Enviar **`CC11`** (`0 → 127`) modula **Depth** suavemente no áudio em tempo real; **`CC28 = 127`** estaciona em **`0.0 dB`** (nunca estoura volume).
- [ ] **06.** Ativar **`Pickup`** em um slot de `Depth`: mova `Depth` com o mouse para `20%`, depois envie `CC11 = 120` — o valor **não salta** (Monitor indica `WAIT`); cruze `20%` com o pedal e confirme o controle suave a partir do cruzamento.

### C. Footswitches, Tap Tempo, Restart e Program Change
- [ ] **07.** **`CC80`** (`Toggle`) alterna Bypass corretamente (soltar o botão `0` ou enviar `127` repetido não desliga por engano).
- [ ] **08.** No perfil **`Keyboard Controller`**, segurar **`CC64 = 127`** ativa Bypass momentâneo e soltar **`CC64 = 0`** volta imediatamente para o efeito.
- [ ] **09.** **`CC81`** alterna **Bank A ↔ Bank B**; **`CC83`** alterna **Quantize**.
- [ ] **10.** Com **`Sync OFF`**, bater 4× no **`CC85`** ajusta o BPM interno no ritmo batido; com **`Sync ON`**, `CC85` é ignorado sem brigar com o REAPER.
- [ ] **11.** **`CC88`** reinicia o padrão exatamente no Passo 1 durante a reprodução.
- [ ] **12.** **`Program Change 0..15`** carrega os 16 presets de fábrica; **`PC 20`** é ignorado com segurança.

### D. MIDI Learn e Performance Lock
- [ ] **13.** Em `MIDI → ASSIGN`, clicar em **`MIDI LEARN`** e mexer um CC (`0..119`) captura Canal + CC imediatamente e já passa a controlar o parâmetro no REAPER (sem precisar reabrir o projeto).
- [ ] **14.** Fechar a janela FX do MORSE com `MIDI LEARN` armado cancela o Learn automaticamente (mexer pedais com a janela fechada não cria mapeamentos fantasma).
- [ ] **15.** Abrir **`LOCK`**, travar **`BPM`**, **`OUTPUT`**, **`BYPASS`** e **`MIDI CFG`**, e trocar presets via `CC86/CC87` ou `PC` — nenhum dos itens travados deve mudar.

### E. User Presets em Disco e Persistência de Projeto `.rpp`
- [ ] **16.** Criar um ritmo personalizado, abrir **`USER`**, clicar em **`+ SAVE CURRENT AS USER`**, renomear e marcar favorito (`★`) — verificar que o arquivo `.morsepreset` aparece na pasta de presets do sistema.
- [ ] **17.** Carregar o User Preset com **`BPM`** travado em `LOCK`: o ritmo e parâmetros destravados são carregados, **`BPM`** permanece travado e seu perfil MIDI customizado **não é apagado**.
- [ ] **18.** Salvar o projeto `.rpp` (`Ctrl+S`), fechar o REAPER completamente, reabrir o projeto e confirmar que: preset ativo, passos/ties, perfil MIDI customizado, `Performance Lock`, modo `PERFORM` e lista de User Presets voltaram intactos.

---

## 5. Como Reportar Qualquer Problema Encontrado

Anote e compartilhe:
1. Sistema operacional, versão do REAPER, interface/driver ASIO, sample rate e buffer size.
2. Controlador/pedaleira MIDI utilizado (ou se testou via item MIDI do REAPER).
3. Número do item do checklist (`01..18`) e o que apareceu na aba **`MIDI → MONITOR`**.
