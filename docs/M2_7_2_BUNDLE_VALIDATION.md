# Validação do bundle 0.2.7.2

O alvo MORSE produz um módulo dentro de MORSE.vst3/Contents. O Windows usa x86_64-win/MORSE.vst3 e o Linux usa x86_64-linux/MORSE.so. No Windows, o manifesto de caminhos gerado pelo CMake usa TARGET_FILE para o módulo, testes e Validator. O dumpbin registra cabeçalhos PE, exports e dependências em pe.log.

O Validator recebe a pasta do mesmo build. Layer E carrega o módulo, obtém GetPluginFactory, valida os FUIDs e os 16 presets, conecta Processor e Controller, processa blocos e testa o estado. No Windows exige InitDll, ExitDll e FreeLibrary. A comparação de Layer E usa o motor como referência. A suíte de paridade usa a referência TypeScript independente.

O host X11 anexa a view ao Xvfb, envia eventos de mouse, encaminha performEdit via ParameterChanges e deixa os componentes trocarem mensagens pelo IConnectionPoint. As sondas R01–R10 usam DC e seno a 48 kHz, blocos de 120 frames, 120 BPM, divisão inicial 1/16, Gate 72%, Depth e Mix 100%, Swing neutro. O teste compara o áudio após fechar e reabrir a janela e após carregar o estado em um Processor novo. Não substitui teste com HWND nem REAPER. E01–E15 continuam usando o harness anterior.

O script tools/package-plugin.py confere inventário, moduleinfo.json e conteúdo após extração em diretório temporário. Executa Layer E novamente e grava SHA-256 ao lado do ZIP. Os artefatos do Actions têm retenção limitada. O pacote não instala DLLs de sistema.
