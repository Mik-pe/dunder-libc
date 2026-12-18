#define _POSIX_C_SOURCE 200809L
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE
#else
#define _GNU_SOURCE
#endif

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

#define CMP_FMT(fmt, ...) do { \
    char _b1[256], _b2[256]; \
    int _n1 = dlibc_snprintf(_b1, sizeof(_b1), fmt, __VA_ARGS__); \
    int _n2 = snprintf(_b2, sizeof(_b2), fmt, __VA_ARGS__); \
    if (_n1 == _n2 && strcmp(_b1, _b2) == 0) { \
        g_pass++; \
    } else { \
        g_fail++; \
        fprintf(stderr, "FAIL %s:%d: fmt=\"%s\" got(%d)=\"%s\" exp(%d)=\"%s\"\n", \
                __FILE__, __LINE__, fmt, _n1, _b1, _n2, _b2); \
    } \
} while (0)

static void test_printf_shim(void) {
    CMP_FMT("%d %i %u %o %x %X", -42, 42, 4294967295u, 0755u, 0xdeadbeefu, 0xCAFEu);
    CMP_FMT("%+08d %-8d % d %#x %#o", 7, 7, 7, 0x1a, 017);
    CMP_FMT("%*.*s", 10, 3, "abcdef");
    CMP_FMT("%-*d", 6, 42);
    CMP_FMT("%lld %llu %zu %td", (long long)-9000000000000LL, (unsigned long long)18446744073709551615ULL, (size_t)1234, (ptrdiff_t)-55);
    CMP_FMT("%.6f %.2e %.4g %.0f", 3.141592653589793, 12345.678, 0.000123456, 2.5);
    CMP_FMT("%a %A", 1.5, -15.25);
    CMP_FMT("%c %% %s", 'Z', (const char *)NULL);
    CMP_FMT("%s", "hello, dunder-libc!");

    /* Truncation contract */
    char tiny[6];
    memset(tiny, 'X', sizeof(tiny));
    int32_t ret = dlibc_snprintf(tiny, sizeof(tiny), "0123456789");
    CHECK(ret == 10 && strcmp(tiny, "01234") == 0);
    CHECK(dlibc_snprintf(NULL, 0, "abc%d", 123) == 6);

    /* %n */
    int32_t count = 0;
    char out[64];
    CHECK(dlibc_sprintf(out, "hello%n world", &count) == 11);
    CHECK(count == 5 && strcmp(out, "hello world") == 0);

    /* asprintf */
    char *dyn = NULL;
    CHECK(dlibc_asprintf(&dyn, "val=%d str=%s", 99, "ok") == 13);
    CHECK(dyn != NULL && strcmp(dyn, "val=99 str=ok") == 0);
    dlibc_free(dyn);
}

static void test_sscanf_shim(void) {
    int32_t i = 0;
    uint32_t u = 0;
    double d = 0.0;
    char word[32], scan[32];
    int32_t nchars = 0;

    int32_t m = dlibc_sscanf("  -42 0xff 3.5 hello abc123", "%d %x %lf %31s %[a-z]%n",
                             &i, &u, &d, word, scan, &nchars);
    CHECK(m == 5);
    CHECK(i == -42 && u == 255u && d == 3.5);
    CHECK(strcmp(word, "hello") == 0);
    CHECK(strcmp(scan, "abc") == 0);
    CHECK(nchars > 0);

    /* Assignment suppression & EOF */
    CHECK(dlibc_sscanf("skip 77", "%*s %d", &i) == 1 && i == 77);
    CHECK(dlibc_sscanf("   ", "%d", &i) == -1);
}

static void test_file_io(void) {
    char p1[128], p2[128];
    snprintf(p1, sizeof(p1), "/tmp/dlibc_stdio_test_%ld.txt", (long)getpid());
    snprintf(p2, sizeof(p2), "/tmp/dlibc_stdio_test_%ld_renamed.txt", (long)getpid());

    dlibc_FILE *f = dlibc_fopen(p1, "w+");
    CHECK(f != NULL);
    if (f == NULL) return;

    CHECK(dlibc_fprintf(f, "line=%d val=%.2f\n", 1, 2.5) > 0);
    const char *msg = "second line\n";
    CHECK(dlibc_fwrite(msg, 1, strlen(msg), f) == strlen(msg));
    CHECK(dlibc_fflush(f) == 0);

    CHECK(dlibc_fseek(f, 0, SEEK_SET) == 0);
    char line[64];
    CHECK(dlibc_fgets(line, (int32_t)sizeof(line), f) != NULL);
    CHECK(strcmp(line, "line=1 val=2.50\n") == 0);

    dlibc_fpos_t pos = 0;
    CHECK(dlibc_fgetpos(f, &pos) == 0);
    CHECK(dlibc_fgetc(f) == 's');
    CHECK(dlibc_ungetc('S', f) == 'S');
    CHECK(dlibc_fgetc(f) == 'S');
    CHECK(dlibc_fsetpos(f, &pos) == 0);

    char *gline = NULL;
    size_t gcap = 0;
    CHECK(dlibc_getline(&gline, &gcap, f) == (ptrdiff_t)strlen(msg));
    CHECK(gline != NULL && strcmp(gline, msg) == 0);
    dlibc_free(gline);

    CHECK(dlibc_fclose(f) == 0);
    CHECK(dlibc_rename(p1, p2) == 0);
    CHECK(dlibc_remove(p2) == 0);

    dlibc_FILE *tf = dlibc_tmpfile();
    CHECK(tf != NULL);
    if (tf != NULL) {
        CHECK(dlibc_fputs("tmp", tf) >= 0);
        dlibc_rewind(tf);
        char buf[8] = {0};
        CHECK(dlibc_fread(buf, 1, 3, tf) == 3 && strcmp(buf, "tmp") == 0);
        CHECK(dlibc_fclose(tf) == 0);
    }
}

int main(void) {
    test_printf_shim();
    test_sscanf_shim();
    test_file_io();
    printf("test_stdio: %d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
