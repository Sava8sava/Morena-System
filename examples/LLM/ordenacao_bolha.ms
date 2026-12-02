# Ordenacao crescente pelo metodo bubble sort.
inicio {
  [5, 2, 4, 1, 3] => valores : vetor[inteiro, 5];
  0 => i : inteiro;

  durante i < 5 {
    0 => j : inteiro;
    durante j < 4 - i {
      quando valores[j] > valores[j + 1] {
        valores[j] => temporario : inteiro;
        valores[j + 1] => valores[j];
        temporario => valores[j + 1];
      }
      j + 1 => j;
    }
    i + 1 => i;
  }

  chame mostrar(valores[0], valores[1], valores[2], valores[3], valores[4]);
}
