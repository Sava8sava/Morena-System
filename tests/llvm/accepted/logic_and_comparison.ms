inicio {
  2 => menor : inteiro;
  5 => maior : inteiro;
  quando menor < maior e_entao maior == 5 {
    chame mostrar("comparacao");
  } alternativa {
    chame mostrar("falhou");
  }
  quando verdadeiro ou_senao (1 / 0 > 0) {
    chame mostrar("curto circuito");
  }
  quando falso e_entao (1 / 0 > 0) {
    chame mostrar("falhou");
  } alternativa {
    chame mostrar("e_entao");
  }
  quando "á" == "á" {
    chame mostrar("texto igual");
  }
}
