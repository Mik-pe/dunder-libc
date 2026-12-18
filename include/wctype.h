#ifndef _DUNDER_LIBC_WCTYPE_H
#define _DUNDER_LIBC_WCTYPE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _DUNDER_LIBC_WINT_T_DEFINED
#define _DUNDER_LIBC_WINT_T_DEFINED
typedef int32_t wint_t;
#endif

#ifndef WEOF
#define WEOF ((wint_t)-1)
#endif

typedef uint32_t wctype_t;
typedef uint32_t wctrans_t;

int iswalnum(wint_t wc);
int iswalpha(wint_t wc);
int iswblank(wint_t wc);
int iswcntrl(wint_t wc);
int iswdigit(wint_t wc);
int iswgraph(wint_t wc);
int iswlower(wint_t wc);
int iswprint(wint_t wc);
int iswpunct(wint_t wc);
int iswspace(wint_t wc);
int iswupper(wint_t wc);
int iswxdigit(wint_t wc);

wint_t    towlower(wint_t wc);
wint_t    towupper(wint_t wc);
wctype_t  wctype(const char *property);
int       iswctype(wint_t wc, wctype_t desc);
wctrans_t wctrans(const char *charclass);
wint_t    towctrans(wint_t wc, wctrans_t desc);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_WCTYPE_H */
