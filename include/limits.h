#ifndef _DUNDER_LIBC_LIMITS_H
#define _DUNDER_LIBC_LIMITS_H

#define CHAR_BIT   8
#define SCHAR_MIN  (-128)
#define SCHAR_MAX  127
#define UCHAR_MAX  255

#ifdef __CHAR_UNSIGNED__
#define CHAR_MIN   0
#define CHAR_MAX   UCHAR_MAX
#else
#define CHAR_MIN   SCHAR_MIN
#define CHAR_MAX   SCHAR_MAX
#endif

#define MB_LEN_MAX 4

#define SHRT_MIN   (-32767 - 1)
#define SHRT_MAX   32767
#define USHRT_MAX  65535

#define INT_MIN    (-2147483647 - 1)
#define INT_MAX    2147483647
#define UINT_MAX   4294967295U

#ifdef __LONG_MAX__
#define LONG_MAX   __LONG_MAX__
#else
#define LONG_MAX   9223372036854775807L
#endif
#define LONG_MIN   (-LONG_MAX - 1L)
#define ULONG_MAX  (2UL * LONG_MAX + 1UL)

#ifdef __LONG_LONG_MAX__
#define LLONG_MAX  __LONG_LONG_MAX__
#else
#define LLONG_MAX  9223372036854775807LL
#endif
#define LLONG_MIN  (-LLONG_MAX - 1LL)
#define ULLONG_MAX (2ULL * LLONG_MAX + 1ULL)

/* Core POSIX limits */
#define SSIZE_MAX  LONG_MAX
#if defined(__APPLE__)
#define PATH_MAX   1024
#define NAME_MAX   255
#define OPEN_MAX   10240
#define ARG_MAX    (1024 * 1024)
#define PIPE_BUF   512
#define LINE_MAX   2048
#else
#define PATH_MAX   4096
#define NAME_MAX   255
#define OPEN_MAX   1024
#define ARG_MAX    (2 * 1024 * 1024)
#define PIPE_BUF   4096
#define LINE_MAX   2048
#endif

#endif /* _DUNDER_LIBC_LIMITS_H */
