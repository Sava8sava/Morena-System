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

As regras semânticas completas são as da especificação `MS_especificacao.pdf`,
incluindo compatibilidade exata de tipos, escopos, imutabilidade, avaliação,
verificação de retornos, uso de locais e diagnósticos. A análise semântica e a
tradução LLVM são etapas de implementação; esta gramática, isoladamente, não
valida essas regras.
