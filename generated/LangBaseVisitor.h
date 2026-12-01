
// Generated from Lang.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"
#include "LangVisitor.h"


/**
 * This class provides an empty implementation of LangVisitor, which can be
 * extended to create a visitor which only needs to handle a subset of the available methods.
 */
class  LangBaseVisitor : public LangVisitor {
public:

  virtual std::any visitPrograma(LangParser::ProgramaContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDeclaracaoRegistro(LangParser::DeclaracaoRegistroContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCampo(LangParser::CampoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDeclaracaoGlobal(LangParser::DeclaracaoGlobalContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInicializadorGlobal(LangParser::InicializadorGlobalContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTarefa(LangParser::TarefaContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitParametros(LangParser::ParametrosContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitParametro(LangParser::ParametroContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTipoRetorno(LangParser::TipoRetornoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitTipo(LangParser::TipoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitInicio(LangParser::InicioContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitBloco(LangParser::BlocoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSentencaDeclaracao(LangParser::SentencaDeclaracaoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSentencaAtribuicao(LangParser::SentencaAtribuicaoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSentencaDirecionamento(LangParser::SentencaDirecionamentoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSentencaChamada(LangParser::SentencaChamadaContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSentencaCondicional(LangParser::SentencaCondicionalContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSentencaRepeticao(LangParser::SentencaRepeticaoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSentencaPare(LangParser::SentencaPareContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSentencaProssiga(LangParser::SentencaProssigaContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitSentencaDevolva(LangParser::SentencaDevolvaContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDeclaracaoLocal(LangParser::DeclaracaoLocalContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAtribuicao(LangParser::AtribuicaoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitDestino(LangParser::DestinoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCondicional(LangParser::CondicionalContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitRepeticao(LangParser::RepeticaoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitChamada(LangParser::ChamadaContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitNomeChamada(LangParser::NomeChamadaContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitArgumentos(LangParser::ArgumentosContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitExpressao(LangParser::ExpressaoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitOuExpressao(LangParser::OuExpressaoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitEExpressao(LangParser::EExpressaoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitIgualdade(LangParser::IgualdadeContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitComparacao(LangParser::ComparacaoContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitAditiva(LangParser::AditivaContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitMultiplicativa(LangParser::MultiplicativaContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitUnaria(LangParser::UnariaContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPostfix(LangParser::PostfixContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitPrimario(LangParser::PrimarioContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitVetorLiteral(LangParser::VetorLiteralContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitConstrucaoRegistro(LangParser::ConstrucaoRegistroContext *ctx) override {
    return visitChildren(ctx);
  }

  virtual std::any visitCampoConstruido(LangParser::CampoConstruidoContext *ctx) override {
    return visitChildren(ctx);
  }


};

