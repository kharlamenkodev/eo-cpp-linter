#!/usr/bin/env bash
set -euo pipefail

PLUGIN=/opt/eo-cpp-linter/lib/EoTidyModule.so
DEFAULT_CHECKS="-*,eo-*"

usage() {
  cat <<'EOF'
EO C++ Linter container

Usage:
  docker run --rm -v "$PWD:/src" -w /src eo-cpp-linter:latest [clang-tidy args]

Examples:
  docker run --rm -v "$PWD:/src" -w /src eo-cpp-linter:latest -p build src/foo.cpp
  docker run --rm -v "$PWD:/src" -w /src eo-cpp-linter:latest --checks='-*,eo-final-or-abstract' src/foo.cpp -- -std=c++20

The container loads /opt/eo-cpp-linter/lib/EoTidyModule.so automatically.
If no --checks/-checks option is passed, it defaults to -checks=-*,eo-*.
EOF
}

case "${1:-}" in
  ""|-h|--help)
    usage
    exit 0
    ;;
  --version)
    clang-tidy-18 --version
    exit 0
    ;;
esac

has_checks=0
for arg in "$@"; do
  case "$arg" in
    --checks=*|-checks=*)
      has_checks=1
      ;;
  esac
done

args=(--load "$PLUGIN")
if [[ "$has_checks" -eq 0 ]]; then
  args+=(--checks="$DEFAULT_CHECKS")
fi

exec clang-tidy-18 "${args[@]}" "$@"
