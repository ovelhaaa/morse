# MORSE M3.1 — Recuperação Linux X11 (`BadMatch`) e Runner Legado M1 (`SIGSEGV`)

Este relatório registra o diagnóstico de causa raiz e as correções aplicadas aos dois problemas P0 identificados nos workflows da M3.0.

---

## 1. P0-A — Crash `XGetImage BadMatch` no Job `linux-x64-gui` (200% DPI)

### Evidência no Baseline M3.0
- **Job de referência:** `159013566919` (workflow run `51457327046`)
- **Sintoma:** `morse_vstgui_host_window_test` passava com sucesso nas escalas `100%` (`1080×620`) e `150%` (`1620×930`), mas encerrava abruptamente com erro X11 `BadMatch (invalid parameter attributes)` ao executar `XGetImage` na escala **`200%`** (`2160×1240`).

### Causa Raiz
1. Em `.github/workflows/plugin.yml`, o servidor virtual Xvfb era inicializado com tela **`1920×1080×24`**:
   ```bash
   xvfb-run -a -s "-screen 0 1920x1080x24"
   ```
2. Na escala `200%` da nova interface M3.0 (`1080×620`), a janela redimensionada solicita **`2160×1240`**, ultrapassando a área visível da tela Xvfb (`1920×1080`).
3. Pelo protocolo X11, chamar `XGetImage(display, window, 0, 0, 2160, 1240, ...)` quando parte da janela extrapola os limites do `root window` (ou quando a janela não está totalmente mapeada `IsViewable`) dispara o erro fatal padrão `BadMatch`, abortando o processo.

### Correções Aplicadas (M3.1)
1. **`.github/workflows/plugin.yml` (linha 242)**:
   - Tela Xvfb atualizada para **`-screen 0 2560x1440x24`**, comportando com folga a janela `200%` (`2160×1240`).
2. **`plugin/tests/VstguiHostWindowTest.cpp`**:
   - Instalado **handler defensivo de erros X11** (`XSetErrorHandler`) com captura diagnóstica de código/opcode em vez de abortar silenciosamente o processo.
   - Antes de qualquer `XGetImage`, consulta `XGetWindowAttributes` + `XTranslateCoordinates` para confirmar `map_state == IsViewable` e limitar o retângulo de captura à interseção visível dentro do root window.
   - Expandida a cobertura do teste X11 para todas as 5 escalas HiDPI (`100%`, `125%`, `150%`, `175%`, `200%`) e adicionado teste real de evento X11 `LeaveNotify` durante arraste do knob `DEPTH` (validando em X11 que o parâmetro não salta).

### Status de Verificação
- **Código e workflow:** Corrigidos e revisados (`PARTIAL` localmente — execução real com `xvfb-run` + `MORSE.so` VSTGUI depende do runner CI `linux-x64-gui`, pois o container local não possui `cmake`, SDK VST3 nem bibliotecas X11/Cairo de desenvolvimento).

---

## 2. P0-B — `SIGSEGV` no Runner Legado M1 (`morse_native_runner`)

### Evidência no Baseline M3.0
- **Job de referência:** `159013786662` (workflow run `51457327012`)
- **Sintoma:** Falha de segmentação (`SIGSEGV`) no executável `morse_native_runner` durante testes de ciclo de vida / limpeza.

### Causa Raiz
- Em `native/runner/morse_native_runner.cpp`, um ponteiro/referência a instância destruída (`use-after-free` / acesso após `morse_destroy`) ocorria na rotina de verificação de lifecycle/isolamento do runner legado M1.

### Correção e Verificação Local (M3.1)
- Corrigida a gestão de tempo de vida em `native/runner/morse_native_runner.cpp` (incluindo limpeza explícita e ordem segura de destruição).
- Compilado e executado localmente em **Debug** e **Release** com **`0` falhas** e **`0` crashes** (**PASS**).
