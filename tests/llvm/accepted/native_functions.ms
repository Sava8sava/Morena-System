inicio {
  ler_inteiro() => quantidade : inteiro;
  ler_real() => medida : real;
  ler_texto() => nome : texto;
  texto(quantidade) => quantidade_texto : texto;
  texto(medida) => medida_texto : texto;
  real(quantidade) => quantidade_real : real;
  logico(verdadeiro) => ativo : logico;
  texto(ativo) => ativo_texto : texto;
  quantidade + 1 => proxima : inteiro;
  "Olá " + nome => saudacao : texto;
  chame mostrar(saudacao, tamanho(nome), quantidade_texto,
                medida_texto, quantidade_real, raiz(9.0),
                inteiro(3.9), ativo_texto, proxima);
}
