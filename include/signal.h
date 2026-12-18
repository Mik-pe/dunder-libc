#ifndef _DUNDER_LIBC_SIGNAL_H
#define _DUNDER_LIBC_SIGNAL_H

#include <stdint.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int sig_atomic_t;
typedef uint64_t sigset_t;
typedef void (*sighandler_t)(int);

#define SIG_DFL ((sighandler_t)0)
#define SIG_IGN ((sighandler_t)1)
#define SIG_ERR ((sighandler_t)-1)

#define SIGHUP   1
#define SIGINT   2
#define SIGQUIT  3
#define SIGILL   4
#define SIGTRAP  5
#define SIGABRT  6
#define SIGFPE   8
#define SIGKILL  9
#define SIGSEGV  11
#define SIGPIPE  13
#define SIGALRM  14
#define SIGTERM  15

#if defined(__APPLE__)
#define SIGBUS   10
#define SIGSYS   12
#define SIGURG   16
#define SIGSTOP  17
#define SIGTSTP  18
#define SIGCONT  19
#define SIGCHLD  20
#define SIGTTIN  21
#define SIGTTOU  22
#define SIGUSR1  30
#define SIGUSR2  31
#else
#define SIGBUS   7
#define SIGUSR1  10
#define SIGUSR2  12
#define SIGCHLD  17
#define SIGCONT  18
#define SIGSTOP  19
#define SIGTSTP  20
#define SIGTTIN  21
#define SIGTTOU  22
#define SIGURG   23
#define SIGSYS   31
#endif

#define SIG_BLOCK   1
#define SIG_UNBLOCK 2
#define SIG_SETMASK 3

struct sigaction {
    sighandler_t sa_handler;
    sigset_t     sa_mask;
    int          sa_flags;
};

sighandler_t signal(int signum, sighandler_t handler);
int          raise(int sig);
int          kill(pid_t pid, int sig);
int          sigemptyset(sigset_t *set);
int          sigfillset(sigset_t *set);
int          sigaddset(sigset_t *set, int signum);
int          sigdelset(sigset_t *set, int signum);
int          sigismember(const sigset_t *set, int signum);
int          sigaction(int signum, const struct sigaction *restrict act,
                       struct sigaction *restrict oldact);
int          sigprocmask(int how, const sigset_t *restrict set,
                         sigset_t *restrict oldset);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_SIGNAL_H */
