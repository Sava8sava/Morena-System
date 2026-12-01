cmake_minimum_required(VERSION 3.16)
project(MorenaSystem LANGUAGES CXX)

find_package(antlr4-runtime CONFIG REQUIRED)

add_executable(morena
  src/main.cpp
  generated/LangLexer.cpp
  generated/LangParser.cpp
  generated/LangBaseVisitor.cpp
  generated/LangVisitor.cpp
)
target_compile_features(morena PRIVATE cxx_std_17)
target_include_directories(morena PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/src"
  "${CMAKE_CURRENT_SOURCE_DIR}/generated"
  "${ANTLR4_INCLUDE_DIR}"
)
target_compile_definitions(morena PRIVATE
  MORENA_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)
target_link_libraries(morena PRIVATE antlr4_shared)
