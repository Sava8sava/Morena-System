
// Generated from Lang.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"




class  LangLexer : public antlr4::Lexer {
public:
  enum {
    REGISTRO = 1, TAREFA = 2, INICIO = 3, DEVOLVA = 4, QUANDO = 5, ALTERNATIVA = 6, 
    DURANTE = 7, PARE = 8, PROSSIGA = 9, CHAME = 10, FIXO = 11, INTEIRO = 12, 
    REAL = 13, TEXTO = 14, LOGICO = 15, VETOR = 16, NADA = 17, VERDADEIRO = 18, 
    FALSO = 19, NAO = 20, E_ENTAO = 21, OU_SENAO = 22, E = 23, OU = 24, 
    SETA = 25, SETA_RETORNO = 26, IGUAL = 27, DIFERENTE = 28, MENOR_IGUAL = 29, 
    MAIOR_IGUAL = 30, MAIS = 31, MENOS = 32, MULTIPLICACAO = 33, DIVISAO = 34, 
    RESTO = 35, MENOR = 36, MAIOR = 37, DOIS_PONTOS = 38, VIRGULA = 39, 
    PV = 40, ABRE_PARENTESE = 41, FECHA_PARENTESE = 42, ABRE_COLCHETE = 43, 
    FECHA_COLCHETE = 44, ABRE = 45, FECHA = 46, ACESSO_CAMPO = 47, REAL_LITERAL = 48, 
    INTEIRO_LITERAL = 49, TEXTO_LITERAL = 50, ID = 51, COMENTARIO = 52, 
    ESPACO = 53
  };

  explicit LangLexer(antlr4::CharStream *input);

  ~LangLexer() override;


  std::string getGrammarFileName() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const std::vector<std::string>& getChannelNames() const override;

  const std::vector<std::string>& getModeNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;

  const antlr4::atn::ATN& getATN() const override;

  // By default the static state used to implement the lexer is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:

  // Individual action functions triggered by action() above.

  // Individual semantic predicate functions triggered by sempred() above.

};

