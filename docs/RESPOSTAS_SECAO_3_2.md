# Respostas e localização dos itens da seção 3.2

Este arquivo relaciona cada requisito da seção 3.2 do trabalho aos arquivos
que contêm sua implementação ou evidência. Os números indicam linhas dos
arquivos-fonte deste projeto, não linhas do PDF do enunciado.

## a) Regras léxicas, sintáticas e semânticas

**Resumo:** As regras léxicas definem tokens, literais, identificadores e
comentários; as sintáticas definem a estrutura dos programas; e as semânticas
validam tipos, escopos, chamadas, retornos e outras condições de validade.

- Regras resumidas: `docs/REGRAS_FORMAL.md:6-82`.
- Gramática ANTLR: `grammar/Lang.g4:1-227`.
- Verificações semânticas: `src/semanticAnalyzer.h:20-78` e
  `src/semanticAnalyzer.h:967-1087`.
- Regressões: `tests/run_grammar_tests.sh` e
  `tests/run_semantic_tests.sh`.

## b) Tradução da árvore sintática para linguagem intermediária

O projeto traduz a árvore ANTLR para LLVM IR. As regras de representação,
operações, comandos, tarefas e runtime estão em `docs/REGRAS_TRADUCAO_LLVM.md:7-73`;
o resumo do que o backend implementa está em `docs/REGRAS_TRADUCAO_LLVM.md:108-132`.
O gerador está em `src/IRGenerator.h:23-1153`.

## c) Compilador em linha de comando

### I. Leitura do código-fonte pela entrada padrão

`src/main.cpp:111-121` cria a entrada ANTLR usando `std::cin` e inicia o parse.

### II. Diagnóstico léxico, sintático ou semântico com linha

- Captura e impressão dos erros léxicos e sintáticos: `src/main.cpp:22-49` e
  `src/main.cpp:122-130`.
- Erro semântico com número da linha: `src/main.cpp:132-145`;
  a linha é transportada por `SemanticError` em
  `src/semanticAnalyzer.h:20-24`.
- Testes da interface para as três categorias: `tests/run_cli_tests.sh:31-54`.

### III. Geração de executável e impressão do LLVM IR em caso de sucesso

- Conversão do LLVM IR em objeto e linkedição do executável: `tools/ll2bin.py:16-49`.
- Chamada do backend, gravação do IR temporário e impressão do IR após sucesso:
  `src/main.cpp:51-94` e `src/main.cpp:132-167`.
- Teste ponta a ponta: `tests/run_cli_tests.sh:10-20`.

### IV. Manual de instalação, pré-requisitos e execução

O manual está em `docs/README.md:9-44` (preparação do WSL, instalação, build e
compilação de um arquivo arbitrário) e `docs/README.md:46-85` (execução, erros,
exemplos e testes).

## d) Exemplos de nível iniciante

- Exemplo válido, com declarações, operações aritméticas e lógicas, vetor e
  saída: `examples/beginner/success.ms:1-22`.
- Exemplo inválido por incompatibilidade de tipo: `examples/beginner/error.ms:1-4`.
- Exemplo complementar com entrada, saída e tipos básicos/conversões:
  `tests/llvm/accepted/native_functions.ms:1-15`.
- Os testes de CLI compilam exemplos válidos e rejeitam os inválidos:
  `tests/run_cli_tests.sh:22-54`.

## e) Exemplos de nível intermediário

- Exemplo válido com atribuição, condicional e repetição:
  `examples/intermediate/success.ms:1-13`.
- Exemplo inválido por condição não lógica:
  `examples/intermediate/error.ms:1-5`.
- Execução dos dois casos pelo teste de CLI: `tests/run_cli_tests.sh:22-54`.

## f) Exemplos de nível avançado

- Exemplo válido com registro, vetor, tarefas, tipos básicos e derivados,
  globais e escopo local: `examples/advanced/success.ms:1-27`.
- Exemplo inválido porque a tarefa não garante retorno em todos os caminhos:
  `examples/advanced/error.ms:1-9`.
- Execução dos dois casos pelo teste de CLI: `tests/run_cli_tests.sh:22-54`.
