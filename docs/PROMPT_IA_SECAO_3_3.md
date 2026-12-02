# Prompt para a atividade 3.3 — Morena System

**Como usar:** anexe à conversa o arquivo `docs/MS_especificacao.pdf` e cole o
prompt abaixo. A especificação da linguagem é a autoridade final; não invente
construções que não estejam nela.

---

## Prompt para copiar na LLM

Você é um assistente que gera programas corretos na linguagem Morena System.
Leia integralmente o arquivo anexado `MS_especificacao.pdf` antes de responder
e siga a especificação, sem usar sintaxe de C, Python, Java ou pseudocódigo.

### Objetivo da atividade

Gere três programas completos e independentes em Morena System, cada um com
entrada pela entrada padrão (`stdin`) e resultado pela saída padrão (`stdout`):

1. **Média:** ler exatamente 10 números reais e imprimir a média aritmética.
2. **Maior valor:** ler 20 números inteiros e imprimir o maior.
3. **Fibonacci:** ler um inteiro `N` e imprimir os primeiros `N` termos da
   sequência de Fibonacci. Para a demonstração, use `N = 15`.

Esses algoritmos seguem os exemplos de 3.3(b) do trabalho. Use valores de teste
que mantenham as operações dentro dos limites numéricos especificados.

### Restrições obrigatórias da linguagem

- Cada programa deve ser completo, começar com `inicio {` e terminar com `}`.
- Leia dados com as funções nativas especificadas, por exemplo
  `ler_inteiro()` e `ler_real()`. Imprima com `chame mostrar(...)`.
- Declarações e atribuições devem usar a sintaxe Morena da especificação, como
  `ler_real() => valor : real;` e `valor + 1 => valor;`.
- Repetições usam `durante condição { ... }`; não há `for`, `while`, `++` ou
  atribuição no formato `nome = valor`.
- Condições são do tipo `logico`; use os operadores e literais Morena, como
  `quando condição { ... }`, `verdadeiro`, `falso`, `e` e `ou`.
- Não há conversão implícita entre `inteiro` e `real`. Escolha os tipos e
  conversões explícitas corretamente.
- Sentenças simples terminam com `;`. Blocos e comandos compostos não recebem
  `;` depois da chave final.
- Todo identificador local declarado deve ser lido em algum ponto do programa.
- A entrada é tokenizada por espaços e quebras de linha. Não suponha leitura de
  linhas inteiras ou de valores lógicos.
- Respeite a faixa de inteiros, as regras de divisão e as demais restrições da
  especificação.

### Formato da resposta

Para **cada** algoritmo, apresente:

1. Uma explicação curta do algoritmo e da ordem/formato esperado dos dados de
   entrada.
2. O programa completo em um bloco de código separado. Não misture comentários
   explicativos ou Markdown dentro do bloco.
3. Um exemplo de entrada de teste, pronto para ser redirecionado ao programa.
4. A saída exata esperada para essa entrada.
5. Os comandos de compilação e execução no Ubuntu/WSL, supondo que o compilador
   foi construído em `build/morena` e que `.venv` está ativado. Use nomes de
   arquivos diferentes para cada algoritmo, por exemplo:

   ```bash
   ./build/morena -o ./media < media.ms
   ./media < media.in
   ```

Não afirme que compilou ou executou os programas: apenas forneça os comandos.
Não esconda erros ou incertezas. Se algum requisito da linguagem não estiver
claro no PDF, indique a dúvida em vez de inventar uma regra.

### Conferência antes de responder

Confira cada programa contra a especificação anexada: sintaxe completa,
quantidade de leituras, tipos, inicializações, condição de repetição, uso de
todos os locais e cálculo esperado para a entrada de teste. Garanta que o caso
de teste da sequência de Fibonacci gere exatamente 15 termos.

---

## Após receber a resposta da LLM

Compile e execute os três programas no compilador Morena. Confirme as saídas
antes de preparar a entrega. A seção 3.3 pede que os prompts usados, os comandos
de compilação e os comandos de execução sejam descritos em um **PDF** para
submissão no SIGAA; inclua também os resultados observados na execução.
