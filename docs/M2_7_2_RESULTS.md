# MORSE 0.2.7.2 experimental

Revisão [0bab0eb](https://github.com/ovelhaaa/morse/commit/0bab0ebd49b7114dd68466b68f989662dfb1306b) na branch recovery/m272-windows. Os números de job abaixo pertencem à [execução 51218841473](https://github.com/ovelhaaa/morse/actions/runs/51218841473). Os artefatos são temporários e o download pode exigir login.

## Matriz de aceitação

| Item | Estado | Evidência |
|---|---|---|
| 01 Descoberta Windows | PASS | 158203565306, windows-toolchain.txt |
| 02 Ambiente MSVC x64 | PASS | VsDevCmd, MSVC 14.52.37025, SDK 10.0.26100.0 |
| 03 LLVM | PASS | clang-cl 22.1.3, x86_64-pc-windows-msvc |
| 04 Ninja | PASS | 1.13.2, Release, ponteiro de oito bytes |
| 05 Configuração Generic | PASS | 158203565306, configure.log |
| 06 Configuração VSTGUI | PASS | 158203565465, configure.log |
| 07 Runtime DSP | PASS | morse_c_api e morse_native_parity no Windows |
| 08 Runtime GUI | PASS | morse_ui_bridge.cpp no alvo MORSE, Windows GUI |
| 09 Windows Generic | PASS | 158203565306, 85/85 |
| 10 Windows VSTGUI | PASS | 158203565465, 85/85 |
| 11 DLL Windows | PASS | smoke host.exe e Layer E, InitDll e ExitDll |
| 12 Factory | PASS | Layer E, FUIDs, conexão e processamento |
| 13 Validator Windows Generic | PASS | validator-windows-generic.log, 47/47 |
| 14 Validator Windows GUI | PASS | validator-windows-gui.log, 47/47 |
| 15 Layer E Windows | PASS | Dois módulos, diferença máxima zero |
| 16 Paridade Windows | PASS | 69/69 em cada camada, 4.480.926 frames BIT_EXACT, deriva zero em 10 min |
| 17 ZIP Windows | PASS | Dois pacotes com SHA-256 |
| 18 Extração Windows | PASS | package.log, segunda execução de Layer E |
| 19 Linux Generic | PASS | 158203565337, Validator 47/47 e Layer E |
| 20 Linux VSTGUI | PASS | 158203564942, Validator 47/47 e Layer E |
| 21 Articulação | PASS | M01–M25 e cinco testes diferenciais em 71/71 TypeScript |
| 22 Concorrência | PASS | 158203565278, ASan+UBSan e TSan, 52/52 em cada, C10 com 121 ciclos |
| 23 Janela até áudio | PASS | R01–R10 em HWND e X11, DC e seno, restauração em novo Processor |
| 24 Demos | PASS | 158203565483, nove WAV e manifesto |
| 25 REAPER Windows | UNVERIFIED | Sem sessão real de DAW ou interface de guitarra |

## Limites de uso

Use para avaliação experimental com cópias dos projetos. O teste com mensagens de mouse do sistema usa um host próprio. A instalação em uma máquina Windows limpa, o fluxo de guitarra e o comportamento no REAPER ainda precisam de avaliação manual antes de recomendar distribuição pública.

No Windows, instale uma variante por vez. O módulo usa o Microsoft Visual C++ Redistributable x64 (MSVCP140, VCRUNTIME140, VCRUNTIME140_1 e, na GUI, MSVCP140_CODECVT_IDS). Os runtimes do sistema não são incluídos no ZIP. Consulte o [guia de instalação](REAPER_QUICKSTART_PT_BR.md), a [recuperação](M2_7_2_WINDOWS_RECOVERY.md), a [toolchain](M2_7_2_TOOLCHAIN.md) e a [validação](M2_7_2_BUNDLE_VALIDATION.md).

## Pacotes do mesmo commit

| Download | Bytes | SHA-256 |
|---|---:|---|
| [MORSE-v0.2.7.2-Windows-x64-GUI.zip](https://github.com/ovelhaaa/morse/actions/runs/51218841473/artifacts/17615895575) | 1640609 | [b5cb8ab97480f14a0cd0c1967d23e894a98fb187ec03c821c36d73c892d7c3e1](https://github.com/ovelhaaa/morse/actions/runs/51218841473/artifacts/17614632886) |
| [MORSE-v0.2.7.2-Windows-x64-Generic.zip](https://github.com/ovelhaaa/morse/actions/runs/51218841473/artifacts/17613409495) | 1056194 | [6f915e0c9aff05e88e95e4a7cc2e66d24f261085377092470791f6e157801820](https://github.com/ovelhaaa/morse/actions/runs/51218841473/artifacts/17614093358) |
| [MORSE-v0.2.7.2-Linux-x64-GUI.zip](https://github.com/ovelhaaa/morse/actions/runs/51218841473/artifacts/17616130845) | 1716770 | [53a3142a5eda685322e1459ed0c3f7ef9836733e50780d220999231a13a6cd7c](https://github.com/ovelhaaa/morse/actions/runs/51218841473/artifacts/17615247259) |
| [MORSE-v0.2.7.2-Linux-x64-Generic.zip](https://github.com/ovelhaaa/morse/actions/runs/51218841473/artifacts/17615093682) | 1054181 | [73ed59f630d64e6f1452556c30ec803aa7ea7e300d7a7500e363cbf1bb2303bb](https://github.com/ovelhaaa/morse/actions/runs/51218841473/artifacts/17614994143) |
| [MORSE-v0.2.7.2-Audio-Demos.zip](https://github.com/ovelhaaa/morse/actions/runs/51218841473/artifacts/17615516248) | 11069504 | [5cb3bfaa36c4e6a0f03876219c085650b52a9121aeff0cd0bac4063e6861c0aa](https://github.com/ovelhaaa/morse/actions/runs/51218841473/artifacts/17615686647) |

O Validator oficial do SDK v3.8.1_build_84 saiu com código zero nas quatro variantes. Nos logs do Windows não houve aviso na seção do Validator. Os avisos do compilador estão descritos no guia da toolchain. No X11 e no HWND o host registrou 1.605 verificações aprovadas por plataforma. O teste musical de restauração instancia um Processor novo no mesmo módulo carregado. O teste de extração abre o módulo em outro processo.
