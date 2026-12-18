#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"

CC=${CC:-clang}
AR=${AR:-ar}
DUNDER=${DUNDER:-dunder}
BUILD_DIR="$ROOT/build"

BUILD_STD=0
BUILD_DYLIB=0
TARGET=""

while [ $# -gt 0 ]; do
    case "$1" in
        --std)
            BUILD_STD=1
            ;;
        --dylib)
            BUILD_DYLIB=1
            ;;
        --target)
            shift
            if [ $# -eq 0 ]; then
                echo "error: --target requires a value" >&2
                exit 1
            fi
            TARGET="$1"
            ;;
        -h|--help)
            echo "Usage: tools/build.sh [--std] [--dylib] [--target <triple>]"
            exit 0
            ;;
        *)
            echo "error: unknown option: $1" >&2
            exit 1
            ;;
    esac
    shift
done

mkdir -p "$BUILD_DIR"

OS=$(uname -s)
ARCH=$(uname -m)

if [ -n "$TARGET" ]; then
    case "$TARGET" in
        arm64-*|aarch64-*) ARCH="arm64" ;;
        x86_64-*)          ARCH="x86_64" ;;
        *)
            echo "error: unsupported target architecture: $TARGET" >&2
            exit 1
            ;;
    esac
    case "$TARGET" in
        *-macos*) OS="Darwin" ;;
        *-linux*) OS="Linux" ;;
        *)
            echo "error: unsupported target OS: $TARGET" >&2
            exit 1
            ;;
    esac
fi

case "$ARCH" in
    arm64|aarch64) SETJMP_SRC="shim/setjmp_arm64.S" ;;
    x86_64|amd64)  SETJMP_SRC="shim/setjmp_x86_64.S" ;;
    *)
        echo "error: unsupported architecture: $ARCH" >&2
        exit 1
        ;;
esac

if [ "$BUILD_STD" -eq 1 ]; then
    DUNDER_INPUT="src/exports_std.ddr"
    CORE_A="$BUILD_DIR/libdunder_libc_core_std.a"
    OUT_A="$BUILD_DIR/libdunder_libc_std.a"
    SHIM_DEFS="-DDLIBC_EXPORT_STD"
    DYLIB_BASE="libdunder_libc_std"
else
    DUNDER_INPUT=""
    CORE_A="$BUILD_DIR/libdunder_libc_core.a"
    OUT_A="$BUILD_DIR/libdunder_libc.a"
    SHIM_DEFS=""
    DYLIB_BASE="libdunder_libc"
fi

echo "==> Building Dunder static library ($CORE_A)"
if [ -n "$DUNDER_INPUT" ]; then
    if [ -n "$TARGET" ]; then
        "$DUNDER" build "$DUNDER_INPUT" --staticlib --target "$TARGET" -o "$CORE_A"
    else
        "$DUNDER" build "$DUNDER_INPUT" --staticlib -o "$CORE_A"
    fi
elif [ -n "$TARGET" ]; then
    "$DUNDER" build --staticlib --target "$TARGET" -o "$CORE_A"
else
    "$DUNDER" build --staticlib -o "$CORE_A"
fi

SHIM_OBJS=""
for src in shim/*.c; do
    [ -f "$src" ] || continue
    base=$(basename "$src" .c)
    obj="$BUILD_DIR/${base}.o"
    echo "==> Compiling $src"
    # shellcheck disable=SC2086
    "$CC" -Wall -Wextra -Werror -std=c11 -O2 -fPIC -ffreestanding -nostdinc \
        -isystem "$ROOT/include" $SHIM_DEFS -c "$src" -o "$obj"
    SHIM_OBJS="$SHIM_OBJS $obj"
done

SETJMP_OBJ="$BUILD_DIR/setjmp.o"
echo "==> Assembling $SETJMP_SRC"
# shellcheck disable=SC2086
"$CC" -Wall -Wextra -Werror -fPIC $SHIM_DEFS -c "$SETJMP_SRC" -o "$SETJMP_OBJ"
SHIM_OBJS="$SHIM_OBJS $SETJMP_OBJ"

echo "==> Archiving $OUT_A"
rm -f "$OUT_A"
if [ "$OS" = "Darwin" ] && command -v libtool >/dev/null 2>&1; then
    # shellcheck disable=SC2086
    libtool -static -o "$OUT_A" "$CORE_A" $SHIM_OBJS
else
    MERGE_DIR="$BUILD_DIR/.merge_objs"
    rm -rf "$MERGE_DIR"
    mkdir -p "$MERGE_DIR"
    (
        cd "$MERGE_DIR"
        "$AR" x "$CORE_A"
    )
    # shellcheck disable=SC2086
    "$AR" rcs "$OUT_A" "$MERGE_DIR"/*.o $SHIM_OBJS
    rm -rf "$MERGE_DIR"
fi

if [ "$BUILD_DYLIB" -eq 1 ]; then
    if [ "$OS" = "Darwin" ]; then
        OUT_DYLIB="$BUILD_DIR/${DYLIB_BASE}.dylib"
        echo "==> Linking $OUT_DYLIB"
        # shellcheck disable=SC2086
        "$CC" -dynamiclib -install_name "@rpath/${DYLIB_BASE}.dylib" \
            -Wl,-force_load,"$OUT_A" -o "$OUT_DYLIB"
    else
        OUT_DYLIB="$BUILD_DIR/${DYLIB_BASE}.so"
        echo "==> Linking $OUT_DYLIB"
        "$CC" -shared -Wl,--whole-archive "$OUT_A" -Wl,--no-whole-archive \
            -o "$OUT_DYLIB"
    fi
fi

echo "==> Built $OUT_A"
