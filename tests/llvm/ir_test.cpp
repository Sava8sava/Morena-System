#include <iostream>

#include "IRGenerator.h"
#include "LangLexer.h"
#include "LangParser.h"
#include "antlr4-runtime.h"
#include "semanticAnalyzer.h"

class SyntaxErrorCounter : public antlr4::BaseErrorListener {
 public:
  size_t count = 0;
  void syntaxError(antlr4::Recognizer*, antlr4::Token*, size_t line,
                   size_t, const std::string& message,
                   std::exception_ptr) override {
    ++count;
    std::cerr << "syntax error at line " << line << ": " << message << '\n';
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
    SemanticAnalyzer semantic;
    semantic.analyze(tree);
    IRGenerator generator;
    std::cout << generator.generate(tree);
  } catch (const SemanticError& error) {
    std::cerr << "semantic error at line " << error.line << ": "
              << error.what() << '\n';
    return 2;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 3;
  }
}
