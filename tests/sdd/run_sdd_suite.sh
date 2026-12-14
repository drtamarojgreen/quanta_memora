#!/usr/bin/env bash
# Builds and runs the Quanta Memora SORREL SDD test suite (Linux / macOS / Windows Git Bash).
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
cd "$REPO_ROOT"

is_windows_shell() {
    case "$(uname -s 2>/dev/null || printf '')" in
        MINGW*|MSYS*|CYGWIN*) return 0 ;;
        *) [ "${OS:-}" = "Windows_NT" ] && return 0 || return 1 ;;
    esac
}

find_runner() {
    for cand in \
        "$REPO_ROOT/build/memora_sdd_tests" \
        "$REPO_ROOT/build/memora_sdd_tests.exe" \
        "$REPO_ROOT/build/Release/memora_sdd_tests" \
        "$REPO_ROOT/build/Release/memora_sdd_tests.exe" \
        "$REPO_ROOT/build/Debug/memora_sdd_tests" \
        "$REPO_ROOT/build/Debug/memora_sdd_tests.exe"; do
        if [ -f "$cand" ]; then
            printf '%s\n' "$cand"
            return 0
        fi
    done
    return 1
}

mkdir -p build
if [ ! -f build/CMakeCache.txt ] && is_windows_shell && ! command -v cl >/dev/null 2>&1 && command -v mingw32-make >/dev/null 2>&1; then
    cmake -S . -B build -G "MinGW Makefiles"
else
    cmake -S . -B build
fi
cmake --build build --target memora_sdd_tests --parallel || cmake --build build --target memora_sdd_tests

RUNNER="$(find_runner)" || {
    echo "Error: memora_sdd_tests binary not found in build/." >&2
    exit 1
}

bash tests/sdd/selftest/run_selftest.sh "$RUNNER"
"$RUNNER" tests/sdd/facts/tissdb.facts tests/sdd/facts/templates.facts
echo "MEMORA SDD SUITE PASSED"
