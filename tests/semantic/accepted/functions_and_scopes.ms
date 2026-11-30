registro Ponto {
  x : real;
}

7.0 => fixo MINIMA : real;
MINIMA + 1.0 => fixo CORTE : real;

tarefa media(notas : vetor[real, 2]) -> real {
  devolva (notas[0] + notas[1]) / 2.0;
}

tarefa aprovado(valor : real) -> logico {
  devolva valor >= CORTE;
}

inicio {
  -2147483648 => limite : inteiro;
  (Ponto { x: 1.0 }).x => coordenada : real;
  [8.0, 9.0] => notas : vetor[real, 2];
  media(notas) => resultado : real;
  quando aprovado(resultado) e_entao coordenada > 0.0 {
    chame mostrar("aprovado", tamanho("ok"), inteiro(resultado), limite);
  } alternativa {
    chame mostrar("reprovado");
  }
}
