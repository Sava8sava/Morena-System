#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
build_dir="$(mktemp -d)"
trap 'rm -rf "$build_dir"' EXIT

g++ -std=c++17 -Wall -Wextra -Werror \
  -I"$root/src" \
  "$root/tests/semantic/type_environment_test.cpp" \
  -o "$build_dir/type_environment_test"
"$build_dir/type_environment_test"
echo "ok type and scope unit tests"

g++ -std=c++17 \
  -I"$root/src" \
  -I"$root/generated" \
  -I"${ANTLR4_INCLUDE_DIR:-/usr/include/antlr4-runtime}" \
  "$root/tests/semantic/semantic_test.cpp" \
  "$root/generated/LangLexer.cpp" \
  "$root/generated/LangParser.cpp" \
  -lantlr4-runtime \
  -o "$build_dir/semantic_test"

for source in "$root"/tests/semantic/accepted/*.ms; do
  if "$build_dir/semantic_test" < "$source"; then
    echo "ok accepted: ${source##*/}"
  else
    echo "FAIL: expected semantic acceptance: $source" >&2
    exit 1
  fi
done

for source in "$root"/tests/semantic/rejected/*.ms; do
  status=0
  "$build_dir/semantic_test" < "$source" || status=$?
  if [ "$status" -eq 1 ]; then
    echo "ok rejected: ${source##*/}"
  else
    echo "FAIL: expected semantic rejection: $source" >&2
    exit 1
  fi
done

status=0
vector_diagnostic="$("$build_dir/semantic_test" \
  < "$root/tests/semantic/rejected/vector_initializer_size_mismatch.ms" 2>&1)" ||
  status=$?
if [ "$status" -ne 1 ] ||
   [[ "$vector_diagnostic" != *"erro de vetor: tamanho declarado 4, mas o literal contém 3 elementos"* ]]; then
  echo "FAIL: expected a vector-size diagnostic" >&2
  echo "$vector_diagnostic" >&2
  exit 1
fi
echo "ok vector-size diagnostic"
