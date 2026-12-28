#!/bin/bash

set -e

usage() {
  cat <<'EOF'
Usage: ./build.sh [--check|--build-only|-h|--help]

  (no option)   Build and run the PC application.
  --check       Build only; do not run the application.
  --build-only  Alias for --check.
  -h, --help    Show this help.
EOF
}

case "${1:-}" in
  "" )
    build_only=false
    ;;
  --check|--build-only)
    build_only=true
    ;;
  -h|--help)
    usage
    exit 0
    ;;
  *)
    usage >&2
    exit 2
    ;;
esac

if [ "$#" -gt 1 ]; then
  usage >&2
  exit 2
fi

mapfile -t sources < <(find . -type f -name "*.cpp" -not -path "./disabled/*" | sort)

g++ -DPLATFORM_PC -std=c++20 -Wall -Wextra -pedantic \
  "${sources[@]}" -o cheetoPet-V2 $(sdl2-config --cflags --libs)

echo "build successful"

if [ "$build_only" = false ]; then
  echo "running program"
  ./cheetoPet-V2
fi
