registro Par {
  valores : vetor[inteiro, 2];
}

5 => fixo BASE : inteiro;
BASE + 3 => fixo LIMITE : inteiro;
[BASE, LIMITE] => numeros : vetor[inteiro, 2];
Par { valores: [BASE, LIMITE] } => par : Par;
0 => total : inteiro;

tarefa somar(valor : inteiro) -> inteiro {
  total + valor => total;
  devolva total;
}

inicio {
  chame mostrar(somar(numeros[0]), par.valores[1], LIMITE);
}
