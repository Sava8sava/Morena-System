inicio {
    ler_inteiro() => maior: inteiro;
    1 => contador: inteiro;

    durante contador < 20 {
        ler_inteiro() => atual: inteiro;
        quando atual > maior {
            atual => maior;
        }
        contador + 1 => contador;
    }

    chame mostrar(maior);
}
