#ifndef _DUNDER_LIBC_H
#define _DUNDER_LIBC_H

/*
 * Prefixed dlibc_* C ABI for libdunder_libc.a.
 * Safe to include alongside host libc headers (e.g. via -idirafter include)
 * so ABI tests can compare dlibc_* directly against the host libc with zero
 * symbol collisions.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Varargs bridge ABI (shared with src/types.ddr and shim/varargs.c)
 * ========================================================================= */

enum {
    DLIBC_VA_I32      = 1,
    DLIBC_VA_I64      = 2,
    DLIBC_VA_U32      = 3,
    DLIBC_VA_U64      = 4,
    DLIBC_VA_F64      = 5,
    DLIBC_VA_PTR      = 6,
    DLIBC_VA_LONG_DBL = 7,
    DLIBC_VA_ISIZE    = 8,
    DLIBC_VA_USIZE    = 9,
    DLIBC_VA_CHAR_PTR = 10
};

typedef struct {
    uint64_t bits;
    uint32_t kind;
    uint32_t pad;
} dlibc_va_val;

typedef void    (*dlibc_va_next_fn)(void *ctx, uint32_t kind, dlibc_va_val *out);
typedef int32_t (*dlibc_write_fn)(void *ctx, const uint8_t *ptr, size_t len);
typedef int32_t (*dlibc_peek_fn)(void *ctx);
typedef int32_t (*dlibc_get_fn)(void *ctx);
typedef int32_t (*dlibc_unget_fn)(void *ctx, int32_t ch);

/* =========================================================================
 * Shared @repr(C) types (prefixed to avoid colliding with host libc)
 * ========================================================================= */

typedef int32_t  dlibc_wchar_t;
typedef int32_t  dlibc_wint_t;
typedef uint32_t dlibc_wctype_t;
typedef uint32_t dlibc_wctrans_t;
typedef uint16_t dlibc_char16_t;
typedef uint32_t dlibc_char32_t;
typedef int64_t  dlibc_off_t;
typedef int64_t  dlibc_fpos_t;
typedef int64_t  dlibc_time_t;
typedef int64_t  dlibc_clock_t;
typedef int32_t  dlibc_clockid_t;
typedef int32_t  dlibc_pid_t;
typedef uint32_t dlibc_uid_t;
typedef uint32_t dlibc_gid_t;
typedef uint32_t dlibc_mode_t;
typedef uint64_t dlibc_sigset_t;
typedef unsigned int dlibc_nfds_t;
typedef void (*dlibc_sighandler_t)(int32_t);

typedef struct dlibc_FILE dlibc_FILE;
typedef struct dlibc_DIR  dlibc_DIR;

typedef struct {
    uint32_t count;
    uint32_t partial;
} dlibc_mbstate_t;

typedef struct {
    int32_t quot;
    int32_t rem;
} dlibc_div_t;

typedef struct {
    int64_t quot;
    int64_t rem;
} dlibc_ldiv_t;

typedef struct {
    int64_t quot;
    int64_t rem;
} dlibc_lldiv_t;

typedef struct {
    int64_t quot;
    int64_t rem;
} dlibc_imaxdiv_t;

typedef struct {
    double re;
    double im;
} dlibc_complex;

typedef struct {
    float re;
    float im;
} dlibc_complexf;

typedef struct {
    uint64_t control;
    uint64_t status;
} dlibc_fenv_t;

typedef struct {
    int64_t tv_sec;
    int64_t tv_nsec;
} dlibc_timespec;

typedef struct {
    int64_t tv_sec;
#if defined(__APPLE__)
    int32_t tv_usec;
    int32_t pad;
#else
    int64_t tv_usec;
#endif
} dlibc_timeval;

typedef struct {
    int32_t tm_sec;
    int32_t tm_min;
    int32_t tm_hour;
    int32_t tm_mday;
    int32_t tm_mon;
    int32_t tm_year;
    int32_t tm_wday;
    int32_t tm_yday;
    int32_t tm_isdst;
    int64_t tm_gmtoff;
    const char *tm_zone;
} dlibc_tm;

typedef struct {
    char *decimal_point;
    char *thousands_sep;
    char *grouping;
    char *int_curr_symbol;
    char *currency_symbol;
    char *mon_decimal_point;
    char *mon_thousands_sep;
    char *mon_grouping;
    char *positive_sign;
    char *negative_sign;
    char  int_frac_digits;
    char  frac_digits;
    char  p_cs_precedes;
    char  p_sep_by_space;
    char  n_cs_precedes;
    char  n_sep_by_space;
    char  p_sign_posn;
    char  n_sign_posn;
    char  int_p_cs_precedes;
    char  int_p_sep_by_space;
    char  int_n_cs_precedes;
    char  int_n_sep_by_space;
    char  int_p_sign_posn;
    char  int_n_sign_posn;
} dlibc_lconv;

typedef struct {
    int32_t fd;
    int16_t events;
    int16_t revents;
} dlibc_pollfd;

struct dlibc_stat {
    uint64_t       st_dev;
    uint64_t       st_ino;
    uint32_t       st_mode;
    uint32_t       st_nlink;
    uint32_t       st_uid;
    uint32_t       st_gid;
    uint64_t       st_rdev;
    int64_t        st_size;
    int64_t        st_blksize;
    int64_t        st_blocks;
    dlibc_timespec st_atim;
    dlibc_timespec st_mtim;
    dlibc_timespec st_ctim;
};

typedef struct {
    uint64_t d_ino;
    int64_t  d_off;
    uint16_t d_reclen;
    uint8_t  d_type;
    uint8_t  d_pad;
    char     d_name[256];
} dlibc_dirent;

typedef struct {
    char *key;
    void *data;
} dlibc_ENTRY;

typedef struct {
    const char *name;
    int32_t     has_arg;
    int32_t    *flag;
    int32_t     val;
} dlibc_option;

typedef struct {
    size_t  gl_pathc;
    char  **gl_pathv;
    size_t  gl_offs;
} dlibc_glob_t;

typedef struct {
    size_t re_nsub;
    void  *internal;
} dlibc_regex_t;

typedef struct {
    ptrdiff_t rm_so;
    ptrdiff_t rm_eo;
} dlibc_regmatch_t;

struct dlibc_sigaction {
    dlibc_sighandler_t handler;
    dlibc_sigset_t     mask;
    int32_t            flags;
};

typedef struct __attribute__((__aligned__(16))) {
    uint64_t regs[32];
} dlibc_jmp_buf[1];

/* =========================================================================
 * errno
 * ========================================================================= */

int32_t *dlibc_errno_ptr(void);
int32_t  dlibc_get_errno(void);
void     dlibc_set_errno(int32_t err);

/* =========================================================================
 * ctype
 * ========================================================================= */

int32_t dlibc_isalnum(int32_t c);
int32_t dlibc_isalpha(int32_t c);
int32_t dlibc_isblank(int32_t c);
int32_t dlibc_iscntrl(int32_t c);
int32_t dlibc_isdigit(int32_t c);
int32_t dlibc_isgraph(int32_t c);
int32_t dlibc_islower(int32_t c);
int32_t dlibc_isprint(int32_t c);
int32_t dlibc_ispunct(int32_t c);
int32_t dlibc_isspace(int32_t c);
int32_t dlibc_isupper(int32_t c);
int32_t dlibc_isxdigit(int32_t c);
int32_t dlibc_isascii(int32_t c);
int32_t dlibc_tolower(int32_t c);
int32_t dlibc_toupper(int32_t c);
int32_t dlibc_toascii(int32_t c);

/* =========================================================================
 * string & strings
 * ========================================================================= */

void   *dlibc_memcpy(void *dst, const void *src, size_t n);
void   *dlibc_memmove(void *dst, const void *src, size_t n);
void   *dlibc_memset(void *dst, int32_t c, size_t n);
int32_t dlibc_memcmp(const void *s1, const void *s2, size_t n);
void   *dlibc_memchr(const void *s, int32_t c, size_t n);
void   *dlibc_memrchr(const void *s, int32_t c, size_t n);
void   *dlibc_memccpy(void *dst, const void *src, int32_t c, size_t n);
void   *dlibc_memmem(const void *haystack, size_t haystacklen,
                     const void *needle, size_t needlelen);
void    dlibc_explicit_bzero(void *s, size_t n);
void    dlibc_bzero(void *s, size_t n);
void    dlibc_bcopy(const void *src, void *dst, size_t n);
int32_t dlibc_bcmp(const void *s1, const void *s2, size_t n);

size_t  dlibc_strlen(const char *s);
size_t  dlibc_strnlen(const char *s, size_t maxlen);
char   *dlibc_strcpy(char *dst, const char *src);
char   *dlibc_strncpy(char *dst, const char *src, size_t n);
char   *dlibc_stpcpy(char *dst, const char *src);
char   *dlibc_stpncpy(char *dst, const char *src, size_t n);
size_t  dlibc_strlcpy(char *dst, const char *src, size_t size);
size_t  dlibc_strlcat(char *dst, const char *src, size_t size);
char   *dlibc_strcat(char *dst, const char *src);
char   *dlibc_strncat(char *dst, const char *src, size_t n);
int32_t dlibc_strcmp(const char *s1, const char *s2);
int32_t dlibc_strncmp(const char *s1, const char *s2, size_t n);
int32_t dlibc_strcoll(const char *s1, const char *s2);
size_t  dlibc_strxfrm(char *dst, const char *src, size_t n);
char   *dlibc_strchr(const char *s, int32_t c);
char   *dlibc_strchrnul(const char *s, int32_t c);
char   *dlibc_strrchr(const char *s, int32_t c);
char   *dlibc_index(const char *s, int32_t c);
char   *dlibc_rindex(const char *s, int32_t c);
char   *dlibc_strstr(const char *haystack, const char *needle);
char   *dlibc_strcasestr(const char *haystack, const char *needle);
char   *dlibc_strpbrk(const char *s, const char *accept);
size_t  dlibc_strspn(const char *s, const char *accept);
size_t  dlibc_strcspn(const char *s, const char *reject);
char   *dlibc_strsep(char **stringp, const char *delim);
char   *dlibc_strtok(char *str, const char *delim);
char   *dlibc_strtok_r(char *str, const char *delim, char **saveptr);
int32_t dlibc_strcasecmp(const char *s1, const char *s2);
int32_t dlibc_strncasecmp(const char *s1, const char *s2, size_t n);
int32_t dlibc_ffs(int32_t i);
int32_t dlibc_ffsl(int64_t i);
int32_t dlibc_ffsll(int64_t i);
char   *dlibc_strdup(const char *s);
char   *dlibc_strndup(const char *s, size_t n);
char   *dlibc_strerror(int32_t errnum);
int32_t dlibc_strerror_r(int32_t errnum, char *buf, size_t buflen);
char   *dlibc_strsignal(int32_t sig);

/* =========================================================================
 * wchar, wctype, uchar
 * ========================================================================= */

int32_t        dlibc_mblen(const char *s, size_t n);
int32_t        dlibc_mbtowc(dlibc_wchar_t *pwc, const char *s, size_t n);
int32_t        dlibc_wctomb(char *s, dlibc_wchar_t wc);
size_t         dlibc_mbstowcs(dlibc_wchar_t *dst, const char *src, size_t n);
size_t         dlibc_wcstombs(char *dst, const dlibc_wchar_t *src, size_t n);
int32_t        dlibc_mbsinit(const dlibc_mbstate_t *ps);
dlibc_wint_t   dlibc_btowc(int32_t c);
int32_t        dlibc_wctob(dlibc_wint_t c);
size_t         dlibc_mbrlen(const char *s, size_t n, dlibc_mbstate_t *ps);
size_t         dlibc_mbrtowc(dlibc_wchar_t *pwc, const char *s, size_t n, dlibc_mbstate_t *ps);
size_t         dlibc_wcrtomb(char *s, dlibc_wchar_t wc, dlibc_mbstate_t *ps);
size_t         dlibc_mbsrtowcs(dlibc_wchar_t *dst, const char **src, size_t len, dlibc_mbstate_t *ps);
size_t         dlibc_wcsrtombs(char *dst, const dlibc_wchar_t **src, size_t len, dlibc_mbstate_t *ps);
size_t         dlibc_mbsnrtowcs(dlibc_wchar_t *dst, const char **src, size_t nmc, size_t len, dlibc_mbstate_t *ps);
size_t         dlibc_wcsnrtombs(char *dst, const dlibc_wchar_t **src, size_t nwc, size_t len, dlibc_mbstate_t *ps);
size_t         dlibc_mbrtoc16(dlibc_char16_t *pc16, const char *s, size_t n, dlibc_mbstate_t *ps);
size_t         dlibc_c16rtomb(char *s, dlibc_char16_t c16, dlibc_mbstate_t *ps);
size_t         dlibc_mbrtoc32(dlibc_char32_t *pc32, const char *s, size_t n, dlibc_mbstate_t *ps);
size_t         dlibc_c32rtomb(char *s, dlibc_char32_t c32, dlibc_mbstate_t *ps);

size_t         dlibc_wcslen(const dlibc_wchar_t *s);
size_t         dlibc_wcsnlen(const dlibc_wchar_t *s, size_t maxlen);
dlibc_wchar_t *dlibc_wcscpy(dlibc_wchar_t *dst, const dlibc_wchar_t *src);
dlibc_wchar_t *dlibc_wcsncpy(dlibc_wchar_t *dst, const dlibc_wchar_t *src, size_t n);
dlibc_wchar_t *dlibc_wcpcpy(dlibc_wchar_t *dst, const dlibc_wchar_t *src);
dlibc_wchar_t *dlibc_wcpncpy(dlibc_wchar_t *dst, const dlibc_wchar_t *src, size_t n);
dlibc_wchar_t *dlibc_wcscat(dlibc_wchar_t *dst, const dlibc_wchar_t *src);
dlibc_wchar_t *dlibc_wcsncat(dlibc_wchar_t *dst, const dlibc_wchar_t *src, size_t n);
int32_t        dlibc_wcscmp(const dlibc_wchar_t *s1, const dlibc_wchar_t *s2);
int32_t        dlibc_wcsncmp(const dlibc_wchar_t *s1, const dlibc_wchar_t *s2, size_t n);
int32_t        dlibc_wcscoll(const dlibc_wchar_t *s1, const dlibc_wchar_t *s2);
size_t         dlibc_wcsxfrm(dlibc_wchar_t *dst, const dlibc_wchar_t *src, size_t n);
dlibc_wchar_t *dlibc_wcschr(const dlibc_wchar_t *s, dlibc_wchar_t c);
dlibc_wchar_t *dlibc_wcsrchr(const dlibc_wchar_t *s, dlibc_wchar_t c);
dlibc_wchar_t *dlibc_wcsstr(const dlibc_wchar_t *haystack, const dlibc_wchar_t *needle);
size_t         dlibc_wcsspn(const dlibc_wchar_t *s, const dlibc_wchar_t *accept);
size_t         dlibc_wcscspn(const dlibc_wchar_t *s, const dlibc_wchar_t *reject);
dlibc_wchar_t *dlibc_wcspbrk(const dlibc_wchar_t *s, const dlibc_wchar_t *accept);
dlibc_wchar_t *dlibc_wcstok(dlibc_wchar_t *str, const dlibc_wchar_t *delim, dlibc_wchar_t **ptr);
dlibc_wchar_t *dlibc_wmemcpy(dlibc_wchar_t *dst, const dlibc_wchar_t *src, size_t n);
dlibc_wchar_t *dlibc_wmemmove(dlibc_wchar_t *dst, const dlibc_wchar_t *src, size_t n);
dlibc_wchar_t *dlibc_wmemset(dlibc_wchar_t *dst, dlibc_wchar_t c, size_t n);
int32_t        dlibc_wmemcmp(const dlibc_wchar_t *s1, const dlibc_wchar_t *s2, size_t n);
dlibc_wchar_t *dlibc_wmemchr(const dlibc_wchar_t *s, dlibc_wchar_t c, size_t n);
int64_t        dlibc_wcstol(const dlibc_wchar_t *nptr, dlibc_wchar_t **endptr, int32_t base);
uint64_t       dlibc_wcstoul(const dlibc_wchar_t *nptr, dlibc_wchar_t **endptr, int32_t base);
int64_t        dlibc_wcstoll(const dlibc_wchar_t *nptr, dlibc_wchar_t **endptr, int32_t base);
uint64_t       dlibc_wcstoull(const dlibc_wchar_t *nptr, dlibc_wchar_t **endptr, int32_t base);

int32_t         dlibc_iswalnum(dlibc_wint_t wc);
int32_t         dlibc_iswalpha(dlibc_wint_t wc);
int32_t         dlibc_iswblank(dlibc_wint_t wc);
int32_t         dlibc_iswcntrl(dlibc_wint_t wc);
int32_t         dlibc_iswdigit(dlibc_wint_t wc);
int32_t         dlibc_iswgraph(dlibc_wint_t wc);
int32_t         dlibc_iswlower(dlibc_wint_t wc);
int32_t         dlibc_iswprint(dlibc_wint_t wc);
int32_t         dlibc_iswpunct(dlibc_wint_t wc);
int32_t         dlibc_iswspace(dlibc_wint_t wc);
int32_t         dlibc_iswupper(dlibc_wint_t wc);
int32_t         dlibc_iswxdigit(dlibc_wint_t wc);
dlibc_wint_t    dlibc_towlower(dlibc_wint_t wc);
dlibc_wint_t    dlibc_towupper(dlibc_wint_t wc);
dlibc_wctype_t  dlibc_wctype(const char *property);
int32_t         dlibc_iswctype(dlibc_wint_t wc, dlibc_wctype_t desc);
dlibc_wctrans_t dlibc_wctrans(const char *charclass);
dlibc_wint_t    dlibc_towctrans(dlibc_wint_t wc, dlibc_wctrans_t desc);

/* =========================================================================
 * stdlib, inttypes, search, getopt
 * ========================================================================= */

void   *dlibc_malloc(size_t size);
void   *dlibc_calloc(size_t nmemb, size_t size);
void   *dlibc_realloc(void *ptr, size_t size);
void   *dlibc_reallocarray(void *ptr, size_t nmemb, size_t size);
void    dlibc_free(void *ptr);
void   *dlibc_aligned_alloc(size_t alignment, size_t size);
int32_t dlibc_posix_memalign(void **memptr, size_t alignment, size_t size);

_Noreturn void dlibc_abort(void);
_Noreturn void dlibc_exit(int32_t status);
_Noreturn void dlibc__Exit(int32_t status);
_Noreturn void dlibc_quick_exit(int32_t status);
int32_t dlibc_atexit(void (*func)(void));
int32_t dlibc_at_quick_exit(void (*func)(void));
int32_t dlibc_system(const char *command);

char   *dlibc_getenv(const char *name);
int32_t dlibc_setenv(const char *name, const char *value, int32_t overwrite);
int32_t dlibc_unsetenv(const char *name);
int32_t dlibc_putenv(char *string);

double   dlibc_atof(const char *nptr);
int32_t  dlibc_atoi(const char *nptr);
int64_t  dlibc_atol(const char *nptr);
int64_t  dlibc_atoll(const char *nptr);
double   dlibc_strtod(const char *nptr, char **endptr);
float    dlibc_strtof(const char *nptr, char **endptr);
double   dlibc_strtold(const char *nptr, char **endptr);
int64_t  dlibc_strtol(const char *nptr, char **endptr, int32_t base);
uint64_t dlibc_strtoul(const char *nptr, char **endptr, int32_t base);
int64_t  dlibc_strtoll(const char *nptr, char **endptr, int32_t base);
uint64_t dlibc_strtoull(const char *nptr, char **endptr, int32_t base);

int32_t  dlibc_rand(void);
void     dlibc_srand(uint32_t seed);
int32_t  dlibc_rand_r(uint32_t *seedp);

void   *dlibc_bsearch(const void *key, const void *base, size_t nmemb, size_t size,
                      int32_t (*compar)(const void *, const void *));
void    dlibc_qsort(void *base, size_t nmemb, size_t size,
                    int32_t (*compar)(const void *, const void *));

int32_t       dlibc_abs(int32_t j);
int64_t       dlibc_labs(int64_t j);
int64_t       dlibc_llabs(int64_t j);
dlibc_div_t   dlibc_div(int32_t numer, int32_t denom);
dlibc_ldiv_t  dlibc_ldiv(int64_t numer, int64_t denom);
dlibc_lldiv_t dlibc_lldiv(int64_t numer, int64_t denom);

int32_t         dlibc_mkstemp(char *tmpl);
char           *dlibc_mkdtemp(char *tmpl);
char           *dlibc_realpath(const char *path, char *resolved_path);

int64_t         dlibc_imaxabs(int64_t j);
dlibc_imaxdiv_t dlibc_imaxdiv(int64_t numer, int64_t denom);
int64_t         dlibc_strtoimax(const char *nptr, char **endptr, int32_t base);
uint64_t        dlibc_strtoumax(const char *nptr, char **endptr, int32_t base);
int64_t         dlibc_wcstoimax(const dlibc_wchar_t *nptr, dlibc_wchar_t **endptr, int32_t base);
uint64_t        dlibc_wcstoumax(const dlibc_wchar_t *nptr, dlibc_wchar_t **endptr, int32_t base);

void        *dlibc_lfind(const void *key, const void *base, size_t *nmemb, size_t size,
                         int32_t (*compar)(const void *, const void *));
void        *dlibc_lsearch(const void *key, void *base, size_t *nmemb, size_t size,
                           int32_t (*compar)(const void *, const void *));
int32_t      dlibc_hcreate(size_t nel);
void         dlibc_hdestroy(void);
dlibc_ENTRY *dlibc_hsearch(dlibc_ENTRY item, int32_t action);
void        *dlibc_tsearch(const void *key, void **rootp,
                           int32_t (*compar)(const void *, const void *));
void        *dlibc_tfind(const void *key, void *const *rootp,
                         int32_t (*compar)(const void *, const void *));
void        *dlibc_tdelete(const void *key, void **rootp,
                           int32_t (*compar)(const void *, const void *));
void         dlibc_twalk(const void *root,
                         void (*action)(const void *nodep, int32_t which, int32_t depth));
void         dlibc_insque(void *elem, void *prev);
void         dlibc_remque(void *elem);

int32_t dlibc_getopt(int32_t argc, char *const argv[], const char *optstring);
int32_t dlibc_getopt_long(int32_t argc, char *const argv[], const char *optstring,
                          const dlibc_option *longopts, int32_t *longindex);
int32_t dlibc_getopt_long_only(int32_t argc, char *const argv[], const char *optstring,
                               const dlibc_option *longopts, int32_t *longindex);
char   *dlibc_optarg(void);
int32_t dlibc_optind(void);
void    dlibc_set_optind(int32_t v);
int32_t dlibc_opterr(void);
void    dlibc_set_opterr(int32_t v);
int32_t dlibc_optopt(void);

/* =========================================================================
 * stdio (Dunder core + *_va callbacks + C varargs shim)
 * ========================================================================= */

dlibc_FILE *dlibc_stdin(void);
dlibc_FILE *dlibc_stdout(void);
dlibc_FILE *dlibc_stderr(void);

dlibc_FILE *dlibc_fopen(const char *path, const char *mode);
dlibc_FILE *dlibc_freopen(const char *path, const char *mode, dlibc_FILE *stream);
dlibc_FILE *dlibc_fdopen(int32_t fd, const char *mode);
dlibc_FILE *dlibc_fmemopen(void *buf, size_t size, const char *mode);
int32_t     dlibc_fclose(dlibc_FILE *stream);
int32_t     dlibc_fflush(dlibc_FILE *stream);
void        dlibc_setbuf(dlibc_FILE *stream, char *buf);
int32_t     dlibc_setvbuf(dlibc_FILE *stream, char *buf, int32_t mode, size_t size);
int32_t     dlibc_fileno(dlibc_FILE *stream);
int32_t     dlibc_remove(const char *path);
int32_t     dlibc_rename(const char *oldpath, const char *newpath);
dlibc_FILE *dlibc_tmpfile(void);
char       *dlibc_tmpnam(char *s);

int32_t   dlibc_fgetc(dlibc_FILE *stream);
int32_t   dlibc_getc(dlibc_FILE *stream);
int32_t   dlibc_getchar(void);
char     *dlibc_fgets(char *s, int32_t size, dlibc_FILE *stream);
int32_t   dlibc_fputc(int32_t c, dlibc_FILE *stream);
int32_t   dlibc_putc(int32_t c, dlibc_FILE *stream);
int32_t   dlibc_putchar(int32_t c);
int32_t   dlibc_fputs(const char *s, dlibc_FILE *stream);
int32_t   dlibc_puts(const char *s);
int32_t   dlibc_ungetc(int32_t c, dlibc_FILE *stream);
size_t    dlibc_fread(void *ptr, size_t size, size_t nmemb, dlibc_FILE *stream);
size_t    dlibc_fwrite(const void *ptr, size_t size, size_t nmemb, dlibc_FILE *stream);
ptrdiff_t dlibc_getline(char **lineptr, size_t *n, dlibc_FILE *stream);
ptrdiff_t dlibc_getdelim(char **lineptr, size_t *n, int32_t delim, dlibc_FILE *stream);
int32_t   dlibc_fseek(dlibc_FILE *stream, int64_t offset, int32_t whence);
int32_t   dlibc_fseeko(dlibc_FILE *stream, dlibc_off_t offset, int32_t whence);
int64_t   dlibc_ftell(dlibc_FILE *stream);
dlibc_off_t dlibc_ftello(dlibc_FILE *stream);
void      dlibc_rewind(dlibc_FILE *stream);
int32_t   dlibc_fgetpos(dlibc_FILE *stream, dlibc_fpos_t *pos);
int32_t   dlibc_fsetpos(dlibc_FILE *stream, const dlibc_fpos_t *pos);
void      dlibc_clearerr(dlibc_FILE *stream);
int32_t   dlibc_feof(dlibc_FILE *stream);
int32_t   dlibc_ferror(dlibc_FILE *stream);
void      dlibc_perror(const char *s);

/* Dunder @export callback-driven formatting / scanning */
int32_t dlibc_format_va(dlibc_write_fn write_fn, void *write_ctx,
                        const char *fmt, dlibc_va_next_fn next, void *va_ctx);
int32_t dlibc_vsnprintf_va(char *buf, size_t size, const char *fmt,
                           dlibc_va_next_fn next, void *va_ctx);
int32_t dlibc_vfprintf_va(dlibc_FILE *stream, const char *fmt,
                          dlibc_va_next_fn next, void *va_ctx);
int32_t dlibc_vprintf_va(const char *fmt, dlibc_va_next_fn next, void *va_ctx);
int32_t dlibc_vdprintf_va(int32_t fd, const char *fmt,
                          dlibc_va_next_fn next, void *va_ctx);
int32_t dlibc_vasprintf_va(char **strp, const char *fmt,
                           dlibc_va_next_fn next, void *va_ctx);

int32_t dlibc_scan_va(dlibc_peek_fn peek_fn, dlibc_get_fn get_fn,
                      dlibc_unget_fn unget_fn, void *in_ctx,
                      const char *fmt, dlibc_va_next_fn next, void *va_ctx);
int32_t dlibc_vsscanf_va(const char *str, const char *fmt,
                         dlibc_va_next_fn next, void *va_ctx);
int32_t dlibc_vfscanf_va(dlibc_FILE *stream, const char *fmt,
                         dlibc_va_next_fn next, void *va_ctx);
int32_t dlibc_vscanf_va(const char *fmt, dlibc_va_next_fn next, void *va_ctx);

/* C shim variadic & va_list entry points (shim/varargs.c) */
int32_t dlibc_printf(const char *fmt, ...);
int32_t dlibc_fprintf(dlibc_FILE *stream, const char *fmt, ...);
int32_t dlibc_sprintf(char *str, const char *fmt, ...);
int32_t dlibc_snprintf(char *str, size_t size, const char *fmt, ...);
int32_t dlibc_dprintf(int32_t fd, const char *fmt, ...);
int32_t dlibc_asprintf(char **strp, const char *fmt, ...);

int32_t dlibc_vprintf(const char *fmt, va_list ap);
int32_t dlibc_vfprintf(dlibc_FILE *stream, const char *fmt, va_list ap);
int32_t dlibc_vsprintf(char *str, const char *fmt, va_list ap);
int32_t dlibc_vsnprintf(char *str, size_t size, const char *fmt, va_list ap);
int32_t dlibc_vdprintf(int32_t fd, const char *fmt, va_list ap);
int32_t dlibc_vasprintf(char **strp, const char *fmt, va_list ap);

int32_t dlibc_scanf(const char *fmt, ...);
int32_t dlibc_fscanf(dlibc_FILE *stream, const char *fmt, ...);
int32_t dlibc_sscanf(const char *str, const char *fmt, ...);

int32_t dlibc_vscanf(const char *fmt, va_list ap);
int32_t dlibc_vfscanf(dlibc_FILE *stream, const char *fmt, va_list ap);
int32_t dlibc_vsscanf(const char *str, const char *fmt, va_list ap);

/* =========================================================================
 * math, complex, fenv
 * ========================================================================= */

int32_t dlibc_fpclassify(double x);
int32_t dlibc_fpclassifyf(float x);
int32_t dlibc_isfinite(double x);
int32_t dlibc_isfinitef(float x);
int32_t dlibc_isinf(double x);
int32_t dlibc_isinff(float x);
int32_t dlibc_isnan(double x);
int32_t dlibc_isnanf(float x);
int32_t dlibc_isnormal(double x);
int32_t dlibc_isnormalf(float x);
int32_t dlibc_signbit(double x);
int32_t dlibc_signbitf(float x);

double  dlibc_fabs(double x);
double  dlibc_copysign(double x, double y);
double  dlibc_fmod(double x, double y);
double  dlibc_remainder(double x, double y);
double  dlibc_remquo(double x, double y, int32_t *quo);
double  dlibc_trunc(double x);
double  dlibc_floor(double x);
double  dlibc_ceil(double x);
double  dlibc_round(double x);
double  dlibc_rint(double x);
double  dlibc_nearbyint(double x);
int64_t dlibc_lrint(double x);
int64_t dlibc_llrint(double x);
int64_t dlibc_lround(double x);
int64_t dlibc_llround(double x);
double  dlibc_fmax(double x, double y);
double  dlibc_fmin(double x, double y);
double  dlibc_fdim(double x, double y);
double  dlibc_fma(double x, double y, double z);
double  dlibc_sqrt(double x);
double  dlibc_cbrt(double x);
double  dlibc_hypot(double x, double y);
double  dlibc_frexp(double x, int32_t *exp);
double  dlibc_ldexp(double x, int32_t exp);
double  dlibc_scalbn(double x, int32_t exp);
double  dlibc_scalbln(double x, int64_t exp);
double  dlibc_modf(double x, double *iptr);
int32_t dlibc_ilogb(double x);
double  dlibc_logb(double x);
double  dlibc_nextafter(double x, double y);
double  dlibc_nexttoward(double x, double y);
double  dlibc_nan(const char *tagp);
double  dlibc_exp(double x);
double  dlibc_exp2(double x);
double  dlibc_expm1(double x);
double  dlibc_log(double x);
double  dlibc_log2(double x);
double  dlibc_log10(double x);
double  dlibc_log1p(double x);
double  dlibc_pow(double x, double y);
double  dlibc_sin(double x);
double  dlibc_cos(double x);
double  dlibc_tan(double x);
void    dlibc_sincos(double x, double *sinp, double *cosp);
double  dlibc_asin(double x);
double  dlibc_acos(double x);
double  dlibc_atan(double x);
double  dlibc_atan2(double y, double x);
double  dlibc_sinh(double x);
double  dlibc_cosh(double x);
double  dlibc_tanh(double x);
double  dlibc_asinh(double x);
double  dlibc_acosh(double x);
double  dlibc_atanh(double x);
double  dlibc_erf(double x);
double  dlibc_erfc(double x);
double  dlibc_tgamma(double x);
double  dlibc_lgamma(double x);
double  dlibc_lgamma_r(double x, int32_t *signp);
double  dlibc_j0(double x);
double  dlibc_j1(double x);
double  dlibc_jn(int32_t n, double x);
double  dlibc_y0(double x);
double  dlibc_y1(double x);
double  dlibc_yn(int32_t n, double x);

float   dlibc_fabsf(float x);
float   dlibc_copysignf(float x, float y);
float   dlibc_fmodf(float x, float y);
float   dlibc_remainderf(float x, float y);
float   dlibc_remquof(float x, float y, int32_t *quo);
float   dlibc_truncf(float x);
float   dlibc_floorf(float x);
float   dlibc_ceilf(float x);
float   dlibc_roundf(float x);
float   dlibc_rintf(float x);
float   dlibc_nearbyintf(float x);
int64_t dlibc_lrintf(float x);
int64_t dlibc_llrintf(float x);
int64_t dlibc_lroundf(float x);
int64_t dlibc_llroundf(float x);
float   dlibc_fmaxf(float x, float y);
float   dlibc_fminf(float x, float y);
float   dlibc_fdimf(float x, float y);
float   dlibc_fmaf(float x, float y, float z);
float   dlibc_sqrtf(float x);
float   dlibc_cbrtf(float x);
float   dlibc_hypotf(float x, float y);
float   dlibc_frexpf(float x, int32_t *exp);
float   dlibc_ldexpf(float x, int32_t exp);
float   dlibc_scalbnf(float x, int32_t exp);
float   dlibc_scalblnf(float x, int64_t exp);
float   dlibc_modff(float x, float *iptr);
int32_t dlibc_ilogbf(float x);
float   dlibc_logbf(float x);
float   dlibc_nextafterf(float x, float y);
float   dlibc_nanf(const char *tagp);
float   dlibc_expf(float x);
float   dlibc_exp2f(float x);
float   dlibc_expm1f(float x);
float   dlibc_logf(float x);
float   dlibc_log2f(float x);
float   dlibc_log10f(float x);
float   dlibc_log1pf(float x);
float   dlibc_powf(float x, float y);
float   dlibc_sinf(float x);
float   dlibc_cosf(float x);
float   dlibc_tanf(float x);
void    dlibc_sincosf(float x, float *sinp, float *cosp);
float   dlibc_asinf(float x);
float   dlibc_acosf(float x);
float   dlibc_atanf(float x);
float   dlibc_atan2f(float y, float x);
float   dlibc_sinhf(float x);
float   dlibc_coshf(float x);
float   dlibc_tanhf(float x);
float   dlibc_asinhf(float x);
float   dlibc_acoshf(float x);
float   dlibc_atanhf(float x);
float   dlibc_erff(float x);
float   dlibc_erfcf(float x);
float   dlibc_tgammaf(float x);
float   dlibc_lgammaf(float x);

double         dlibc_creal(dlibc_complex z);
double         dlibc_cimag(dlibc_complex z);
dlibc_complex  dlibc_conj(dlibc_complex z);
double         dlibc_cabs(dlibc_complex z);
double         dlibc_carg(dlibc_complex z);
dlibc_complex  dlibc_cproj(dlibc_complex z);
dlibc_complex  dlibc_csqrt(dlibc_complex z);
dlibc_complex  dlibc_cexp(dlibc_complex z);
dlibc_complex  dlibc_clog(dlibc_complex z);
dlibc_complex  dlibc_cpow(dlibc_complex x, dlibc_complex y);
dlibc_complex  dlibc_csin(dlibc_complex z);
dlibc_complex  dlibc_ccos(dlibc_complex z);
dlibc_complex  dlibc_ctan(dlibc_complex z);
dlibc_complex  dlibc_csinh(dlibc_complex z);
dlibc_complex  dlibc_ccosh(dlibc_complex z);
dlibc_complex  dlibc_ctanh(dlibc_complex z);
dlibc_complex  dlibc_casin(dlibc_complex z);
dlibc_complex  dlibc_cacos(dlibc_complex z);
dlibc_complex  dlibc_catan(dlibc_complex z);
dlibc_complex  dlibc_casinh(dlibc_complex z);
dlibc_complex  dlibc_cacosh(dlibc_complex z);
dlibc_complex  dlibc_catanh(dlibc_complex z);

float          dlibc_crealf(dlibc_complexf z);
float          dlibc_cimagf(dlibc_complexf z);
dlibc_complexf dlibc_conjf(dlibc_complexf z);
float          dlibc_cabsf(dlibc_complexf z);
float          dlibc_cargf(dlibc_complexf z);
dlibc_complexf dlibc_cprojf(dlibc_complexf z);
dlibc_complexf dlibc_csqrtf(dlibc_complexf z);
dlibc_complexf dlibc_cexpf(dlibc_complexf z);
dlibc_complexf dlibc_clogf(dlibc_complexf z);
dlibc_complexf dlibc_cpowf(dlibc_complexf x, dlibc_complexf y);
dlibc_complexf dlibc_csinf(dlibc_complexf z);
dlibc_complexf dlibc_ccosf(dlibc_complexf z);
dlibc_complexf dlibc_ctanf(dlibc_complexf z);
dlibc_complexf dlibc_csinhf(dlibc_complexf z);
dlibc_complexf dlibc_ccoshf(dlibc_complexf z);
dlibc_complexf dlibc_ctanhf(dlibc_complexf z);
dlibc_complexf dlibc_casinf(dlibc_complexf z);
dlibc_complexf dlibc_cacosf(dlibc_complexf z);
dlibc_complexf dlibc_catanf(dlibc_complexf z);
dlibc_complexf dlibc_casinhf(dlibc_complexf z);
dlibc_complexf dlibc_cacoshf(dlibc_complexf z);
dlibc_complexf dlibc_catanhf(dlibc_complexf z);

int32_t dlibc_feclearexcept(int32_t excepts);
int32_t dlibc_fetestexcept(int32_t excepts);
int32_t dlibc_feraiseexcept(int32_t excepts);
int32_t dlibc_fegetround(void);
int32_t dlibc_fesetround(int32_t round);
int32_t dlibc_fegetenv(dlibc_fenv_t *envp);
int32_t dlibc_fesetenv(const dlibc_fenv_t *envp);
int32_t dlibc_feholdexcept(dlibc_fenv_t *envp);
int32_t dlibc_feupdateenv(const dlibc_fenv_t *envp);

/* =========================================================================
 * time, locale, signal, setjmp
 * ========================================================================= */

dlibc_clock_t dlibc_clock(void);
double        dlibc_difftime(dlibc_time_t time1, dlibc_time_t time0);
dlibc_time_t  dlibc_mktime(dlibc_tm *tm);
dlibc_time_t  dlibc_timegm(dlibc_tm *tm);
dlibc_time_t  dlibc_time(dlibc_time_t *tloc);
int32_t       dlibc_timespec_get(dlibc_timespec *ts, int32_t base);
char         *dlibc_asctime(const dlibc_tm *tm);
char         *dlibc_asctime_r(const dlibc_tm *tm, char *buf);
char         *dlibc_ctime(const dlibc_time_t *timep);
char         *dlibc_ctime_r(const dlibc_time_t *timep, char *buf);
dlibc_tm     *dlibc_gmtime(const dlibc_time_t *timep);
dlibc_tm     *dlibc_gmtime_r(const dlibc_time_t *timep, dlibc_tm *result);
dlibc_tm     *dlibc_localtime(const dlibc_time_t *timep);
dlibc_tm     *dlibc_localtime_r(const dlibc_time_t *timep, dlibc_tm *result);
size_t        dlibc_strftime(char *s, size_t max, const char *format, const dlibc_tm *tm);
char         *dlibc_strptime(const char *s, const char *format, dlibc_tm *tm);
int32_t       dlibc_clock_gettime(dlibc_clockid_t clk_id, dlibc_timespec *tp);
int32_t       dlibc_clock_getres(dlibc_clockid_t clk_id, dlibc_timespec *res);
int32_t       dlibc_nanosleep(const dlibc_timespec *req, dlibc_timespec *rem);
int32_t       dlibc_gettimeofday(dlibc_timeval *tv, void *tz);

char        *dlibc_setlocale(int32_t category, const char *locale);
dlibc_lconv *dlibc_localeconv(void);

dlibc_sighandler_t dlibc_signal(int32_t signum, dlibc_sighandler_t handler);
int32_t dlibc_raise(int32_t sig);
int32_t dlibc_kill(dlibc_pid_t pid, int32_t sig);
int32_t dlibc_sigemptyset(dlibc_sigset_t *set);
int32_t dlibc_sigfillset(dlibc_sigset_t *set);
int32_t dlibc_sigaddset(dlibc_sigset_t *set, int32_t signum);
int32_t dlibc_sigdelset(dlibc_sigset_t *set, int32_t signum);
int32_t dlibc_sigismember(const dlibc_sigset_t *set, int32_t signum);
int32_t dlibc_sigaction(int32_t signum, const struct dlibc_sigaction *act, struct dlibc_sigaction *oldact);
int32_t dlibc_sigprocmask(int32_t how, const dlibc_sigset_t *set, dlibc_sigset_t *oldset);

int32_t dlibc_setjmp(dlibc_jmp_buf env) __attribute__((__returns_twice__));
_Noreturn void dlibc_longjmp(dlibc_jmp_buf env, int32_t val);
int32_t dlibc__setjmp(dlibc_jmp_buf env) __attribute__((__returns_twice__));
_Noreturn void dlibc__longjmp(dlibc_jmp_buf env, int32_t val);
int32_t dlibc_sigsetjmp(dlibc_jmp_buf env, int32_t savemask) __attribute__((__returns_twice__));
_Noreturn void dlibc_siglongjmp(dlibc_jmp_buf env, int32_t val);

/* =========================================================================
 * POSIX: unistd, fcntl, ioctl, sys/stat, sys/mman, sys/wait, dirent, poll,
 *        fnmatch, glob, regex
 * ========================================================================= */

ptrdiff_t   dlibc_read(int32_t fd, void *buf, size_t count);
ptrdiff_t   dlibc_write(int32_t fd, const void *buf, size_t count);
int32_t     dlibc_close(int32_t fd);
dlibc_off_t dlibc_lseek(int32_t fd, dlibc_off_t offset, int32_t whence);
int32_t     dlibc_dup(int32_t oldfd);
int32_t     dlibc_dup2(int32_t oldfd, int32_t newfd);
int32_t     dlibc_pipe(int32_t pipefd[2]);
int32_t     dlibc_fsync(int32_t fd);
int32_t     dlibc_isatty(int32_t fd);
int32_t     dlibc_ftruncate(int32_t fd, dlibc_off_t length);
int32_t     dlibc_truncate(const char *path, dlibc_off_t length);
int32_t     dlibc_access(const char *path, int32_t mode);
int32_t     dlibc_unlink(const char *path);
int32_t     dlibc_rmdir(const char *path);
int32_t     dlibc_link(const char *oldpath, const char *newpath);
int32_t     dlibc_symlink(const char *target, const char *linkpath);
ptrdiff_t   dlibc_readlink(const char *path, char *buf, size_t bufsiz);
int32_t     dlibc_chdir(const char *path);
char       *dlibc_getcwd(char *buf, size_t size);
dlibc_pid_t dlibc_getpid(void);
dlibc_pid_t dlibc_getppid(void);
dlibc_uid_t dlibc_getuid(void);
dlibc_uid_t dlibc_geteuid(void);
dlibc_gid_t dlibc_getgid(void);
dlibc_gid_t dlibc_getegid(void);
dlibc_pid_t dlibc_fork(void);
int32_t     dlibc_execve(const char *path, char *const argv[], char *const envp[]);
int32_t     dlibc_execv(const char *path, char *const argv[]);
int32_t     dlibc_execvp(const char *file, char *const argv[]);
_Noreturn void dlibc__exit(int32_t status);
uint32_t    dlibc_sleep(uint32_t seconds);
int32_t     dlibc_usleep(uint32_t usec);

int32_t dlibc_open3(const char *path, int32_t flags, dlibc_mode_t mode);
int32_t dlibc_open_va(const char *path, int32_t flags, ...);
int32_t dlibc_creat(const char *path, dlibc_mode_t mode);
int32_t dlibc_fcntl3(int32_t fd, int32_t cmd, uintptr_t arg);
int32_t dlibc_fcntl_va(int32_t fd, int32_t cmd, ...);
int32_t dlibc_ioctl3(int32_t fd, unsigned long req, void *arg);
int32_t dlibc_ioctl_va(int32_t fd, unsigned long req, ...);

int32_t      dlibc_stat(const char *path, struct dlibc_stat *buf);
int32_t      dlibc_fstat(int32_t fd, struct dlibc_stat *buf);
int32_t      dlibc_lstat(const char *path, struct dlibc_stat *buf);
int32_t      dlibc_mkdir(const char *path, dlibc_mode_t mode);
int32_t      dlibc_chmod(const char *path, dlibc_mode_t mode);
dlibc_mode_t dlibc_umask(dlibc_mode_t mask);

void   *dlibc_mmap(void *addr, size_t length, int32_t prot, int32_t flags,
                   int32_t fd, dlibc_off_t offset);
int32_t dlibc_munmap(void *addr, size_t length);
int32_t dlibc_mprotect(void *addr, size_t length, int32_t prot);

dlibc_pid_t dlibc_wait(int32_t *wstatus);
dlibc_pid_t dlibc_waitpid(dlibc_pid_t pid, int32_t *wstatus, int32_t options);

dlibc_DIR    *dlibc_opendir(const char *name);
dlibc_dirent *dlibc_readdir(dlibc_DIR *dirp);
void          dlibc_rewinddir(dlibc_DIR *dirp);
int32_t       dlibc_closedir(dlibc_DIR *dirp);
int32_t       dlibc_dirfd(dlibc_DIR *dirp);

int32_t dlibc_poll(dlibc_pollfd *fds, dlibc_nfds_t nfds, int32_t timeout);

int32_t dlibc_fnmatch(const char *pattern, const char *string, int32_t flags);
int32_t dlibc_glob(const char *pattern, int32_t flags,
                   int32_t (*errfunc)(const char *epath, int32_t eerrno),
                   dlibc_glob_t *pglob);
void    dlibc_globfree(dlibc_glob_t *pglob);

int32_t dlibc_regcomp(dlibc_regex_t *preg, const char *regex, int32_t cflags);
int32_t dlibc_regexec(const dlibc_regex_t *preg, const char *string,
                      size_t nmatch, dlibc_regmatch_t pmatch[], int32_t eflags);
size_t  dlibc_regerror(int32_t errcode, const dlibc_regex_t *preg,
                       char *errbuf, size_t errbuf_size);
void    dlibc_regfree(dlibc_regex_t *preg);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_H */
