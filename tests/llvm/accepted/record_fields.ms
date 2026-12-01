registro Ponto {
  x : real;
  rotulo : texto;
  valido : logico;
}

inicio {
  Ponto { x: 1.5, rotulo: "origem", valido: verdadeiro } => p : Ponto;
  q : Ponto;
  q.rotulo == "" => rotulo_vazio : logico;
  chame mostrar(q.x, q.rotulo, q.valido, rotulo_vazio);
  2.25 => p.x;
  p => q;
  chame mostrar(q.x, q.rotulo, q.valido);
  nomes : vetor[texto, 2];
  nomes[0] == "" => nome_vazio : logico;
  chame mostrar(nomes[0], nome_vazio);
}
