registro Ponto {
  x : real;
  rotulo : texto;
  valido : logico;
}

inicio {
  Ponto { x: 1.5, rotulo: "origem", valido: verdadeiro } => p : Ponto;
  q : Ponto;
  chame mostrar(q.x, q.rotulo, q.valido);
  2.25 => p.x;
  p => q;
  chame mostrar(q.x, q.rotulo, q.valido);
}
