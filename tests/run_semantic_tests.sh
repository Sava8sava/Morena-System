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
echo "ok semantic type and scope tests"
