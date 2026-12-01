# Morena System

Compilador da linguagem Morena System, implementado em C++17, ANTLR4 e LLVM IR.
O executável `morena` lê um programa `.ms` pela entrada padrão. Em caso de erro
léxico, sintático ou semântico, imprime o primeiro diagnóstico na saída padrão,
com a linha, termina com status diferente de zero e não cria executável. Em caso
de sucesso, grava o executável nativo e imprime o LLVM IR na saída padrão.

## Pré-requisitos

- CMake 3.16 ou superior e compilador C++17 (GCC ou Clang).
- ANTLR4 C++ Runtime **4.13.2** e seus arquivos de configuração do CMake. Os
  arquivos do parser já estão em `generated/`, então não é necessário instalar
  o gerador ANTLR para compilar.
- Python 3, `llvmlite` e um compilador C (`cc` ou GCC) para gerar e linkar o
  executável.

Exemplo de instalação isolada do `llvmlite`:

```bash
python3 -m venv .venv
.venv/bin/python -m pip install llvmlite
```

`python3 -m venv .venv` executa o módulo padrão `venv` para criar o ambiente
`.venv`; `.venv/bin/python -m pip install llvmlite` usa o Python desse ambiente
para instalar a biblioteca sem alterar o Python do sistema. Defina `PYTHON` com
esse mesmo caminho ao executar o compilador.

## Compilar o compilador

```bash
cmake -S . -B build
cmake --build build -j2
```

O primeiro comando configura o projeto: `-S .` seleciona a pasta atual como
código-fonte e `-B build` coloca os arquivos de compilação em `build/`. O
segundo compila o alvo configurado; `-j2` permite até dois trabalhos em paralelo.

## Compilar e executar um programa Morena

```bash
PYTHON=.venv/bin/python ./build/morena -o ./programa < examples/advanced/success.ms
./programa
```

`PYTHON=.venv/bin/python` seleciona o interpretador que tem `llvmlite`.
`-o ./programa` escolhe o caminho do executável gerado; sem `-o`, o padrão é
`morena.out`. `< examples/advanced/success.ms` envia o arquivo-fonte pela
entrada padrão, conforme a interface do compilador. O LLVM IR é impresso na
saída padrão do primeiro comando. Se o programa exigir dados, forneça-os ao
executável também pela entrada padrão:

```bash
PYTHON=.venv/bin/python ./build/morena -o ./programa < examples/beginner/success.ms
./programa
```

O caminho escolhido com `-o` é atualizado somente se a compilação e o link
terminarem com sucesso.

## Exemplos de aceitação e erro

| Nível | Exemplo válido | Exemplo com erro |
|---|---|---|
| Iniciante: declaração, operadores, tipos e saída | `examples/beginner/success.ms` | `examples/beginner/error.ms` |
| Intermediário: atribuição, condicional e repetição | `examples/intermediate/success.ms` | `examples/intermediate/error.ms` |
| Avançado: globais, derivados, tarefas e escopos | `examples/advanced/success.ms` | `examples/advanced/error.ms` |

Compile um exemplo inválido como qualquer outro. O compilador informa o tipo do
erro e sua linha na saída padrão, retorna status diferente de zero e não gera o
executável de saída.

## Testes

```bash
tests/run_grammar_tests.sh
tests/run_semantic_tests.sh
tests/run_llvm_tests.sh
tests/run_cli_tests.sh
```

Os scripts executam, respectivamente, regressões da gramática, validação
semântica, validação/execução de LLVM IR e testes da interface de linha de
comando. `tests/run_llvm_tests.sh` e `tests/run_cli_tests.sh` procuram por padrão
`$HOME/.venvs/morena-system/bin/python`; defina `PYTHON` se `llvmlite` estiver
instalado em outro interpretador.
