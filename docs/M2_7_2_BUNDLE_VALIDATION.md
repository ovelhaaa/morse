# Validação do bundle 0.2.7.2

O alvo MORSE produz um módulo dentro de MORSE.vst3/Contents. O Windows usa x86_64-win/MORSE.vst3 e o Linux usa x86_64-linux/MORSE.so. No Windows, o manifesto de caminhos gerado pelo CMake usa TARGET_FILE para o módulo, testes e Validator. O dumpbin registra cabeçalhos PE, exports e dependências em pe.log.

O Validator recebe a pasta do mesmo build. Layer E carrega o módulo, obtém GetPluginFactory, valida os FUIDs e os 16 presets, conecta Processor e Controller, processa blocos e testa o estado. No Windows exige InitDll, ExitDll e FreeLibrary. A comparação de Layer E usa o motor como referência. A suíte de paridade usa a referência TypeScript independente.

O host X11 anexa a view ao Xvfb, envia eventos de mouse, encaminha performEdit via ParameterChanges e deixa os componentes trocarem mensagens pelo IConnectionPoint. As sondas R01–R10 usam DC e seno a 48 kHz, blocos de 120 frames, 120 BPM, divisão inicial 1/16, Gate 72%, Depth e Mix 100%, Swing neutro. O teste compara o áudio após fechar e reabrir a janela e após carregar o estado em um Processor novo. A janela X11 é específica do Linux. Nenhum desses hosts substitui o REAPER. E01–E15 continuam usando o harness anterior.

O script tools/package-plugin.py confere inventário, moduleinfo.json e conteúdo após extração em diretório temporário. Executa Layer E novamente e grava SHA-256 ao lado do ZIP. Os artefatos do Actions têm retenção limitada. O pacote não instala DLLs de sistema.

## Janelas e áudio

No Windows o mesmo host cria uma janela Win32, anexa kPlatformTypeHWND e envia WM_LBUTTONDOWN, WM_MOUSEMOVE e WM_LBUTTONUP à janela filha via SendMessageW. A contagem inicial de referências do handler e do stream é estabelecida por FUNKNOWN_CTOR. Sem essa referência, soltar o handler do Controller antes de liberar a referência do host podia causar uso após liberação. O aborto do X11 observado nos primeiros runs deixou de ocorrer após a correção.

A primeira sondagem de bypass exigia saída seca a partir de 2400 frames. O DSP canônico usa uma transição exponencial com constante de 8 ms (384 frames), com ajuste exato quando o peso restante cai abaixo de 1e-7. No frame 600 o host HWND mediu -0,943990 para a senoide, compatível com -0,94398969 previsto a partir do envelope DC. R07 confere a transição amostra a amostra com margem de um epsilon float para as duas medições arredondadas. Após a convergência exige igualdade exata com a entrada. Nenhuma referência ou tolerância da suíte de paridade foi alterada.
