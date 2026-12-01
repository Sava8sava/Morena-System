# Morena System

Compilador C++17 que lê o código Morena pela entrada padrão, gera um executável
nativo e imprime o LLVM IR. Os comandos abaixo são para **Ubuntu no WSL**;
execução nativa no Windows não é suportada.

## Preparar o WSL (uma vez)

Abra o terminal Ubuntu/WSL e instale as ferramentas:

```bash
sudo apt update
sudo apt install -y build-essential cmake curl unzip python3 python3-venv
```

O runtime C++ do ANTLR precisa ser a versão 4.13.2. Baixe e instale essa versão:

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

`-S .` seleciona o runtime ANTLR extraído; `-B build` cria a pasta de build.
`-DCMAKE_INSTALL_PREFIX=/usr/local` instala no local padrão do sistema,
`-DANTLR4_INSTALL=ON` gera os arquivos de configuração usados pelo projeto e
`-DANTLR_BUILD_CPP_TESTS=OFF` evita baixar dependências extras de teste.
`-j2` limita a compilação a dois trabalhos paralelos.

## Preparar o projeto

Mantenha o projeto no sistema de arquivos do WSL (por exemplo, `~/Morena-System`)
e, no terminal WSL, entre nessa pasta. Depois execute:

```bash
python3 -m venv .venv
.venv/bin/python -m pip install llvmlite
cmake -S . -B build
cmake --build build -j2
```

Isso cria um ambiente Python local, instala `llvmlite` nele e compila o
compilador. A configuração do CMake usa a pasta atual como código-fonte e
`build/` para os arquivos de compilação.

## Compilar qualquer arquivo `.ms`

Na pasta do projeto, use o caminho do seu arquivo-fonte:

```bash
PYTHON=.venv/bin/python ./build/morena -o ./programa < qualquercoisa.ms
./programa
```

Troque `qualquercoisa.ms` pelo arquivo que deseja compilar; ele pode estar fora
da pasta `examples/`, bastando informar o caminho, como
`~/Documentos/qualquercoisa.ms`. Um arquivo no disco C: do Windows pode ser
referenciado como `/mnt/c/Users/SEU_USUARIO/Documents/qualquercoisa.ms`.
`-o ./programa` escolhe o nome do executável. Na primeira linha, `<` envia o
código-fonte ao compilador pela entrada padrão; em caso de sucesso, o LLVM IR
aparece no terminal.

Se o programa Morena pedir dados durante a execução, forneça-os ao executável:

```bash
./programa < entrada.txt
```

Erros léxicos, sintáticos e semânticos mostram a linha e não geram executável.
O padrão sem `-o` é `morena.out`.

## Exemplos e testes

Os exemplos válidos e inválidos estão em `examples/beginner/`,
`examples/intermediate/` e `examples/advanced/`. Para executar a suíte completa:

```bash
tests/run_grammar_tests.sh
tests/run_semantic_tests.sh
tests/run_llvm_tests.sh
tests/run_cli_tests.sh
```
