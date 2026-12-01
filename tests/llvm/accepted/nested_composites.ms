registro Ponto {
  coordenadas : vetor[real, 2];
}

registro Caixa {
  pontos : vetor[Ponto, 2];
}

tarefa primeira(ponto : Ponto) -> real {
  devolva ponto.coordenadas[0];
}

inicio {
  Caixa { pontos: [
    Ponto { coordenadas: [1.0, 2.0] },
    Ponto { coordenadas: [3.0, 4.0] }
  ] } => caixa : Caixa;
  8.0 => caixa.pontos[0].coordenadas[1];
  caixa.pontos[1] => copia : Ponto;
  chame mostrar(caixa.pontos[0].coordenadas[1], primeira(copia));
}
