#define _POSIX_C_SOURCE 200809L
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE
#else
#define _GNU_SOURCE
#endif

#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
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

static void test_errno_time_locale_signal(void) {
    dlibc_set_errno(EINVAL);
    CHECK(*dlibc_errno_ptr() == EINVAL && dlibc_get_errno() == EINVAL);
    dlibc_set_errno(0);

    dlibc_time_t now = dlibc_time(NULL);
    CHECK(now > 1577836800LL); /* >= 2020-01-01 */

    dlibc_tm gmt, loc;
    CHECK(dlibc_gmtime_r(&now, &gmt) == &gmt);
    CHECK(dlibc_localtime_r(&now, &loc) == &loc);
    CHECK(dlibc_timegm(&gmt) == now);

    char tbuf[64];
    CHECK(dlibc_strftime(tbuf, sizeof(tbuf), "%Y-%m-%d %H:%M:%S", &gmt) == 19);
    dlibc_tm parsed;
    memset(&parsed, 0, sizeof(parsed));
    CHECK(dlibc_strptime(tbuf, "%Y-%m-%d %H:%M:%S", &parsed) != NULL);
    CHECK(parsed.tm_year == gmt.tm_year && parsed.tm_mon == gmt.tm_mon && parsed.tm_mday == gmt.tm_mday);

    dlibc_timespec ts;
    CHECK(dlibc_clock_gettime(CLOCK_REALTIME, &ts) == 0 && ts.tv_sec > 0);
    dlibc_timespec req = { 0, 1000000 }; /* 1 ms */
    CHECK(dlibc_nanosleep(&req, NULL) == 0);

    CHECK(strcmp(dlibc_setlocale(0, "C"), "C") == 0);
    dlibc_lconv *lc = dlibc_localeconv();
    CHECK(lc != NULL && strcmp(lc->decimal_point, ".") == 0);

    dlibc_sigset_t ss = 0;
    CHECK(dlibc_sigemptyset(&ss) == 0);
    CHECK(dlibc_sigaddset(&ss, SIGTERM) == 0);
    CHECK(dlibc_sigismember(&ss, SIGTERM) == 1);
    CHECK(dlibc_sigismember(&ss, SIGINT) == 0);
}

static void test_fd_stat_poll_dir(void) {
    char path[128];
    snprintf(path, sizeof(path), "/tmp/dlibc_posix_test_%ld.txt", (long)getpid());

    int32_t fd = dlibc_open_va(path, O_CREAT | O_TRUNC | O_RDWR, 0600);
    CHECK(fd >= 0);
    if (fd >= 0) {
        const char *msg = "posix-ok";
        CHECK(dlibc_write(fd, msg, strlen(msg)) == (ptrdiff_t)strlen(msg));
        CHECK(dlibc_lseek(fd, 0, SEEK_SET) == 0);

        char buf[32] = {0};
        CHECK(dlibc_read(fd, buf, sizeof(buf) - 1) == (ptrdiff_t)strlen(msg));
        CHECK(strcmp(buf, msg) == 0);

        struct dlibc_stat st;
        CHECK(dlibc_fstat(fd, &st) == 0 && st.st_size == (int64_t)strlen(msg));
        CHECK(dlibc_stat(path, &st) == 0 && S_ISREG(st.st_mode));
        CHECK(dlibc_lstat(path, &st) == 0 && S_ISREG(st.st_mode));

        int32_t fd2 = dlibc_dup(fd);
        CHECK(fd2 >= 0);
        if (fd2 >= 0) CHECK(dlibc_close(fd2) == 0);

        CHECK(dlibc_fcntl_va(fd, F_GETFL) >= 0);
        CHECK(dlibc_close(fd) == 0);
    }
    CHECK(dlibc_unlink(path) == 0);

    int32_t pfd[2] = { -1, -1 };
    CHECK(dlibc_pipe(pfd) == 0);
    if (pfd[0] >= 0 && pfd[1] >= 0) {
        CHECK(dlibc_write(pfd[1], "x", 1) == 1);
        dlibc_pollfd p = { pfd[0], POLLIN, 0 };
        CHECK(dlibc_poll(&p, 1, 100) == 1 && (p.revents & POLLIN) != 0);
        char ch = 0;
        CHECK(dlibc_read(pfd[0], &ch, 1) == 1 && ch == 'x');
        dlibc_close(pfd[0]);
        dlibc_close(pfd[1]);
    }

    dlibc_DIR *dir = dlibc_opendir("/tmp");
    CHECK(dir != NULL);
    if (dir != NULL) {
        int entries = 0;
        dlibc_dirent *de;
        while ((de = dlibc_readdir(dir)) != NULL) {
            entries++;
        }
        CHECK(entries > 0);
        CHECK(dlibc_closedir(dir) == 0);
    }
}

static void test_fnmatch_regex_glob(void) {
    CHECK(dlibc_fnmatch("*.ddr", "main.ddr", 0) == 0);
    CHECK(dlibc_fnmatch("*.ddr", "main.c", 0) != 0);

    dlibc_regex_t rx;
    dlibc_regmatch_t pm[2];
    CHECK(dlibc_regcomp(&rx, "foo([0-9]+)", 1 /* REG_EXTENDED */) == 0);
    CHECK(dlibc_regexec(&rx, "xxfoo123yy", 2, pm, 0) == 0);
    CHECK(pm[0].rm_so == 2 && pm[0].rm_eo == 8);
    CHECK(pm[1].rm_so == 5 && pm[1].rm_eo == 8);
    CHECK(dlibc_regexec(&rx, "bar", 0, NULL, 0) != 0);
    dlibc_regfree(&rx);

    dlibc_glob_t g;
    memset(&g, 0, sizeof(g));
    CHECK(dlibc_glob("/tmp/*", 0, NULL, &g) == 0 || g.gl_pathc == 0);
    dlibc_globfree(&g);
}

int main(void) {
    test_errno_time_locale_signal();
    test_fd_stat_poll_dir();
    test_fnmatch_regex_glob();
    printf("test_posix: %d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
