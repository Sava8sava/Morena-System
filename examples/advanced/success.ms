registro Pessoa {
  nome : texto;
  notas : vetor[real, 2];
}

7.0 => fixo MINIMA : real;
0 => processados : inteiro;

tarefa media(notas : vetor[real, 2]) -> real {
  devolva (notas[0] + notas[1]) / 2.0;
}

tarefa aprovada(pessoa : Pessoa) -> logico {
  devolva media(pessoa.notas) >= MINIMA;
}

inicio {
  Pessoa { nome: "Ana", notas: [8.0, 9.0] } => pessoa : Pessoa;
  chame mostrar(pessoa.nome, media(pessoa.notas));
  processados + 1 => processados;
  quando aprovada(pessoa) {
    chame mostrar("aprovada");
  } alternativa {
    chame mostrar("reprovada");
  }
  chame mostrar("processados", processados);
}
