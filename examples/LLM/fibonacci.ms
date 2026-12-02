inicio {
    ler_inteiro() => n: inteiro;
    0 => anterior: inteiro;
    1 => atual: inteiro;
    0 => contador: inteiro;

    durante contador < n {
        chame mostrar(anterior);
        anterior + atual => proximo: inteiro;
        atual => anterior;
        proximo => atual;
        contador + 1 => contador;
    }
}
