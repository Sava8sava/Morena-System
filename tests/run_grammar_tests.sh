#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
build_dir="$(mktemp -d)"
trap 'rm -rf "$build_dir"' EXIT
antlr_include="${ANTLR4_INCLUDE_DIR:-/usr/include/antlr4-runtime}"

g++ -std=c++17 \
  -I"$antlr_include" \
  -I"$root/generated" \
  "$root/tests/grammar/parser_test.cpp" \
  "$root/generated/LangLexer.cpp" \
  "$root/generated/LangParser.cpp" \
  -lantlr4-runtime \
  -o "$build_dir/parser_test"

for source in "$root"/tests/grammar/accepted/*.ms; do
  if "$build_dir/parser_test" < "$source"; then
    echo "ok accepted: ${source##*/}"
  else
    echo "FAIL: expected syntax acceptance: $source" >&2
    exit 1
  fi
done

for source in "$root"/tests/grammar/rejected/*.ms; do
  if "$build_dir/parser_test" < "$source"; then
    echo "FAIL: expected syntax rejection: $source" >&2
    exit 1
  else
    echo "ok rejected: ${source##*/}"
  fi
done
