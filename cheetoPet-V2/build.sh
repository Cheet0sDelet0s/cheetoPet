#!/bin/bash

set -e

usage() {
  cat <<'EOF'
Usage: ./build.sh [--check|--build-only|-h|--help]

  (no option)   Build and run the PC application.
  --check       Build only; do not run the application.
  --build-only  Alias for --check.
  -h, --help    Show this help.

Set BUILD_JOBS to override the number of parallel build jobs (default: CPU count).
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

jobs="${BUILD_JOBS:-}"
if [ -z "$jobs" ]; then
  jobs="$(nproc 2>/dev/null || getconf _NPROCESSORS_ONLN 2>/dev/null || printf 1)"
fi

make -j "$jobs" cheetoPet-V2

echo "build successful"

if [ "$build_only" = false ]; then
  echo "running program"
  ./cheetoPet-V2
fi
