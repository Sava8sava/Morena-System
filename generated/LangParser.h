
// Generated from Lang.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"




class  LangParser : public antlr4::Parser {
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

  enum {
    RulePrograma = 0, RuleDeclaracaoRegistro = 1, RuleCampo = 2, RuleDeclaracaoGlobal = 3, 
    RuleInicializadorGlobal = 4, RuleTarefa = 5, RuleParametros = 6, RuleParametro = 7, 
    RuleTipoRetorno = 8, RuleTipo = 9, RuleInicio = 10, RuleBloco = 11, 
    RuleSentenca = 12, RuleDeclaracaoLocal = 13, RuleAtribuicao = 14, RuleDestino = 15, 
    RuleCondicional = 16, RuleRepeticao = 17, RuleChamada = 18, RuleNomeChamada = 19, 
    RuleArgumentos = 20, RuleExpressao = 21, RuleOuExpressao = 22, RuleEExpressao = 23, 
    RuleIgualdade = 24, RuleComparacao = 25, RuleAditiva = 26, RuleMultiplicativa = 27, 
    RuleUnaria = 28, RulePostfix = 29, RulePrimario = 30, RuleVetorLiteral = 31, 
    RuleConstrucaoRegistro = 32, RuleCampoConstruido = 33
  };

  explicit LangParser(antlr4::TokenStream *input);

  LangParser(antlr4::TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options);

  ~LangParser() override;

  std::string getGrammarFileName() const override;

  const antlr4::atn::ATN& getATN() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;


  class ProgramaContext;
  class DeclaracaoRegistroContext;
  class CampoContext;
  class DeclaracaoGlobalContext;
  class InicializadorGlobalContext;
  class TarefaContext;
  class ParametrosContext;
  class ParametroContext;
  class TipoRetornoContext;
  class TipoContext;
  class InicioContext;
  class BlocoContext;
  class SentencaContext;
  class DeclaracaoLocalContext;
  class AtribuicaoContext;
  class DestinoContext;
  class CondicionalContext;
  class RepeticaoContext;
  class ChamadaContext;
  class NomeChamadaContext;
  class ArgumentosContext;
  class ExpressaoContext;
  class OuExpressaoContext;
  class EExpressaoContext;
  class IgualdadeContext;
  class ComparacaoContext;
  class AditivaContext;
  class MultiplicativaContext;
  class UnariaContext;
  class PostfixContext;
  class PrimarioContext;
  class VetorLiteralContext;
  class ConstrucaoRegistroContext;
  class CampoConstruidoContext; 

  class  ProgramaContext : public antlr4::ParserRuleContext {
  public:
    ProgramaContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    InicioContext *inicio();
    antlr4::tree::TerminalNode *EOF();
    std::vector<DeclaracaoRegistroContext *> declaracaoRegistro();
    DeclaracaoRegistroContext* declaracaoRegistro(size_t i);
    std::vector<DeclaracaoGlobalContext *> declaracaoGlobal();
    DeclaracaoGlobalContext* declaracaoGlobal(size_t i);
    std::vector<TarefaContext *> tarefa();
    TarefaContext* tarefa(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ProgramaContext* programa();

  class  DeclaracaoRegistroContext : public antlr4::ParserRuleContext {
  public:
    DeclaracaoRegistroContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *REGISTRO();
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *ABRE();
    antlr4::tree::TerminalNode *FECHA();
    std::vector<CampoContext *> campo();
    CampoContext* campo(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  DeclaracaoRegistroContext* declaracaoRegistro();

  class  CampoContext : public antlr4::ParserRuleContext {
  public:
    CampoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *DOIS_PONTOS();
    TipoContext *tipo();
    antlr4::tree::TerminalNode *PV();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  CampoContext* campo();

  class  DeclaracaoGlobalContext : public antlr4::ParserRuleContext {
  public:
    DeclaracaoGlobalContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *DOIS_PONTOS();
    TipoContext *tipo();
    antlr4::tree::TerminalNode *PV();
    InicializadorGlobalContext *inicializadorGlobal();
    antlr4::tree::TerminalNode *FIXO();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  DeclaracaoGlobalContext* declaracaoGlobal();

  class  InicializadorGlobalContext : public antlr4::ParserRuleContext {
  public:
    InicializadorGlobalContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    ExpressaoContext *expressao();
    antlr4::tree::TerminalNode *SETA();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  InicializadorGlobalContext* inicializadorGlobal();

  class  TarefaContext : public antlr4::ParserRuleContext {
  public:
    TarefaContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *TAREFA();
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *ABRE_PARENTESE();
    antlr4::tree::TerminalNode *FECHA_PARENTESE();
    antlr4::tree::TerminalNode *SETA_RETORNO();
    TipoRetornoContext *tipoRetorno();
    BlocoContext *bloco();
    ParametrosContext *parametros();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  TarefaContext* tarefa();

  class  ParametrosContext : public antlr4::ParserRuleContext {
  public:
    ParametrosContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<ParametroContext *> parametro();
    ParametroContext* parametro(size_t i);
    std::vector<antlr4::tree::TerminalNode *> VIRGULA();
    antlr4::tree::TerminalNode* VIRGULA(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ParametrosContext* parametros();

  class  ParametroContext : public antlr4::ParserRuleContext {
  public:
    ParametroContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *DOIS_PONTOS();
    TipoContext *tipo();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ParametroContext* parametro();

  class  TipoRetornoContext : public antlr4::ParserRuleContext {
  public:
    TipoRetornoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    TipoContext *tipo();
    antlr4::tree::TerminalNode *NADA();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  TipoRetornoContext* tipoRetorno();

  class  TipoContext : public antlr4::ParserRuleContext {
  public:
    TipoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *INTEIRO();
    antlr4::tree::TerminalNode *REAL();
    antlr4::tree::TerminalNode *TEXTO();
    antlr4::tree::TerminalNode *LOGICO();
    antlr4::tree::TerminalNode *VETOR();
    antlr4::tree::TerminalNode *ABRE_COLCHETE();
    TipoContext *tipo();
    antlr4::tree::TerminalNode *VIRGULA();
    antlr4::tree::TerminalNode *INTEIRO_LITERAL();
    antlr4::tree::TerminalNode *FECHA_COLCHETE();
    antlr4::tree::TerminalNode *ID();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  TipoContext* tipo();

  class  InicioContext : public antlr4::ParserRuleContext {
  public:
    InicioContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *INICIO();
    BlocoContext *bloco();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  InicioContext* inicio();

  class  BlocoContext : public antlr4::ParserRuleContext {
  public:
    BlocoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ABRE();
    antlr4::tree::TerminalNode *FECHA();
    std::vector<SentencaContext *> sentenca();
    SentencaContext* sentenca(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  BlocoContext* bloco();

  class  SentencaContext : public antlr4::ParserRuleContext {
  public:
    SentencaContext(antlr4::ParserRuleContext *parent, size_t invokingState);
   
    SentencaContext() = default;
    void copyFrom(SentencaContext *context);
    using antlr4::ParserRuleContext::copyFrom;

    virtual size_t getRuleIndex() const override;

   
  };

  class  SentencaDirecionamentoContext : public SentencaContext {
  public:
    SentencaDirecionamentoContext(SentencaContext *ctx);

    ExpressaoContext *expressao();
    antlr4::tree::TerminalNode *SETA();
    antlr4::tree::TerminalNode *CHAME();
    ChamadaContext *chamada();
    antlr4::tree::TerminalNode *PV();

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class  SentencaRepeticaoContext : public SentencaContext {
  public:
    SentencaRepeticaoContext(SentencaContext *ctx);

    RepeticaoContext *repeticao();

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class  SentencaAtribuicaoContext : public SentencaContext {
  public:
    SentencaAtribuicaoContext(SentencaContext *ctx);

    AtribuicaoContext *atribuicao();
    antlr4::tree::TerminalNode *PV();

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class  SentencaCondicionalContext : public SentencaContext {
  public:
    SentencaCondicionalContext(SentencaContext *ctx);

    CondicionalContext *condicional();

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class  SentencaDeclaracaoContext : public SentencaContext {
  public:
    SentencaDeclaracaoContext(SentencaContext *ctx);

    DeclaracaoLocalContext *declaracaoLocal();
    antlr4::tree::TerminalNode *PV();

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class  SentencaPareContext : public SentencaContext {
  public:
    SentencaPareContext(SentencaContext *ctx);

    antlr4::tree::TerminalNode *PARE();
    antlr4::tree::TerminalNode *PV();

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class  SentencaChamadaContext : public SentencaContext {
  public:
    SentencaChamadaContext(SentencaContext *ctx);

    antlr4::tree::TerminalNode *CHAME();
    ChamadaContext *chamada();
    antlr4::tree::TerminalNode *PV();

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class  SentencaDevolvaContext : public SentencaContext {
  public:
    SentencaDevolvaContext(SentencaContext *ctx);

    antlr4::tree::TerminalNode *DEVOLVA();
    antlr4::tree::TerminalNode *PV();
    ExpressaoContext *expressao();

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class  SentencaProssigaContext : public SentencaContext {
  public:
    SentencaProssigaContext(SentencaContext *ctx);

    antlr4::tree::TerminalNode *PROSSIGA();
    antlr4::tree::TerminalNode *PV();

    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  SentencaContext* sentenca();

  class  DeclaracaoLocalContext : public antlr4::ParserRuleContext {
  public:
    DeclaracaoLocalContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *DOIS_PONTOS();
    TipoContext *tipo();
    ExpressaoContext *expressao();
    antlr4::tree::TerminalNode *SETA();
    antlr4::tree::TerminalNode *FIXO();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  DeclaracaoLocalContext* declaracaoLocal();

  class  AtribuicaoContext : public antlr4::ParserRuleContext {
  public:
    AtribuicaoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    ExpressaoContext *expressao();
    antlr4::tree::TerminalNode *SETA();
    DestinoContext *destino();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  AtribuicaoContext* atribuicao();

  class  DestinoContext : public antlr4::ParserRuleContext {
  public:
    DestinoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> ID();
    antlr4::tree::TerminalNode* ID(size_t i);
    std::vector<antlr4::tree::TerminalNode *> ACESSO_CAMPO();
    antlr4::tree::TerminalNode* ACESSO_CAMPO(size_t i);
    std::vector<antlr4::tree::TerminalNode *> ABRE_COLCHETE();
    antlr4::tree::TerminalNode* ABRE_COLCHETE(size_t i);
    std::vector<ExpressaoContext *> expressao();
    ExpressaoContext* expressao(size_t i);
    std::vector<antlr4::tree::TerminalNode *> FECHA_COLCHETE();
    antlr4::tree::TerminalNode* FECHA_COLCHETE(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  DestinoContext* destino();

  class  CondicionalContext : public antlr4::ParserRuleContext {
  public:
    CondicionalContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> QUANDO();
    antlr4::tree::TerminalNode* QUANDO(size_t i);
    std::vector<ExpressaoContext *> expressao();
    ExpressaoContext* expressao(size_t i);
    std::vector<BlocoContext *> bloco();
    BlocoContext* bloco(size_t i);
    std::vector<antlr4::tree::TerminalNode *> ALTERNATIVA();
    antlr4::tree::TerminalNode* ALTERNATIVA(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  CondicionalContext* condicional();

  class  RepeticaoContext : public antlr4::ParserRuleContext {
  public:
    RepeticaoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *DURANTE();
    ExpressaoContext *expressao();
    BlocoContext *bloco();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  RepeticaoContext* repeticao();

  class  ChamadaContext : public antlr4::ParserRuleContext {
  public:
    ChamadaContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    NomeChamadaContext *nomeChamada();
    antlr4::tree::TerminalNode *ABRE_PARENTESE();
    antlr4::tree::TerminalNode *FECHA_PARENTESE();
    ArgumentosContext *argumentos();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ChamadaContext* chamada();

  class  NomeChamadaContext : public antlr4::ParserRuleContext {
  public:
    NomeChamadaContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *INTEIRO();
    antlr4::tree::TerminalNode *REAL();
    antlr4::tree::TerminalNode *TEXTO();
    antlr4::tree::TerminalNode *LOGICO();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  NomeChamadaContext* nomeChamada();

  class  ArgumentosContext : public antlr4::ParserRuleContext {
  public:
    ArgumentosContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<ExpressaoContext *> expressao();
    ExpressaoContext* expressao(size_t i);
    std::vector<antlr4::tree::TerminalNode *> VIRGULA();
    antlr4::tree::TerminalNode* VIRGULA(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ArgumentosContext* argumentos();

  class  ExpressaoContext : public antlr4::ParserRuleContext {
  public:
    ExpressaoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    OuExpressaoContext *ouExpressao();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ExpressaoContext* expressao();

  class  OuExpressaoContext : public antlr4::ParserRuleContext {
  public:
    OuExpressaoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<EExpressaoContext *> eExpressao();
    EExpressaoContext* eExpressao(size_t i);
    std::vector<antlr4::tree::TerminalNode *> OU();
    antlr4::tree::TerminalNode* OU(size_t i);
    std::vector<antlr4::tree::TerminalNode *> OU_SENAO();
    antlr4::tree::TerminalNode* OU_SENAO(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  OuExpressaoContext* ouExpressao();

  class  EExpressaoContext : public antlr4::ParserRuleContext {
  public:
    EExpressaoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<IgualdadeContext *> igualdade();
    IgualdadeContext* igualdade(size_t i);
    std::vector<antlr4::tree::TerminalNode *> E();
    antlr4::tree::TerminalNode* E(size_t i);
    std::vector<antlr4::tree::TerminalNode *> E_ENTAO();
    antlr4::tree::TerminalNode* E_ENTAO(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  EExpressaoContext* eExpressao();

  class  IgualdadeContext : public antlr4::ParserRuleContext {
  public:
    IgualdadeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<ComparacaoContext *> comparacao();
    ComparacaoContext* comparacao(size_t i);
    antlr4::tree::TerminalNode *IGUAL();
    antlr4::tree::TerminalNode *DIFERENTE();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  IgualdadeContext* igualdade();

  class  ComparacaoContext : public antlr4::ParserRuleContext {
  public:
    ComparacaoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<AditivaContext *> aditiva();
    AditivaContext* aditiva(size_t i);
    antlr4::tree::TerminalNode *MENOR();
    antlr4::tree::TerminalNode *MENOR_IGUAL();
    antlr4::tree::TerminalNode *MAIOR();
    antlr4::tree::TerminalNode *MAIOR_IGUAL();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ComparacaoContext* comparacao();

  class  AditivaContext : public antlr4::ParserRuleContext {
  public:
    AditivaContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<MultiplicativaContext *> multiplicativa();
    MultiplicativaContext* multiplicativa(size_t i);
    std::vector<antlr4::tree::TerminalNode *> MAIS();
    antlr4::tree::TerminalNode* MAIS(size_t i);
    std::vector<antlr4::tree::TerminalNode *> MENOS();
    antlr4::tree::TerminalNode* MENOS(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  AditivaContext* aditiva();

  class  MultiplicativaContext : public antlr4::ParserRuleContext {
  public:
    MultiplicativaContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<UnariaContext *> unaria();
    UnariaContext* unaria(size_t i);
    std::vector<antlr4::tree::TerminalNode *> MULTIPLICACAO();
    antlr4::tree::TerminalNode* MULTIPLICACAO(size_t i);
    std::vector<antlr4::tree::TerminalNode *> DIVISAO();
    antlr4::tree::TerminalNode* DIVISAO(size_t i);
    std::vector<antlr4::tree::TerminalNode *> RESTO();
    antlr4::tree::TerminalNode* RESTO(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  MultiplicativaContext* multiplicativa();

  class  UnariaContext : public antlr4::ParserRuleContext {
  public:
    UnariaContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    UnariaContext *unaria();
    antlr4::tree::TerminalNode *MAIS();
    antlr4::tree::TerminalNode *MENOS();
    antlr4::tree::TerminalNode *NAO();
    PostfixContext *postfix();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  UnariaContext* unaria();

  class  PostfixContext : public antlr4::ParserRuleContext {
  public:
    PostfixContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    PrimarioContext *primario();
    std::vector<antlr4::tree::TerminalNode *> ACESSO_CAMPO();
    antlr4::tree::TerminalNode* ACESSO_CAMPO(size_t i);
    std::vector<antlr4::tree::TerminalNode *> ID();
    antlr4::tree::TerminalNode* ID(size_t i);
    std::vector<antlr4::tree::TerminalNode *> ABRE_COLCHETE();
    antlr4::tree::TerminalNode* ABRE_COLCHETE(size_t i);
    std::vector<ExpressaoContext *> expressao();
    ExpressaoContext* expressao(size_t i);
    std::vector<antlr4::tree::TerminalNode *> FECHA_COLCHETE();
    antlr4::tree::TerminalNode* FECHA_COLCHETE(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  PostfixContext* postfix();

  class  PrimarioContext : public antlr4::ParserRuleContext {
  public:
    PrimarioContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *INTEIRO_LITERAL();
    antlr4::tree::TerminalNode *REAL_LITERAL();
    antlr4::tree::TerminalNode *TEXTO_LITERAL();
    antlr4::tree::TerminalNode *VERDADEIRO();
    antlr4::tree::TerminalNode *FALSO();
    ChamadaContext *chamada();
    antlr4::tree::TerminalNode *ID();
    VetorLiteralContext *vetorLiteral();
    ConstrucaoRegistroContext *construcaoRegistro();
    antlr4::tree::TerminalNode *ABRE_PARENTESE();
    ExpressaoContext *expressao();
    antlr4::tree::TerminalNode *FECHA_PARENTESE();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  PrimarioContext* primario();

  class  VetorLiteralContext : public antlr4::ParserRuleContext {
  public:
    VetorLiteralContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ABRE_COLCHETE();
    std::vector<ExpressaoContext *> expressao();
    ExpressaoContext* expressao(size_t i);
    antlr4::tree::TerminalNode *FECHA_COLCHETE();
    std::vector<antlr4::tree::TerminalNode *> VIRGULA();
    antlr4::tree::TerminalNode* VIRGULA(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  VetorLiteralContext* vetorLiteral();

  class  ConstrucaoRegistroContext : public antlr4::ParserRuleContext {
  public:
    ConstrucaoRegistroContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *ABRE();
    antlr4::tree::TerminalNode *FECHA();
    std::vector<CampoConstruidoContext *> campoConstruido();
    CampoConstruidoContext* campoConstruido(size_t i);
    std::vector<antlr4::tree::TerminalNode *> VIRGULA();
    antlr4::tree::TerminalNode* VIRGULA(size_t i);


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ConstrucaoRegistroContext* construcaoRegistro();

  class  CampoConstruidoContext : public antlr4::ParserRuleContext {
  public:
    CampoConstruidoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *DOIS_PONTOS();
    ExpressaoContext *expressao();


    virtual std::any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  CampoConstruidoContext* campoConstruido();


  // By default the static state used to implement the parser is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:
};

