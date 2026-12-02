# Morena System — guia rápido de teste

Este guia é para testar o compilador a partir da pasta raiz do projeto
(`Morena-System`). Funciona em **Ubuntu/Linux** e **Ubuntu no WSL**; Windows
nativo não é suportado. No WSL, recomenda-se manter o projeto no sistema de
arquivos Linux, por exemplo `~/Morena-System`.

## Preparação do ambiente (primeira execução)

Dependências necessárias:

- Ubuntu/Linux ou Ubuntu no WSL.
- CMake 3.16 ou superior e compiladores C/C++ (`gcc`/`g++`).
- ANTLR C++ Runtime versão 4.13.2.
- Python 3, `venv` e `llvmlite`.
- `curl` e `unzip` para baixar e extrair o runtime ANTLR.

Em Ubuntu/Linux ou Ubuntu no WSL, instale os pré-requisitos:

```bash
sudo apt update
sudo apt install -y build-essential cmake curl unzip python3 python3-venv
```

`-y` confirma a instalação dos pacotes sem pedir confirmação interativa.
O runtime C++ do ANTLR precisa ser a versão 4.13.2:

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

`-L` segue redirecionamentos do download e `-o antlr.zip` salva o arquivo com
esse nome. `-DCMAKE_INSTALL_PREFIX=/usr/local` define o local de instalação,
`-DANTLR4_INSTALL=ON` gera a configuração CMake usada pelo compilador e
`-DANTLR_BUILD_CPP_TESTS=OFF` evita baixar dependências de teste.

Na pasta raiz do projeto, prepare Python e compile:

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install llvmlite
cmake -S . -B build
cmake --build build -j2
```

`source` ativa o ambiente `.venv` neste terminal. `-S .` usa a pasta atual como
código-fonte do projeto, `-B build` guarda os arquivos de compilação em `build/`
e `-j2` permite dois trabalhos de compilação em paralelo.

## Teste rápido

Se as dependências já estão instaladas, ative `.venv` e compile o compilador:

```bash
source .venv/bin/activate
cmake -S . -B build
cmake --build build -j2
```

### Programa válido

Compile e execute um exemplo válido:

```bash
./build/morena -o /tmp/morena-ok < examples/beginner/success.ms > /tmp/morena-ok.ll
/tmp/morena-ok
```

`-o /tmp/morena-ok` escolhe o caminho do executável. `<` envia o fonte ao
compilador pela entrada padrão; `>` salva o LLVM IR impresso pelo compilador no
arquivo `/tmp/morena-ok.ll`. O executável precisa ser rodado separadamente.

### Programa inválido: tamanho do vetor

Este caso mantém três elementos no literal e declara um vetor de tamanho quatro:

```bash
./build/morena -o /tmp/morena-erro-vetor < tests/semantic/rejected/vector_initializer_size_mismatch.ms
```

O esperado é um diagnóstico semântico na linha 2 indicando erro de vetor:
`erro de vetor: tamanho declarado 4, mas o literal contém 3 elementos`. Como a
compilação falha, o executável não deve ser criado.

### Exemplo que lê dados pela entrada padrão

Este programa lê um inteiro, um real e um texto. Compile e depois envie o arquivo
de entrada já existente no repositório:

```bash
./build/morena -o /tmp/morena-entrada < tests/llvm/accepted/native_functions.ms > /tmp/morena-entrada.ll
/tmp/morena-entrada < tests/llvm/expected/native_functions.in
```

A saída esperada é:

```text
Olá olá 3 42 8 42 3 3 verdadeiro 43
```

### Verificações automatizadas

```bash
tests/run_grammar_tests.sh
tests/run_semantic_tests.sh
tests/run_llvm_tests.sh
tests/run_cli_tests.sh
```

Os scripts verificam gramática, semântica, execução de LLVM/runtime e interface
de linha de comando. O teste de vetor acima também é conferido pelo script
`tests/run_semantic_tests.sh`.

## Exemplos por nível

| Nível | Válido | Inválido |
|---|---|---|
| Iniciante | `examples/beginner/success.ms` | `examples/beginner/error.ms` |
| Intermediário | `examples/intermediate/success.ms` | `examples/intermediate/error.ms` |
| Avançado | `examples/advanced/success.ms` | `examples/advanced/error.ms` |

Em um exemplo inválido, o compilador informa a categoria do erro e a linha. Em
um exemplo válido, ele gera o executável e imprime LLVM IR; execute o programa
gerado para ver a saída do algoritmo.

## Compilar outro arquivo `.ms`

Troque `meu_programa.ms` pelo nome ou caminho do seu arquivo:

```bash
./build/morena -o ./meu_programa < meu_programa.ms > meu_programa.ll
./meu_programa
```

## Referências da linguagem

O README é um roteiro de teste, não a especificação completa:

- [Regras formais](REGRAS_FORMAL.md): léxico, sintaxe e semântica.
- [Regras de tradução LLVM](REGRAS_TRADUCAO_LLVM.md): representação e backend.
- [Especificação aprovada](MS_especificacao.pdf): autoridade em caso de divergência.
