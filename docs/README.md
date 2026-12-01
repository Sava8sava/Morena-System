# Morena System

Compilador C++17 que lê o código Morena pela entrada padrão, gera um executável
nativo e imprime LLVM IR. Há instruções para **Linux nativo (Ubuntu)** e
**Windows usando WSL Ubuntu**. Windows nativo não é suportado.

## Linux nativo (Ubuntu)

Use os comandos de preparação abaixo em um terminal Ubuntu e mantenha o projeto
em uma pasta Linux, como `~/Morena-System`.

## Windows usando WSL

Abra o terminal Ubuntu/WSL e siga os mesmos comandos de preparação. Mantenha o
projeto no sistema de arquivos do WSL (por exemplo, `~/Morena-System`). Se o
código-fonte estiver no disco C: do Windows, o caminho correspondente começa
com `/mnt/c/`, por exemplo `/mnt/c/Users/SEU_USUARIO/Documents/qualquercoisa.ms`.

## Preparar o ambiente (uma vez)

Instale as ferramentas do sistema:

```bash
sudo apt update
sudo apt install -y build-essential cmake curl unzip python3 python3-venv
```

Instale o runtime C++ do ANTLR, versão 4.13.2:

```bash
mkdir -p ~/src/antlr4-runtime
cd ~/src/antlr4-runtime
curl -L https://www.antlr.org/download/antlr4-cpp-runtime-4.13.2-source.zip -o antlr.zip
unzip -q antlr.zip
cmake -S . -B build -DCMAKE_INSTALL_PREFIX=/usr/local -DANTLR4_INSTALL=ON -DANTLR_BUILD_CPP_TESTS=OFF
cmake --build build -j2
sudo cmake --install build
sudo ldconfig
```

`-S .` seleciona o runtime ANTLR extraído e `-B build` cria a pasta de build.
`-DCMAKE_INSTALL_PREFIX=/usr/local` escolhe o local de instalação,
`-DANTLR4_INSTALL=ON` gera a configuração CMake usada pelo projeto e
`-DANTLR_BUILD_CPP_TESTS=OFF` evita baixar dependências de teste. `-j2` usa até
dois trabalhos paralelos.

## Preparar e compilar o projeto

No terminal, entre na pasta do projeto e execute:

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install llvmlite
cmake -S . -B build
cmake --build build -j2
```

Isso cria e ativa um ambiente Python local, instala `llvmlite` nele e compila o
compilador. `-S .` usa a pasta atual como fonte e `-B build` guarda os arquivos
de compilação em `build/`.

## Compilar qualquer arquivo `.ms`

Ative `.venv` em cada novo terminal. Da pasta do projeto, compile seu arquivo:

```bash
source .venv/bin/activate
./build/morena -o ./programa < qualquercoisa.ms
./programa
```

Troque `qualquercoisa.ms` pelo nome ou caminho do seu arquivo; ele não precisa
estar em `examples/`. `-o ./programa` escolhe o nome do executável e `<` envia
o código-fonte ao compilador pela entrada padrão. O LLVM IR aparece no terminal.
Se o programa pedir dados durante a execução, forneça-os assim:

```bash
./programa < entrada.txt
```

Erros léxicos, sintáticos e semânticos mostram a linha e não geram executável.
Sem `-o`, o nome padrão do executável é `morena.out`.

## Exemplos e testes

Os exemplos válidos e inválidos estão em `examples/beginner/`,
`examples/intermediate/` e `examples/advanced/`. Para executar os testes:

```bash
tests/run_grammar_tests.sh
tests/run_semantic_tests.sh
tests/run_llvm_tests.sh
tests/run_cli_tests.sh
```
