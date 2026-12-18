# dunder-libc

A C standard library (C11/C17 + core POSIX) implementation written in [Dunder](https://github.com/Mik-pe/dunder) (`.ddr`), with zero Dunder heap allocation across C ABI paths.

## Status & Verified Metrics

Verified with Dunder `2.8.0` (manifest targets `dunder = "2.7"`+; cross-checks clean on `arm64-macos`, `arm64-linux`, and `x86_64-linux`):

| Artifact / Suite | Result |
| --- | --- |
| Prefixed static archive (`build/libdunder_libc.a`) | **575** exported `dlibc_*` symbols (377 KB on `arm64-macos`, 573 KB on `arm64-linux`) |
| Shared library (`build/libdunder_libc.dylib`) | 352 KB on `arm64-macos`, 0 unresolved symbols |
| Unprefixed static archive (`build/libdunder_libc_std.a`, `--std`) | **692** exported symbols (397 KB on `arm64-macos`) |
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

## Performance

All optimizations are pure Dunder — **zero hand-rolled SIMD or assembly**. Median of 5 runs (`CLOCK_MONOTONIC`, `clang -O2`) on Apple M5 comparing `dunder-libc` against macOS `arm64` `libSystem` and Linux `arm64` `glibc 2.36` (ratio = `dlibc / host`; `< 1.00x` means `dunder-libc` is faster):

| Benchmark | macOS `dlibc` (Before → After) | macOS Ratio (B → A) | Linux `dlibc` (Before → After) | Linux Ratio (B → A) |
| --- | ---: | ---: | ---: | ---: |
| `memcpy` 4 KB | 157.6 → **78.2 ns** (52.4 GB/s) | 3.65x → **1.81x** | 128.4 → **63.1 ns** (64.9 GB/s) | 4.32x → **2.10x** |
| `memcpy` 1 MB | 32.9 → **18.0 µs** (58.2 GB/s) | 2.73x → **1.61x** | 32.0 → **19.2 µs** (54.7 GB/s) | 2.00x → **1.20x** |
| `memmove` 64 KB | 1.82 → **1.10 µs** (59.4 GB/s) | 3.84x → **2.33x** | 1.82 → **1.17 µs** (56.2 GB/s) | 3.91x → **2.40x** |
| `memset` 1 MB | 28.9 → **14.6 µs** (72.0 GB/s) | 2.40x → **1.18x** | 30.9 → **16.4 µs** (64.1 GB/s) | 2.70x → **1.41x** |
| `memcmp` 4 KB | 139.5 → **82.0 ns** (49.9 GB/s) | 1.82x → **1.10x** | 160.9 → **87.5 ns** (46.8 GB/s) | 3.76x → **2.08x** |
| `strlen` 4 KB | 162.2 → **130.2 ns** (31.5 GB/s) | 2.40x → **1.92x** | 177.3 → **146.6 ns** (27.9 GB/s) | 3.85x → **3.56x** |
| `memchr` 4 KB (end) | 236.1 → **111.9 ns** (36.6 GB/s) | 3.21x → **1.52x** | 250.2 → **122.0 ns** (33.6 GB/s) | 4.97x → **2.28x** |
| `strstr` 4 KB (end) | 3.89 µs → **321.8 ns** | 4.26x → **0.35x** | 4.24 µs → **350.7 ns** | 62.49x → **4.76x** |
| `strstr` 4 KB (periodic) | 3.81 → **2.61 µs** | 0.23x → **0.17x** | 4.30 → **2.87 µs** | 1.71x → **1.10x** |
| `malloc+free` 32 B | 41.2 → **19.0 ns** | 4.54x → **2.06x** | 52.8 → **24.2 ns** | 8.32x → **3.68x** |
| `alloc` mixed 16 B–4 KB | 71.9 → **42.7 ns** | 4.15x → **2.38x** | 78.0 → **43.3 ns** | 2.34x → **1.38x** |
| `calloc+free` 4 KB | 70.5 → 82.7 ns | 1.36x → 1.60x | 80.6 → 96.4 ns | 1.94x → 3.77x |
| `alloc` large 256 KB | 2.94 µs → **23.0 ns** | 41.39x → **0.26x** | 2.61 µs → **17.0 ns** | 284.55x → **1.83x** |
| `sin` / `cos` | 5.2 → **4.6 ns** / 5.3 → **4.8 ns** | 2.86x / 2.61x | 5.4 → **4.8 ns** / 5.4 → **4.9 ns** | 1.66x / 1.74x |
| `exp` / `log` | 4.8 → **3.0 ns** / 4.4 → **3.1 ns** | 2.07x / 2.00x | 5.0 → **3.0 ns** / 4.7 → **3.1 ns** | 2.75x / 2.12x |
| `pow` | 42.2 → **6.9 ns** | 10.87x → **1.74x** | 42.7 → **6.9 ns** | 14.24x → **2.19x** |
| `atan2` / `tgamma` | 8.7 → **4.8 ns** / 362.2 → **12.6 ns** | **1.26x** / **1.77x** | 9.2 → **4.9 ns** / 366.9 → **13.0 ns** | **1.16x** / **1.05x** |
| `strtol` (varied+endptr) | 26.7 → **17.3 ns** | 2.62x → **1.24x** | 22.5 → **11.0 ns** | 2.60x → **1.25x** |
| `strtod` (8-digit fast) | 31.9 → **29.3 ns** | 3.05x → **2.84x** | 27.9 → **27.5 ns** | 0.98x → **1.06x** |
| `strtod` (18-digit) | 8.30 µs → **67.5 ns** | 538.35x → **4.57x** | 8.32 µs → **67.8 ns** | 178.51x → **1.48x** |
| `qsort` 10k rand | 1.57 ms → **331 µs** | 4.79x → **1.06x** | 1.57 ms → **296 µs** | 4.52x → **0.85x** |
| `qsort` 10k sorted | 4.47 ms → **6.95 µs** | 252.45x → **0.39x** | 4.49 ms → **6.81 µs** | 59.80x → **0.09x** |
| `qsort` 10k reversed | 4.03 ms → **8.00 µs** | 43.12x → **0.09x** | 4.02 ms → **7.94 µs** | 44.20x → **0.09x** |
| `bsearch` 10k | 53.5 → **47.6 ns** | 1.64x → **1.45x** | 53.8 → **49.1 ns** | 1.33x → **1.23x** |
| `snprintf` int+str | 86.6 → **69.6 ns** | 1.36x → **1.14x** | 89.9 → **73.3 ns** | 1.87x → **1.55x** |
| `snprintf` `%.6f` | 119.0 → **27.6 ns** | 2.18x → **0.50x** | 122.1 → **30.1 ns** | 1.58x → **0.39x** |
| `sscanf` int+str+f64 | 178.8 → **176.1 ns** | 2.20x → **2.19x** | 179.8 → 180.5 ns | 1.72x → 1.72x |
| `regexec` (match / no match) | 2.89 µs → **492.9 ns** / 4.02 µs → **385.4 ns** | **1.01x** / **0.74x** | 3.19 µs → **547.1 ns** / 3.87 µs → **404.9 ns** | 4.91x / 16.59x |
| `gmtime_r` / `strftime` | 10.6 → 11.1 ns / 47.4 → 48.2 ns | **0.36x** / **0.21x** | 11.1 → 11.2 ns / 49.7 → 48.4 ns | **0.89x** / 1.49x |

Notes:
- `sqrt` measures **0.9 ns** (macOS, `1.89x`) and **1.4 ns** (Linux, `2.51x`) vs **0.5 ns** host because Clang inlines `fsqrt` at the call site whereas `dlibc_sqrt` pays the `@export` prologue.
- `calloc+free` 4 KB rose slightly (70.5 → 82.7 ns macOS, 80.6 → 96.4 ns Linux) because 4 KB allocations now reuse arena blocks cleared with `fast_mem_zero` instead of receiving fresh zeroed pages.
- Small fixed-size `memcpy`/`memset` 64 B host timings reflect Clang-inlined NEON instructions (`5.9`/`3.2 ns` macOS and `3.3`/`3.3 ns` Linux for `dlibc`).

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
