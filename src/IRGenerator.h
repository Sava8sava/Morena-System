#pragma once

#include <cstdint>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "LangBaseVisitor.h"
#include "LangParser.h"
#include "Types.h"

struct IRValue {
  Type type;
  std::string operand;
};

class IRGenerator : public LangBaseVisitor {
  struct Variable {
    Type type;
    std::string address;
  };
  struct LoopLabels {
    std::string test;
    std::string end;
  };

  std::string allocations;
  std::string body;
  std::string globals;
  std::vector<std::map<std::string, Variable>> scopes;
  std::vector<LoopLabels> loops;
  std::size_t temporary = 0;
  std::size_t label = 0;
  std::size_t stringId = 0;
  bool terminated = false;

  // shortcut: real/composite/task lowering waits until its full runtime checks are added.

  [[noreturn]] static void unsupported(antlr4::ParserRuleContext* ctx,
                                       const std::string& feature) {
    throw std::runtime_error("LLVM backend slice does not support " + feature +
                             " at line " +
                             std::to_string(ctx->getStart()->getLine()));
  }

  std::string temp() { return "%t" + std::to_string(temporary++); }
  std::string newLabel(const std::string& prefix) {
    return prefix + std::to_string(label++);
  }
  void emit(const std::string& instruction) {
    body += "  " + instruction + "\n";
    if (instruction.rfind("br ", 0) == 0 ||
        instruction.rfind("ret ", 0) == 0 ||
        instruction == "unreachable")
      terminated = true;
  }
  void place(const std::string& name) {
    body += name + ":\n";
    terminated = false;
  }

  static std::string llvmType(const Type& type) {
    if (type.kind == Type::Kind::Integer) return "i32";
    if (type.kind == Type::Kind::Logical) return "i1";
    if (type.kind == Type::Kind::Text) return "ptr";
    throw std::runtime_error("LLVM backend slice supports integer, logical, and text values");
  }

  static std::string decodeText(const std::string& token) {
    std::string result;
    for (std::size_t i = 1; i + 1 < token.size(); ++i) {
      if (token[i] != '\\') {
        result += token[i];
        continue;
      }
      const char escaped = token[++i];
      if (escaped == 'n') result += '\n';
      else if (escaped == 't') result += '\t';
      else result += escaped;
    }
    return result;
  }

  static std::string llvmBytes(const std::string& text) {
    static constexpr char hex[] = "0123456789ABCDEF";
    std::string result;
    for (unsigned char byte : text) {
      if (byte >= 0x20 && byte <= 0x7e && byte != '"' && byte != '\\') {
        result += static_cast<char>(byte);
      } else {
        result += '\\';
        result += hex[byte >> 4];
        result += hex[byte & 0x0f];
      }
    }
    result += "\\00";
    return result;
  }

  IRValue stringValue(const std::string& text) {
    const std::string name = "@.str" + std::to_string(stringId++);
    const std::size_t length = text.size() + 1;
    globals += name + " = private unnamed_addr constant [" +
               std::to_string(length) + " x i8] c\"" + llvmBytes(text) +
               "\"\n";
    return {Type::text(), "getelementptr inbounds ([" +
                               std::to_string(length) + " x i8], ptr " + name +
                               ", i32 0, i32 0)"};
  }

  void enterScope() { scopes.emplace_back(); }
  void leaveScope() { scopes.pop_back(); }

  Variable* find(const std::string& name) {
    for (auto scope = scopes.rbegin(); scope != scopes.rend(); ++scope) {
      auto found = scope->find(name);
      if (found != scope->end()) return &found->second;
    }
    return nullptr;
  }

  void declare(const std::string& name, const Type& type,
               antlr4::ParserRuleContext* ctx) {
    if (type.kind != Type::Kind::Integer && type.kind != Type::Kind::Logical &&
        type.kind != Type::Kind::Text)
      unsupported(ctx, "this value type");
    if (scopes.back().count(name)) unsupported(ctx, "duplicate local");
    std::string address = "%v" + std::to_string(temporary++);
    allocations += "  " + address + " = alloca " + llvmType(type) + "\n";
    scopes.back().emplace(name, Variable{type, address});
  }

  IRValue value(LangParser::ExpressaoContext* ctx) {
    return std::any_cast<IRValue>(ctx->accept(this));
  }

  static std::string overflowIntrinsic(const std::string& op) {
    if (op == "+") return "llvm.sadd.with.overflow.i32";
    if (op == "-") return "llvm.ssub.with.overflow.i32";
    return "llvm.smul.with.overflow.i32";
  }

  IRValue checkedArithmetic(const std::string& op, const IRValue& left,
                            const IRValue& right,
                            antlr4::ParserRuleContext* ctx) {
    if (left.type.kind != Type::Kind::Integer ||
        right.type.kind != Type::Kind::Integer)
      unsupported(ctx, "non-integer arithmetic");
    const std::string pair = temp();
    const std::string result = temp();
    const std::string overflow = temp();
    const std::string failed = newLabel("overflow");
    const std::string ok = newLabel("arith_ok");
    emit(pair + " = call { i32, i1 } @" + overflowIntrinsic(op) +
         "(i32 " + left.operand + ", i32 " + right.operand + ")");
    emit(result + " = extractvalue { i32, i1 } " + pair + ", 0");
    emit(overflow + " = extractvalue { i32, i1 } " + pair + ", 1");
    emit("br i1 " + overflow + ", label %" + failed + ", label %" + ok);
    place(failed);
    emit("call void @ms_overflow()");
    emit("unreachable");
    place(ok);
    return {Type::integer(), result};
  }

  IRValue binary(antlr4::ParserRuleContext* ctx,
                 const std::string& op, const IRValue& left,
                 const IRValue& right) {
    if (op == "+" || op == "-" || op == "*")
      return checkedArithmetic(op, left, right, ctx);
    if (left.type.kind != Type::Kind::Integer ||
        right.type.kind != Type::Kind::Integer)
      unsupported(ctx, "non-integer division or remainder");

    const std::string zero = temp();
    const std::string failZero = newLabel("div_zero");
    const std::string checkOverflow = newLabel("div_check");
    const std::string ok = newLabel("div_ok");
    emit(zero + " = icmp eq i32 " + right.operand + ", 0");
    emit("br i1 " + zero + ", label %" + failZero + ", label %" +
         checkOverflow);
    place(failZero);
    emit("call void @ms_division_zero()");
    emit("unreachable");
    place(checkOverflow);

    const std::string isMin = temp();
    const std::string isMinusOne = temp();
    const std::string badDiv = temp();
    const std::string failOverflow = newLabel("div_overflow");
    const std::string result = temp();
    emit(isMin + " = icmp eq i32 " + left.operand + ", -2147483648");
    emit(isMinusOne + " = icmp eq i32 " + right.operand + ", -1");
    emit(badDiv + " = and i1 " + isMin + ", " + isMinusOne);
    if (op == "/") {
      emit("br i1 " + badDiv + ", label %" + failOverflow + ", label %" + ok);
      place(failOverflow);
      emit("call void @ms_overflow()");
      emit("unreachable");
      place(ok);
      emit(result + " = sdiv i32 " + left.operand + ", " + right.operand);
    } else {
      const std::string normal = temp();
      const std::string zeroRemainder = newLabel("rem_zero");
      const std::string normalRemainder = newLabel("rem_normal");
      const std::string remainderEnd = newLabel("rem_end");
      emit("br i1 " + badDiv + ", label %" + zeroRemainder + ", label %" +
           normalRemainder);
      place(zeroRemainder);
      emit("br label %" + remainderEnd);
      place(normalRemainder);
      emit(normal + " = srem i32 " + left.operand + ", " + right.operand);
      emit("br label %" + remainderEnd);
      place(remainderEnd);
      emit(result + " = phi i32 [ 0, %" + zeroRemainder + " ], [ " + normal +
           ", %" + normalRemainder + " ]");
    }
    return {Type::integer(), result};
  }

  void emitPrint(const std::vector<IRValue>& values,
                 antlr4::ParserRuleContext* ctx) {
    for (std::size_t i = 0; i < values.size(); ++i) {
      const IRValue& argument = values[i];
      if (argument.type.kind == Type::Kind::Real ||
          argument.type.isComposite() ||
          argument.type.kind == Type::Kind::Nothing)
        unsupported(ctx, "mostrar argument");
      if (i) emit("call i32 (ptr, ...) @printf(ptr @.space)");
      if (argument.type.kind == Type::Kind::Integer)
        emit("call i32 (ptr, ...) @printf(ptr @.fmt_int, i32 " +
             argument.operand + ")");
      else if (argument.type.kind == Type::Kind::Text)
        emit("call i32 (ptr, ...) @printf(ptr @.fmt_text, ptr " +
             argument.operand + ")");
      else {
        std::string selected = temp();
        emit(selected + " = select i1 " + argument.operand +
             ", ptr @.true, ptr @.false");
        emit("call i32 (ptr, ...) @printf(ptr @.fmt_text, ptr " + selected +
             ")");
      }
    }
    emit("call i32 (ptr, ...) @printf(ptr @.newline)");
  }

  void block(LangParser::BlocoContext* ctx, bool scope = true) {
    if (scope) enterScope();
    for (auto* statement : ctx->sentenca()) {
      if (terminated) place(newLabel("dead"));
      statementCode(statement);
    }
    if (scope) leaveScope();
  }

  void statementCode(LangParser::SentencaContext* ctx) {
    if (auto* statement = dynamic_cast<LangParser::SentencaDeclaracaoContext*>(ctx)) {
      auto* decl = statement->declaracaoLocal();
      Type type = typeOf(decl->tipo());
      IRValue initial{type, defaultValue(type)};
      if (decl->expressao()) initial = value(decl->expressao());
      else if (type.kind == Type::Kind::Text) initial = stringValue("");
      declare(decl->ID()->getText(), type, decl);
      Variable* variable = find(decl->ID()->getText());
      emit("store " + llvmType(type) + " " + initial.operand + ", ptr " +
           variable->address);
      return;
    }
    if (auto* statement = dynamic_cast<LangParser::SentencaAtribuicaoContext*>(ctx)) {
      auto* assignment = statement->atribuicao();
      IRValue source = value(assignment->expressao());
      auto* destination = assignment->destino();
      if (destination->ID().size() != 1 || !destination->expressao().empty())
        unsupported(ctx, "field or vector assignment");
      Variable* variable = find(destination->ID(0)->getText());
      if (!variable) unsupported(ctx, "unknown assignment target");
      emit("store " + llvmType(variable->type) + " " + source.operand +
           ", ptr " + variable->address);
      return;
    }
    if (auto* statement = dynamic_cast<LangParser::SentencaChamadaContext*>(ctx)) {
      auto* call = statement->chamada();
      if (call->nomeChamada()->getText() != "mostrar")
        unsupported(ctx, "native or user call");
      std::vector<IRValue> args;
      if (call->argumentos())
        for (auto* arg : call->argumentos()->expressao()) args.push_back(value(arg));
      emitPrint(args, ctx);
      return;
    }
    if (auto* statement =
            dynamic_cast<LangParser::SentencaDirecionamentoContext*>(ctx)) {
      if (statement->chamada()->nomeChamada()->getText() != "mostrar")
        unsupported(ctx, "forwarded call");
      std::vector<IRValue> args{value(statement->expressao())};
      if (statement->chamada()->argumentos())
        for (auto* arg : statement->chamada()->argumentos()->expressao())
          args.push_back(value(arg));
      emitPrint(args, ctx);
      return;
    }
    if (auto* statement =
            dynamic_cast<LangParser::SentencaCondicionalContext*>(ctx)) {
      auto* conditional = statement->condicional();
      const std::string end = newLabel("if_end");
      for (std::size_t i = 0; i < conditional->expressao().size(); ++i) {
        IRValue condition = value(conditional->expressao(i));
        const std::string bodyLabel = newLabel("if_body");
        const std::string next = newLabel("if_next");
        emit("br i1 " + condition.operand + ", label %" + bodyLabel +
             ", label %" + next);
        place(bodyLabel);
        block(conditional->bloco(i));
        if (!terminated) emit("br label %" + end);
        place(next);
      }
      if (conditional->bloco().size() > conditional->expressao().size()) {
        block(conditional->bloco(conditional->bloco().size() - 1));
      }
      if (!terminated) emit("br label %" + end);
      place(end);
      return;
    }
    if (auto* statement = dynamic_cast<LangParser::SentencaRepeticaoContext*>(ctx)) {
      auto* loop = statement->repeticao();
      const LoopLabels labels{newLabel("loop_test"), newLabel("loop_end")};
      const std::string bodyLabel = newLabel("loop_body");
      emit("br label %" + labels.test);
      place(labels.test);
      IRValue condition = value(loop->expressao());
      emit("br i1 " + condition.operand + ", label %" + bodyLabel + ", label %" +
           labels.end);
      place(bodyLabel);
      loops.push_back(labels);
      block(loop->bloco());
      loops.pop_back();
      if (!terminated) emit("br label %" + labels.test);
      place(labels.end);
      return;
    }
    if (dynamic_cast<LangParser::SentencaPareContext*>(ctx)) {
      emit("br label %" + loops.back().end);
      return;
    }
    if (dynamic_cast<LangParser::SentencaProssigaContext*>(ctx)) {
      emit("br label %" + loops.back().test);
      return;
    }
    unsupported(ctx, "return statement or statement form");
  }

  static std::string defaultValue(const Type& type) {
    if (type.kind == Type::Kind::Integer) return "0";
    if (type.kind == Type::Kind::Logical) return "0";
    return "null";
  }

  Type typeOf(LangParser::TipoContext* ctx) {
    if (ctx->INTEIRO()) return Type::integer();
    if (ctx->LOGICO()) return Type::logical();
    if (ctx->TEXTO()) return Type::text();
    unsupported(ctx, "real, vector, or record declaration");
  }

 public:
  std::string generate(LangParser::ProgramaContext* program) {
    if (!program->declaracaoRegistro().empty() ||
        !program->declaracaoGlobal().empty() || !program->tarefa().empty())
      unsupported(program, "global, record, or task declaration");
    enterScope();
    block(program->inicio()->bloco(), false);
    leaveScope();

    const std::string prelude =
        "source_filename = \"morena-system\"\n"
        "@.fmt_int = private unnamed_addr constant [3 x i8] c\"%d\\00\"\n"
        "@.fmt_text = private unnamed_addr constant [3 x i8] c\"%s\\00\"\n"
        "@.space = private unnamed_addr constant [2 x i8] c\" \\00\"\n"
        "@.newline = private unnamed_addr constant [2 x i8] c\"\\0A\\00\"\n"
        "@.true = private unnamed_addr constant [11 x i8] c\"verdadeiro\\00\"\n"
        "@.false = private unnamed_addr constant [6 x i8] c\"falso\\00\"\n"
        "@.overflow = private unnamed_addr constant [36 x i8] "
        "c\"erro de execucao: overflow inteiro\\0A\\00\"\n"
        "@.division_zero = private unnamed_addr constant [36 x i8] "
        "c\"erro de execucao: divisao por zero\\0A\\00\"\n"
        "@stderr = external global ptr\n"
        "declare i32 @printf(ptr, ...)\n"
        "declare i32 @fprintf(ptr, ...)\n"
        "declare void @exit(i32) noreturn\n"
        "declare { i32, i1 } @llvm.sadd.with.overflow.i32(i32, i32)\n"
        "declare { i32, i1 } @llvm.ssub.with.overflow.i32(i32, i32)\n"
        "declare { i32, i1 } @llvm.smul.with.overflow.i32(i32, i32)\n"
        "define void @ms_overflow() {\n"
        "entry:\n"
        "  %s = load ptr, ptr @stderr\n"
        "  %r = call i32 (ptr, ...) @fprintf(ptr %s, ptr @.overflow)\n"
        "  call void @exit(i32 1)\n"
        "  unreachable\n"
        "}\n"
        "define void @ms_division_zero() {\n"
        "entry:\n"
        "  %s = load ptr, ptr @stderr\n"
        "  %r = call i32 (ptr, ...) @fprintf(ptr %s, ptr @.division_zero)\n"
        "  call void @exit(i32 1)\n"
        "  unreachable\n"
        "}\n";
    return prelude + globals +
           "define i32 @main() {\nentry:\n" + allocations + body +
           "  ret i32 0\n}\n";
  }

  std::any visitExpressao(LangParser::ExpressaoContext* ctx) override {
    return visit(ctx->ouExpressao());
  }

  std::any visitOuExpressao(LangParser::OuExpressaoContext* ctx) override {
    if (ctx->eExpressao().size() != 1) unsupported(ctx, "logical operators");
    return visit(ctx->eExpressao(0));
  }

  std::any visitEExpressao(LangParser::EExpressaoContext* ctx) override {
    if (ctx->igualdade().size() != 1) unsupported(ctx, "logical operators");
    return visit(ctx->igualdade(0));
  }

  std::any visitIgualdade(LangParser::IgualdadeContext* ctx) override {
    if (ctx->comparacao().size() != 1) unsupported(ctx, "equality operators");
    return visit(ctx->comparacao(0));
  }

  std::any visitComparacao(LangParser::ComparacaoContext* ctx) override {
    if (ctx->aditiva().size() != 1) unsupported(ctx, "comparison operators");
    return visit(ctx->aditiva(0));
  }

  std::any visitAditiva(LangParser::AditivaContext* ctx) override {
    auto operands = ctx->multiplicativa();
    IRValue result = std::any_cast<IRValue>(visit(operands[0]));
    for (std::size_t i = 1; i < operands.size(); ++i)
      result = binary(ctx, ctx->children[2 * i - 1]->getText(), result,
                      std::any_cast<IRValue>(visit(operands[i])));
    return result;
  }

  std::any visitMultiplicativa(LangParser::MultiplicativaContext* ctx) override {
    auto operands = ctx->unaria();
    IRValue result = std::any_cast<IRValue>(visit(operands[0]));
    for (std::size_t i = 1; i < operands.size(); ++i)
      result = binary(ctx, ctx->children[2 * i - 1]->getText(), result,
                      std::any_cast<IRValue>(visit(operands[i])));
    return result;
  }

  std::any visitUnaria(LangParser::UnariaContext* ctx) override {
    if (ctx->postfix()) return visit(ctx->postfix());
    if (ctx->NAO()) unsupported(ctx, "logical negation");
    if (ctx->MENOS() && ctx->unaria()->postfix() &&
        ctx->unaria()->postfix()->primario()->INTEIRO_LITERAL() &&
        ctx->unaria()->postfix()->primario()->INTEIRO_LITERAL()->getText() ==
            "2147483648")
      return IRValue{Type::integer(), "-2147483648"};
    IRValue operand = std::any_cast<IRValue>(visit(ctx->unaria()));
    if (ctx->MAIS()) return operand;
    return checkedArithmetic("-", {Type::integer(), "0"}, operand, ctx);
  }

  std::any visitPostfix(LangParser::PostfixContext* ctx) override {
    if (!ctx->ACESSO_CAMPO().empty() || !ctx->ABRE_COLCHETE().empty())
      unsupported(ctx, "field or vector access");
    return visit(ctx->primario());
  }

  std::any visitPrimario(LangParser::PrimarioContext* ctx) override {
    if (ctx->INTEIRO_LITERAL()) {
      const std::string text = ctx->INTEIRO_LITERAL()->getText();
      if (text == "2147483648") unsupported(ctx, "positive integer overflow");
      return IRValue{Type::integer(), text};
    }
    if (ctx->VERDADEIRO()) return IRValue{Type::logical(), "1"};
    if (ctx->FALSO()) return IRValue{Type::logical(), "0"};
    if (ctx->TEXTO_LITERAL())
      return stringValue(decodeText(ctx->TEXTO_LITERAL()->getText()));
    if (ctx->ID()) {
      Variable* variable = find(ctx->ID()->getText());
      if (!variable) unsupported(ctx, "unknown local");
      std::string result = temp();
      emit(result + " = load " + llvmType(variable->type) + ", ptr " +
           variable->address);
      return IRValue{variable->type, result};
    }
    if (ctx->ABRE_PARENTESE()) return visit(ctx->expressao());
    unsupported(ctx, "call or composite expression");
  }
};
