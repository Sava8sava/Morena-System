#pragma once

#include <cmath>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "LangBaseVisitor.h"
#include "LangParser.h"
#include "SymbolTable.h"

struct SemanticError : std::runtime_error {
  std::size_t line;
  SemanticError(const std::string& message, std::size_t lineNumber)
      : std::runtime_error(message), line(lineNumber) {}
};

class SemanticAnalyzer : public LangBaseVisitor {
  SymbolTable symbols;
  std::map<std::string, Type> records;
  std::vector<std::vector<std::string>> locals;
  std::string currentFunction;
  Type currentReturn = Type::nothing();
  std::size_t loopDepth = 0;

  [[noreturn]] static void fail(antlr4::ParserRuleContext* ctx,
                                const std::string& message) {
    throw SemanticError(message, ctx->getStart()->getLine());
  }

  static std::string id(antlr4::tree::TerminalNode* node) {
    return node->getText();
  }

  bool nativeName(const std::string& name) const {
    static const std::set<std::string> names{
        "ler_inteiro", "ler_real", "ler_texto", "mostrar", "tamanho",
        "raiz", "inteiro", "real", "texto", "logico"};
    return names.count(name) != 0;
  }

  bool globalConstantExpression(antlr4::tree::ParseTree* tree) const {
    if (!tree) return true;
    if (auto* primary = dynamic_cast<LangParser::PrimarioContext*>(tree)) {
      if (primary->INTEIRO_LITERAL() || primary->REAL_LITERAL() ||
          primary->TEXTO_LITERAL() || primary->VERDADEIRO() || primary->FALSO())
        return true;
      if (primary->ID()) {
        const auto* symbol = symbols.findVariable(id(primary->ID()));
        return symbol && symbol->global && symbol->immutable;
      }
      if (primary->chamada()) {
        const std::string name = primary->chamada()->nomeChamada()->getText();
        if (name != "inteiro" && name != "real" && name != "texto" &&
            name != "logico")
          return false;
      }
    }
    if (auto* call = dynamic_cast<LangParser::ChamadaContext*>(tree)) {
      const std::string name = call->nomeChamada()->getText();
      if (name != "inteiro" && name != "real" && name != "texto" &&
          name != "logico")
        return false;
    }
    for (auto* child : tree->children)
      if (!globalConstantExpression(child)) return false;
    return true;
  }

  void checkDataName(const std::string& name,
                     antlr4::ParserRuleContext* ctx) const {
    if (nativeName(name) || records.count(name) || symbols.findFunction(name))
      fail(ctx, "nome reservado ou já usado: " + name);
  }

  Type typeOf(LangParser::TipoContext* ctx) {
    if (ctx->INTEIRO()) return Type::integer();
    if (ctx->REAL()) return Type::real();
    if (ctx->TEXTO()) return Type::text();
    if (ctx->LOGICO()) return Type::logical();
    if (ctx->ID()) {
      auto found = records.find(id(ctx->ID()));
      if (found == records.end()) fail(ctx, "tipo não declarado: " + id(ctx->ID()));
      return found->second;
    }

    std::uint64_t size = 0;
    try {
      size = std::stoull(ctx->INTEIRO_LITERAL()->getText());
    } catch (...) {
      fail(ctx, "tamanho de vetor fora do intervalo");
    }
    if (size == 0) fail(ctx, "tamanho de vetor deve ser positivo");
    if (size > 1'000'000) fail(ctx, "vetor excede o limite de valores básicos");
    Type result = Type::vector(typeOf(ctx->tipo()), static_cast<std::size_t>(size));
    if (valueCount(result) > 1'000'000)
      fail(ctx, "vetor excede o limite de valores básicos");
    return result;
  }

  static std::uint64_t valueCount(const Type& type) {
    if (type.isBasic()) return 1;
    if (type.kind == Type::Kind::Vector) {
      std::uint64_t count = valueCount(*type.element);
      if (count > 1'000'000 / type.size) return 1'000'001;
      return count * type.size;
    }
    if (type.kind == Type::Kind::Record) {
      std::uint64_t count = 0;
      for (const auto& [_, field] : type.record->fields) {
        count += valueCount(field);
        if (count > 1'000'000) return count;
      }
      return count;
    }
    return 0;
  }

  Type returnType(LangParser::TipoRetornoContext* ctx) {
    if (ctx->NADA()) return Type::nothing();
    Type type = typeOf(ctx->tipo());
    if (!type.isBasic()) fail(ctx, "retorno de tarefa deve ser básico ou nada");
    return type;
  }

  void declareVariable(const std::string& name, Type type, bool immutable,
                       bool global, bool parameter, std::size_t line,
                       antlr4::ParserRuleContext* ctx) {
    checkDataName(name, ctx);
    if (!global && symbols.findInCurrentScope(name))
      fail(ctx, "nome já declarado neste escopo: " + name);
    if (!symbols.declare(name, {std::move(type), immutable, global, line,
                                false, parameter}))
      fail(ctx, "nome já declarado neste escopo: " + name);
    if (!global && !parameter && !locals.empty()) locals.back().push_back(name);
  }

  void checkUnused() {
    for (const std::string& name : locals.back()) {
      const auto* symbol = symbols.findInCurrentScope(name);
      if (symbol && !symbol->read)
        throw SemanticError("variável local não utilizada: " + name,
                            symbol->declarationLine);
    }
  }

  void enterScope() {
    symbols.enterScope();
    locals.emplace_back();
  }

  void leaveScope() {
    checkUnused();
    symbols.leaveScope();
    locals.pop_back();
  }

  void analyzeRecord(LangParser::DeclaracaoRegistroContext* ctx) {
    const std::string name = id(ctx->ID());
    if (nativeName(name) || records.count(name) || symbols.findFunction(name))
      fail(ctx, "tipo já declarado: " + name);

    std::vector<std::pair<std::string, Type>> fields;
    std::set<std::string> fieldNames;
    for (auto* field : ctx->campo()) {
      const std::string fieldName = id(field->ID());
      if (!fieldNames.insert(fieldName).second)
        fail(field, "campo duplicado: " + fieldName);
      fields.emplace_back(fieldName, typeOf(field->tipo()));
    }
    auto definition = defineRecord(name, std::move(fields));
    Type record = Type::namedRecord(definition);
    if (valueCount(record) > 1'000'000)
      fail(ctx, "registro excede o limite de valores básicos");
    records.emplace(name, std::move(record));
  }

  void analyzeGlobal(LangParser::DeclaracaoGlobalContext* ctx) {
    const std::string name = id(ctx->ID());
    const Type declared = typeOf(ctx->tipo());
    const bool immutable = ctx->FIXO() != nullptr;
    if (immutable && !ctx->inicializadorGlobal())
      fail(ctx, "constante global exige inicializador");
    if (ctx->inicializadorGlobal()) {
      if (!globalConstantExpression(ctx->inicializadorGlobal()->expressao()))
        fail(ctx->inicializadorGlobal(), "inicializador global deve ser constante");
      Type actual = expression(ctx->inicializadorGlobal()->expressao());
      if (actual != declared)
        fail(ctx, "tipos incompatíveis no inicializador global");
    }
    declareVariable(name, declared, immutable, true, false,
                    ctx->getStart()->getLine(), ctx);
  }

  void registerFunction(LangParser::TarefaContext* ctx) {
    const std::string name = id(ctx->ID());
    if (nativeName(name) || records.count(name) || symbols.findFunction(name) ||
        symbols.findVariable(name))
      fail(ctx, "tarefa já declarada ou nome reservado: " + name);

    FunctionSymbol function;
    function.result = returnType(ctx->tipoRetorno());
    function.declarationLine = ctx->getStart()->getLine();
    std::set<std::string> parameterNames;
    if (ctx->parametros()) {
      for (auto* parameter : ctx->parametros()->parametro()) {
        const std::string parameterName = id(parameter->ID());
        if (!parameterNames.insert(parameterName).second)
          fail(parameter, "parâmetro duplicado: " + parameterName);
        Type type = typeOf(parameter->tipo());
        if (type.kind == Type::Kind::Nothing)
          fail(parameter, "parâmetro não pode ter tipo nada");
        function.parameters.push_back(std::move(type));
      }
    }
    if (!symbols.declareFunction(name, std::move(function)))
      fail(ctx, "tarefa já declarada: " + name);
  }

  bool guaranteesReturn(LangParser::SentencaContext* statement) {
    if (dynamic_cast<LangParser::SentencaDevolvaContext*>(statement))
      return true;
    if (auto* conditional =
            dynamic_cast<LangParser::SentencaCondicionalContext*>(statement)) {
      auto* ctx = conditional->condicional();
      if (!ctx->ALTERNATIVA().size() ||
          ctx->bloco().size() != ctx->expressao().size() + 1)
        return false;
      for (auto* block : ctx->bloco())
        if (!blockGuaranteesReturn(block)) return false;
      return true;
    }
    return false;
  }

  bool blockGuaranteesReturn(LangParser::BlocoContext* block) {
    for (auto* statement : block->sentenca())
      if (guaranteesReturn(statement)) return true;
    return false;
  }

  void analyzeFunction(LangParser::TarefaContext* ctx) {
    currentFunction = id(ctx->ID());
    currentReturn = symbols.findFunction(currentFunction)->result;
    enterScope();
    if (ctx->parametros()) {
      for (auto* parameter : ctx->parametros()->parametro()) {
        const std::string name = id(parameter->ID());
        declareVariable(name, typeOf(parameter->tipo()), false, false, true,
                        parameter->getStart()->getLine(), parameter);
      }
    }
    analyzeBlock(ctx->bloco(), false);
    if (currentReturn.kind != Type::Kind::Nothing &&
        !blockGuaranteesReturn(ctx->bloco()))
      fail(ctx, "tarefa não garante devolução de valor");
    leaveScope();
    currentFunction.clear();
    currentReturn = Type::nothing();
  }

  void analyzeBlock(LangParser::BlocoContext* ctx, bool newScope) {
    if (newScope) enterScope();
    for (auto* statement : ctx->sentenca()) analyzeStatement(statement);
    if (newScope) leaveScope();
  }

  void analyzeStatement(LangParser::SentencaContext* ctx) {
    if (auto* declaration = dynamic_cast<LangParser::SentencaDeclaracaoContext*>(ctx)) {
      auto* decl = declaration->declaracaoLocal();
      const std::string name = id(decl->ID());
      Type initial = Type::nothing();
      if (decl->expressao()) initial = expression(decl->expressao());
      Type declared = typeOf(decl->tipo());
      if (decl->FIXO() && !decl->expressao())
        fail(decl, "constante local exige inicializador");
      if (decl->expressao() && initial != declared)
        fail(decl, "tipos incompatíveis no inicializador local");
      declareVariable(name, declared, decl->FIXO() != nullptr, false, false,
                      decl->getStart()->getLine(), decl);
      return;
    }
    if (auto* assignment = dynamic_cast<LangParser::SentencaAtribuicaoContext*>(ctx)) {
      Type source = expression(assignment->atribuicao()->expressao());
      Type target = destination(assignment->atribuicao()->destino());
      if (source != target) fail(ctx, "tipos incompatíveis na atribuição");
      return;
    }
    if (auto* call = dynamic_cast<LangParser::SentencaChamadaContext*>(ctx)) {
      (void)callType(call->chamada(), true);
      return;
    }
    if (auto* forwarded =
            dynamic_cast<LangParser::SentencaDirecionamentoContext*>(ctx)) {
      Type first = expression(forwarded->expressao());
      (void)callType(forwarded->chamada(), true, &first);
      return;
    }
    if (auto* conditional =
            dynamic_cast<LangParser::SentencaCondicionalContext*>(ctx)) {
      auto* cond = conditional->condicional();
      for (auto* condition : cond->expressao())
        requireType(expression(condition), Type::logical(), condition,
                    "condição deve ser logica");
      for (auto* condition : cond->expressao())
        if (hasUnparenthesizedRecord(condition, false))
          fail(condition, "construção de registro na condição exige parênteses");
      for (auto* block : cond->bloco()) analyzeBlock(block, true);
      return;
    }
    if (auto* loop = dynamic_cast<LangParser::SentencaRepeticaoContext*>(ctx)) {
      auto* repetition = loop->repeticao();
      requireType(expression(repetition->expressao()), Type::logical(),
                  repetition->expressao(), "condição de durante deve ser logica");
      if (hasUnparenthesizedRecord(repetition->expressao(), false))
        fail(repetition->expressao(),
             "construção de registro na condição exige parênteses");
      ++loopDepth;
      analyzeBlock(repetition->bloco(), true);
      --loopDepth;
      return;
    }
    if (dynamic_cast<LangParser::SentencaPareContext*>(ctx) ||
        dynamic_cast<LangParser::SentencaProssigaContext*>(ctx)) {
      if (!loopDepth) fail(ctx, "pare/prossiga só são válidos dentro de durante");
      return;
    }
    if (auto* returned = dynamic_cast<LangParser::SentencaDevolvaContext*>(ctx)) {
      if (currentFunction.empty()) fail(ctx, "devolva não é permitido em inicio");
      if (currentReturn.kind == Type::Kind::Nothing) {
        if (returned->expressao()) fail(ctx, "tarefa nada não devolve valor");
      } else {
        if (!returned->expressao()) fail(ctx, "devolva exige um valor");
        Type value = expression(returned->expressao());
        if (value != currentReturn) fail(ctx, "tipo devolvido incompatível");
      }
      return;
    }
    fail(ctx, "sentença não suportada");
  }

  static void requireType(const Type& actual, const Type& expected,
                          antlr4::ParserRuleContext* ctx,
                          const std::string& message) {
    if (actual != expected) fail(ctx, message);
  }

  static bool hasUnparenthesizedRecord(antlr4::tree::ParseTree* tree,
                                       bool parenthesized) {
    if (dynamic_cast<LangParser::ConstrucaoRegistroContext*>(tree))
      return !parenthesized;
    if (auto* primary = dynamic_cast<LangParser::PrimarioContext*>(tree))
      parenthesized = parenthesized || primary->ABRE_PARENTESE() != nullptr;
    for (auto* child : tree->children)
      if (hasUnparenthesizedRecord(child, parenthesized)) return true;
    return false;
  }

  static std::optional<std::int64_t> constantInteger(
      LangParser::ExpressaoContext* ctx) {
    // shortcut: folds literal indices only; add expression folding with constant evaluation.
    std::string text = ctx->getText();
    while (text.size() >= 2 && text.front() == '(' && text.back() == ')')
      text = text.substr(1, text.size() - 2);
    std::size_t firstDigit =
        !text.empty() && (text.front() == '-' || text.front() == '+') ? 1 : 0;
    if (firstDigit == text.size()) return std::nullopt;
    for (std::size_t i = firstDigit; i < text.size(); ++i)
      if (text[i] < '0' || text[i] > '9') return std::nullopt;
    try {
      return std::stoll(text);
    } catch (...) {
      return std::nullopt;
    }
  }

  static void checkConstantIndex(const Type& vector,
                                 LangParser::ExpressaoContext* ctx) {
    auto index = constantInteger(ctx);
    if (index && (*index < 0 || static_cast<std::uint64_t>(*index) >= vector.size))
      fail(ctx, "índice constante fora dos limites do vetor");
  }

  Type expression(LangParser::ExpressaoContext* ctx) {
    Type type = std::any_cast<Type>(ctx->accept(this));
    if (type.kind == Type::Kind::Nothing)
      fail(ctx, "tarefa nada não pode ser usada como expressão");
    return type;
  }

  Type callType(LangParser::ChamadaContext* ctx, bool statement,
                const Type* firstArgument = nullptr) {
    const std::string name = ctx->nomeChamada()->getText();
    std::vector<Type> arguments;
    if (firstArgument) arguments.push_back(*firstArgument);
    if (ctx->argumentos())
      for (auto* argument : ctx->argumentos()->expressao())
        arguments.push_back(expression(argument));

    if (name == "ler_inteiro" || name == "ler_real" || name == "ler_texto") {
      if (!arguments.empty()) fail(ctx, name + " não aceita argumentos");
      if (firstArgument) fail(ctx, name + " não aceita valor direcionado");
      if (name == "ler_inteiro") return Type::integer();
      return name == "ler_real" ? Type::real() : Type::text();
    }
    if (name == "mostrar") {
      for (const Type& argument : arguments)
        if (!argument.isBasic()) fail(ctx, "mostrar aceita somente tipos básicos");
      return Type::nothing();
    }
    if (name == "tamanho" || name == "raiz" || name == "inteiro" ||
        name == "real" || name == "texto" || name == "logico") {
      if (arguments.size() != 1)
        fail(ctx, name + " exige exatamente um argumento");
      const Type& arg = arguments.front();
      if (name == "tamanho" && arg.kind == Type::Kind::Text) return Type::integer();
      if (name == "raiz" && arg.kind == Type::Kind::Real) return Type::real();
      if (name == "inteiro" &&
          (arg.kind == Type::Kind::Integer || arg.kind == Type::Kind::Real))
        return Type::integer();
      if (name == "real" &&
          (arg.kind == Type::Kind::Real || arg.kind == Type::Kind::Integer))
        return Type::real();
      if (name == "texto" && arg.isBasic()) return Type::text();
      if (name == "logico" && arg.kind == Type::Kind::Logical) return Type::logical();
      fail(ctx, "conversão ou chamada nativa não suportada: " + name);
    }

    const FunctionSymbol* function = symbols.findFunction(name);
    if (!function) fail(ctx, "tarefa não declarada: " + name);
    if (!statement && function->result.kind == Type::Kind::Nothing)
      fail(ctx, "tarefa nada não pode ser usada como expressão");
    if (arguments.size() != function->parameters.size())
      fail(ctx, "quantidade de argumentos incompatível em " + name);
    for (std::size_t i = 0; i < arguments.size(); ++i)
      if (arguments[i] != function->parameters[i])
        fail(ctx, "tipo de argumento incompatível em " + name);
    if (statement) return function->result;
    return function->result;
  }

  Type destination(LangParser::DestinoContext* ctx) {
    const std::string name = id(ctx->ID(0));
    VariableSymbol* symbol = symbols.findVariable(name);
    if (!symbol) fail(ctx, "variável não declarada: " + name);
    Type current = symbol->type;
    if (symbol->immutable) fail(ctx, "não é permitido alterar fixo: " + name);

    const auto& children = ctx->children;
    std::size_t i = 1;
    while (i < children.size()) {
      auto* token = dynamic_cast<antlr4::tree::TerminalNode*>(children[i]);
      if (token && token->getSymbol()->getType() == LangParser::ACESSO_CAMPO) {
        if (current.kind != Type::Kind::Record)
          fail(ctx, "acesso a campo exige registro");
        const std::string fieldName = children[i + 1]->getText();
        const Type* fieldType = current.field(fieldName);
        if (!fieldType) fail(ctx, "campo não declarado: " + fieldName);
        current = *fieldType;
        i += 2;
      } else {
        if (current.kind != Type::Kind::Vector)
          fail(ctx, "indexação exige vetor");
        auto* expr = dynamic_cast<LangParser::ExpressaoContext*>(children[i + 1]);
        requireType(expression(expr), Type::integer(), expr, "índice deve ser inteiro");
        checkConstantIndex(current, expr);
        current = *current.element;
        i += 3;
      }
    }
    return current;
  }

 public:
  void analyze(LangParser::ProgramaContext* program) {
    for (auto* record : program->declaracaoRegistro()) analyzeRecord(record);
    for (auto* global : program->declaracaoGlobal()) analyzeGlobal(global);
    for (auto* function : program->tarefa()) registerFunction(function);
    for (auto* function : program->tarefa()) analyzeFunction(function);
    currentFunction.clear();
    enterScope();
    analyzeBlock(program->inicio()->bloco(), false);
    leaveScope();
  }

  std::any visitExpressao(LangParser::ExpressaoContext* ctx) override {
    return visit(ctx->ouExpressao());
  }

  std::any visitOuExpressao(LangParser::OuExpressaoContext* ctx) override {
    auto operands = ctx->eExpressao();
    if (operands.size() == 1) return visit(operands[0]);
    for (auto* operand : operands)
      requireType(std::any_cast<Type>(visit(operand)), Type::logical(), operand,
                  "operador logico exige operandos logicos");
    return Type::logical();
  }

  std::any visitEExpressao(LangParser::EExpressaoContext* ctx) override {
    auto operands = ctx->igualdade();
    if (operands.size() == 1) return visit(operands[0]);
    for (auto* operand : operands)
      requireType(std::any_cast<Type>(visit(operand)), Type::logical(), operand,
                  "operador logico exige operandos logicos");
    return Type::logical();
  }

  std::any visitIgualdade(LangParser::IgualdadeContext* ctx) override {
    auto operands = ctx->comparacao();
    Type left = std::any_cast<Type>(visit(operands[0]));
    if (operands.size() == 1) return left;
    Type right = std::any_cast<Type>(visit(operands[1]));
    if (left != right || !left.isBasic())
      fail(ctx, "igualdade exige tipos básicos iguais");
    return Type::logical();
  }

  std::any visitComparacao(LangParser::ComparacaoContext* ctx) override {
    auto operands = ctx->aditiva();
    Type left = std::any_cast<Type>(visit(operands[0]));
    if (operands.size() == 1) return left;
    Type right = std::any_cast<Type>(visit(operands[1]));
    if (left != right ||
        (left.kind != Type::Kind::Integer && left.kind != Type::Kind::Real))
      fail(ctx, "comparação de ordem exige inteiros ou reais do mesmo tipo");
    return Type::logical();
  }

  std::any visitAditiva(LangParser::AditivaContext* ctx) override {
    auto operands = ctx->multiplicativa();
    Type result = std::any_cast<Type>(visit(operands[0]));
    for (std::size_t i = 1; i < operands.size(); ++i) {
      Type right = std::any_cast<Type>(visit(operands[i]));
      const std::string op = ctx->children[2 * i - 1]->getText();
      if (result != right ||
          !(result.kind == Type::Kind::Integer || result.kind == Type::Kind::Real ||
            (op == "+" && result.kind == Type::Kind::Text)))
        fail(ctx, "operação aditiva exige operandos compatíveis");
    }
    return result;
  }

  std::any visitMultiplicativa(LangParser::MultiplicativaContext* ctx) override {
    auto operands = ctx->unaria();
    Type result = std::any_cast<Type>(visit(operands[0]));
    for (std::size_t i = 1; i < operands.size(); ++i) {
      Type right = std::any_cast<Type>(visit(operands[i]));
      const std::string op = ctx->children[2 * i - 1]->getText();
      const bool numeric = result.kind == Type::Kind::Integer ||
                           result.kind == Type::Kind::Real;
      if (result != right || !numeric ||
          (op == "%" && result.kind != Type::Kind::Integer))
        fail(ctx, "operação multiplicativa exige operandos compatíveis");
    }
    return result;
  }

  std::any visitUnaria(LangParser::UnariaContext* ctx) override {
    if (ctx->postfix()) return visit(ctx->postfix());
    auto* operandContext = ctx->unaria();
    if (ctx->MENOS() && operandContext->postfix() &&
        operandContext->postfix()->primario()->INTEIRO_LITERAL() &&
        operandContext->postfix()->primario()->INTEIRO_LITERAL()->getText() ==
            "2147483648")
      return Type::integer();
    Type operand = std::any_cast<Type>(visit(ctx->unaria()));
    if (ctx->NAO()) {
      requireType(operand, Type::logical(), ctx, "nao exige operando logico");
      return Type::logical();
    }
    if (operand.kind != Type::Kind::Integer && operand.kind != Type::Kind::Real)
      fail(ctx, "sinal unário exige operando numérico");
    return operand;
  }

  std::any visitPostfix(LangParser::PostfixContext* ctx) override {
    Type current = std::any_cast<Type>(visit(ctx->primario()));
    const auto& children = ctx->children;
    std::size_t i = 1;
    while (i < children.size()) {
      auto* token = dynamic_cast<antlr4::tree::TerminalNode*>(children[i]);
      if (token && token->getSymbol()->getType() == LangParser::ACESSO_CAMPO) {
        if (current.kind != Type::Kind::Record)
          fail(ctx, "acesso a campo exige registro");
        const std::string fieldName = children[i + 1]->getText();
        const Type* fieldType = current.field(fieldName);
        if (!fieldType) fail(ctx, "campo não declarado: " + fieldName);
        current = *fieldType;
        i += 2;
      } else {
        if (current.kind != Type::Kind::Vector)
          fail(ctx, "indexação exige vetor");
        auto* index = dynamic_cast<LangParser::ExpressaoContext*>(children[i + 1]);
        requireType(expression(index), Type::integer(), index, "índice deve ser inteiro");
        checkConstantIndex(current, index);
        current = *current.element;
        i += 3;
      }
    }
    return current;
  }

  std::any visitPrimario(LangParser::PrimarioContext* ctx) override {
    if (ctx->INTEIRO_LITERAL()) {
      try {
        auto value = std::stoull(ctx->INTEIRO_LITERAL()->getText());
        if (value > 2'147'483'647ULL) fail(ctx, "inteiro fora do intervalo");
      } catch (const std::out_of_range&) {
        fail(ctx, "inteiro fora do intervalo");
      }
      return Type::integer();
    }
    if (ctx->REAL_LITERAL()) {
      try {
        double value = std::stod(ctx->REAL_LITERAL()->getText());
        if (!std::isfinite(value)) fail(ctx, "literal real fora do intervalo");
      } catch (...) {
        fail(ctx, "literal real fora do intervalo");
      }
      return Type::real();
    }
    if (ctx->TEXTO_LITERAL()) return Type::text();
    if (ctx->VERDADEIRO() || ctx->FALSO()) return Type::logical();
    if (ctx->chamada()) return callType(ctx->chamada(), false);
    if (ctx->ID()) {
      const std::string name = id(ctx->ID());
      VariableSymbol* symbol = symbols.findVariable(name);
      if (!symbol) fail(ctx, "variável não declarada: " + name);
      symbols.markRead(name);
      return symbol->type;
    }
    if (ctx->vetorLiteral()) {
      auto values = ctx->vetorLiteral()->expressao();
      Type element = expression(values[0]);
      for (std::size_t i = 1; i < values.size(); ++i)
        if (expression(values[i]) != element)
          fail(values[i], "elementos do vetor devem ter tipos iguais");
      return Type::vector(element, values.size());
    }
    if (ctx->construcaoRegistro()) {
      auto* construction = ctx->construcaoRegistro();
      const std::string name = id(construction->ID());
      auto found = records.find(name);
      if (found == records.end()) fail(ctx, "tipo de registro não declarado: " + name);
      std::set<std::string> provided;
      for (auto* item : construction->campoConstruido()) {
        const std::string fieldName = id(item->ID());
        if (!provided.insert(fieldName).second)
          fail(item, "campo repetido na construção: " + fieldName);
        const Type* expected = found->second.field(fieldName);
        if (!expected) fail(item, "campo não declarado: " + fieldName);
        if (expression(item->expressao()) != *expected)
          fail(item, "tipo incompatível no campo: " + fieldName);
      }
      if (provided.size() != found->second.record->fields.size())
        fail(ctx, "construção deve fornecer todos os campos do registro");
      return found->second;
    }
    return visit(ctx->expressao());
  }
};
