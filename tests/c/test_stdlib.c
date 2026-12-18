#define _POSIX_C_SOURCE 200809L
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE
#else
#define _GNU_SOURCE
#endif

#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dunder_libc.h>

static int g_pass = 0;
static int g_fail = 0;

#define CHECK(cond) do { \
    if (cond) { \
        g_pass++; \
    } else { \
        g_fail++; \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
    } \
} while (0)

static int32_t cmp_i32(const void *a, const void *b) {
    int32_t va = *(const int32_t *)a;
    int32_t vb = *(const int32_t *)b;
    return (va > vb) - (va < vb);
}

static void test_allocator(void) {
    void *ptrs[64];
    for (int i = 0; i < 64; i++) {
        size_t sz = (size_t)(i * 31 + 1);
        ptrs[i] = dlibc_malloc(sz);
        CHECK(ptrs[i] != NULL);
        CHECK(((uintptr_t)ptrs[i] & 15u) == 0);
        memset(ptrs[i], i & 0xff, sz);
    }
    for (int i = 0; i < 64; i++) {
        size_t sz = (size_t)(i * 31 + 1);
        unsigned char *p = (unsigned char *)ptrs[i];
        int ok = 1;
        for (size_t j = 0; j < sz; j++) {
            if (p[j] != (unsigned char)(i & 0xff)) { ok = 0; break; }
        }
        CHECK(ok);
    }

    /* calloc zero-init + overflow check */
    uint8_t *z = (uint8_t *)dlibc_calloc(256, 4);
    CHECK(z != NULL);
    int all_zero = 1;
    for (size_t i = 0; i < 1024; i++) if (z[i] != 0) all_zero = 0;
    CHECK(all_zero);
    CHECK(dlibc_calloc(SIZE_MAX, 2) == NULL);

    /* realloc & reallocarray */
    z = (uint8_t *)dlibc_realloc(z, 2048);
    CHECK(z != NULL);
    z = (uint8_t *)dlibc_reallocarray(z, 1024, 4);
    CHECK(z != NULL);
    CHECK(dlibc_reallocarray(NULL, SIZE_MAX, 4) == NULL);
    dlibc_free(z);

    /* large mmap-backed allocation */
    uint8_t *big = (uint8_t *)dlibc_malloc(512 * 1024);
    CHECK(big != NULL);
    big[0] = 0x42;
    big[512 * 1024 - 1] = 0x99;
    dlibc_free(big);

    /* aligned_alloc & posix_memalign */
    void *al = dlibc_aligned_alloc(64, 256);
    CHECK(al != NULL && ((uintptr_t)al & 63u) == 0);
    dlibc_free(al);

    void *pm = NULL;
    CHECK(dlibc_posix_memalign(&pm, 4096, 128) == 0);
    CHECK(pm != NULL && ((uintptr_t)pm & 4095u) == 0);
    dlibc_free(pm);
    CHECK(dlibc_posix_memalign(&pm, 3, 16) != 0);

    for (int i = 0; i < 64; i += 2) dlibc_free(ptrs[i]);
    for (int i = 1; i < 64; i += 2) dlibc_free(ptrs[i]);
    dlibc_free(NULL);
}

static void test_conversions_and_math(void) {
    char *end = NULL;
    CHECK(dlibc_atoi("  -1234xyz") == -1234);
    CHECK(dlibc_atol("9876543210") == 9876543210LL);
    CHECK(dlibc_atoll("-9876543210") == -9876543210LL);

    CHECK(dlibc_strtol("  0xff!", &end, 0) == 255 && end != NULL && *end == '!');
    CHECK(dlibc_strtol("10110", NULL, 2) == 22);
    CHECK(dlibc_strtoul("18446744073709551615", NULL, 10) == UINT64_MAX);
    CHECK(dlibc_strtoll("9223372036854775807", NULL, 10) == INT64_MAX);
    dlibc_set_errno(0);
    CHECK(dlibc_strtoll("999999999999999999999999", NULL, 10) == INT64_MAX);
    CHECK(dlibc_get_errno() == ERANGE);

    CHECK(fabs(dlibc_strtod("3.141592653589793", NULL) - 3.141592653589793) < 1e-14);
    CHECK(dlibc_strtod("0x1.fp+3", &end) == 15.5 && *end == '\0');
    CHECK(isinf(dlibc_strtod("-inf", NULL)) != 0);
    CHECK(isnan(dlibc_strtod("nan", NULL)) != 0);
    CHECK(fabsf(dlibc_strtof("1.25", NULL) - 1.25f) < 1e-6f);

    CHECK(dlibc_abs(-42) == 42);
    CHECK(dlibc_labs(-10000000000LL) == 10000000000LL);
    dlibc_div_t dv = dlibc_div(-17, 5);
    CHECK(dv.quot == -3 && dv.rem == -2);
    dlibc_ldiv_t ldv = dlibc_ldiv(17, 5);
    CHECK(ldv.quot == 3 && ldv.rem == 2);

    dlibc_srand(12345u);
    int32_t r1 = dlibc_rand();
    dlibc_srand(12345u);
    CHECK(dlibc_rand() == r1 && r1 >= 0);
    uint32_t seed = 99u;
    int32_t rr = dlibc_rand_r(&seed);
    CHECK(rr >= 0 && seed != 99u);
}

static void test_sort_env_temp_search_getopt(void) {
    int32_t arr[] = { 9, 1, 5, 3, 7, 5, 2, 8, 4, 6, 0 };
    size_t n = sizeof(arr) / sizeof(arr[0]);
    dlibc_qsort(arr, n, sizeof(int32_t), cmp_i32);
    for (size_t i = 1; i < n; i++) CHECK(arr[i - 1] <= arr[i]);
    int32_t key = 7;
    int32_t *found = (int32_t *)dlibc_bsearch(&key, arr, n, sizeof(int32_t), cmp_i32);
    CHECK(found != NULL && *found == 7);
    key = 99;
    CHECK(dlibc_bsearch(&key, arr, n, sizeof(int32_t), cmp_i32) == NULL);

    /* strdup / strndup */
    char *s = dlibc_strdup("hello");
    CHECK(s != NULL && strcmp(s, "hello") == 0);
    dlibc_free(s);
    s = dlibc_strndup("abcdef", 3);
    CHECK(s != NULL && strcmp(s, "abc") == 0);
    dlibc_free(s);

    /* env */
    CHECK(dlibc_setenv("DLIBC_TEST_VAR", "value1", 1) == 0);
    CHECK(strcmp(dlibc_getenv("DLIBC_TEST_VAR"), "value1") == 0);
    CHECK(dlibc_setenv("DLIBC_TEST_VAR", "value2", 0) == 0);
    CHECK(strcmp(dlibc_getenv("DLIBC_TEST_VAR"), "value1") == 0);
    CHECK(dlibc_setenv("DLIBC_TEST_VAR", "value2", 1) == 0);
    CHECK(strcmp(dlibc_getenv("DLIBC_TEST_VAR"), "value2") == 0);
    CHECK(dlibc_unsetenv("DLIBC_TEST_VAR") == 0);
    CHECK(dlibc_getenv("DLIBC_TEST_VAR") == NULL);

    /* mkstemp / mkdtemp */
    char tmpl[] = "/tmp/dlibc_mkstemp_XXXXXX";
    int32_t fd = dlibc_mkstemp(tmpl);
    CHECK(fd >= 0);
    if (fd >= 0) {
        dlibc_close(fd);
        dlibc_unlink(tmpl);
    }
    char dtmpl[] = "/tmp/dlibc_mkdtemp_XXXXXX";
    char *dp = dlibc_mkdtemp(dtmpl);
    CHECK(dp != NULL);
    if (dp != NULL) {
        dlibc_rmdir(dtmpl);
    }

    /* hsearch */
    CHECK(dlibc_hcreate(16) != 0);
    dlibc_ENTRY e = { "alpha", (void *)(uintptr_t)42 };
    dlibc_ENTRY *ep = dlibc_hsearch(e, 1 /* ENTER */);
    CHECK(ep != NULL && (uintptr_t)ep->data == 42);
    ep = dlibc_hsearch((dlibc_ENTRY){ "alpha", NULL }, 0 /* FIND */);
    CHECK(ep != NULL && (uintptr_t)ep->data == 42);
    CHECK(dlibc_hsearch((dlibc_ENTRY){ "missing", NULL }, 0 /* FIND */) == NULL);
    dlibc_hdestroy();

    /* tsearch / lsearch */
    void *root = NULL;
    int32_t k1 = 10, k2 = 5, k3 = 15;
    CHECK(dlibc_tsearch(&k1, &root, cmp_i32) != NULL);
    CHECK(dlibc_tsearch(&k2, &root, cmp_i32) != NULL);
    CHECK(dlibc_tsearch(&k3, &root, cmp_i32) != NULL);
    void *tf = dlibc_tfind(&k2, &root, cmp_i32);
    CHECK(tf != NULL && **(int32_t **)tf == 5);
    dlibc_tdelete(&k2, &root, cmp_i32);
    CHECK(dlibc_tfind(&k2, &root, cmp_i32) == NULL);

    int32_t lbuf[8] = { 3, 6 };
    size_t lcount = 2;
    int32_t lk = 9;
    CHECK(dlibc_lsearch(&lk, lbuf, &lcount, sizeof(int32_t), cmp_i32) != NULL);
    CHECK(lcount == 3 && lbuf[2] == 9);

    /* getopt_long */
    char a0[] = "prog", a1[] = "-a", a2[] = "--output", a3[] = "file.txt", a4[] = "pos";
    char *argv[] = { a0, a1, a2, a3, a4, NULL };
    dlibc_option longopts[] = {
        { "output", 1, NULL, 'o' },
        { NULL, 0, NULL, 0 }
    };
    dlibc_set_optind(1);
    int32_t lidx = -1;
    CHECK(dlibc_getopt_long(5, argv, "ao:", longopts, &lidx) == 'a');
    CHECK(dlibc_getopt_long(5, argv, "ao:", longopts, &lidx) == 'o');
    CHECK(dlibc_optarg() != NULL && strcmp(dlibc_optarg(), "file.txt") == 0);
    CHECK(lidx == 0);
    CHECK(dlibc_getopt_long(5, argv, "ao:", longopts, &lidx) == -1);
    CHECK(dlibc_optind() == 4);
}

static dlibc_jmp_buf g_jb;
static void __attribute__((noinline)) do_longjmp(int32_t val) {
    dlibc_longjmp(g_jb, val);
}

static void test_setjmp(void) {
    volatile double keep = 7.5;
    int32_t r = dlibc_setjmp(g_jb);
    if (r == 0) {
        do_longjmp(0);
    }
    CHECK(r == 1 && keep == 7.5);
    r = dlibc_setjmp(g_jb);
    if (r == 0) {
        do_longjmp(123);
    }
    CHECK(r == 123 && keep == 7.5);
}

int main(void) {
    test_allocator();
    test_conversions_and_math();
    test_sort_env_temp_search_getopt();
    test_setjmp();
    printf("test_stdlib: %d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
