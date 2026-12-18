#ifndef _DUNDER_LIBC_STDLIB_H
#define _DUNDER_LIBC_STDLIB_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#define RAND_MAX     0x7fffffff
#define MB_CUR_MAX   4

typedef struct {
    int quot;
    int rem;
} div_t;

typedef struct {
    long quot;
    long rem;
} ldiv_t;

typedef struct {
    long long quot;
    long long rem;
} lldiv_t;

/* Memory management */
void *malloc(size_t size);
void *calloc(size_t nmemb, size_t size);
void *realloc(void *ptr, size_t size);
void *reallocarray(void *ptr, size_t nmemb, size_t size);
void  free(void *ptr);
void *aligned_alloc(size_t alignment, size_t size);
int   posix_memalign(void **memptr, size_t alignment, size_t size);

/* Process control */
_Noreturn void abort(void);
_Noreturn void exit(int status);
_Noreturn void _Exit(int status);
_Noreturn void quick_exit(int status);
int  atexit(void (*func)(void));
int  at_quick_exit(void (*func)(void));
int  system(const char *command);

/* Environment */
char *getenv(const char *name);
int   setenv(const char *name, const char *value, int overwrite);
int   unsetenv(const char *name);
int   putenv(char *string);

/* String conversion */
double             atof(const char *nptr);
int                atoi(const char *nptr);
long               atol(const char *nptr);
long long          atoll(const char *nptr);
double             strtod(const char *restrict nptr, char **restrict endptr);
float              strtof(const char *restrict nptr, char **restrict endptr);
long double        strtold(const char *restrict nptr, char **restrict endptr);
long               strtol(const char *restrict nptr, char **restrict endptr, int base);
unsigned long      strtoul(const char *restrict nptr, char **restrict endptr, int base);
long long          strtoll(const char *restrict nptr, char **restrict endptr, int base);
unsigned long long strtoull(const char *restrict nptr, char **restrict endptr, int base);

/* Pseudo-random sequence generation */
int  rand(void);
void srand(unsigned int seed);
int  rand_r(unsigned int *seedp);

/* Searching and sorting */
void *bsearch(const void *key, const void *base, size_t nmemb, size_t size,
              int (*compar)(const void *, const void *));
void  qsort(void *base, size_t nmemb, size_t size,
            int (*compar)(const void *, const void *));

/* Integer arithmetic */
int       abs(int j);
long      labs(long j);
long long llabs(long long j);
div_t     div(int numer, int denom);
ldiv_t    ldiv(long numer, long denom);
lldiv_t   lldiv(long long numer, long long denom);

/* Multibyte / wide character conversion */
int    mblen(const char *s, size_t n);
int    mbtowc(wchar_t *restrict pwc, const char *restrict s, size_t n);
int    wctomb(char *s, wchar_t wc);
size_t mbstowcs(wchar_t *restrict dst, const char *restrict src, size_t n);
size_t wcstombs(char *restrict dst, const wchar_t *restrict src, size_t n);

/* Temporary files & paths */
int   mkstemp(char *tmpl);
char *mkdtemp(char *tmpl);
char *realpath(const char *restrict path, char *restrict resolved_path);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_STDLIB_H */
