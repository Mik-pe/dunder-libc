#ifndef _DUNDER_LIBC_WCHAR_H
#define _DUNDER_LIBC_WCHAR_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _DUNDER_LIBC_WINT_T_DEFINED
#define _DUNDER_LIBC_WINT_T_DEFINED
typedef int32_t wint_t;
#endif

#ifndef _DUNDER_LIBC_MBSTATE_T_DEFINED
#define _DUNDER_LIBC_MBSTATE_T_DEFINED
typedef struct {
    uint32_t count;
    uint32_t partial;
} mbstate_t;
#endif

#ifndef WEOF
#define WEOF ((wint_t)-1)
#endif

/* Multibyte <-> wide character conversions */
int    mbsinit(const mbstate_t *ps);
wint_t btowc(int c);
int    wctob(wint_t c);
size_t mbrlen(const char *restrict s, size_t n, mbstate_t *restrict ps);
size_t mbrtowc(wchar_t *restrict pwc, const char *restrict s, size_t n,
               mbstate_t *restrict ps);
size_t wcrtomb(char *restrict s, wchar_t wc, mbstate_t *restrict ps);
size_t mbsrtowcs(wchar_t *restrict dst, const char **restrict src, size_t len,
                 mbstate_t *restrict ps);
size_t wcsrtombs(char *restrict dst, const wchar_t **restrict src, size_t len,
                 mbstate_t *restrict ps);
size_t mbsnrtowcs(wchar_t *restrict dst, const char **restrict src, size_t nmc,
                  size_t len, mbstate_t *restrict ps);
size_t wcsnrtombs(char *restrict dst, const wchar_t **restrict src, size_t nwc,
                  size_t len, mbstate_t *restrict ps);

/* Wide string functions */
size_t   wcslen(const wchar_t *s);
size_t   wcsnlen(const wchar_t *s, size_t maxlen);
wchar_t *wcscpy(wchar_t *restrict dst, const wchar_t *restrict src);
wchar_t *wcsncpy(wchar_t *restrict dst, const wchar_t *restrict src, size_t n);
wchar_t *wcpcpy(wchar_t *restrict dst, const wchar_t *restrict src);
wchar_t *wcpncpy(wchar_t *restrict dst, const wchar_t *restrict src, size_t n);
wchar_t *wcscat(wchar_t *restrict dst, const wchar_t *restrict src);
wchar_t *wcsncat(wchar_t *restrict dst, const wchar_t *restrict src, size_t n);
int      wcscmp(const wchar_t *s1, const wchar_t *s2);
int      wcsncmp(const wchar_t *s1, const wchar_t *s2, size_t n);
int      wcscoll(const wchar_t *s1, const wchar_t *s2);
size_t   wcsxfrm(wchar_t *restrict dst, const wchar_t *restrict src, size_t n);
wchar_t *wcschr(const wchar_t *s, wchar_t c);
wchar_t *wcsrchr(const wchar_t *s, wchar_t c);
wchar_t *wcsstr(const wchar_t *haystack, const wchar_t *needle);
size_t   wcsspn(const wchar_t *s, const wchar_t *accept);
size_t   wcscspn(const wchar_t *s, const wchar_t *reject);
wchar_t *wcspbrk(const wchar_t *s, const wchar_t *accept);
wchar_t *wcstok(wchar_t *restrict str, const wchar_t *restrict delim,
                wchar_t **restrict ptr);

/* Wide memory functions */
wchar_t *wmemcpy(wchar_t *restrict dst, const wchar_t *restrict src, size_t n);
wchar_t *wmemmove(wchar_t *dst, const wchar_t *src, size_t n);
wchar_t *wmemset(wchar_t *dst, wchar_t c, size_t n);
int      wmemcmp(const wchar_t *s1, const wchar_t *s2, size_t n);
wchar_t *wmemchr(const wchar_t *s, wchar_t c, size_t n);

/* Wide numeric conversions */
long               wcstol(const wchar_t *restrict nptr, wchar_t **restrict endptr, int base);
unsigned long      wcstoul(const wchar_t *restrict nptr, wchar_t **restrict endptr, int base);
long long          wcstoll(const wchar_t *restrict nptr, wchar_t **restrict endptr, int base);
unsigned long long wcstoull(const wchar_t *restrict nptr, wchar_t **restrict endptr, int base);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_WCHAR_H */
