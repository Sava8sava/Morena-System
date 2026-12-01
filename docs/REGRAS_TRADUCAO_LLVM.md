# Regras de tradução para LLVM IR

Este é o contrato do backend: primeiro a análise semântica rejeita programas
inválidos; só então a árvore sintática é traduzida. O backend usa LLVM IR com
ponteiros opacos (`ptr`). As regras seguem `MS_especificacao.pdf`.

## Tipos e armazenamento

| Morena System | LLVM IR |
|---|---|
| `inteiro` | `i32` |
| `logico` | `i1` (`verdadeiro` = `1`, `falso` = `0`) |
| `real` | `double` |
| `texto` | `ptr` para representação UTF-8 imutável terminada em NUL |
| `vetor[T, N]` | `[N x llvm(T)]` |
| `registro R` | `%struct.R = type { llvm(T1), ..., llvm(Tn) }` |
| retorno `nada` | `void` |

Variáveis locais e parâmetros vivem em `alloca`; globais têm armazenamento
estático e são inicializados, em ordem, no início de `main`, antes do bloco
`inicio`. Valores simples e compostos são passados por valor na ABI interna do
LLVM, e parâmetros compostos são copiados para armazenamento local mutável.
Atribuições e inicializações de compostos copiam o valor completo; `fixo` é
verificado antes da geração e nunca recebe um endereço gravável.

## Expressões, chamadas e destinos

Cada expressão produz um par `(tipo, operando)`. Literais numéricos e lógicos
podem ser operandos imediatos; operações produzem temporários SSA. O backend
emite operandos e argumentos em ordem da esquerda para a direita.

| Construção | Tradução |
|---|---|
| `a + b`, `a - b`, `a * b` inteiros | `add`, `sub`, `mul` com checagem de overflow |
| operações `real` | `fadd`, `fsub`, `fmul`, `fdiv`, seguidas de checagem de finitude |
| divisão/resto inteiro | `sdiv`/`srem`, com verificações de zero e overflow antes da operação |
| comparação inteira/lógica | `icmp`; real: `fcmp` com predicado ordenado |
| `nao`, `e`, `ou` | `xor i1`, `and i1`, `or i1`; operandos de `e`/`ou` são emitidos sempre |
| `e_entao`, `ou_senao` | blocos de desvio e `phi`, preservando o curto-circuito |
| texto `+` texto | chamada ao runtime de concatenação UTF-8 |
| `f(a, b)` | `call` da tarefa; parâmetros compostos são copiados por valor |
| `v[i]`, `r.campo` | `getelementptr`; índice recebe teste de limites antes do acesso |
| atribuição | emitir RHS primeiro, calcular o endereço do destino depois, então `store`/cópia |

Índices usam `i32`; o teste sem sinal `icmp uge` detecta tanto índice negativo
quanto índice maior ou igual ao tamanho. Índice constante inválido é rejeitado
na análise semântica; os demais têm verificação em execução.

## Comandos e tarefas

- `quando` gera um bloco para cada condição, desvios para o primeiro ramo
  verdadeiro e um bloco de junção. Cada corpo tem seu escopo.
- `durante` gera blocos de teste, corpo e saída. `pare` desvia para a saída;
  `prossiga` desvia ao teste mais próximo.
- `devolva` gera `ret` do tipo exato da assinatura. Tarefas `nada` usam `ret void`.
- Uma tarefa vira `define llvm(retorno) @f_nome(...)`. As assinaturas são
  emitidas antes dos corpos, permitindo chamadas futuras e recursão.
- O bloco `inicio` vira a função LLVM `main`, que executa inicializações globais
  antes do corpo.

## Nativas e runtime

`ler_inteiro`, `ler_real`, `ler_texto`, `mostrar`, `tamanho`, `raiz` e as
conversões são chamadas a funções auxiliares de runtime. `tamanho` conta pontos
de código Unicode, não bytes UTF-8. Falhas de entrada, limites, divisão por zero,
overflow inteiro, resultado real não finito e raiz de negativo chamam a rotina
fatal: escreve o diagnóstico em stderr e termina com status diferente de zero.
`mostrar` e `texto(real)` usam a mesma rotina de formatação decimal.

Os valores em `NUL` terminados permitem usar buffers de string e chamadas C
variádicas para I/O; concatenação e leitura produzem buffers novos. O conteúdo
de uma string nunca é mutável depois da criação, portanto compartilhar esse
buffer preserva a semântica de cópia observável.

## Exemplo de lowering

Fonte:

```ms
inicio {
  2 + 3 * 4 => total : inteiro;
  chame mostrar(total);
}
```

Forma LLVM essencial:

```llvm
define i32 @main() {
entry:
  %mul = call { i32, i1 } @checked_mul(i32 3, i32 4)
  %m = extractvalue { i32, i1 } %mul, 0
  %add = call { i32, i1 } @checked_add(i32 2, i32 %m)
  %a = extractvalue { i32, i1 } %add, 0
  %total = alloca i32
  store i32 %a, ptr %total
  %value = load i32, ptr %total
  call void @ms_mostrar_inteiro(i32 %value)
  ret i32 0
}
```

Os helpers de overflow representam a regra numérica; uma implementação pode
usar `llvm.sadd.with.overflow.i32` e `llvm.smul.with.overflow.i32` em vez de
funções externas. Os nomes temporários acima são ilustrativos, não fazem parte
da ABI.

## Estado da implementação

`src/IRGenerator.h` implementa lowering para locais `inteiro`, `real`, `logico`
e `texto`; aritmética inteira com overflow checado; aritmética real com
verificação de finitude; comparações numéricas e igualdade de texto; operadores
lógicos eager e com curto-circuito; `mostrar`; e controle de fluxo (`quando`,
`durante`, `pare` e `prossiga`). Também suporta vetores locais de elementos
básicos e compostos, literais, cópia, leitura e escrita indexada com checagem
de limites.
Registros locais também suportam definição de tipo, construção, cópia e acesso
ou atribuição de campos, inclusive caminhos aninhados.
Tarefas suportam assinaturas, parâmetros básicos e compostos, chamadas
(incluindo recursão), retornos básicos ou `nada` e escopo local. Parâmetros
compostos são passados por valor na ABI LLVM desta fatia.
Globais possuem armazenamento estático, são inicializadas na ordem declarada
antes do bloco `inicio` e ficam visíveis nas tarefas e no programa principal.
As nativas de entrada, concatenação, tamanho, raiz e conversões usam o runtime
em `runtime/ms_runtime.c`; `mostrar` e `texto(real)` compartilham formatação.
`tools/ll2bin.py` valida o IR com llvmlite, gera objeto nativo e o linka com `cc`.
`tests/run_llvm_tests.sh` verifica IR e executa exemplos aceitos e erros em
execução. `src/main.cpp` conecta parsing, análise semântica, geração de IR e
linkedição; `tests/run_cli_tests.sh` testa esse fluxo de ponta a ponta.

Ordenação de texto não faz parte da linguagem. O backend cobre as construções
da especificação, com limites conhecidos de memória/recursos do processo.
