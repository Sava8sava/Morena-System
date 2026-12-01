inicio {
  0 => contador : inteiro;
  durante contador < 5 {
    contador + 1 => contador;
    quando contador == 2 {
      prossiga;
    }
    quando contador == 4 {
      pare;
    }
    chame mostrar(contador);
  }
}
