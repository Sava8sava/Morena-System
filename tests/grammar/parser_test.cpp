#include <iostream>

#include "LangLexer.h"
#include "LangParser.h"
#include "antlr4-runtime.h"

class ErrorCounter : public antlr4::BaseErrorListener {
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
  ErrorCounter errors;
  lexer.removeErrorListeners();
  lexer.addErrorListener(&errors);

  antlr4::CommonTokenStream tokens(&lexer);
  LangParser parser(&tokens);
  parser.removeErrorListeners();
  parser.addErrorListener(&errors);
  parser.programa();

  return errors.count == 0 && parser.getNumberOfSyntaxErrors() == 0 ? 0 : 1;
}
