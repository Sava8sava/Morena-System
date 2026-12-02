tarefa fatorial(n: inteiro) -> inteiro {
    quando n <= 1 {
        devolva 1;
    } alternativa {
        devolva n * fatorial(n - 1);
    }
}

tarefa exibirResultado(numero: inteiro, resultado: inteiro) -> nada {
    chame mostrar("Fatorial de", numero, "=", resultado);
    devolva;
}

inicio {
    ler_inteiro() => quantidade: inteiro;
    0 => contador: inteiro;

    durante contador < quantidade {
        ler_inteiro() => valor: inteiro;
        fatorial(valor) => fat: inteiro;
        chame exibirResultado(valor, fat);
        contador + 1 => contador;
    }
}
