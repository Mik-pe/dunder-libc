# dunder-libc

A C standard library (C11/C17 + core POSIX) implementation written in [Dunder](https://github.com/Mik-pe/dunder) (`.ddr`), with zero Dunder heap allocation across C ABI paths.

## Status & Verified Metrics

Verified with Dunder `2.8.0` (manifest targets `dunder = "2.7"`+; cross-checks clean on `arm64-macos`, `arm64-linux`, and `x86_64-linux`):

| Artifact / Suite | Result |
| --- | --- |
| Prefixed static archive (`build/libdunder_libc.a`) | **575** exported `dlibc_*` symbols (345 KB on `arm64-macos`) |
| Shared library (`build/libdunder_libc.dylib`) | 320 KB on `arm64-macos`, 0 unresolved symbols |
| Unprefixed static archive (`build/libdunder_libc_std.a`, `--std`) | **692** exported symbols |
| Public headers (`include/`) | **44** headers (43 standard C11/C17 + core POSIX headers, plus `dunder_libc.h`) |
| Dunder unit tests (`dunder test --all`) | **46 passed, 0 failed** (6 test files) |
| C11 ABI oracle suite (`tools/test_c.sh`, `arm64-macos`) | **4,892 passed, 0 failed** |
| C11 ABI oracle suite (`tools/test_c.sh`, `arm64-linux`) | **4,892 passed, 0 failed** |

C11 oracle breakdown (identical on `arm64-macos` and `arm64-linux`):
`test_strings`: 4,294 · `test_stdlib`: 266 · `test_math`: 245 · `test_posix`: 44 · `test_stdio`: 43.

## Architecture

| Path | Responsibility |
| --- | --- |
| `src/types.ddr`, `src/errno.ddr` | `@repr(C)` ABI types, portable constants, and thread-safe `errno` storage |
| `src/os/{mod,linux,darwin}.ddr` | Unified OS layer: pure `sys.linux_syscall` on Linux (`arm64-linux`, `x86_64-linux`); `@link("c")` on Darwin (`arm64-macos`) |
| `src/alloc.ddr` | Custom 16-bin boundary-tag coalescing allocator backed by `mmap`/`munmap` |
| `src/string.ddr`, `src/ctype.ddr`, `src/wchar.ddr`, `src/locale.ddr` | Memory/string routines (including Crochemore-Perrin Two-Way `strstr`/`memmem`), `ctype`, UTF-8/wide-char, and `"C"`/`"POSIX"` locale |
| `src/stdlib.ddr`, `src/search.ddr`, `src/getopt.ddr` | Numeric parsing (`strtol`/`strtod`/hex floats), `qsort`/`bsearch`, PRNG, env, `atexit`, temp files, `hsearch`/`tsearch`, `getopt_long` |
| `src/math.ddr`, `src/complex.ddr`, `src/fenv.ddr` | Pure IEEE-754 `libm` (0 host `libm` imports), complex math, and `fenv` |
| `src/stdio.ddr`, `src/printf.ddr`, `src/scanf.ddr` | Buffered `FILE` streams and stack-allocated `BigDec` `printf`/`scanf` engines |
| `src/time.ddr`, `src/signal.ddr`, `src/posix.ddr`, `src/regex.ddr` | Time/date formatting, signals, POSIX file/dir/process APIs, `fnmatch`/`glob`, and Pike/Thompson NFA regex |
| `src/exports_prefixed.ddr`, `src/exports_std.ddr` | Prefixed (`dlibc_*`) and unprefixed standard C ABI export layers |
| `shim/varargs.c`, `shim/setjmp_{arm64,x86_64}.S` | Minimal C/assembly shims for `va_list` trampolines and `setjmp`/`longjmp` |
| `include/` | 43 standard C11/C17 + core POSIX headers and `dunder_libc.h` |
| `tests/`, `examples/demo.ddr` | Dunder `@test` suites, C11 oracle tests (`tests/c/`), and standalone demo |

## Building

Requires Dunder `2.8.0` (or compatible `2.7`+), `clang`, `ar`, and POSIX `sh`.

```sh
# Prefixed archive (safe alongside host libc)
./tools/build.sh

# Prefixed archive + shared library (.dylib on macOS, .so on Linux)
./tools/build.sh --dylib

# Unprefixed standard C symbol archive (libdunder_libc_std.a)
./tools/build.sh --std

# Cross-build for another supported target
./tools/build.sh --target arm64-linux
./tools/build.sh --target x86_64-linux
```

## Testing

```sh
# Dunder unit tests
dunder test --all

# C11 ABI oracle tests against build/libdunder_libc.a
./tools/test_c.sh

# Standalone C11 tests against build/libdunder_libc_std.a
./tools/build.sh --std
./tools/test_c.sh --standalone
```

## Design Notes & Limitations

- **Allocator / host-libc coexistence**: Dunder library builds unconditionally import `calloc`/`free` from `"c"`. Prefixed `dlibc_*` mode (`build/libdunder_libc.a`) is the safe ABI when linking alongside host libc; avoid interposing host `calloc`/`free` recursively in `--std` mode.
- **Minimal C/asm shim**: Dunder does not currently support defining C variadic functions (`va_list`) or inline assembly, so `shim/varargs.c` forwards `va_list` calls to callback-driven `dlibc_*_va` entry points and `shim/setjmp_{arm64,x86_64}.S` implements `setjmp`/`longjmp`.
- **Platform syscalls**: Linux uses direct `sys.linux_syscall` calls; macOS/Darwin uses `@link("c")` because Apple mandates `libSystem`.
- **Target coverage**: Runtime oracle tests are verified on `arm64-macos` and `arm64-linux`. `x86_64-linux` cross-checks cleanly.
- **Known gaps**:
  - `dlibc_strtold` currently returns `f64` (double precision).
  - `dlibc_qsort_r` uses GNU / POSIX.1-2024 parameter order `(base, nmemb, size, compar, arg)`.
  - `dlibc_glob` does not yet merge `GLOB_APPEND`.
  - On ARM64, `FPCR` does not expose sticky `FPSR` exception flags for `fenv` exception operations (those return `-1` / `0`).

## License

MIT — see [LICENSE](LICENSE).
