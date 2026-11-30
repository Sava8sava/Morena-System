#include <iostream>

#include "LangLexer.h"
#include "LangParser.h"
#include "antlr4-runtime.h"
#include "semanticAnalyzer.h"

class SyntaxErrorCounter : public antlr4::BaseErrorListener {
 public:
  size_t count = 0;
  void syntaxError(antlr4::Recognizer*, antlr4::Token*, size_t, size_t,
                   const std::string&, std::exception_ptr) override {
    ++count;
  }
};

int main() {
  antlr4::ANTLRInputStream input(std::cin);
  LangLexer lexer(&input);
  SyntaxErrorCounter errors;
  lexer.removeErrorListeners();
  lexer.addErrorListener(&errors);
  antlr4::CommonTokenStream tokens(&lexer);
  LangParser parser(&tokens);
  parser.removeErrorListeners();
  parser.addErrorListener(&errors);
  auto* tree = parser.programa();
  if (errors.count || parser.getNumberOfSyntaxErrors()) return 2;

  try {
    SemanticAnalyzer analyzer;
    analyzer.analyze(tree);
  } catch (const SemanticError& error) {
    std::cerr << "line " << error.line << ": " << error.what() << '\n';
    return 1;
  }
  return 0;
}
