#include <cassert>
#include <stdexcept>
#include <string>
#include <vector>

#include "SymbolTable.h"

int main() {
  const Type integer = Type::integer();
  const Type real = Type::real();
  assert(integer != real);
  assert(integer.name() == "inteiro");
  assert(Type::vector(integer, 3) != Type::vector(integer, 2));
  assert(Type::vector(integer, 3) == Type::vector(Type::integer(), 3));

  bool rejectedEmptyVector = false;
  try {
    (void)Type::vector(integer, 0);
  } catch (const std::invalid_argument&) {
    rejectedEmptyVector = true;
  }
  assert(rejectedEmptyVector);

  auto first = defineRecord("PontoA", {{"x", real}});
  auto second = defineRecord("PontoB", {{"x", real}});
  assert(Type::namedRecord(first) != Type::namedRecord(second));
  assert(Type::namedRecord(first) ==
         Type::namedRecord(defineRecord("PontoA", {{"outro", integer}})));
  assert(Type::namedRecord(first).field("x") != nullptr);
  assert(Type::namedRecord(first).field("y") == nullptr);

  bool rejectedDuplicateField = false;
  try {
    (void)defineRecord("Duplicado", {{"x", integer}, {"x", real}});
  } catch (const std::invalid_argument&) {
    rejectedDuplicateField = true;
  }
  assert(rejectedDuplicateField);

  SymbolTable symbols;
  assert(symbols.declare("valor", {integer, false, true, 1}));
  assert(!symbols.declare("valor", {real, false, true, 2}));
  assert(symbols.findVariable("valor")->type == integer);
  assert(symbols.declareFunction("calcular", {{real, integer}, real, 4}));
  assert(symbols.findFunction("calcular")->parameters.size() == 2);

  symbols.enterScope();
  assert(symbols.declare("valor", {real, true, false, 5}));
  assert(symbols.findVariable("valor")->type == real);
  assert(symbols.findVariable("valor")->immutable);
  assert(symbols.findInCurrentScope("valor") != nullptr);
  symbols.leaveScope();
  assert(symbols.findVariable("valor")->type == integer);
  assert(symbols.findInCurrentScope("valor")->global);
  assert(symbols.findVariable("ausente") == nullptr);

  bool rejectedGlobalExit = false;
  try {
    symbols.leaveScope();
  } catch (const std::logic_error&) {
    rejectedGlobalExit = true;
  }
  assert(rejectedGlobalExit);
}
