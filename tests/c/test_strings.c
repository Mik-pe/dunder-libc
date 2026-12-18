#define _POSIX_C_SOURCE 200809L
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE
#else
#define _GNU_SOURCE
#endif

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <wchar.h>
#include <wctype.h>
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

static int norm_bool(int v) { return v != 0 ? 1 : 0; }
static int norm_cmp(int v) { return v < 0 ? -1 : (v > 0 ? 1 : 0); }

static void test_ctype(void) {
    for (int c = -1; c <= 255; c++) {
        CHECK(norm_bool(dlibc_isalnum(c))  == norm_bool(isalnum(c)));
        CHECK(norm_bool(dlibc_isalpha(c))  == norm_bool(isalpha(c)));
        CHECK(norm_bool(dlibc_isblank(c))  == norm_bool(isblank(c)));
        CHECK(norm_bool(dlibc_iscntrl(c))  == norm_bool(iscntrl(c)));
        CHECK(norm_bool(dlibc_isdigit(c))  == norm_bool(isdigit(c)));
        CHECK(norm_bool(dlibc_isgraph(c))  == norm_bool(isgraph(c)));
        CHECK(norm_bool(dlibc_islower(c))  == norm_bool(islower(c)));
        CHECK(norm_bool(dlibc_isprint(c))  == norm_bool(isprint(c)));
        CHECK(norm_bool(dlibc_ispunct(c))  == norm_bool(ispunct(c)));
        CHECK(norm_bool(dlibc_isspace(c))  == norm_bool(isspace(c)));
        CHECK(norm_bool(dlibc_isupper(c))  == norm_bool(isupper(c)));
        CHECK(norm_bool(dlibc_isxdigit(c)) == norm_bool(isxdigit(c)));
        CHECK(norm_bool(dlibc_isascii(c))  == norm_bool((c & ~0x7f) == 0));
        CHECK(dlibc_tolower(c) == tolower(c));
        CHECK(dlibc_toupper(c) == toupper(c));
        CHECK(dlibc_toascii(c) == (c & 0x7f));
    }
}

static void test_memory(void) {
    unsigned char src[128], dst1[128], dst2[128];
    for (size_t i = 0; i < sizeof(src); i++) {
        src[i] = (unsigned char)((i * 37u + 13u) & 0xffu);
    }

    for (size_t off = 0; off < 16; off++) {
        memset(dst1, 0xaa, sizeof(dst1));
        memset(dst2, 0xaa, sizeof(dst2));
        CHECK(dlibc_memcpy(dst1 + off, src + off, 73) == dst1 + off);
        memcpy(dst2 + off, src + off, 73);
        CHECK(memcmp(dst1, dst2, sizeof(dst1)) == 0);
    }

    /* Overlapping memmove forward & backward */
    memcpy(dst1, src, 96);
    memcpy(dst2, src, 96);
    CHECK(dlibc_memmove(dst1 + 7, dst1, 64) == dst1 + 7);
    memmove(dst2 + 7, dst2, 64);
    CHECK(memcmp(dst1, dst2, 96) == 0);

    CHECK(dlibc_memmove(dst1, dst1 + 11, 64) == dst1);
    memmove(dst2, dst2 + 11, 64);
    CHECK(memcmp(dst1, dst2, 96) == 0);

    /* memset & memcmp */
    CHECK(dlibc_memset(dst1 + 3, 0x5a, 77) == dst1 + 3);
    memset(dst2 + 3, 0x5a, 77);
    CHECK(memcmp(dst1, dst2, 96) == 0);
    CHECK(dlibc_memcmp(dst1, dst2, 96) == 0);
    dst1[50] = 0x5b;
    CHECK(norm_cmp(dlibc_memcmp(dst1, dst2, 96)) == norm_cmp(memcmp(dst1, dst2, 96)));
    dst1[50] = 0x01;
    CHECK(norm_cmp(dlibc_memcmp(dst1, dst2, 96)) == norm_cmp(memcmp(dst1, dst2, 96)));

    /* memchr, memrchr, memccpy, memmem */
    const char *hay = "ababaababcabaabab";
    size_t hlen = strlen(hay);
    CHECK(dlibc_memchr(hay, 'c', hlen) == memchr(hay, 'c', hlen));
    CHECK(dlibc_memchr(hay, 'z', hlen) == NULL);
    CHECK((const char *)dlibc_memrchr(hay, 'b', hlen) == hay + hlen - 1);
    CHECK(dlibc_memrchr(hay, 'z', hlen) == NULL);

    memset(dst1, 0, sizeof(dst1));
    void *endp = dlibc_memccpy(dst1, hay, 'c', hlen);
    CHECK(endp == dst1 + (size_t)((const char *)strchr(hay, 'c') - hay) + 1);
    CHECK(memcmp(dst1, hay, (size_t)((unsigned char *)endp - dst1)) == 0);
    CHECK(dlibc_memccpy(dst1, hay, 'z', 5) == NULL);

    CHECK(dlibc_memmem(hay, hlen, "ababc", 5) == hay + 5);
    CHECK(dlibc_memmem(hay, hlen, "", 0) == hay);
    CHECK(dlibc_memmem(hay, hlen, "xyz", 3) == NULL);
    CHECK(dlibc_memmem("ab", 2, "abc", 3) == NULL);

    /* explicit_bzero, bzero, bcopy, bcmp */
    memset(dst1, 0xff, 32);
    dlibc_explicit_bzero(dst1, 32);
    int all_zero = 1;
    for (int i = 0; i < 32; i++) if (dst1[i] != 0) all_zero = 0;
    CHECK(all_zero);

    memset(dst1, 0x33, 32);
    dlibc_bzero(dst1, 16);
    CHECK(dst1[0] == 0 && dst1[15] == 0 && dst1[16] == 0x33);
    dlibc_bcopy(src, dst1, 24);
    CHECK(dlibc_bcmp(src, dst1, 24) == 0);
    dst1[23] ^= 1;
    CHECK(dlibc_bcmp(src, dst1, 24) != 0);
}

static void test_strings(void) {
    char b1[128], b2[128];
    const char *samples[] = { "", "a", "hello", "hello, world!", "0123456789abcdef0123456789" };
    for (size_t i = 0; i < sizeof(samples) / sizeof(samples[0]); i++) {
        const char *s = samples[i];
        CHECK(dlibc_strlen(s) == strlen(s));
        CHECK(dlibc_strnlen(s, 4) == strnlen(s, 4));
        CHECK(dlibc_strnlen(s, 64) == strnlen(s, 64));

        dlibc_strcpy(b1, s);
        strcpy(b2, s);
        CHECK(strcmp(b1, b2) == 0);

        memset(b1, 0x7f, 16);
        memset(b2, 0x7f, 16);
        dlibc_strncpy(b1, s, 12);
        strncpy(b2, s, 12);
        CHECK(memcmp(b1, b2, 16) == 0);

        CHECK((size_t)(dlibc_stpcpy(b1, s) - b1) == strlen(s));
        CHECK(strcmp(b1, s) == 0);

        memset(b1, 0x55, 16);
        memset(b2, 0x55, 16);
        char *p1 = dlibc_stpncpy(b1, s, 10);
        char *p2 = stpncpy(b2, s, 10);
        CHECK((p1 - b1) == (p2 - b2));
        CHECK(memcmp(b1, b2, 16) == 0);
    }

    /* strlcpy / strlcat */
    memset(b1, 'X', 16);
    CHECK(dlibc_strlcpy(b1, "abcdef", 4) == 6);
    CHECK(strcmp(b1, "abc") == 0);
    CHECK(dlibc_strlcpy(b1, "hi", 0) == 2);
    CHECK(dlibc_strlcat(b1, "defgh", 6) == 8);
    CHECK(strcmp(b1, "abcde") == 0);
    CHECK(dlibc_strlcat(b1, "zz", 3) == 5);

    /* strcat / strncat */
    strcpy(b1, "foo");
    strcpy(b2, "foo");
    dlibc_strcat(b1, "bar");
    strcat(b2, "bar");
    CHECK(strcmp(b1, b2) == 0);
    dlibc_strncat(b1, "bazqux", 3);
    strncat(b2, "bazqux", 3);
    CHECK(strcmp(b1, b2) == 0);

    /* strcmp / strncmp / strcasecmp / strncasecmp */
    CHECK(norm_cmp(dlibc_strcmp("abc", "abd")) == norm_cmp(strcmp("abc", "abd")));
    CHECK(norm_cmp(dlibc_strcmp("abd", "abc")) == norm_cmp(strcmp("abd", "abc")));
    CHECK(dlibc_strcmp("abc", "abc") == 0);
    CHECK(dlibc_strncmp("abcd", "abce", 3) == 0);
    CHECK(dlibc_strcasecmp("HeLLo", "hElLo") == 0);
    CHECK(norm_cmp(dlibc_strcasecmp("abc", "ABD")) == norm_cmp(strcasecmp("abc", "ABD")));
    CHECK(dlibc_strncasecmp("AbCd", "aBcZ", 3) == 0);
    CHECK(dlibc_strcoll("abc", "abc") == 0);
    CHECK(dlibc_strxfrm(b1, "hello", 16) == 5 && strcmp(b1, "hello") == 0);

    /* search helpers */
    const char *s = "alpha:beta:gamma";
    CHECK(dlibc_strchr(s, ':') == strchr(s, ':'));
    CHECK(dlibc_strchr(s, '\0') == strchr(s, '\0'));
    CHECK(dlibc_strchr(s, 'z') == NULL);
    CHECK(dlibc_strchrnul(s, 'z') == s + strlen(s));
    CHECK(dlibc_strrchr(s, ':') == strrchr(s, ':'));
    CHECK(dlibc_index(s, 'b') == strchr(s, 'b'));
    CHECK(dlibc_rindex(s, 'a') == strrchr(s, 'a'));
    CHECK(dlibc_strstr(s, "beta") == strstr(s, "beta"));
    CHECK(dlibc_strstr(s, "") == s);
    CHECK(dlibc_strstr(s, "missing") == NULL);
    CHECK(dlibc_strcasestr(s, "BETA") == s + 6);
    CHECK(dlibc_strpbrk(s, "xy:") == strpbrk(s, "xy:"));
    CHECK(dlibc_strspn(s, "ahlp") == strspn(s, "ahlp"));
    CHECK(dlibc_strcspn(s, ":") == strcspn(s, ":"));

    /* strsep, strtok_r, strtok */
    strcpy(b1, "one,,two:three");
    char *sp = b1;
    CHECK(strcmp(dlibc_strsep(&sp, ",:"), "one") == 0);
    CHECK(strcmp(dlibc_strsep(&sp, ",:"), "") == 0);
    CHECK(strcmp(dlibc_strsep(&sp, ",:"), "two") == 0);
    CHECK(strcmp(dlibc_strsep(&sp, ",:"), "three") == 0);
    CHECK(dlibc_strsep(&sp, ",:") == NULL);

    strcpy(b1, "  alpha  beta\tgamma  ");
    char *save = NULL;
    CHECK(strcmp(dlibc_strtok_r(b1, " \t", &save), "alpha") == 0);
    CHECK(strcmp(dlibc_strtok_r(NULL, " \t", &save), "beta") == 0);
    CHECK(strcmp(dlibc_strtok_r(NULL, " \t", &save), "gamma") == 0);
    CHECK(dlibc_strtok_r(NULL, " \t", &save) == NULL);

    strcpy(b1, "a/b/c");
    CHECK(strcmp(dlibc_strtok(b1, "/"), "a") == 0);
    CHECK(strcmp(dlibc_strtok(NULL, "/"), "b") == 0);
    CHECK(strcmp(dlibc_strtok(NULL, "/"), "c") == 0);
    CHECK(dlibc_strtok(NULL, "/") == NULL);

    /* ffs / strerror / strsignal */
    CHECK(dlibc_ffs(0) == 0);
    CHECK(dlibc_ffs(1) == 1);
    CHECK(dlibc_ffs(0x10) == 5);
    CHECK(dlibc_ffsl(0x100000000LL) == 33);
    CHECK(dlibc_ffsll((int64_t)(1ULL << 63)) == 64);
    CHECK(dlibc_strerror(0) != NULL && dlibc_strlen(dlibc_strerror(0)) > 0);
    CHECK(dlibc_strerror(2) != NULL && dlibc_strlen(dlibc_strerror(2)) > 0);
    CHECK(dlibc_strerror_r(2, b1, sizeof(b1)) == 0 && dlibc_strlen(b1) > 0);
    CHECK(dlibc_strsignal(9) != NULL && dlibc_strlen(dlibc_strsignal(9)) > 0);
}

static void test_wchar_uchar(void) {
    dlibc_mbstate_t st = {0, 0};
    dlibc_wchar_t wc = 0;

    /* Valid 4-byte UTF-8 emoji U+1F600 = F0 9F 98 80 split across calls */
    const char *emoji = "\xF0\x9F\x98\x80";
    CHECK(dlibc_mbsinit(&st) != 0);
    CHECK(dlibc_mbrtowc(&wc, emoji, 2, &st) == (size_t)-2);
    CHECK(dlibc_mbsinit(&st) == 0);
    CHECK(dlibc_mbrtowc(&wc, emoji + 2, 2, &st) == 2);
    CHECK(wc == 0x1F600);
    CHECK(dlibc_mbsinit(&st) != 0);

    /* Overlong 2-byte NUL C0 80 must be rejected */
    st.count = 0; st.partial = 0;
    CHECK(dlibc_mbrtowc(&wc, "\xC0\x80", 2, &st) == (size_t)-1);

    /* UTF-8 surrogate ED A0 80 (U+D800) must be rejected */
    st.count = 0; st.partial = 0;
    CHECK(dlibc_mbrtowc(&wc, "\xED\xA0\x80", 3, &st) == (size_t)-1);

    /* Roundtrip mbrtoc16 / c16rtomb surrogate pair */
    dlibc_char16_t c16 = 0;
    st.count = 0; st.partial = 0;
    CHECK(dlibc_mbrtoc16(&c16, emoji, 4, &st) == 4 && c16 == 0xD83D);
    CHECK(dlibc_mbrtoc16(&c16, "", 0, &st) == (size_t)-3 && c16 == 0xDE00);

    char out[16];
    memset(out, 0, sizeof(out));
    st.count = 0; st.partial = 0;
    CHECK(dlibc_c16rtomb(out, 0xD83D, &st) == 0);
    CHECK(dlibc_c16rtomb(out, 0xDE00, &st) == 4);
    CHECK(memcmp(out, emoji, 4) == 0);

    /* Roundtrip mbrtoc32 / c32rtomb */
    dlibc_char32_t c32 = 0;
    st.count = 0; st.partial = 0;
    CHECK(dlibc_mbrtoc32(&c32, emoji, 4, &st) == 4 && c32 == 0x1F600);
    memset(out, 0, sizeof(out));
    st.count = 0; st.partial = 0;
    CHECK(dlibc_c32rtomb(out, 0x1F600, &st) == 4 && memcmp(out, emoji, 4) == 0);

    /* Wide string & tokenizing */
    dlibc_wchar_t wbuf[32] = { 'a', 'b', ',', 'c', 'd', ',', 'e', 0 };
    dlibc_wchar_t delim[2] = { ',', 0 };
    dlibc_wchar_t *wsave = NULL;
    dlibc_wchar_t *tok = dlibc_wcstok(wbuf, delim, &wsave);
    CHECK(tok != NULL && dlibc_wcslen(tok) == 2 && tok[0] == 'a' && tok[1] == 'b');
    tok = dlibc_wcstok(NULL, delim, &wsave);
    CHECK(tok != NULL && dlibc_wcslen(tok) == 2 && tok[0] == 'c' && tok[1] == 'd');
    tok = dlibc_wcstok(NULL, delim, &wsave);
    CHECK(tok != NULL && dlibc_wcslen(tok) == 1 && tok[0] == 'e');
    CHECK(dlibc_wcstok(NULL, delim, &wsave) == NULL);

    /* Wide ctype & wcstol */
    CHECK(dlibc_iswalpha('A') != 0);
    CHECK(dlibc_iswdigit('9') != 0);
    CHECK(dlibc_iswspace(' ') != 0);
    CHECK(dlibc_towlower('Z') == 'z');
    CHECK(dlibc_towupper('a') == 'A');
    CHECK(dlibc_iswctype('7', dlibc_wctype("digit")) != 0);
    CHECK(dlibc_towctrans('Q', dlibc_wctrans("tolower")) == 'q');

    dlibc_wchar_t wnum[] = { ' ', '-', '0', 'x', '2', 'a', '!', 0 };
    dlibc_wchar_t *wend = NULL;
    CHECK(dlibc_wcstol(wnum, &wend, 0) == -42 && wend != NULL && *wend == '!');
    dlibc_wchar_t wunum[] = { '1', '0', '1', '0', 0 };
    CHECK(dlibc_wcstoul(wunum, NULL, 2) == 10);
}

int main(void) {
    test_ctype();
    test_memory();
    test_strings();
    test_wchar_uchar();
    printf("test_strings: %d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
