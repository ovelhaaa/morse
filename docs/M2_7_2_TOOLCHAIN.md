# Toolchain x64

Execute na raiz de um checkout limpo em PowerShell 7 com Node 22, Git, Python 3, Ninja, CMake, LLVM e Visual Studio ou Build Tools com VC x64 e Windows SDK.

```powershell
$env:MORSE_PLUGIN_VERSION = '0.2.7.2'
$env:MORSE_VST3_SDK_TAG = 'v3.8.1_build_84'
$env:GITHUB_SHA = git rev-parse HEAD
npm ci
npm run m2:presets:check
npm test
npm run native:generate
git clone --depth 1 --branch $env:MORSE_VST3_SDK_TAG https://github.com/steinbergmedia/vst3sdk.git vst3sdk
git -C vst3sdk submodule update --init --depth 1 base pluginterfaces public.sdk cmake
./tools/windows/build.ps1 -Variant Generic
git -C vst3sdk submodule update --init --depth 1 vstgui4
npm run ui:generate
./tools/windows/build.ps1 -Variant GUI
```

Cada variante exige diretório de build novo. O script importa o ambiente x64 no processo PowerShell, testa a DLL antes do CMake e usa Ninja Release com clang-cl em C e C++. A variável MORSE_GUI_BACKEND seleciona NONE ou VSTGUI. MORSE_ENABLE_EXPERIMENTAL_GUI é o alias antigo para OFFSCREEN. O Validator roda explicitamente após o build.

O GeaStack 1.0.101 usa atributos Clang, __builtin_expect, __builtin_clz e, quando disponível, unsigned __int128. O header gerado condiciona sys/mman.h e pthread ao Linux, usa _aligned_malloc no Windows e separa a captura da pilha de execinfo. Mantemos GEA_RUNTIME_COMPACT_ALLOCATION=1, CRT dinâmico, ponto flutuante preciso e contração desativada no código MORSE. O SDK tem opções próprias no subdiretório. Consulte ci-logs/windows-toolchain.txt, configure.log e compile_commands.json para caminhos, versões e comandos efetivos.

No runner windows-2025-vs2026, VS 18.13.0, MSVC 14.52.37025 e Windows SDK 10.0.26100.0 foram detectados. O LLVM 20.1.8 do PATH falhou no smoke com STL1000. O script busca Clang 22+ x64 no VS e no PATH. Na ausência de candidato, o Actions extrai o LLVM oficial 22.1.8 após verificar o digest do release. Não ignora o controle de versão da STL.

Na revisão 0bab0eb, o CI selecionou clang-cl 22.1.3 do Visual Studio, target x86_64-pc-windows-msvc, ponteiro de 8 bytes, Ninja 1.13.2 e CMake 4.5.0. O restante da execução usou Node 22.24.0, Python 3.12.10 e Git 2.56.1.windows.2. Não foi necessário baixar o LLVM alternativo.

Os avisos de compilação incluem mudanças de empacotamento nos headers do SDK (-Wpragma-pack) e a substituição explícita da política de contração de /fp:precise por -ffp-contract=off. A validação de ABI pelo host e a paridade numérica estão em [Resultados](M2_7_2_RESULTS.md).
