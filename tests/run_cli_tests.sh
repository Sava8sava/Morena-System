#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
build_dir="$(mktemp -d)"
trap 'rm -rf "$build_dir"' EXIT
python="${PYTHON:-$HOME/.venvs/morena-system/bin/python}"
if [ ! -x "$python" ]; then python=python3; fi

cmake -S "$root" -B "$build_dir/build" >/dev/null
cmake --build "$build_dir/build" -j2 >/dev/null
compiler="$build_dir/build/morena"
source="$root/tests/llvm/accepted/native_functions.ms"
output="$build_dir/program"
PYTHON="$python" "$compiler" -o "$output" < "$source" > "$build_dir/program.ll"
grep -q 'define i32 @main()' "$build_dir/program.ll"
PYTHON="$python" "$output" < "$root/tests/llvm/expected/native_functions.in" \
  > "$build_dir/program.out"
diff -u "$root/tests/llvm/expected/native_functions.out" "$build_dir/program.out"
echo "ok CLI builds executable, prints LLVM IR, and runs with stdin"

for source in "$root"/examples/*/success.ms; do
  name="$(basename "$(dirname "$source")")"
  PYTHON="$python" "$compiler" -o "$build_dir/$name" < "$source" \
    > "$build_dir/$name.ll"
  "$build_dir/$name" > "$build_dir/$name.out"
  grep -q 'define i32 @main()' "$build_dir/$name.ll"
  echo "ok CLI example: $name"
done

check_error() {
  local file="$1"
  local diagnostic="$2"
  local output="$build_dir/should-not-exist"
  local status=0
  "$compiler" -o "$output" < "$file" > "$build_dir/error.out" || status=$?
  if [ "$status" -eq 0 ] || ! grep -q "$diagnostic" "$build_dir/error.out" ||
     [ -e "$output" ]; then
    echo "FAIL: expected $diagnostic for ${file##*/}" >&2
    cat "$build_dir/error.out" >&2
    exit 1
  fi
  echo "ok CLI rejects ${file##*/}"
}

check_error "$root/tests/grammar/rejected/invalid_character.ms" \
  "erro lexico na linha"
check_error "$root/tests/grammar/rejected/missing_semicolon.ms" \
  "erro sintatico na linha"
check_error "$root/tests/semantic/rejected/type_mismatch.ms" \
  "erro semantico na linha"
for source in "$root"/examples/*/error.ms; do
  check_error "$source" "erro semantico na linha"
done
