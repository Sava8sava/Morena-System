#pragma once

#include <map>
#include <string>
#include <utility>
#include <vector>

#include "Types.h"

struct VariableSymbol {
  Type type;
  bool immutable = false;
  bool global = false;
  std::size_t declarationLine = 0;
  bool read = false;
  bool parameter = false;
};

struct FunctionSymbol {
  std::vector<Type> parameters;
  Type result = Type::nothing();
  std::size_t declarationLine = 0;
};

class SymbolTable {
  std::vector<std::map<std::string, VariableSymbol>> scopes{1};
  std::map<std::string, FunctionSymbol> functions;

 public:
  void enterScope() { scopes.emplace_back(); }

  void leaveScope() {
    if (scopes.size() == 1) throw std::logic_error("cannot leave global scope");
    scopes.pop_back();
  }

  bool declare(const std::string& name, VariableSymbol symbol) {
    return scopes.back().emplace(name, std::move(symbol)).second;
  }

  VariableSymbol* findVariable(const std::string& name) {
    for (auto scope = scopes.rbegin(); scope != scopes.rend(); ++scope) {
      auto found = scope->find(name);
      if (found != scope->end()) return &found->second;
    }
    return nullptr;
  }

  const VariableSymbol* findVariable(const std::string& name) const {
    for (auto scope = scopes.rbegin(); scope != scopes.rend(); ++scope) {
      auto found = scope->find(name);
      if (found != scope->end()) return &found->second;
    }
    return nullptr;
  }

  VariableSymbol* findInCurrentScope(const std::string& name) {
    auto found = scopes.back().find(name);
    return found == scopes.back().end() ? nullptr : &found->second;
  }

  const VariableSymbol* findInCurrentScope(const std::string& name) const {
    auto found = scopes.back().find(name);
    return found == scopes.back().end() ? nullptr : &found->second;
  }

  bool declareFunction(const std::string& name, FunctionSymbol function) {
    return functions.emplace(name, std::move(function)).second;
  }

  const FunctionSymbol* findFunction(const std::string& name) const {
    auto found = functions.find(name);
    return found == functions.end() ? nullptr : &found->second;
  }

  void markRead(const std::string& name) {
    if (auto* symbol = findVariable(name)) symbol->read = true;
  }
};
