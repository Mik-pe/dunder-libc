#ifndef _DUNDER_LIBC_TIME_H
#define _DUNDER_LIBC_TIME_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _DUNDER_LIBC_TIME_T_DEFINED
#define _DUNDER_LIBC_TIME_T_DEFINED
typedef int64_t time_t;
#endif

#ifndef _DUNDER_LIBC_CLOCK_T_DEFINED
#define _DUNDER_LIBC_CLOCK_T_DEFINED
typedef int64_t clock_t;
#endif

#ifndef _DUNDER_LIBC_CLOCKID_T_DEFINED
#define _DUNDER_LIBC_CLOCKID_T_DEFINED
typedef int32_t clockid_t;
#endif

#define CLOCKS_PER_SEC ((clock_t)1000000)
#define TIME_UTC       1

#if defined(__APPLE__)
#define CLOCK_REALTIME           0
#define CLOCK_MONOTONIC          6
#define CLOCK_PROCESS_CPUTIME_ID 12
#define CLOCK_THREAD_CPUTIME_ID  16
#else
#define CLOCK_REALTIME           0
#define CLOCK_MONOTONIC          1
#define CLOCK_PROCESS_CPUTIME_ID 2
#define CLOCK_THREAD_CPUTIME_ID  3
#endif

#ifndef _DUNDER_LIBC_TIMESPEC_DEFINED
#define _DUNDER_LIBC_TIMESPEC_DEFINED
struct timespec {
    time_t tv_sec;
    long   tv_nsec;
};
#endif

struct tm {
    int   tm_sec;
    int   tm_min;
    int   tm_hour;
    int   tm_mday;
    int   tm_mon;
    int   tm_year;
    int   tm_wday;
    int   tm_yday;
    int   tm_isdst;
    long  tm_gmtoff;
    const char *tm_zone;
};

clock_t    clock(void);
double     difftime(time_t time1, time_t time0);
time_t     mktime(struct tm *tm);
time_t     timegm(struct tm *tm);
time_t     time(time_t *tloc);
int        timespec_get(struct timespec *ts, int base);
char      *asctime(const struct tm *tm);
char      *asctime_r(const struct tm *restrict tm, char *restrict buf);
char      *ctime(const time_t *timep);
char      *ctime_r(const time_t *timep, char *buf);
struct tm *gmtime(const time_t *timep);
struct tm *gmtime_r(const time_t *restrict timep, struct tm *restrict result);
struct tm *localtime(const time_t *timep);
struct tm *localtime_r(const time_t *restrict timep, struct tm *restrict result);
size_t     strftime(char *restrict s, size_t max, const char *restrict format,
                    const struct tm *restrict tm);
char      *strptime(const char *restrict s, const char *restrict format,
                    struct tm *restrict tm);
int        clock_gettime(clockid_t clk_id, struct timespec *tp);
int        clock_getres(clockid_t clk_id, struct timespec *res);
int        nanosleep(const struct timespec *req, struct timespec *rem);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_TIME_H */
