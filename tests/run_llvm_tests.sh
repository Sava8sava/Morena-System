#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
build_dir="$(mktemp -d)"
trap 'rm -rf "$build_dir"' EXIT
python="${PYTHON:-$HOME/.venvs/morena-system/bin/python}"
if [ ! -x "$python" ]; then
  python=python3
fi
"$python" -c 'import llvmlite.binding' || {
  echo "llvmlite is required; set PYTHON to its interpreter" >&2
  exit 1
}

g++ -std=c++17 \
  -I"$root/src" \
  -I"$root/generated" \
  -I"${ANTLR4_INCLUDE_DIR:-/usr/include/antlr4-runtime}" \
  "$root/tests/llvm/ir_test.cpp" \
  "$root/generated/LangLexer.cpp" \
  "$root/generated/LangParser.cpp" \
  -lantlr4-runtime \
  -o "$build_dir/ir_test"

for source in "$root"/tests/llvm/accepted/*.ms; do
  name="${source##*/}"
  name="${name%.ms}"
  "$build_dir/ir_test" < "$source" > "$build_dir/$name.ll"
  "$python" "$root/tools/ll2bin.py" "$build_dir/$name.ll" "$build_dir/$name"
  if [ -f "$root/tests/llvm/expected/$name.in" ]; then
    "$build_dir/$name" < "$root/tests/llvm/expected/$name.in" > "$build_dir/$name.out"
  else
    "$build_dir/$name" > "$build_dir/$name.out"
  fi
  if ! diff -u "$root/tests/llvm/expected/$name.out" "$build_dir/$name.out"; then
    echo "FAIL: output mismatch for $name" >&2
    exit 1
  fi
  echo "ok compiled and ran: $name"
done

for source in "$root"/tests/llvm/rejected_at_runtime/*.ms; do
  name="${source##*/}"
  name="${name%.ms}"
  "$build_dir/ir_test" < "$source" > "$build_dir/$name.ll"
  "$python" "$root/tools/ll2bin.py" "$build_dir/$name.ll" "$build_dir/$name"
  status=0
  if [ -f "$root/tests/llvm/expected/$name.in" ]; then
    "$build_dir/$name" < "$root/tests/llvm/expected/$name.in" > "$build_dir/$name.out" 2> "$build_dir/$name.err" || status=$?
  else
    "$build_dir/$name" < /dev/null > "$build_dir/$name.out" 2> "$build_dir/$name.err" || status=$?
  fi
  if [ "$status" -ne 1 ] ||
     [ -s "$build_dir/$name.out" ] ||
     ! diff -u "$root/tests/llvm/expected/$name.err" "$build_dir/$name.err"; then
    echo "FAIL: expected runtime diagnostic and exit 1 for $name" >&2
    exit 1
  fi
  echo "ok runtime check: $name"
done
