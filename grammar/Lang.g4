grammar Lang;

programa
    : declaracaoRegistro* declaracaoGlobal* tarefa* inicio EOF
    ;

declaracaoRegistro
    : REGISTRO ID ABRE campo+ FECHA
    ;

campo
    : ID DOIS_PONTOS tipo PV
    ;

declaracaoGlobal
    : inicializadorGlobal? FIXO? ID DOIS_PONTOS tipo PV
    ;

inicializadorGlobal
    : expressao SETA
    ;

tarefa
    : TAREFA ID ABRE_PARENTESE parametros? FECHA_PARENTESE SETA_RETORNO tipoRetorno bloco
    ;

parametros
    : parametro (VIRGULA parametro)*
    ;

parametro
    : ID DOIS_PONTOS tipo
    ;

tipoRetorno
    : tipo
    | NADA
    ;

tipo
    : INTEIRO
    | REAL
    | TEXTO
    | LOGICO
    | VETOR ABRE_COLCHETE tipo VIRGULA INTEIRO_LITERAL FECHA_COLCHETE
    | ID
    ;

inicio
    : INICIO bloco
    ;

bloco
    : ABRE sentenca* FECHA
    ;

sentenca
    : declaracaoLocal PV                                      # sentencaDeclaracao
    | atribuicao PV                                           # sentencaAtribuicao
    | expressao SETA CHAME chamada PV                         # sentencaDirecionamento
    | CHAME chamada PV                                        # sentencaChamada
    | condicional                                             # sentencaCondicional
    | repeticao                                               # sentencaRepeticao
    | PARE PV                                                 # sentencaPare
    | PROSSIGA PV                                             # sentencaProssiga
    | DEVOLVA expressao? PV                                   # sentencaDevolva
    ;

declaracaoLocal
    : (expressao SETA)? FIXO? ID DOIS_PONTOS tipo
    ;

atribuicao
    : expressao SETA destino
    ;

destino
    : ID (ACESSO_CAMPO ID | ABRE_COLCHETE expressao FECHA_COLCHETE)*
    ;

condicional
    : QUANDO expressao bloco (ALTERNATIVA QUANDO expressao bloco)* (ALTERNATIVA bloco)?
    ;

repeticao
    : DURANTE expressao bloco
    ;

chamada
    : nomeChamada ABRE_PARENTESE argumentos? FECHA_PARENTESE
    ;

nomeChamada
    : ID
    | INTEIRO
    | REAL
    | TEXTO
    | LOGICO
    ;

argumentos
    : expressao (VIRGULA expressao)*
    ;

expressao
    : ouExpressao
    ;

ouExpressao
    : eExpressao ((OU | OU_SENAO) eExpressao)*
    ;

eExpressao
    : igualdade ((E | E_ENTAO) igualdade)*
    ;

igualdade
    : comparacao ((IGUAL | DIFERENTE) comparacao)?
    ;

comparacao
    : aditiva ((MENOR | MENOR_IGUAL | MAIOR | MAIOR_IGUAL) aditiva)?
    ;

aditiva
    : multiplicativa ((MAIS | MENOS) multiplicativa)*
    ;

multiplicativa
    : unaria ((MULTIPLICACAO | DIVISAO | RESTO) unaria)*
    ;

unaria
    : (MAIS | MENOS | NAO) unaria
    | postfix
    ;

postfix
    : primario (ACESSO_CAMPO ID | ABRE_COLCHETE expressao FECHA_COLCHETE)*
    ;

primario
    : INTEIRO_LITERAL
    | REAL_LITERAL
    | TEXTO_LITERAL
    | VERDADEIRO
    | FALSO
    | chamada
    | ID
    | vetorLiteral
    | construcaoRegistro
    | ABRE_PARENTESE expressao FECHA_PARENTESE
    ;

vetorLiteral
    : ABRE_COLCHETE expressao (VIRGULA expressao)* FECHA_COLCHETE
    ;

construcaoRegistro
    : ID ABRE (campoConstruido (VIRGULA campoConstruido)*)? FECHA
    ;

campoConstruido
    : ID DOIS_PONTOS expressao
    ;

REGISTRO     : 'registro';
TAREFA       : 'tarefa';
INICIO       : 'inicio';
DEVOLVA      : 'devolva';
QUANDO       : 'quando';
ALTERNATIVA  : 'alternativa';
DURANTE      : 'durante';
PARE         : 'pare';
PROSSIGA     : 'prossiga';
CHAME        : 'chame';
FIXO         : 'fixo';
INTEIRO      : 'inteiro';
REAL         : 'real';
TEXTO        : 'texto';
LOGICO       : 'logico';
VETOR        : 'vetor';
NADA         : 'nada';
VERDADEIRO   : 'verdadeiro';
FALSO        : 'falso';
NAO          : 'nao';
E_ENTAO      : 'e_entao';
OU_SENAO     : 'ou_senao';
E            : 'e';
OU           : 'ou';

SETA              : '=>';
SETA_RETORNO      : '->';
IGUAL             : '==';
DIFERENTE         : '!=';
MENOR_IGUAL       : '<=';
MAIOR_IGUAL       : '>=';
MAIS              : '+';
MENOS             : '-';
MULTIPLICACAO     : '*';
DIVISAO           : '/';
RESTO             : '%';
MENOR             : '<';
MAIOR             : '>';
DOIS_PONTOS       : ':';
VIRGULA           : ',';
PV                : ';';
ABRE_PARENTESE    : '(';
FECHA_PARENTESE   : ')';
ABRE_COLCHETE     : '[';
FECHA_COLCHETE    : ']';
ABRE              : '{';
FECHA             : '}';
ACESSO_CAMPO      : '.';

REAL_LITERAL
    : DIGITO+ '.' DIGITO+ ([eE] [+-]? DIGITO+)?
    | DIGITO+ [eE] [+-]? DIGITO+
    ;
INTEIRO_LITERAL : DIGITO+;
TEXTO_LITERAL   : '"' (ESCAPE | ~["\\\r\n])* '"';
ID              : [A-Za-z_] [A-Za-z0-9_]*;
COMENTARIO      : '#' ~[\r\n]* -> skip;
ESPACO          : [ \t\r\n]+ -> skip;

fragment DIGITO : [0-9];
fragment ESCAPE : '\\' [nt"\\];
