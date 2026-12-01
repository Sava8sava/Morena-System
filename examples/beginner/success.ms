inicio {
  8 => a : inteiro;
  3 => b : inteiro;
  -a => negativo : inteiro;
  a + b => soma : inteiro;
  a - b => diferenca : inteiro;
  a * b => produto : inteiro;
  a / b => quociente : inteiro;
  a % b => resto : inteiro;
  a > b => maior : logico;
  a == 8 => igual : logico;
  verdadeiro e falso => eager_and : logico;
  verdadeiro ou falso => eager_or : logico;
  falso e_entao (1 / 0 > 0) => curto_and : logico;
  verdadeiro ou_senao (1 / 0 > 0) => curto_or : logico;
  nao falso => negacao : logico;
  "Morena " + texto(a) => saudacao : texto;
  [1, 2, 3] => valores : vetor[inteiro, 3];
  chame mostrar(saudacao, negativo, soma, diferenca, produto,
                quociente, resto, maior, igual, eager_and,
                eager_or, curto_and, curto_or, negacao, valores[1]);
}
