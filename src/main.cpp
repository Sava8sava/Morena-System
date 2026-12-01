#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>

#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "IRGenerator.h"
#include "LangLexer.h"
#include "LangParser.h"
#include "antlr4-runtime.h"
#include "semanticAnalyzer.h"

#ifndef MORENA_SOURCE_DIR
#define MORENA_SOURCE_DIR "."
#endif

class DiagnosticListener : public antlr4::BaseErrorListener {
 public:
  enum class Kind { Lexical, Syntax };
  Kind kind;
  std::string message;
  std::size_t line = 0;

  explicit DiagnosticListener(Kind errorKind) : kind(errorKind) {}

  void syntaxError(antlr4::Recognizer*, antlr4::Token*, std::size_t errorLine,
                   std::size_t, const std::string& error,
                   std::exception_ptr) override {
    if (!message.empty()) return;
    line = errorLine;
    message = error;
    if (kind == Kind::Lexical) {
      const std::string prefix = "token recognition error at: ";
      const std::size_t position = message.find(prefix);
      if (position != std::string::npos)
        message.replace(position, prefix.size(), "caractere invalido ");
    }
  }

  void print() const {
    std::cout << (kind == Kind::Lexical ? "erro lexico" : "erro sintatico")
              << " na linha " << line << ": " << message << '\n';
  }
};

static bool compileNative(const std::string& irPath,
                          const std::string& executable) {
  int errors[2];
  if (pipe(errors) != 0) {
    std::cout << "erro ao iniciar LLVM: " << std::strerror(errno) << '\n';
    return false;
  }
  const pid_t child = fork();
  if (child < 0) {
    close(errors[0]);
    close(errors[1]);
    std::cout << "erro ao iniciar LLVM: " << std::strerror(errno) << '\n';
    return false;
  }
  if (child == 0) {
    close(errors[0]);
    dup2(errors[1], STDERR_FILENO);
    close(errors[1]);
    const char* python = std::getenv("PYTHON");
    if (!python || !*python) python = "python3";
    const std::string script = std::string(MORENA_SOURCE_DIR) + "/tools/ll2bin.py";
    execlp(python, python, script.c_str(), irPath.c_str(), executable.c_str(),
           static_cast<char*>(nullptr));
    std::cerr << "python3 indisponivel: " << std::strerror(errno) << '\n';
    _exit(127);
  }

  close(errors[1]);
  std::string diagnostic;
  char buffer[1024];
  ssize_t count;
  while ((count = read(errors[0], buffer, sizeof(buffer))) > 0)
    diagnostic.append(buffer, static_cast<std::size_t>(count));
  close(errors[0]);
  int status = 0;
  waitpid(child, &status, 0);
  if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
    std::cout << "erro ao gerar executavel: "
              << (diagnostic.empty() ? "falha no backend LLVM" : diagnostic);
    if (diagnostic.empty() || diagnostic.back() != '\n') std::cout << '\n';
    return false;
  }
  return true;
}

int main(int argc, char** argv) {
  std::string executable = "morena.out";
  for (int i = 1; i < argc; ++i) {
    if (std::string(argv[i]) == "--help") {
      std::cout << "Uso: morena [-o executavel] < programa.ms\n";
      return 0;
    }
    if (std::string(argv[i]) == "-o" && i + 1 < argc) {
      executable = argv[++i];
    } else {
      std::cout << "uso: morena [-o executavel] < programa.ms\n";
      return 2;
    }
  }

  antlr4::ANTLRInputStream input(std::cin);
  LangLexer lexer(&input);
  DiagnosticListener lexical(DiagnosticListener::Kind::Lexical);
  lexer.removeErrorListeners();
  lexer.addErrorListener(&lexical);
  antlr4::CommonTokenStream tokens(&lexer);
  LangParser parser(&tokens);
  DiagnosticListener syntax(DiagnosticListener::Kind::Syntax);
  parser.removeErrorListeners();
  parser.addErrorListener(&syntax);
  LangParser::ProgramaContext* tree = parser.programa();
  if (!lexical.message.empty()) {
    lexical.print();
    return 1;
  }
  if (!syntax.message.empty() || parser.getNumberOfSyntaxErrors()) {
    if (!syntax.message.empty()) syntax.print();
    else std::cout << "erro sintatico na linha 1: entrada invalida\n";
    return 1;
  }

  std::string ir;
  try {
    SemanticAnalyzer semantic;
    semantic.analyze(tree);
    IRGenerator generator;
    ir = generator.generate(tree);
  } catch (const SemanticError& error) {
    std::cout << "erro semantico na linha " << error.line << ": "
              << error.what() << '\n';
    return 1;
  } catch (const std::exception& error) {
    std::cout << "erro de traducao: " << error.what() << '\n';
    return 1;
  }

  char path[] = "/tmp/morena-ir-XXXXXX";
  const int fd = mkstemp(path);
  if (fd < 0) {
    std::cout << "erro ao salvar LLVM IR: " << std::strerror(errno) << '\n';
    return 1;
  }
  close(fd);
  {
    std::ofstream file(path);
    file << ir;
    if (!file) {
      unlink(path);
      std::cout << "erro ao salvar LLVM IR\n";
      return 1;
    }
  }
  const bool compiled = compileNative(path, executable);
  unlink(path);
  if (!compiled) return 1;
  std::cout << ir;
}
