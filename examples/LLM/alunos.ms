registro Estudante {
    nome: texto;
    notas: vetor [real, 2];
    media: real;
}

7.0 => fixo MEDIA_MINIMA: real;

tarefa calcularMedia(estudante: Estudante) -> real {
    devolva (estudante.notas[0] + estudante.notas[1]) / 2.0;
}

inicio {
    ler_inteiro() => n: inteiro;
    0 => contador: inteiro;

    durante contador < n {
        Estudante {
            nome: "",
            notas: [0.0, 0.0],
            media: 0.0
        } => aluno: Estudante;

        ler_texto() => aluno.nome;
        ler_real() => aluno.notas[0];
        ler_real() => aluno.notas[1];
        calcularMedia(aluno) => aluno.media;

        quando aluno.media >= MEDIA_MINIMA {
            chame mostrar(aluno.nome, aluno.media, "Aprovado");
        } alternativa {
            chame mostrar(aluno.nome, aluno.media, "Reprovado");
        }

        contador + 1 => contador;
    }
}
