registro Aluno {
  nome : texto;
  notas : vetor[real, 2];
}

7.0 => fixo NOTA_MINIMA : real;

tarefa media(notas : vetor[real, 2]) -> real {
  devolva (notas[0] + notas[1]) / 2.0;
}

inicio {
  Aluno { nome: "Ana#1", notas: [8.0, 9.0] } => aluno : Aluno;
  quando media(aluno.notas) >= NOTA_MINIMA {
    chame mostrar(aluno.nome, "aprovada");
  } alternativa {
    durante falso {
      pare;
    }
  }
}
