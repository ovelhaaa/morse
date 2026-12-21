# M2.5 — Guia de Testes Musicais no REAPER (Execução Manual pelo Usuário)

> **AVISO IMPORTANTE DE HONESTIDADE TÉCNICA**
>
> **Nenhum teste auditivo em DAW (REAPER ou outra DAW) foi executado neste ambiente.** A validação automatizada da M2.5 foi realizada em container Linux headless (`validator` oficial da Steinberg `47/47`, teste Layer E no `MORSE.vst3` carregado em memória e `73/73` testes de host).
>
> Este guia foi escrito para **você executar manualmente no REAPER** (Windows x64 após o build de CI ou Linux x86_64) e validar auditivamente a versão **MORSE `0.2.5 experimental`**.

---

## 1. Instalação do `MORSE.vst3`

### Windows x64
1. Baixe o artefato `MORSE-v0.2.5-Windows-x64.zip` gerado pelo workflow `.github/workflows/plugin.yml` no GitHub Actions (ou compile localmente com Visual Studio 2022 + `-T ClangCL`).
2. Extraia a pasta **`MORSE.vst3`** (mantendo a estrutura interna `MORSE.vst3/Contents/...`) para:
   ```text
   C:\Program Files\Common Files\VST3\MORSE.vst3
   ```

### Linux x86_64
1. Baixe `MORSE-v0.2.5-Linux-x86_64.zip` do GitHub Actions ou utilize o bundle compilado localmente.
2. Copie a pasta **`MORSE.vst3`** para:
   ```bash
   ~/.vst3/MORSE.vst3
   ```

### Escaneamento no REAPER
1. Abra o REAPER → `Options` → `Preferences` → `Plug-ins` → `VST`.
2. Confirme que o diretório VST3 acima está listado em *VST plug-in paths*.
3. Clique em **Re-scan** → **Re-scan VST paths for new/modified plug-ins** (ou *Clear cache and re-scan* caso já tenha testado versões anteriores).
4. Insira uma trilha com um som contínuo (ex.: um pad sustentado, acorde no ReaSynth ou loop de guitarra/synth longo) e carregue **`VST3: MORSE (ovelhaaa)`**.

> **Nota sobre a interface na M2.5**: A versão `0.2.5` usa intencionalmente o **editor genérico de parâmetros da DAW** (sliders/menus nativos do REAPER). A GUI dedicada será construída em uma etapa futura.

---

## 2. Roteiro de 15 Testes Musicais no REAPER

Marque `[ ]` como `[x]` conforme validar cada comportamento auditivamente.

### [ ] TESTE 1 — Carregamento, Identidade e Editor Genérico
- **Procedimento**: Carregue `VST3: MORSE` na trilha. Clique no botão `UI` do REAPER para garantir que o editor genérico exiba todos os 19 parâmetros (`Bypass` até `Factory Preset`) e a lista de presets da DAW (*Program List*).
- **Esperado**: Nenhum crash, áudio passa normalmente com o padrão default (`03. MORSE CODE`), rótulos formatados legíveis (`ms`, `%`, `BPM`, nomes das divisões e presets).

### [ ] TESTE 2 — Bypass Limpo e Sem Cliques
- **Procedimento**: Toque um pad contínuo e alterne tanto o parâmetro `Bypass` do plugin quanto o bypass nativo do REAPER várias vezes durante a execução.
- **Esperado**: Transição limpa para o sinal seco (`dry`), sem ruídos, travamentos ou vazamento de envelope residual.

### [ ] TESTE 3 — Seleção dos 16 Presets de Fábrica (ProgramList + Parâmetro)
- **Procedimento**: Percorra todos os 16 presets (`01. TRANCE GATE` até `16. SILENT PULSE`) usando primeiro o menu de presets do cabeçalho do REAPER (`IUnitInfo / ProgramList`) e depois o slider `Factory Preset`.
- **Esperado**: Cada preset altera imediatamente o ritmo, acentuações, stereo e envelope correspondentes à identidade da versão Web do MORSE, sem estalos ou áudio mudo inesperado.

### [ ] TESTE 4 — Sincronismo com o Transporte da DAW (`Host Sync` Play / Stop)
- **Procedimento**: Ative `Sync = On`, ajuste o projeto para `120 BPM` e coloque um metrônomo (click) do REAPER junto com o pad passando pelo MORSE. Pressione `Play` e `Stop` repetidamente.
- **Esperado**: Com o transporte parado (`Stop`), o sinal passa limpo (*passthrough*, sem travar mudo nem ficar pulsando fora de hora). Ao dar `Play`, os pulsos do MORSE cravam exatamente na grade do metrônomo.

### [ ] TESTE 5 — Mudança de Tempo (BPM) e Curva de Tempo do Projeto
- **Procedimento**: Com `Sync = On`, mude o BPM do projeto entre `85`, `128` e `150 BPM` e insira um marcador de mudança de tempo (*Tempo Map*) no meio de um compasso.
- **Esperado**: O MORSE acompanha o metrônomo instantaneamente, sem derivar de fase. Ao desligar `Sync = Off`, o `BPM` interno original do plugin (que você configurou antes) deve continuar intacto — **não** sobrescrito pelo tempo da DAW.

### [ ] TESTE 6 — Seek (Salto na Linha do Tempo) e Loop Region
- **Procedimento**: Crie uma seleção de loop de 2 compassos no REAPER com `Repeat` ativado e clique aleatoriamente em diferentes pontos da régua enquanto o áudio toca.
- **Esperado**: Ao voltar para o início do loop ou saltar para o compasso 5, o passo ativo do MORSE realinha imediatamente à posição musical do compasso, sem defasagem acumulada.

### [ ] TESTE 7 — Pré-Roll / Posição Musical Negativa
- **Procedimento**: Ative *Pre-roll before playback* (1 compasso) no REAPER ou comece a reprodução antes do compasso `1.1.00`.
- **Esperado**: Nenhuma falha numérica, silêncio travado ou clique na travessia do `0.0 PPQ` para o compasso `1`.

### [ ] TESTE 8 — Automação no Meio do Compasso (`Division`, `Steps`, `Swing`)
- **Procedimento**: Crie envelopes de automação em degrau (*square points*) no REAPER mudando `Division` (`1/8` → `1/16` → `1/16T`), `Steps` (`16` → `7` → `12`) e `Swing` (`0%` → `35%`) no meio de um compasso com `Sync = On`.
- **Esperado**: As transições acontecem exatamente no ponto da automação, mantendo o pulso alinhado ao metrônomo sem perder o groove ou gerar artefatos.

### [ ] TESTE 9 — Automação Densa / Contínua (`Depth`, `Gate`, `Attack`, `Release`)
- **Procedimento**: Desenhe curvas contínuas rápidas (ou use LFO de *Parameter Modulation* do REAPER) simultaneamente em `Depth`, `Gate`, `Attack` e `Release` durante 16 compassos.
- **Esperado**: Modulação fluida e musical, zero dropouts no medidor de RT CPU do REAPER e valor final exato ao parar a automação.

### [ ] TESTE 10 — Modos Estéreo (`Linked`, `Offset`, `Inverse`, `Independent`)
- **Procedimento**: Use um pad estéreo largo ou fones de ouvido. Alterne `Stereo Mode` entre os 4 modos e varie `Stereo Offset` (no modo `Offset`) e `Stereo Width`.
- **Esperado**:
  - `Linked`: L e R idênticos.
  - `Offset`: padrão do canal R deslocado em passos em relação ao L.
  - `Inverse`: ping-pong complementar entre L e R antes do `Depth`.
  - `Independent`: presets com bancos L/R distintos exibem ritmos independentes em cada ouvido.

### [ ] TESTE 11 — Continuidade de Ligaduras (*Ties*) e Subdivisões (*Ratchets*)
- **Procedimento**: Teste presets com ligaduras longas e ratchets (ex.: `03. MORSE CODE`, `05. SYNCOPATED TIES`, `07. RATCHET STUTTER`). Varie `Attack`, `Release` e `Envelope Shape` (`Linear`, `Smooth`, `Exp`, `Optical`).
- **Esperado**: Notas ligadas mantêm sustentação contínua sem re-ataque entre passos ligados; ratchets disparam subdivisões nítidas e sincronizadas; curvas `Optical` soam mais arredondadas que `Linear`.

### [ ] TESTE 12 — Bancos A/B, Quantização e Cadeias (`Chain Mode`)
- **Procedimento**: Em um preset com bancos A e B distintos, alterne `Active Bank` com `Quantize` ligado e depois teste `Chain Mode` (`A`, `B`, `AB`, `AABB`, `AAAB`, `ABBA`).
- **Esperado**: A troca quantizada ocorre apenas na virada do ciclo, e a cadeia alterna ciclos de forma rigorosamente sincronizada com o transporte.

### [ ] TESTE 13 — Persistência de Projeto (Salvar e Reabrir Após Automação — Regressão P0-1)
- **Procedimento**:
  1. Carregue um preset, modifique parâmetros via **automação do REAPER** (não apenas movendo o slider manualmente), ex.: leve `Depth` a `25%` e `Division` a `1/8D`.
  2. Desarme a automação (ou deixe em `Trim/Read` no ponto final), salve o projeto `.rpp`, feche o REAPER completamente e reabra o `.rpp`.
- **Esperado**: O plugin retorna **exatamente** com os valores finais (`Depth = 25%`, `Division = 1/8D`, mesmo preset e estado de `Sync`/`BPM`) sem reverter para valores antigos.

### [ ] TESTE 14 — Múltiplas Instâncias Simultâneas (Isolamento e CPU)
- **Procedimento**: Duplique a trilha até ter **8 a 16 instâncias** simultâneas do `MORSE.vst3` com presets, divisões e modos estéreo diferentes tocando ao mesmo tempo. Observe o *Performance Meter* do REAPER (`Ctrl+Alt+P`).
- **Esperado**: Isolamento completo entre instâncias (mudar preset/parâmetro numa trilha nunca afeta outra), áudio limpo sem xruns e uso baixo de RT CPU.

### [ ] TESTE 15 — Troca de Sample Rate e Tamanho de Buffer (e Trilha Mono)
- **Procedimento**:
  1. Alterne o buffer de áudio da interface (`64`, `128`, `256`, `512` samples) e o sample rate (`44.1 kHz` ↔ `48 kHz` ↔ `96 kHz` se disponível).
  2. Teste também o MORSE inserido em uma trilha mono ou com entrada apenas no canal esquerdo.
- **Esperado**: Nenhuma alteração na velocidade rítmica ou no tempo de `Attack`/`Release` em milissegundos entre `44.1`, `48` e `96 kHz`; operação limpa sem crashes nem silêncio indevido em mono.

---

## 3. Como Reportar Problemas Encontrados na DAW

Se qualquer teste falhar, anote:
1. Sistema operacional, versão do REAPER, sample rate e tamanho de buffer.
2. Número do teste (`TESTE 1`–`TESTE 15`) e preset ativo.
3. Passos exatos para reproduzir (e, se possível, um projeto `.rpp` mínimo).
