#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"

CC=${CC:-clang}
BUILD_DIR="$ROOT/build"
LIB="$BUILD_DIR/libdunder_libc.a"
STANDALONE=0
TESTS=""

while [ $# -gt 0 ]; do
    case "$1" in
        --standalone)
            STANDALONE=1
            LIB="$BUILD_DIR/libdunder_libc_std.a"
            ;;
        --lib)
            shift
            if [ $# -eq 0 ]; then
                echo "error: --lib requires a path" >&2
                exit 1
            fi
            LIB="$1"
            ;;
        -h|--help)
            echo "Usage: tools/test_c.sh [--standalone] [--lib <path>] [test.c ...]"
            exit 0
            ;;
        *)
            TESTS="$TESTS $1"
            ;;
    esac
    shift
done

if [ ! -f "$LIB" ]; then
    echo "error: library not found: $LIB (run tools/build.sh first)" >&2
    exit 1
fi

if [ -z "$TESTS" ]; then
    for f in tests/c/*.c; do
        [ -f "$f" ] || continue
        TESTS="$TESTS $f"
    done
fi

if [ -z "$TESTS" ]; then
    echo "No C ABI tests found under tests/c/"
    exit 0
fi

mkdir -p "$BUILD_DIR"

PASS=0
FAIL=0
for src in $TESTS; do
    name=$(basename "$src" .c)
    bin="$BUILD_DIR/test_c_${name}"
    echo "==> Compiling $src"
    if [ "$STANDALONE" -eq 1 ]; then
        "$CC" -Wall -Wextra -Werror -std=c11 -O1 -ffreestanding -nostdinc \
            -isystem "$ROOT/include" "$src" "$LIB" -o "$bin"
    else
        "$CC" -Wall -Wextra -Werror -std=c11 -O1 -idirafter "$ROOT/include" \
            "$src" "$LIB" -o "$bin"
    fi
    echo "==> Running $name"
    if "$bin"; then
        PASS=$((PASS + 1))
    else
        echo "FAIL: $name" >&2
        FAIL=$((FAIL + 1))
    fi
done

echo "==> C ABI tests: $PASS passed, $FAIL failed"
[ "$FAIL" -eq 0 ]
