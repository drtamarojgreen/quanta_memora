#!/usr/bin/env sh
# ==============================================================================
# Quanta Memora - Cross-Platform TissDB Installer (Linux / macOS / WSL / Windows Git Bash)
#
# Installs TissDB from https://github.com/drtamarojgreen/quanta_tissu (tissdb/)
# into third_party/tissdb, optionally builds Quanta Memora via CMake, loads
# SQL/templates.sql into data/tissdb, and runs the test suites.
# ==============================================================================

set -eu

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
REPO_ROOT=$(CDPATH= cd -- "$SCRIPT_DIR/.." && pwd)

DEST_DIR="${REPO_ROOT}/third_party/tissdb"
REPO_URL="https://github.com/drtamarojgreen/quanta_tissu.git"
REPO_REF=""
SOURCE_DIR=""
SQL_FILE="${REPO_ROOT}/SQL/templates.sql"
DATA_DIR="${REPO_ROOT}/data/tissdb"
FORCE=0
DO_BUILD=0
LOAD_SQL=0
WITH_TESTS=0

usage() {
    cat <<EOF
Quanta Memora - TissDB Installer (Linux / macOS / Windows Git Bash)

Usage:
  sh scripts/install_tissdb.sh [OPTIONS]

Options:
  --dest DIR        Where to install TissDB sources (default: third_party/tissdb)
  --repo URL        Quanta Tissu git repository URL (default: ${REPO_URL})
  --ref REF         Optional git branch, tag, or commit SHA
  --source DIR      Copy tissdb from an existing local quanta_tissu or tissdb checkout
  --sql FILE        SQL script to load into TissDB (default: SQL/templates.sql)
  --data-dir DIR    TissDB database directory (default: data/tissdb)
  --force           Reinstall even if third_party/tissdb already exists
  --build           Configure and build Quanta Memora with CMake after installing TissDB
  --load-sql        Build memora_tissdb_loader (if needed) and load SQL script into TissDB
  --with-tests      Run CTest (unit tests + SORREL SDD harness selftest + SDD scenarios)
  -h, --help        Show this help message
EOF
}

is_windows_shell() {
    case "$(uname -s 2>/dev/null || printf '')" in
        MINGW*|MSYS*|CYGWIN*) return 0 ;;
        *)
            [ "${OS:-}" = "Windows_NT" ] && return 0
            return 1
            ;;
    esac
}

is_valid_tissdb() {
    [ -n "$1" ] &&
        [ -f "$1/storage/lsm_tree.h" ] &&
        [ -f "$1/query/parser.h" ] &&
        [ -f "$1/query/executor.h" ]
}

find_binary() {
    build_dir="$1"
    base_name="$2"
    for cand in \
        "${build_dir}/${base_name}" \
        "${build_dir}/${base_name}.exe" \
        "${build_dir}/Release/${base_name}" \
        "${build_dir}/Release/${base_name}.exe" \
        "${build_dir}/Debug/${base_name}" \
        "${build_dir}/Debug/${base_name}.exe"; do
        if [ -f "$cand" ]; then
            printf '%s\n' "$cand"
            return 0
        fi
    done
    return 1
}

while [ $# -gt 0 ]; do
    case "$1" in
        --dest) DEST_DIR="$2"; shift 2 ;;
        --dest=*) DEST_DIR="${1#--dest=}"; shift ;;
        --repo) REPO_URL="$2"; shift 2 ;;
        --repo=*) REPO_URL="${1#--repo=}"; shift ;;
        --ref) REPO_REF="$2"; shift 2 ;;
        --ref=*) REPO_REF="${1#--ref=}"; shift ;;
        --source) SOURCE_DIR="$2"; shift 2 ;;
        --source=*) SOURCE_DIR="${1#--source=}"; shift ;;
        --sql) SQL_FILE="$2"; shift 2 ;;
        --sql=*) SQL_FILE="${1#--sql=}"; shift ;;
        --data-dir) DATA_DIR="$2"; shift 2 ;;
        --data-dir=*) DATA_DIR="${1#--data-dir=}"; shift ;;
        --force) FORCE=1; shift ;;
        --build) DO_BUILD=1; shift ;;
        --load-sql) LOAD_SQL=1; shift ;;
        --with-tests) WITH_TESTS=1; DO_BUILD=1; shift ;;
        -h|--help) usage; exit 0 ;;
        *) printf 'Unknown option: %s\n' "$1" >&2; exit 1 ;;
    esac
done

echo "===================================================="
echo "        Quanta Memora - TissDB Installer            "
echo "===================================================="

if is_valid_tissdb "$DEST_DIR" && [ "$FORCE" -eq 0 ]; then
    echo "[ok] TissDB is already installed at ${DEST_DIR} (pass --force to reinstall)"
else
    mkdir -p "$(dirname -- "$DEST_DIR")"
    rm -rf "$DEST_DIR"

    if [ -n "$SOURCE_DIR" ]; then
        TISSDB_SRC="$SOURCE_DIR"
        if is_valid_tissdb "${SOURCE_DIR}/tissdb"; then
            TISSDB_SRC="${SOURCE_DIR}/tissdb"
        fi
        if ! is_valid_tissdb "$TISSDB_SRC"; then
            echo "[error] --source '${SOURCE_DIR}' does not contain valid TissDB sources." >&2
            exit 1
        fi
        echo "[1/4] Copying TissDB from local source: ${TISSDB_SRC}"
        cp -R "$TISSDB_SRC" "$DEST_DIR"
        echo "[ok] Installed TissDB to ${DEST_DIR}"
    else
        command -v git >/dev/null 2>&1 || { echo "[error] git is required to install TissDB." >&2; exit 1; }
        TMP_DIR=$(mktemp -d "${TMPDIR:-/tmp}/memora-tissdb.XXXXXX")
        trap 'rm -rf "$TMP_DIR"' EXIT INT TERM
        echo "[1/4] Fetching tissdb from ${REPO_URL}..."
        if [ -n "$REPO_REF" ]; then
            if git clone --depth 1 --filter=blob:none --sparse --branch "$REPO_REF" "$REPO_URL" "$TMP_DIR" 2>/dev/null; then
                git -C "$TMP_DIR" sparse-checkout set tissdb
            else
                rm -rf "$TMP_DIR"
                git clone --depth 1 --branch "$REPO_REF" "$REPO_URL" "$TMP_DIR"
            fi
        else
            if git clone --depth 1 --filter=blob:none --sparse "$REPO_URL" "$TMP_DIR" 2>/dev/null; then
                git -C "$TMP_DIR" sparse-checkout set tissdb
            else
                rm -rf "$TMP_DIR"
                git clone --depth 1 "$REPO_URL" "$TMP_DIR"
            fi
        fi

        if ! is_valid_tissdb "${TMP_DIR}/tissdb"; then
            echo "[error] Cloned repository did not contain tissdb/ sources." >&2
            exit 1
        fi
        cp -R "${TMP_DIR}/tissdb" "$DEST_DIR"
        echo "[ok] Installed TissDB to ${DEST_DIR}"
    fi
fi

if [ "$DO_BUILD" -eq 1 ] || [ "$LOAD_SQL" -eq 1 ] || [ "$WITH_TESTS" -eq 1 ]; then
    command -v cmake >/dev/null 2>&1 || { echo "[error] cmake is required to build Quanta Memora." >&2; exit 1; }
    BUILD_DIR="${REPO_ROOT}/build"
    echo "[2/4] Configuring and building Quanta Memora via CMake..."

    if [ ! -f "${BUILD_DIR}/CMakeCache.txt" ] && is_windows_shell && ! command -v cl >/dev/null 2>&1 && command -v mingw32-make >/dev/null 2>&1; then
        cmake -S "$REPO_ROOT" -B "$BUILD_DIR" -G "MinGW Makefiles" "-DMEMORA_TISSDB_DIR=${DEST_DIR}"
    else
        cmake -S "$REPO_ROOT" -B "$BUILD_DIR" "-DMEMORA_TISSDB_DIR=${DEST_DIR}"
    fi

    if [ "$DO_BUILD" -eq 1 ]; then
        cmake --build "$BUILD_DIR" --parallel || cmake --build "$BUILD_DIR"
        echo "[ok] Built all Quanta Memora targets in ${BUILD_DIR}"
    else
        cmake --build "$BUILD_DIR" --target memora_tissdb_loader --parallel || cmake --build "$BUILD_DIR" --target memora_tissdb_loader
    fi

    if [ "$LOAD_SQL" -eq 1 ]; then
        echo "[3/4] Loading SQL template script into TissDB..."
        LOADER_BIN=$(find_binary "$BUILD_DIR" "memora_tissdb_loader") || {
            echo "[error] memora_tissdb_loader binary was not found in ${BUILD_DIR}." >&2
            exit 1
        }
        "$LOADER_BIN" --sql "$SQL_FILE" --db-dir "$DATA_DIR" --verify
        echo "[ok] Loaded ${SQL_FILE} into TissDB (${DATA_DIR})"
    fi

    if [ "$WITH_TESTS" -eq 1 ]; then
        echo "[4/4] Running unit and SORREL SDD test suites..."
        ctest --test-dir "$BUILD_DIR" --output-on-failure
        echo "[ok] All test suites passed"
    fi
fi

echo "TissDB setup complete."
