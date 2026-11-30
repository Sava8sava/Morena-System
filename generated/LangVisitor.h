
// Generated from Lang.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"
#include "LangParser.h"



/**
 * This class defines an abstract visitor for a parse tree
 * produced by LangParser.
 */
class  LangVisitor : public antlr4::tree::AbstractParseTreeVisitor {
public:

  /**
   * Visit parse trees produced by LangParser.
   */
    virtual std::any visitPrograma(LangParser::ProgramaContext *context) = 0;

    virtual std::any visitDeclaracaoRegistro(LangParser::DeclaracaoRegistroContext *context) = 0;

    virtual std::any visitCampo(LangParser::CampoContext *context) = 0;

    virtual std::any visitDeclaracaoGlobal(LangParser::DeclaracaoGlobalContext *context) = 0;

    virtual std::any visitInicializadorGlobal(LangParser::InicializadorGlobalContext *context) = 0;

    virtual std::any visitTarefa(LangParser::TarefaContext *context) = 0;

    virtual std::any visitParametros(LangParser::ParametrosContext *context) = 0;

    virtual std::any visitParametro(LangParser::ParametroContext *context) = 0;

    virtual std::any visitTipoRetorno(LangParser::TipoRetornoContext *context) = 0;

    virtual std::any visitTipo(LangParser::TipoContext *context) = 0;

    virtual std::any visitInicio(LangParser::InicioContext *context) = 0;

    virtual std::any visitBloco(LangParser::BlocoContext *context) = 0;

    virtual std::any visitSentencaDeclaracao(LangParser::SentencaDeclaracaoContext *context) = 0;

    virtual std::any visitSentencaAtribuicao(LangParser::SentencaAtribuicaoContext *context) = 0;

    virtual std::any visitSentencaDirecionamento(LangParser::SentencaDirecionamentoContext *context) = 0;

    virtual std::any visitSentencaChamada(LangParser::SentencaChamadaContext *context) = 0;

    virtual std::any visitSentencaCondicional(LangParser::SentencaCondicionalContext *context) = 0;

    virtual std::any visitSentencaRepeticao(LangParser::SentencaRepeticaoContext *context) = 0;

    virtual std::any visitSentencaPare(LangParser::SentencaPareContext *context) = 0;

    virtual std::any visitSentencaProssiga(LangParser::SentencaProssigaContext *context) = 0;

    virtual std::any visitSentencaDevolva(LangParser::SentencaDevolvaContext *context) = 0;

    virtual std::any visitDeclaracaoLocal(LangParser::DeclaracaoLocalContext *context) = 0;

    virtual std::any visitAtribuicao(LangParser::AtribuicaoContext *context) = 0;

    virtual std::any visitDestino(LangParser::DestinoContext *context) = 0;

    virtual std::any visitCondicional(LangParser::CondicionalContext *context) = 0;

    virtual std::any visitRepeticao(LangParser::RepeticaoContext *context) = 0;

    virtual std::any visitChamada(LangParser::ChamadaContext *context) = 0;

    virtual std::any visitNomeChamada(LangParser::NomeChamadaContext *context) = 0;

    virtual std::any visitArgumentos(LangParser::ArgumentosContext *context) = 0;

    virtual std::any visitExpressao(LangParser::ExpressaoContext *context) = 0;

    virtual std::any visitOuExpressao(LangParser::OuExpressaoContext *context) = 0;

    virtual std::any visitEExpressao(LangParser::EExpressaoContext *context) = 0;

    virtual std::any visitIgualdade(LangParser::IgualdadeContext *context) = 0;

    virtual std::any visitComparacao(LangParser::ComparacaoContext *context) = 0;

    virtual std::any visitAditiva(LangParser::AditivaContext *context) = 0;

    virtual std::any visitMultiplicativa(LangParser::MultiplicativaContext *context) = 0;

    virtual std::any visitUnaria(LangParser::UnariaContext *context) = 0;

    virtual std::any visitPostfix(LangParser::PostfixContext *context) = 0;

    virtual std::any visitPrimario(LangParser::PrimarioContext *context) = 0;

    virtual std::any visitVetorLiteral(LangParser::VetorLiteralContext *context) = 0;

    virtual std::any visitConstrucaoRegistro(LangParser::ConstrucaoRegistroContext *context) = 0;

    virtual std::any visitCampoConstruido(LangParser::CampoConstruidoContext *context) = 0;


};

