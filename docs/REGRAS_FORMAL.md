# Regras formais da Morena System

Este documento acompanha a implementação da especificação `MS_especificacao.pdf`.
Em caso de divergência, prevalece a especificação aprovada da linguagem.

## Regras léxicas

- A entrada é texto UTF-8 e diferencia maiúsculas de minúsculas.
- Identificadores: `[A-Za-z_][A-Za-z0-9_]*`.
- Inteiros: `[0-9]+`. Reais: `[0-9]+\.[0-9]+([eE][+-]?[0-9]+)?` ou
  `[0-9]+[eE][+-]?[0-9]+`.
- Texto é delimitado por aspas duplas, não atravessa linhas e aceita somente os
  escapes `\n`, `\t`, `\"` e `\\`.
- Comentários começam com `#` e terminam na quebra de linha. `#` dentro de texto
  é conteúdo literal.
- Espaços, tabulações e quebras de linha separam tokens.
- As palavras reservadas e os operadores são definidos em `grammar/Lang.g4`.
  Palavras reservadas são reconhecidas antes de identificadores.

## Regras sintáticas

O arquivo segue a ordem `declaracaoRegistro* declaracaoGlobal* tarefa* inicio`,
com exatamente um bloco `inicio` ao final. Registros, funções e comandos
compostos não recebem ponto-e-vírgula após a chave; sentenças simples terminam
em `;`.

A gramática ANTLR4 completa fica em `grammar/Lang.g4`. Sua regra inicial é
`programa`; `antlr4 -Dlanguage=Cpp -visitor -no-listener` gera o parser C++ em
`generated/`.

Entre as construções da gramática estão:

- Tipos básicos `inteiro`, `real`, `texto`, `logico`, tipos nomeados e
  `vetor[tipo, tamanho_literal]`.
- Declarações e inicializações usando `expressao => nome : tipo;`,
  `nome : tipo;` e `expressao => fixo nome : tipo;`.
- Blocos `{ ... }`, `quando`/`alternativa`, `durante`, `pare`, `prossiga` e
  `devolva`.
- Chamadas `chame f(...)`, expressões de chamada `f(...)` e direcionamento
  `expressao => chame f(...);`.
- Operadores agrupados em níveis de precedência na gramática: acesso/chamada,
  unários, multiplicativos, aditivos, comparação, igualdade, `e`/`e_entao` e
  `ou`/`ou_senao`.

## Regras semânticas

As verificações semânticas são feitas após a análise sintática e seguem
`MS_especificacao.pdf`:

- Registros só podem usar tipos já declarados; nomes de registro identificam
  tipos distintos. Campos e nomes declarados no mesmo escopo não se repetem.
- Vetores exigem tamanho literal positivo. Tipos de vetores são compatíveis
  somente quando elemento e tamanho coincidem; tipos compostos não podem ser
  usados em operações que aceitam apenas tipos básicos.
- Uma inicialização ou atribuição exige igualdade exata entre os tipos. Não há
  conversão implícita. Inicializadores globais só podem usar literais,
  operadores, conversões permitidas, construções compostas e constantes globais
  declaradas anteriormente.
- Escopos locais podem sombrear escopos externos. O próprio nome ainda não está
  visível durante seu inicializador. `fixo` impede atribuição ao valor e a
  qualquer campo ou elemento contido nele.
- Operadores verificam tipo e aridade segundo a tabela de operadores da
  especificação. Chamadas verificam nome, quantidade e tipos dos argumentos;
  `mostrar` aceita zero ou mais argumentos básicos.
- Condições de `quando` e `durante` são lógicas. `pare` e `prossiga` só ocorrem
  dentro de laços. `devolva` só aparece em tarefas e deve corresponder ao tipo
  declarado; tarefas com resultado precisam garantir retorno em todos os
  caminhos estruturais.
- Cada variável ou constante local precisa ser lida. Parâmetros e globais são
  dispensados dessa regra. Índices constantes avaliáveis são verificados contra
  os limites do vetor.
- Expressões constantes detectáveis são verificadas para overflow, divisão por
  zero, resultados reais não finitos e raiz de negativo, inclusive em código
  inalcançável; operandos pulados por curto-circuito não são avaliados.
- Falhas de compilação reportam o primeiro erro encontrado com sua linha; o
  executável não deve ser gerado quando houver erro.

`src/semanticAnalyzer.h` implementa essas verificações sobre a árvore ANTLR.
`tests/run_semantic_tests.sh` executa testes de aceitação e rejeição da análise.
`src/IRGenerator.h`, `runtime/ms_runtime.c` e `src/main.cpp` conectam a análise à
geração de LLVM IR, execução nativa e diagnósticos pela linha de comando.
`README.md` documenta pré-requisitos, compilação, execução e exemplos por nível.
