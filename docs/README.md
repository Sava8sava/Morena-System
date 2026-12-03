# Morena System — guia rápido de teste

Este guia é para testar o compilador a partir da pasta raiz do projeto
(`Morena-System`). Funciona em **Ubuntu/Linux** e **Ubuntu no WSL**; Windows
nativo não é suportado. No WSL, recomenda-se manter o projeto no sistema de
arquivos Linux, por exemplo `~/Morena-System`.

## Windows: instalar o Ubuntu no WSL (só na primeira vez)

Se `wsl` não executa seus comandos, confira com `wsl -l -v` (PowerShell). Se a
única distro listada for `docker-desktop`, não há Linux utilizável: essa distro
é interna do Docker. Instale o Ubuntu e crie seu usuário e senha quando pedido:

```powershell
wsl --install -d Ubuntu-24.04
```

Reinicie o Windows se solicitado e abra o "Ubuntu 24.04" pelo menu Iniciar (ou
`wsl -d Ubuntu-24.04`). Se `docker-desktop` for a distro padrão, use sempre
`-d Ubuntu-24.04` ou rode `wsl --set-default Ubuntu-24.04`. Os comandos das
próximas seções são executados **dentro** do Ubuntu.

Coloque o projeto no sistema de arquivos Linux. Clonar de dentro do WSL é o
caminho mais seguro, pois mantém os finais de linha corretos:

```bash
cd ~
git clone <url-do-repositório> Morena-System
cd Morena-System
```

Se preferir copiar a pasta do Windows (`/mnt/c/...`), use `cp -r` (a pasta de
destino `~/Morena-System` **não pode existir ainda**; se existir, o `cp` cria
outra cópia dentro dela, em `~/Morena-System/Morena-System`) e converta os
finais de linha; um checkout com `core.autocrlf=true` deixa os `.sh` em CRLF e
eles falham com `set: pipefail: invalid option name` ou `bad interpreter`:

```bash
cp -r /mnt/c/Users/SEU_USUARIO/Documents/Morena-System ~/Morena-System
cd ~/Morena-System
git ls-files -z | grep -zv '\.pdf$' | xargs -0 sed -i 's/\r$//'
```

Converta **apenas** os arquivos versionados, como acima, e faça isso antes de
criar o `.venv` e o `build/`. Um `sed` sobre a pasta inteira altera também os
binários do `.venv` (por exemplo `libllvmlite.so`) e os corrompe.

O repositório tem um `.gitattributes` que força LF nos checkouts novos.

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

Não use `-j` sem número: no WSL (que por padrão usa metade da RAM do Windows)
o build sem limite de paralelismo esgota a memória e trava a distro com
`Wsl/Service/WSAETIMEDOUT`. Se isso acontecer, rode
`wsl --terminate Ubuntu-24.04` no PowerShell e refaça o build com `-j2`.

Os passos acima terminam dentro de `~/src/antlr4-runtime`. **Volte para a pasta
raiz do projeto** (a que contém `examples/`, `src/` e `tests/`) antes de seguir;
todos os comandos abaixo usam caminhos relativos a ela:

```bash
cd ~/Morena-System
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

Se as dependências já estão instaladas, entre na pasta do projeto, ative `.venv`
e compile o compilador. Em cada terminal novo, repita o `cd` e o `source`:

```bash
cd ~/Morena-System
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

Se `/tmp/morena-ok` não existir depois do comando, veja o que foi gravado no
`.ll`, pois as mensagens de erro do compilador também saem na saída padrão e
vão parar nesse arquivo:

```bash
cat /tmp/morena-ok.ll
```

- `erro ao gerar executavel: llvmlite indisponivel`: o `.venv` não está ativo
  neste terminal. Rode `source .venv/bin/activate` na pasta do projeto.
- `erro ao gerar executavel: falha no backend LLVM` (sem mais detalhes) ou
  `Segmentation fault` ao rodar `python -c "import llvmlite.binding"`: a
  instalação do `llvmlite` no `.venv` está corrompida. Reinstale:
  `python -m pip install --force-reinstall --no-cache-dir llvmlite`.
- `examples/beginner/success.ms: No such file or directory` (ou
  `./build/morena: No such file or directory`): você não está na pasta raiz do
  projeto ou ainda não compilou. Rode `cd ~/Morena-System` e confira com `ls`
  que `build/morena` existe.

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

Com o runtime ANTLR instalado em `/usr/local` (como acima) e o `.venv` ativo,
informe onde estão os headers; sem isso os scripts procuram em
`/usr/include/antlr4-runtime` e falham com `antlr4-runtime.h: No such file`:

```bash
source .venv/bin/activate
export ANTLR4_INCLUDE_DIR=/usr/local/include/antlr4-runtime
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

Rode na pasta raiz do projeto, com o `.venv` ativo e o compilador já compilado
(`build/morena` existe). Para trocar o programa, edite **só as duas primeiras
linhas** do bloco: `FONTE` é o seu arquivo `.ms` e `SAIDA` é o nome que o
executável terá.

```bash
FONTE=examples/beginner/success.ms
SAIDA=meu_programa

./build/morena -o "$SAIDA" < "$FONTE" > "$SAIDA.ll"
./"$SAIDA"
```

Como está, o bloco compila um exemplo que já existe no repositório, então dá
para copiar e colar para ver funcionando. Depois, troque `FONTE` pelo seu
arquivo, por exemplo `FONTE=/home/luand/meu_codigo.ms` (caminho completo) ou
`FONTE=meu_codigo.ms` (arquivo dentro da pasta do projeto), e `SAIDA` por outro
nome, como `SAIDA=teste1`.

O que cada parte significa:

| Parte | O que faz |
|---|---|
| `FONTE=...` / `SAIDA=...` | Guardam os nomes em variáveis do terminal; `"$FONTE"` e `"$SAIDA"` no comando são substituídos por esses valores. Não pode haver espaço ao redor do `=`. |
| `./build/morena` | O compilador, gerado pelo `cmake --build`. O `./` indica que ele está na pasta atual, por isso o comando precisa ser rodado na raiz do projeto. |
| `-o "$SAIDA"` | Nome do executável a criar, no diretório atual. Se omitir o `-o`, o nome padrão é `morena.out`. |
| `< "$FONTE"` | O compilador não recebe o arquivo como argumento: o `<` entrega o conteúdo de `FONTE` pela entrada padrão. Sem ele, o compilador fica esperando você digitar o programa. |
| `> "$SAIDA.ll"` | Salva em `meu_programa.ll` o LLVM IR que o compilador imprime. É opcional: sem essa parte o IR aparece na tela. |
| `./"$SAIDA"` | Executa o programa gerado. O `./` é obrigatório, pois o Linux não procura executáveis na pasta atual sozinho. |

Se o programa lê dados, envie-os pela entrada padrão com `<`, como no exemplo
de entrada acima. Se `SAIDA` não existir depois da compilação, o programa tem
erro: o diagnóstico (categoria e linha) aparece na tela ou, se você usou o `>`,
dentro de `"$SAIDA.ll"` (veja com `cat "$SAIDA.ll"`).

```bash
./"$SAIDA" < minha_entrada.txt
```

Os arquivos `meu_programa` e `meu_programa.ll` são gerados na pasta do projeto.
Apague-os quando terminar: `rm -f "$SAIDA" "$SAIDA.ll"`.

## Compilar e executar todos os exemplos e testes

Esta seção lista **um comando para cada programa** `.ms` do repositório (54 no
total), organizados por pasta. Não é um comando único: são vários comandos, um
por código, e você pode copiar o bloco inteiro de uma vez ou só as linhas que
quiser testar.

### Preparação (uma vez por terminal)

Rode na pasta raiz do projeto. Este bloco compila o compilador (`build/morena`)
e define a pasta onde os executáveis gerados serão guardados:

```bash
cd ~/Morena-System
source .venv/bin/activate
cmake -S . -B build
cmake --build build -j2
OUT=/tmp/morena-testes
mkdir -p "$OUT"
```

`OUT` é só uma variável com o nome de uma pasta fora do projeto, para os
executáveis não aparecerem no `git status`. Ela vale só neste terminal: em um
terminal novo, repita as duas últimas linhas.

### Como ler os comandos

Há três formatos de linha, conforme o tipo de programa:

| Tipo | Formato | O que acontece |
|---|---|---|
| Programa válido | `./build/morena -o "$OUT/nome" < fonte.ms > /dev/null && "$OUT/nome"` | Compila e, **só se a compilação deu certo** (`&&`), executa. O `> /dev/null` descarta o LLVM IR que o compilador imprime. |
| Programa válido que lê dados | o mesmo, terminando em `< entrada.in` | A execução recebe o conteúdo de `entrada.in` como se você o tivesse digitado. |
| Programa inválido | `./build/morena -o "$OUT/nome" < fonte.ms` | Imprime o diagnóstico (categoria e linha) e **não** cria o executável. |

### Entradas: com arquivo ou digitadas

Os programas que leem dados (`ler_inteiro`, `ler_real`, `ler_texto`) já
aparecem abaixo com o arquivo de entrada correspondente (`< ....in`). Também é
possível executá-los **sem** o arquivo de entrada: basta apagar o trecho
`< ....in` da linha. Nesse caso o programa fica parado esperando e **você
precisa digitar as entradas manualmente**, na mesma ordem em que o programa as
lê, separadas por espaço ou por Enter. Ao terminar, pressione `Ctrl+D` para
indicar o fim da entrada. Se faltarem valores, o programa encerra com
`erro de execucao: entrada esgotada`.

Para `examples/LLM/avarage.ms`, que não tem arquivo `.in`, a entrada vai direto
na linha com `<<<` (um texto curto enviado como entrada).

**Cuidado ao colar um bloco inteiro:** se você apagar o `< ....in` de uma
linha, o programa passa a ler do teclado e consome como entrada as linhas que
foram coladas logo depois. Para digitar entradas à mão, rode esse programa
sozinho, uma linha por vez.

### 1. Exemplos por nível (`examples/beginner`, `intermediate`, `advanced`)

Seis programas: o `success.ms` de cada nível compila e executa (nenhum lê
entrada); o `error.ms` de cada nível deve falhar com
`erro semantico na linha ...` e não criar o executável.

```bash
# beginner
./build/morena -o "$OUT/beginner_success" < examples/beginner/success.ms > /dev/null && "$OUT/beginner_success"
./build/morena -o "$OUT/beginner_error" < examples/beginner/error.ms

# intermediate
./build/morena -o "$OUT/intermediate_success" < examples/intermediate/success.ms > /dev/null && "$OUT/intermediate_success"
./build/morena -o "$OUT/intermediate_error" < examples/intermediate/error.ms

# advanced
./build/morena -o "$OUT/advanced_success" < examples/advanced/success.ms > /dev/null && "$OUT/advanced_success"
./build/morena -o "$OUT/advanced_error" < examples/advanced/error.ms
```

### 2. Exemplos de `examples/LLM`

Seis programas. Cinco leem dados; quatro têm arquivo `.in` pronto (`fibonacci`,
`loop`, `media` e `alunos`, este com `notas.in`). O `avarage.ms` lê 10 números
reais, aqui enviados com `<<<`. O `ordenacao_bolha.ms` não lê nada.

```bash
./build/morena -o "$OUT/llm_alunos" < examples/LLM/alunos.ms > /dev/null && "$OUT/llm_alunos" < examples/LLM/notas.in
./build/morena -o "$OUT/llm_avarage" < examples/LLM/avarage.ms > /dev/null && "$OUT/llm_avarage" <<< "1 2 3 4 5 6 7 8 9 10"
./build/morena -o "$OUT/llm_fibonacci" < examples/LLM/fibonacci.ms > /dev/null && "$OUT/llm_fibonacci" < examples/LLM/fibo_in.in
./build/morena -o "$OUT/llm_loop" < examples/LLM/loop.ms > /dev/null && "$OUT/llm_loop" < examples/LLM/loop.in
./build/morena -o "$OUT/llm_media" < examples/LLM/media.ms > /dev/null && "$OUT/llm_media" < examples/LLM/media.in
./build/morena -o "$OUT/llm_ordenacao_bolha" < examples/LLM/ordenacao_bolha.ms > /dev/null && "$OUT/llm_ordenacao_bolha"
```

### 3. Testes de gramática (`tests/grammar`)

O programa aceito (`full_language.ms`) usa toda a sintaxe da linguagem e compila
e executa sem entrada. Os dois rejeitados devem falhar: o primeiro com
`erro lexico na linha ...` e o segundo com `erro sintatico na linha ...`.

```bash
./build/morena -o "$OUT/full_language" < tests/grammar/accepted/full_language.ms > /dev/null && "$OUT/full_language"
./build/morena -o "$OUT/invalid_character" < tests/grammar/rejected/invalid_character.ms
./build/morena -o "$OUT/missing_semicolon" < tests/grammar/rejected/missing_semicolon.ms
```

### 4. Testes semânticos (`tests/semantic`)

**Aceitos (3):** compilam e executam sem entrada.

```bash
./build/morena -o "$OUT/constant_short_circuit" < tests/semantic/accepted/constant_short_circuit.ms > /dev/null && "$OUT/constant_short_circuit"
./build/morena -o "$OUT/functions_and_scopes" < tests/semantic/accepted/functions_and_scopes.ms > /dev/null && "$OUT/functions_and_scopes"
./build/morena -o "$OUT/llvm_integer_arithmetic" < tests/semantic/accepted/llvm_integer_arithmetic.ms > /dev/null && "$OUT/llvm_integer_arithmetic"
```

**Rejeitados (15):** cada um deve imprimir `erro semantico na linha ...` com a
descrição do problema, e não criar o executável. O nome do arquivo indica o erro
testado.

```bash
./build/morena -o "$OUT/constant_computed_index_out_of_range" < tests/semantic/rejected/constant_computed_index_out_of_range.ms
./build/morena -o "$OUT/constant_index_out_of_range" < tests/semantic/rejected/constant_index_out_of_range.ms
./build/morena -o "$OUT/constant_integer_division_by_zero" < tests/semantic/rejected/constant_integer_division_by_zero.ms
./build/morena -o "$OUT/constant_integer_overflow" < tests/semantic/rejected/constant_integer_overflow.ms
./build/morena -o "$OUT/constant_real_overflow" < tests/semantic/rejected/constant_real_overflow.ms
./build/morena -o "$OUT/constant_short_circuit_true_division_by_zero" < tests/semantic/rejected/constant_short_circuit_true_division_by_zero.ms
./build/morena -o "$OUT/global_function_name_conflict" < tests/semantic/rejected/global_function_name_conflict.ms
./build/morena -o "$OUT/global_nonconstant" < tests/semantic/rejected/global_nonconstant.ms
./build/morena -o "$OUT/immutable_assignment" < tests/semantic/rejected/immutable_assignment.ms
./build/morena -o "$OUT/loop_control_outside_loop" < tests/semantic/rejected/loop_control_outside_loop.ms
./build/morena -o "$OUT/non_guaranteed_return" < tests/semantic/rejected/non_guaranteed_return.ms
./build/morena -o "$OUT/record_condition_without_parentheses" < tests/semantic/rejected/record_condition_without_parentheses.ms
./build/morena -o "$OUT/type_mismatch" < tests/semantic/rejected/type_mismatch.ms
./build/morena -o "$OUT/unused_local" < tests/semantic/rejected/unused_local.ms
./build/morena -o "$OUT/vector_initializer_size_mismatch" < tests/semantic/rejected/vector_initializer_size_mismatch.ms
```

### 5. Testes de LLVM e runtime (`tests/llvm`)

**Aceitos (12):** compilam e executam. Só `native_functions.ms` lê dados
(`native_functions.in`). A saída esperada de cada um está em
`tests/llvm/expected/NOME.out`; para conferir automaticamente, acrescente
`| diff - tests/llvm/expected/NOME.out` ao final da linha (sem saída do `diff`
significa que é idêntica).

```bash
./build/morena -o "$OUT/control_flow" < tests/llvm/accepted/control_flow.ms > /dev/null && "$OUT/control_flow"
./build/morena -o "$OUT/globals_and_initialization" < tests/llvm/accepted/globals_and_initialization.ms > /dev/null && "$OUT/globals_and_initialization"
./build/morena -o "$OUT/integer_arithmetic" < tests/llvm/accepted/integer_arithmetic.ms > /dev/null && "$OUT/integer_arithmetic"
./build/morena -o "$OUT/integer_division_remainder" < tests/llvm/accepted/integer_division_remainder.ms > /dev/null && "$OUT/integer_division_remainder"
./build/morena -o "$OUT/logic_and_comparison" < tests/llvm/accepted/logic_and_comparison.ms > /dev/null && "$OUT/logic_and_comparison"
./build/morena -o "$OUT/native_functions" < tests/llvm/accepted/native_functions.ms > /dev/null && "$OUT/native_functions" < tests/llvm/expected/native_functions.in
./build/morena -o "$OUT/nested_composites" < tests/llvm/accepted/nested_composites.ms > /dev/null && "$OUT/nested_composites"
./build/morena -o "$OUT/real_arithmetic_and_format" < tests/llvm/accepted/real_arithmetic_and_format.ms > /dev/null && "$OUT/real_arithmetic_and_format"
./build/morena -o "$OUT/record_fields" < tests/llvm/accepted/record_fields.ms > /dev/null && "$OUT/record_fields"
./build/morena -o "$OUT/tasks_and_recursion" < tests/llvm/accepted/tasks_and_recursion.ms > /dev/null && "$OUT/tasks_and_recursion"
./build/morena -o "$OUT/text_and_boolean_output" < tests/llvm/accepted/text_and_boolean_output.ms > /dev/null && "$OUT/text_and_boolean_output"
./build/morena -o "$OUT/vector_access" < tests/llvm/accepted/vector_access.ms > /dev/null && "$OUT/vector_access"
```

**Falham na execução (9):** estes programas **compilam** normalmente, mas
terminam com erro na execução: a mensagem sai no terminal e o código de saída é
diferente de zero. A mensagem esperada de cada um está em
`tests/llvm/expected/NOME.err`. Quatro usam um arquivo `.in` com o valor que
provoca o erro. O `input_exhausted.ms` roda de propósito com a entrada vazia
(`< /dev/null`), para provocar `entrada esgotada`; se você digitar um valor, ele
não falha.

```bash
./build/morena -o "$OUT/rt_eager_logical_division_by_zero" < tests/llvm/rejected_at_runtime/eager_logical_division_by_zero.ms > /dev/null && "$OUT/rt_eager_logical_division_by_zero" < tests/llvm/expected/eager_logical_division_by_zero.in
./build/morena -o "$OUT/rt_input_exhausted" < tests/llvm/rejected_at_runtime/input_exhausted.ms > /dev/null && "$OUT/rt_input_exhausted" < /dev/null
./build/morena -o "$OUT/rt_integer_division_by_zero" < tests/llvm/rejected_at_runtime/integer_division_by_zero.ms > /dev/null && "$OUT/rt_integer_division_by_zero"
./build/morena -o "$OUT/rt_integer_overflow" < tests/llvm/rejected_at_runtime/integer_overflow.ms > /dev/null && "$OUT/rt_integer_overflow"
./build/morena -o "$OUT/rt_invalid_input_real" < tests/llvm/rejected_at_runtime/invalid_input_real.ms > /dev/null && "$OUT/rt_invalid_input_real" < tests/llvm/expected/invalid_input_real.in
./build/morena -o "$OUT/rt_negative_root" < tests/llvm/rejected_at_runtime/negative_root.ms > /dev/null && "$OUT/rt_negative_root" < tests/llvm/expected/negative_root.in
./build/morena -o "$OUT/rt_real_overflow" < tests/llvm/rejected_at_runtime/real_overflow.ms > /dev/null && "$OUT/rt_real_overflow"
./build/morena -o "$OUT/rt_real_to_integer_overflow" < tests/llvm/rejected_at_runtime/real_to_integer_overflow.ms > /dev/null && "$OUT/rt_real_to_integer_overflow" < tests/llvm/expected/real_to_integer_overflow.in
./build/morena -o "$OUT/rt_vector_out_of_bounds" < tests/llvm/rejected_at_runtime/vector_out_of_bounds.ms > /dev/null && "$OUT/rt_vector_out_of_bounds"
```

### Conferir tudo de uma vez

Os quatro scripts de `tests/` fazem essas mesmas verificações automaticamente,
comparando com as saídas esperadas (veja "Verificações automatizadas" acima).
Os comandos desta seção servem para ver cada programa rodando individualmente.

## Referências da linguagem

O README é um roteiro de teste, não a especificação completa:

- [Regras formais](REGRAS_FORMAL.md): léxico, sintaxe e semântica.
- [Regras de tradução LLVM](REGRAS_TRADUCAO_LLVM.md): representação e backend.
- [Especificação aprovada](MS_especificacao.pdf): autoridade em caso de divergência.
