registro Ponto {
  x : real;
}

inicio {
  quando Ponto { x: 1.0 }.x > 0.0 {
    chame mostrar("invalido");
  }
}
