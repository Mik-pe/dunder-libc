#ifndef _DUNDER_LIBC_STRINGS_H
#define _DUNDER_LIBC_STRINGS_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void  bzero(void *s, size_t n);
void  bcopy(const void *src, void *dst, size_t n);
int   bcmp(const void *s1, const void *s2, size_t n);
char *index(const char *s, int c);
char *rindex(const char *s, int c);
int   strcasecmp(const char *s1, const char *s2);
int   strncasecmp(const char *s1, const char *s2, size_t n);
int   ffs(int i);
int   ffsl(long i);
int   ffsll(long long i);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_STRINGS_H */
