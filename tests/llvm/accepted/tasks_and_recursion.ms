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

tarefa par(valor : inteiro) -> logico {
  quando valor == 0 {
    devolva verdadeiro;
  } alternativa {
    devolva impar(valor - 1);
  }
}

tarefa impar(valor : inteiro) -> logico {
  quando valor == 0 {
    devolva falso;
  } alternativa {
    devolva par(valor - 1);
  }
}

inicio {
  chame anunciar(fatorial(6));
  chame mostrar(media([8.0, 10.0]));
  chame mostrar(par(8), impar(8));
}
