#ifndef _DUNDER_LIBC_STDDEF_H
#define _DUNDER_LIBC_STDDEF_H

#ifndef __SIZE_TYPE__
#define __SIZE_TYPE__ unsigned long
#endif
#ifndef __PTRDIFF_TYPE__
#define __PTRDIFF_TYPE__ long
#endif
#ifndef __WCHAR_TYPE__
#define __WCHAR_TYPE__ int
#endif

typedef __SIZE_TYPE__ size_t;
typedef __PTRDIFF_TYPE__ ptrdiff_t;

#ifndef __cplusplus
#ifndef _DUNDER_LIBC_WCHAR_T_DEFINED
#define _DUNDER_LIBC_WCHAR_T_DEFINED
typedef __WCHAR_TYPE__ wchar_t;
#endif
#endif

#if (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L) || \
    (defined(__cplusplus) && __cplusplus >= 201103L)
typedef struct {
    long long __dlibc_max_align_ll __attribute__((__aligned__(__alignof__(long long))));
    long double __dlibc_max_align_ld __attribute__((__aligned__(__alignof__(long double))));
} max_align_t;
#endif

#undef NULL
#ifdef __cplusplus
#define NULL nullptr
#else
#define NULL ((void *)0)
#endif

#define offsetof(type, member) __builtin_offsetof(type, member)

#endif /* _DUNDER_LIBC_STDDEF_H */
