#pragma once

#include <cstdint>
#include <cstring>
#include <functional>
#include <iomanip>
#include <map>
#include <sstream>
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
  struct FunctionInfo {
    Type result = Type::nothing();
    std::vector<std::pair<std::string, Type>> parameters;
  };

  std::string allocations;
  std::string body;
  std::string globals;
  std::string globalDefinitions;
  std::string functions;
  std::vector<std::map<std::string, Variable>> scopes;
  std::vector<LoopLabels> loops;
  std::map<std::string, Type> recordTypes;
  std::map<std::string, FunctionInfo> functionTypes;
  std::map<std::string, Variable> globalVariables;
  std::size_t temporary = 0;
  std::size_t label = 0;
  std::size_t stringId = 0;
  bool terminated = false;
  std::string currentBlock = "entry";

  // shortcut: nested/composite aggregate access stays unsupported until all paths are lowered.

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
    currentBlock = name;
  }

  std::string llvmType(const Type& type) const {
    if (type.kind == Type::Kind::Nothing) return "void";
    if (type.kind == Type::Kind::Integer) return "i32";
    if (type.kind == Type::Kind::Real) return "double";
    if (type.kind == Type::Kind::Logical) return "i1";
    if (type.kind == Type::Kind::Text) return "ptr";
    if (type.kind == Type::Kind::Vector)
      return "[" + std::to_string(type.size) + " x " + llvmType(*type.element) +
             "]";
    if (type.kind == Type::Kind::Record) return "%struct." + type.record->name;
    throw std::runtime_error("LLVM backend encountered an unsupported type");
  }

  std::size_t recordFieldIndex(const Type& type, const std::string& name,
                               antlr4::ParserRuleContext* ctx) const {
    if (type.kind != Type::Kind::Record) unsupported(ctx, "field on non-record");
    for (std::size_t i = 0; i < type.record->fields.size(); ++i)
      if (type.record->fields[i].first == name) return i;
    unsupported(ctx, "unknown record field");
  }

  std::string recordFieldAddress(const Type& record, const std::string& base,
                                 const std::string& field,
                                 antlr4::ParserRuleContext* ctx) {
    const std::size_t index = recordFieldIndex(record, field, ctx);
    const std::string address = temp();
    emit(address + " = getelementptr inbounds " + llvmType(record) +
         ", ptr " + base + ", i32 0, i32 " +
         std::to_string(index));
    return address;
  }

  std::string vectorElementAddress(const Type& vector, const std::string& base,
                                   const IRValue& index,
                                   antlr4::ParserRuleContext* ctx) {
    if (vector.kind != Type::Kind::Vector ||
        index.type.kind != Type::Kind::Integer)
      unsupported(ctx, "non-vector or non-integer index");
    const std::string outOfRange = temp();
    const std::string failed = newLabel("bounds_error");
    const std::string ok = newLabel("bounds_ok");
    emit(outOfRange + " = icmp uge i32 " + index.operand + ", " +
         std::to_string(vector.size));
    emit("br i1 " + outOfRange + ", label %" + failed + ", label %" + ok);
    place(failed);
    emit("call void @ms_bounds_error()");
    emit("unreachable");
    place(ok);
    const std::string address = temp();
    emit(address + " = getelementptr inbounds " + llvmType(vector) +
         ", ptr " + base + ", i32 0, i32 " + index.operand);
    return address;
  }

  std::pair<Type, std::string> addressPath(
      const Type& baseType, const std::string& baseAddress,
      const std::vector<antlr4::tree::ParseTree*>& children, std::size_t start,
      antlr4::ParserRuleContext* ctx) {
    Type current = baseType;
    std::string address = baseAddress;
    std::size_t i = start;
    while (i < children.size()) {
      auto* token = dynamic_cast<antlr4::tree::TerminalNode*>(children[i]);
      if (token && token->getSymbol()->getType() == LangParser::ACESSO_CAMPO) {
        const std::string field = children[i + 1]->getText();
        const std::size_t index = recordFieldIndex(current, field, ctx);
        Type container = current;
        current = container.record->fields[index].second;
        address = recordFieldAddress(container, address, field, ctx);
        i += 2;
      } else {
        if (current.kind != Type::Kind::Vector)
          unsupported(ctx, "index on non-vector");
        auto* expression = dynamic_cast<LangParser::ExpressaoContext*>(children[i + 1]);
        IRValue index = value(expression);
        address = vectorElementAddress(current, address, index, ctx);
        current = *current.element;
        i += 3;
      }
    }
    return {current, address};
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
    auto global = globalVariables.find(name);
    if (global != globalVariables.end()) return &global->second;
    return nullptr;
  }

  void declare(const std::string& name, const Type& type,
               antlr4::ParserRuleContext* ctx) {
    if (type.kind != Type::Kind::Integer && type.kind != Type::Kind::Real &&
        type.kind != Type::Kind::Logical && type.kind != Type::Kind::Text &&
        type.kind != Type::Kind::Vector &&
        type.kind != Type::Kind::Record)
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

  static std::string functionName(const std::string& name) {
    static constexpr char hex[] = "0123456789abcdef";
    std::string result = "@morena_fn_";
    for (unsigned char byte : name) {
      result += hex[byte >> 4];
      result += hex[byte & 0x0f];
    }
    return result;
  }

  static std::string globalName(const std::string& name) {
    static constexpr char hex[] = "0123456789abcdef";
    std::string result = "@morena_global_";
    for (unsigned char byte : name) {
      result += hex[byte >> 4];
      result += hex[byte & 0x0f];
    }
    return result;
  }

  IRValue callFunction(const std::string& name,
                       const std::vector<IRValue>& arguments,
                       antlr4::ParserRuleContext* ctx) {
    auto unaryNative = [&]() -> const IRValue& {
      if (arguments.size() != 1) unsupported(ctx, "native call arity");
      return arguments[0];
    };
    if (name == "ler_inteiro" || name == "ler_real" || name == "ler_texto") {
      if (!arguments.empty()) unsupported(ctx, "input native arguments");
      const Type resultType = name == "ler_inteiro" ? Type::integer()
                              : name == "ler_real" ? Type::real()
                                                   : Type::text();
      const std::string result = temp();
      emit(result + " = call " + llvmType(resultType) + " @ms_read_" +
           (name == "ler_inteiro" ? "integer"
            : name == "ler_real" ? "real"
                                 : "text") +
           "()");
      return {resultType, result};
    }
    if (name == "tamanho") {
      const IRValue& argument = unaryNative();
      if (argument.type.kind != Type::Kind::Text)
        unsupported(ctx, "tamanho argument");
      const std::string result = temp();
      emit(result + " = call i32 @ms_text_length(ptr " + argument.operand + ")");
      return {Type::integer(), result};
    }
    if (name == "raiz") {
      const IRValue& argument = unaryNative();
      if (argument.type.kind != Type::Kind::Real)
        unsupported(ctx, "raiz argument");
      const std::string negative = temp();
      const std::string failed = newLabel("sqrt_negative");
      const std::string ok = newLabel("sqrt_ok");
      emit(negative + " = fcmp olt double " + argument.operand + ", 0.0");
      emit("br i1 " + negative + ", label %" + failed + ", label %" + ok);
      place(failed);
      emit("call void @ms_negative_root()");
      emit("unreachable");
      place(ok);
      const std::string result = temp();
      emit(result + " = call double @llvm.sqrt.f64(double " + argument.operand +
           ")");
      checkFinite(result);
      return {Type::real(), result};
    }
    if (name == "inteiro") {
      const IRValue& argument = unaryNative();
      if (argument.type.kind == Type::Kind::Integer) return argument;
      if (argument.type.kind != Type::Kind::Real)
        unsupported(ctx, "inteiro conversion argument");
      const std::string result = temp();
      emit(result + " = call i32 @ms_real_to_integer(double " +
           argument.operand + ")");
      return {Type::integer(), result};
    }
    if (name == "real") {
      const IRValue& argument = unaryNative();
      if (argument.type.kind == Type::Kind::Real) return argument;
      if (argument.type.kind != Type::Kind::Integer)
        unsupported(ctx, "real conversion argument");
      const std::string result = temp();
      emit(result + " = sitofp i32 " + argument.operand + " to double");
      return {Type::real(), result};
    }
    if (name == "texto") {
      const IRValue& argument = unaryNative();
      if (argument.type.kind == Type::Kind::Text) return argument;
      std::string function;
      std::string value = argument.operand;
      std::string llvmArgumentType = llvmType(argument.type);
      if (argument.type.kind == Type::Kind::Integer)
        function = "@ms_integer_to_text";
      else if (argument.type.kind == Type::Kind::Real)
        function = "@ms_real_to_text";
      else if (argument.type.kind == Type::Kind::Logical) {
        function = "@ms_logical_to_text";
        value = temp();
        emit(value + " = zext i1 " + argument.operand + " to i32");
        llvmArgumentType = "i32";
      } else {
        unsupported(ctx, "texto conversion argument");
      }
      const std::string result = temp();
      emit(result + " = call ptr " + function + "(" + llvmArgumentType + " " +
           value + ")");
      return {Type::text(), result};
    }
    if (name == "logico") {
      const IRValue& argument = unaryNative();
      if (argument.type.kind != Type::Kind::Logical)
        unsupported(ctx, "logico conversion argument");
      return argument;
    }
    auto found = functionTypes.find(name);
    if (found == functionTypes.end()) unsupported(ctx, "unknown task call");
    if (arguments.size() != found->second.parameters.size())
      unsupported(ctx, "task call argument count");
    std::string call = "call " + llvmType(found->second.result) + " " +
                       functionName(name) + "(";
    for (std::size_t i = 0; i < arguments.size(); ++i) {
      if (i) call += ", ";
      call += llvmType(found->second.parameters[i].second) + " " +
              arguments[i].operand;
    }
    call += ")";
    if (found->second.result.kind == Type::Kind::Nothing) {
      emit(call);
      return {Type::nothing(), ""};
    }
    const std::string result = temp();
    emit(result + " = " + call);
    return {found->second.result, result};
  }

  std::vector<IRValue> callArguments(LangParser::ChamadaContext* ctx) {
    std::vector<IRValue> arguments;
    if (ctx->argumentos())
      for (auto* argument : ctx->argumentos()->expressao())
        arguments.push_back(value(argument));
    return arguments;
  }

  IRValue checkedArithmetic(const std::string& op, const IRValue& left,
                            const IRValue& right,
                            antlr4::ParserRuleContext* ctx) {
    if (left.type.kind == Type::Kind::Real &&
        right.type.kind == Type::Kind::Real) {
      const std::string result = temp();
      const std::string instruction =
          op == "+" ? "fadd" : op == "-" ? "fsub" : "fmul";
      emit(result + " = " + instruction + " double " + left.operand + ", " +
           right.operand);
      checkFinite(result);
      return {Type::real(), result};
    }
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
    if (op == "+" && left.type.kind == Type::Kind::Text &&
        right.type.kind == Type::Kind::Text) {
      const std::string result = temp();
      emit(result + " = call ptr @ms_concat(ptr " + left.operand + ", ptr " +
           right.operand + ")");
      return {Type::text(), result};
    }
    if (op == "+" || op == "-" || op == "*")
      return checkedArithmetic(op, left, right, ctx);
    if (left.type.kind == Type::Kind::Real &&
        right.type.kind == Type::Kind::Real) {
      if (op != "/") unsupported(ctx, "real remainder");
      const std::string zero = temp();
      const std::string failed = newLabel("real_div_zero");
      const std::string ok = newLabel("real_div_ok");
      emit(zero + " = fcmp oeq double " + right.operand + ", 0.0");
      emit("br i1 " + zero + ", label %" + failed + ", label %" + ok);
      place(failed);
      emit("call void @ms_division_zero()");
      emit("unreachable");
      place(ok);
      const std::string result = temp();
      emit(result + " = fdiv double " + left.operand + ", " + right.operand);
      checkFinite(result);
      return {Type::real(), result};
    }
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

  void checkFinite(const std::string& value) {
    const std::string magnitude = temp();
    const std::string finite = temp();
    const std::string failed = newLabel("real_nonfinite");
    const std::string ok = newLabel("real_finite");
    emit(magnitude + " = call double @llvm.fabs.f64(double " + value + ")");
    emit(finite + " = fcmp ole double " + magnitude +
         ", 0x7FEFFFFFFFFFFFFF");
    emit("br i1 " + finite + ", label %" + ok + ", label %" + failed);
    place(failed);
    emit("call void @ms_real_nonfinite()");
    emit("unreachable");
    place(ok);
  }

  IRValue logicalBinary(antlr4::ParserRuleContext* ctx, const std::string& op,
                        const IRValue& left, const IRValue& right) {
    if (left.type.kind != Type::Kind::Logical ||
        right.type.kind != Type::Kind::Logical)
      unsupported(ctx, "non-logical operands");
    const std::string result = temp();
    emit(result + " = " + (op == "e" ? "and" : "or") + " i1 " +
         left.operand + ", " + right.operand);
    return {Type::logical(), result};
  }

  IRValue shortCircuit(antlr4::ParserRuleContext* ctx, const IRValue& left,
                       bool isAnd, std::function<IRValue()> evaluateRight) {
    if (left.type.kind != Type::Kind::Logical)
      unsupported(ctx, "non-logical short-circuit operand");
    const std::string rightBlock = newLabel("logic_right");
    const std::string shortBlock = newLabel("logic_short");
    const std::string endBlock = newLabel("logic_end");
    if (isAnd)
      emit("br i1 " + left.operand + ", label %" + rightBlock + ", label %" +
           shortBlock);
    else
      emit("br i1 " + left.operand + ", label %" + shortBlock + ", label %" +
           rightBlock);

    place(rightBlock);
    IRValue right = evaluateRight();
    if (right.type.kind != Type::Kind::Logical)
      unsupported(ctx, "non-logical short-circuit operand");
    const std::string rightPredecessor = currentBlock;
    emit("br label %" + endBlock);

    place(shortBlock);
    emit("br label %" + endBlock);
    place(endBlock);
    const std::string result = temp();
    emit(result + " = phi i1 [ " + right.operand + ", %" + rightPredecessor +
         " ], [ " + (isAnd ? "0" : "1") + ", %" + shortBlock + " ]");
    return {Type::logical(), result};
  }

  void emitPrint(const std::vector<IRValue>& values,
                 antlr4::ParserRuleContext* ctx) {
    for (std::size_t i = 0; i < values.size(); ++i) {
      const IRValue& argument = values[i];
      if (argument.type.isComposite() ||
          argument.type.kind == Type::Kind::Nothing)
        unsupported(ctx, "mostrar argument");
      std::string function =
          argument.type.kind == Type::Kind::Integer ? "@ms_show_integer"
          : argument.type.kind == Type::Kind::Real  ? "@ms_show_real"
          : argument.type.kind == Type::Kind::Text   ? "@ms_show_text"
                                                     : "@ms_show_logical";
      std::string llvmValue = argument.operand;
      std::string type = llvmType(argument.type);
      if (argument.type.kind == Type::Kind::Logical) {
        llvmValue = temp();
        emit(llvmValue + " = zext i1 " + argument.operand + " to i32");
        type = "i32";
      }
      emit("call void " + function + "(" + type + " " + llvmValue + ")");
    }
    emit("call void @ms_show_end()");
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
      Variable* variable = find(destination->ID(0)->getText());
      if (!variable) unsupported(ctx, "unknown assignment target");
      auto [targetType, address] =
          addressPath(variable->type, variable->address, destination->children, 1,
                      ctx);
      emit("store " + llvmType(targetType) + " " + source.operand + ", ptr " +
           address);
      return;
    }
    if (auto* statement = dynamic_cast<LangParser::SentencaChamadaContext*>(ctx)) {
      auto* call = statement->chamada();
      std::vector<IRValue> args = callArguments(call);
      if (call->nomeChamada()->getText() == "mostrar")
        emitPrint(args, ctx);
      else
        callFunction(call->nomeChamada()->getText(), args, ctx);
      return;
    }
    if (auto* statement =
            dynamic_cast<LangParser::SentencaDirecionamentoContext*>(ctx)) {
      std::vector<IRValue> args{value(statement->expressao())};
      auto more = callArguments(statement->chamada());
      args.insert(args.end(), more.begin(), more.end());
      if (statement->chamada()->nomeChamada()->getText() == "mostrar")
        emitPrint(args, ctx);
      else
        callFunction(statement->chamada()->nomeChamada()->getText(), args, ctx);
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
    if (auto* statement =
            dynamic_cast<LangParser::SentencaDevolvaContext*>(ctx)) {
      if (statement->expressao()) {
        IRValue result = value(statement->expressao());
        if (result.type.isComposite() || result.type.kind == Type::Kind::Nothing)
          unsupported(ctx, "composite task return");
        emit("ret " + llvmType(result.type) + " " + result.operand);
      } else {
        emit("ret void");
      }
      return;
    }
    unsupported(ctx, "return statement or statement form");
  }

  std::string defaultValue(const Type& type) const {
    if (type.kind == Type::Kind::Integer || type.kind == Type::Kind::Logical)
      return "0";
    if (type.kind == Type::Kind::Real) return "0.0";
    if (type.kind == Type::Kind::Text)
      return "getelementptr inbounds ([1 x i8], ptr @.empty, i32 0, i32 0)";
    if (type.kind == Type::Kind::Vector) {
      std::string values = "[";
      for (std::size_t i = 0; i < type.size; ++i) {
        if (i) values += ", ";
        values += llvmType(*type.element) + " " + defaultValue(*type.element);
      }
      return values + "]";
    }
    if (type.kind == Type::Kind::Record) {
      std::string values = "{";
      for (std::size_t i = 0; i < type.record->fields.size(); ++i) {
        if (i) values += ", ";
        const Type& field = type.record->fields[i].second;
        values += llvmType(field) + " " + defaultValue(field);
      }
      return values + "}";
    }
    return "zeroinitializer";
  }

  Type typeOf(LangParser::TipoContext* ctx) {
    if (ctx->INTEIRO()) return Type::integer();
    if (ctx->REAL()) return Type::real();
    if (ctx->LOGICO()) return Type::logical();
    if (ctx->TEXTO()) return Type::text();
    if (ctx->VETOR()) {
      Type element = typeOf(ctx->tipo());
      return Type::vector(element,
                          std::stoul(ctx->INTEIRO_LITERAL()->getText()));
    }
    if (ctx->ID()) {
      auto found = recordTypes.find(ctx->ID()->getText());
      if (found == recordTypes.end()) unsupported(ctx, "unknown record type");
      return found->second;
    }
    unsupported(ctx, "real, vector, or record declaration");
  }

  void generateTask(LangParser::TarefaContext* task) {
    const std::string name = task->ID()->getText();
    const FunctionInfo& info = functionTypes.at(name);
    std::string parameters;
    for (std::size_t i = 0; i < info.parameters.size(); ++i) {
      if (i) parameters += ", ";
      parameters += llvmType(info.parameters[i].second) + " %arg" +
                    std::to_string(i);
    }

    const std::string savedAllocations = std::move(allocations);
    const std::string savedBody = std::move(body);
    const auto savedScopes = std::move(scopes);
    const auto savedLoops = std::move(loops);
    const std::size_t savedTemporary = temporary;
    const std::size_t savedLabel = label;
    const bool savedTerminated = terminated;
    const std::string savedBlock = currentBlock;
    allocations.clear();
    body.clear();
    scopes.clear();
    loops.clear();
    temporary = 0;
    label = 0;
    terminated = false;
    currentBlock = "entry";
    enterScope();

    for (std::size_t i = 0; i < info.parameters.size(); ++i) {
      const auto& [parameterName, type] = info.parameters[i];
      declare(parameterName, type, task);
      emit("store " + llvmType(type) + " %arg" + std::to_string(i) +
           ", ptr " + find(parameterName)->address);
    }
    block(task->bloco(), false);
    if (!terminated) {
      if (info.result.kind == Type::Kind::Nothing)
        emit("ret void");
      else
        emit("unreachable");
    }
    functions += "define " + llvmType(info.result) + " " + functionName(name) +
                 "(" + parameters + ") {\nentry:\n" + allocations + body +
                 "}\n";

    allocations = savedAllocations;
    body = savedBody;
    scopes = std::move(savedScopes);
    loops = savedLoops;
    temporary = savedTemporary;
    label = savedLabel;
    terminated = savedTerminated;
    currentBlock = savedBlock;
  }

 public:
  std::string generate(LangParser::ProgramaContext* program) {
    for (auto* declaration : program->declaracaoRegistro()) {
      std::vector<std::pair<std::string, Type>> fields;
      for (auto* field : declaration->campo())
        fields.emplace_back(field->ID()->getText(), typeOf(field->tipo()));
      Type record =
          Type::namedRecord(defineRecord(declaration->ID()->getText(),
                                         std::move(fields)));
      recordTypes.emplace(declaration->ID()->getText(), std::move(record));
    }
    for (auto* declaration : program->declaracaoGlobal()) {
      const std::string name = declaration->ID()->getText();
      Type type = typeOf(declaration->tipo());
      const std::string address = globalName(name);
      globalVariables.emplace(name, Variable{type, address});
      globalDefinitions += address + " = global " + llvmType(type) + " " +
                           defaultValue(type) + "\n";
    }
    for (auto* task : program->tarefa()) {
      FunctionInfo info;
      if (!task->tipoRetorno()->NADA()) info.result = typeOf(task->tipoRetorno()->tipo());
      if (task->parametros())
        for (auto* parameter : task->parametros()->parametro())
          info.parameters.emplace_back(parameter->ID()->getText(),
                                       typeOf(parameter->tipo()));
      functionTypes.emplace(task->ID()->getText(), std::move(info));
    }
    for (auto* task : program->tarefa()) generateTask(task);
    enterScope();
    for (auto* declaration : program->declaracaoGlobal()) {
      Type type = typeOf(declaration->tipo());
      IRValue initial{type, defaultValue(type)};
      if (declaration->inicializadorGlobal())
        initial = value(declaration->inicializadorGlobal()->expressao());
      else if (type.kind == Type::Kind::Text)
        initial = stringValue("");
      emit("store " + llvmType(type) + " " + initial.operand + ", ptr " +
           globalVariables.at(declaration->ID()->getText()).address);
    }
    block(program->inicio()->bloco(), false);
    leaveScope();

    std::string prelude =
        "source_filename = \"morena-system\"\n"
        "@.empty = private unnamed_addr constant [1 x i8] c\"\\00\"\n";
    for (const auto& [name, type] : recordTypes) {
      prelude += "%struct." + name + " = type { ";
      for (std::size_t i = 0; i < type.record->fields.size(); ++i) {
        if (i) prelude += ", ";
        prelude += llvmType(type.record->fields[i].second);
      }
      prelude += " }\n";
    }
    prelude +=
        "@.overflow = private unnamed_addr constant [36 x i8] "
        "c\"erro de execucao: overflow inteiro\\0A\\00\"\n"
        "@.division_zero = private unnamed_addr constant [36 x i8] "
        "c\"erro de execucao: divisao por zero\\0A\\00\"\n"
        "@.real_nonfinite = private unnamed_addr constant [35 x i8] "
        "c\"erro de execucao: real nao finito\\0A\\00\"\n"
        "@.bounds = private unnamed_addr constant [43 x i8] "
        "c\"erro de execucao: indice fora dos limites\\0A\\00\"\n"
        "@stderr = external global ptr\n"
        "declare i32 @fprintf(ptr, ...)\n"
        "declare i32 @strcmp(ptr, ptr)\n"
        "declare void @ms_show_integer(i32)\n"
        "declare void @ms_show_real(double)\n"
        "declare void @ms_show_text(ptr)\n"
        "declare void @ms_show_logical(i32)\n"
        "declare void @ms_show_end()\n"
        "declare i32 @ms_read_integer()\n"
        "declare double @ms_read_real()\n"
        "declare ptr @ms_read_text()\n"
        "declare i32 @ms_text_length(ptr)\n"
        "declare i32 @ms_real_to_integer(double)\n"
        "declare ptr @ms_integer_to_text(i32)\n"
        "declare ptr @ms_real_to_text(double)\n"
        "declare ptr @ms_logical_to_text(i32)\n"
        "declare ptr @ms_concat(ptr, ptr)\n"
        "declare void @ms_negative_root()\n"
        "declare double @llvm.fabs.f64(double)\n"
        "declare double @llvm.sqrt.f64(double)\n"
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
        "}\n"
        "define void @ms_real_nonfinite() {\n"
        "entry:\n"
        "  %s = load ptr, ptr @stderr\n"
        "  %r = call i32 (ptr, ...) @fprintf(ptr %s, ptr @.real_nonfinite)\n"
        "  call void @exit(i32 1)\n"
        "  unreachable\n"
        "}\n"
        "define void @ms_bounds_error() {\n"
        "entry:\n"
        "  %s = load ptr, ptr @stderr\n"
        "  %r = call i32 (ptr, ...) @fprintf(ptr %s, ptr @.bounds)\n"
        "  call void @exit(i32 1)\n"
        "  unreachable\n"
        "}\n";
    return prelude + globalDefinitions + globals + functions +
           "define i32 @main() {\nentry:\n" + allocations + body +
           "  ret i32 0\n}\n";
  }

  std::any visitExpressao(LangParser::ExpressaoContext* ctx) override {
    return visit(ctx->ouExpressao());
  }

  std::any visitOuExpressao(LangParser::OuExpressaoContext* ctx) override {
    auto operands = ctx->eExpressao();
    IRValue result = std::any_cast<IRValue>(visit(operands[0]));
    for (std::size_t i = 1; i < operands.size(); ++i) {
      const std::string op = ctx->children[2 * i - 1]->getText();
      if (op == "ou_senao")
        result = shortCircuit(ctx, result, false, [&] {
          return std::any_cast<IRValue>(visit(operands[i]));
        });
      else
        result = logicalBinary(ctx, op, result,
                               std::any_cast<IRValue>(visit(operands[i])));
    }
    return result;
  }

  std::any visitEExpressao(LangParser::EExpressaoContext* ctx) override {
    auto operands = ctx->igualdade();
    IRValue result = std::any_cast<IRValue>(visit(operands[0]));
    for (std::size_t i = 1; i < operands.size(); ++i) {
      const std::string op = ctx->children[2 * i - 1]->getText();
      if (op == "e_entao")
        result = shortCircuit(ctx, result, true, [&] {
          return std::any_cast<IRValue>(visit(operands[i]));
        });
      else
        result = logicalBinary(ctx, op, result,
                               std::any_cast<IRValue>(visit(operands[i])));
    }
    return result;
  }

  std::any visitIgualdade(LangParser::IgualdadeContext* ctx) override {
    auto operands = ctx->comparacao();
    IRValue left = std::any_cast<IRValue>(visit(operands[0]));
    if (operands.size() == 1) return left;
    IRValue right = std::any_cast<IRValue>(visit(operands[1]));
    if (left.type != right.type) unsupported(ctx, "mixed equality operands");
    const std::string op = ctx->IGUAL() ? "eq" : "ne";
    std::string comparison;
    if (left.type.kind == Type::Kind::Text) {
      std::string equal = temp();
      std::string result = temp();
      emit(equal + " = call i32 @strcmp(ptr " + left.operand + ", ptr " +
           right.operand + ")");
      emit(result + " = icmp " + op + " i32 " + equal + ", 0");
      comparison = result;
    } else if (left.type.kind == Type::Kind::Real) {
      comparison = temp();
      emit(comparison + " = fcmp " + (op == "eq" ? "oeq" : "one") +
           " double " + left.operand + ", " + right.operand);
    } else if (left.type.kind == Type::Kind::Integer ||
               left.type.kind == Type::Kind::Logical) {
      comparison = temp();
      emit(comparison + " = icmp " + op + " " + llvmType(left.type) + " " +
           left.operand + ", " + right.operand);
    } else {
      unsupported(ctx, "equality type");
    }
    return IRValue{Type::logical(), comparison};
  }

  std::any visitComparacao(LangParser::ComparacaoContext* ctx) override {
    auto operands = ctx->aditiva();
    IRValue left = std::any_cast<IRValue>(visit(operands[0]));
    if (operands.size() == 1) return left;
    IRValue right = std::any_cast<IRValue>(visit(operands[1]));
    const std::string op = ctx->children[1]->getText();
    const std::string result = temp();
    if (left.type.kind == Type::Kind::Integer &&
        right.type.kind == Type::Kind::Integer) {
      const std::string predicate =
          op == "<"    ? "slt"
          : op == "<=" ? "sle"
          : op == ">"  ? "sgt"
                       : "sge";
      emit(result + " = icmp " + predicate + " i32 " + left.operand + ", " +
           right.operand);
    } else if (left.type.kind == Type::Kind::Real &&
               right.type.kind == Type::Kind::Real) {
      const std::string predicate =
          op == "<"    ? "olt"
          : op == "<=" ? "ole"
          : op == ">"  ? "ogt"
                       : "oge";
      emit(result + " = fcmp " + predicate + " double " + left.operand +
           ", " + right.operand);
    } else {
      unsupported(ctx, "incompatible ordering operands");
    }
    return IRValue{Type::logical(), result};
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
    if (ctx->NAO()) {
      IRValue operand = std::any_cast<IRValue>(visit(ctx->unaria()));
      if (operand.type.kind != Type::Kind::Logical)
        unsupported(ctx, "non-logical negation");
      const std::string result = temp();
      emit(result + " = xor i1 " + operand.operand + ", 1");
      return IRValue{Type::logical(), result};
    }
    if (ctx->MENOS() && ctx->unaria()->postfix() &&
        ctx->unaria()->postfix()->primario()->INTEIRO_LITERAL() &&
        ctx->unaria()->postfix()->primario()->INTEIRO_LITERAL()->getText() ==
            "2147483648")
      return IRValue{Type::integer(), "-2147483648"};
    IRValue operand = std::any_cast<IRValue>(visit(ctx->unaria()));
    if (ctx->MAIS()) return operand;
    if (operand.type.kind == Type::Kind::Real) {
      const std::string result = temp();
      emit(result + " = fneg double " + operand.operand);
      return IRValue{Type::real(), result};
    }
    return checkedArithmetic("-", {Type::integer(), "0"}, operand, ctx);
  }

  std::any visitPostfix(LangParser::PostfixContext* ctx) override {
    if (ctx->children.size() == 1) return visit(ctx->primario());
    Type baseType = Type::nothing();
    std::string baseAddress;
    if (ctx->primario()->ID()) {
      Variable* variable = find(ctx->primario()->ID()->getText());
      if (!variable) unsupported(ctx, "unknown local");
      baseType = variable->type;
      baseAddress = variable->address;
    } else {
      IRValue base = std::any_cast<IRValue>(visit(ctx->primario()));
      if (!base.type.isComposite())
        unsupported(ctx, "postfix access on non-composite value");
      baseType = base.type;
      baseAddress = temp();
      allocations += "  " + baseAddress + " = alloca " + llvmType(baseType) + "\n";
      emit("store " + llvmType(baseType) + " " + base.operand + ", ptr " +
           baseAddress);
    }
    auto [resultType, address] =
        addressPath(baseType, baseAddress, ctx->children, 1, ctx);
    const std::string result = temp();
    emit(result + " = load " + llvmType(resultType) + ", ptr " + address);
    return IRValue{resultType, result};
  }

  std::any visitPrimario(LangParser::PrimarioContext* ctx) override {
    if (ctx->INTEIRO_LITERAL()) {
      const std::string text = ctx->INTEIRO_LITERAL()->getText();
      if (text == "2147483648") unsupported(ctx, "positive integer overflow");
      return IRValue{Type::integer(), text};
    }
    if (ctx->REAL_LITERAL()) {
      double value = std::stod(ctx->REAL_LITERAL()->getText());
      std::uint64_t bits = 0;
      std::memcpy(&bits, &value, sizeof(bits));
      std::ostringstream hex;
      hex << "0x" << std::uppercase << std::hex << std::setw(16)
          << std::setfill('0') << bits;
      return IRValue{Type::real(), hex.str()};
    }
    if (ctx->VERDADEIRO()) return IRValue{Type::logical(), "1"};
    if (ctx->FALSO()) return IRValue{Type::logical(), "0"};
    if (ctx->TEXTO_LITERAL())
      return stringValue(decodeText(ctx->TEXTO_LITERAL()->getText()));
    if (ctx->construcaoRegistro()) {
      auto* construction = ctx->construcaoRegistro();
      auto found = recordTypes.find(construction->ID()->getText());
      if (found == recordTypes.end())
        unsupported(ctx, "unknown record construction");
      const Type& record = found->second;
      std::map<std::string, IRValue> fieldValues;
      for (auto* field : construction->campoConstruido())
        fieldValues.emplace(field->ID()->getText(), value(field->expressao()));
      std::string aggregate = "undef";
      for (std::size_t i = 0; i < record.record->fields.size(); ++i) {
        const auto& [fieldName, fieldType] = record.record->fields[i];
        auto field = fieldValues.find(fieldName);
        if (field == fieldValues.end())
          unsupported(ctx, "missing record field");
        const std::string inserted = temp();
        emit(inserted + " = insertvalue " + llvmType(record) + " " + aggregate +
             ", " + llvmType(fieldType) + " " + field->second.operand + ", " +
             std::to_string(i));
        aggregate = inserted;
      }
      return IRValue{record, aggregate};
    }
    if (ctx->chamada()) {
      auto* call = ctx->chamada();
      return callFunction(call->nomeChamada()->getText(), callArguments(call),
                          ctx);
    }
    if (ctx->vetorLiteral()) {
      const auto elements = ctx->vetorLiteral()->expressao();
      if (elements.empty()) unsupported(ctx, "empty vector literal");
      IRValue first = value(elements[0]);
      Type vectorType = Type::vector(first.type, elements.size());
      std::string aggregate = "undef";
      for (std::size_t i = 0; i < elements.size(); ++i) {
        IRValue element = i == 0 ? first : value(elements[i]);
        if (element.type != first.type)
          unsupported(ctx, "mixed vector literal");
        const std::string inserted = temp();
        emit(inserted + " = insertvalue " + llvmType(vectorType) + " " +
             aggregate + ", " + llvmType(first.type) + " " + element.operand +
             ", " + std::to_string(i));
        aggregate = inserted;
      }
      return IRValue{vectorType, aggregate};
    }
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
