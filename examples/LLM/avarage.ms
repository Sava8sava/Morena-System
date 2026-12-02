inicio {
    0.0 => soma: real;
    0 => contador: inteiro;

    durante contador < 10 {
        ler_real() => valor: real;
        soma + valor => soma;
        contador + 1 => contador;
    }

    soma / 10.0 => media: real;
    chame mostrar(media);
}
