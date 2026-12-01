tarefa fatorial(n : inteiro) -> inteiro {
  quando n <= 1 {
    devolva 1;
  } alternativa {
    devolva n * fatorial(n - 1);
  }
}

tarefa anunciar(valor : inteiro) -> nada {
  chame mostrar("fatorial", valor);
}

tarefa media(valores : vetor[real, 2]) -> real {
  devolva (valores[0] + valores[1]) / 2.0;
}

inicio {
  chame anunciar(fatorial(6));
  chame mostrar(media([8.0, 10.0]));
}
