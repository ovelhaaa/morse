# M2.7.2 — recuperação Windows

A revisão inicial era 04dabacc084812ad774883330112159a05e95926. Na [execução anterior](https://github.com/ovelhaaa/morse/actions/runs/51211125978), os jobs 158177757590 e 158177757730 procuravam Visual Studio 17 2022 na imagem windows-2025-vs2026. Ambos pararam em project(). Linux Generic, VSTGUI e demos passaram. Sanitizers falhou em C10 com nove ciclos, mínimo de vinte, zero alocações registradas e zero amostras não finitas.

O teste C10 agora mantém a thread de processamento em atividade pelo menos durante o número original de blocos e até completar 120 ciclos. A sincronização adicional fica no laço do teste, fora de process(). A instrumentação de malloc por --wrap continua exclusiva do Linux sem sanitizers.

O build usa [Ninja com clang-cl](M2_7_2_TOOLCHAIN.md). A primeira tentativa em CI detectou VS 18.13 mas o cmd interpretou mal as aspas do caminho. O script passou a executar VsDevCmd no diretório de instalação descoberto. No SDK 3.8.1, smtg_target_make_plugin_package configura saídas Windows por CMAKE_CONFIGURATION_TYPES. Essa variável pode ficar vazia no escopo do plugin com Ninja. Nesse caso usamos as propriedades do pacote e da arquitetura do SDK para definir LIBRARY_OUTPUT_DIRECTORY.

O contrato musical permanece em TypeScript. Os testes diferenciais usam dois bancos, comprimentos 2, 7, 16, 31 e 32, com edições circulares. A unificação das regras de articulação fica para trabalho futuro.

Após a configuração, lld-link rejeitou três definições weak repetidas no formato COFF (job 158197500995). O adaptador morse_ui_bridge.cpp agora dá nomes próprios à cópia da UI de gea_cpp_clear_microtasks e gea_cycle_collection_defer_begin/end no Windows. As implementações geradas continuam intactas. O job 158200113593 compilou e recarregou o bundle gráfico após a alteração.
