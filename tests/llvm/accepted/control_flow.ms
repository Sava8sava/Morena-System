inicio {
  quando verdadeiro {
    chame mostrar("condicao");
  } alternativa {
    chame mostrar("nao");
  }
  durante verdadeiro {
    chame mostrar("laco");
    pare;
    chame mostrar("codigo morto");
  }
}
