#ifndef _DUNDER_LIBC_UNISTD_H
#define _DUNDER_LIBC_UNISTD_H

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define STDIN_FILENO  0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

#define F_OK 0
#define X_OK 1
#define W_OK 2
#define R_OK 4

#ifndef SEEK_SET
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#endif

extern char **environ;

ssize_t read(int fd, void *buf, size_t count);
ssize_t write(int fd, const void *buf, size_t count);
int     close(int fd);
off_t   lseek(int fd, off_t offset, int whence);
int     dup(int oldfd);
int     dup2(int oldfd, int newfd);
int     pipe(int pipefd[2]);
int     fsync(int fd);
int     isatty(int fd);
int     ftruncate(int fd, off_t length);
int     truncate(const char *path, off_t length);

int     access(const char *path, int mode);
int     unlink(const char *path);
int     rmdir(const char *path);
int     link(const char *oldpath, const char *newpath);
int     symlink(const char *target, const char *linkpath);
ssize_t readlink(const char *restrict path, char *restrict buf, size_t bufsiz);
int     chdir(const char *path);
char   *getcwd(char *buf, size_t size);

pid_t getpid(void);
pid_t getppid(void);
uid_t getuid(void);
uid_t geteuid(void);
gid_t getgid(void);
gid_t getegid(void);

pid_t fork(void);
int   execve(const char *path, char *const argv[], char *const envp[]);
int   execv(const char *path, char *const argv[]);
int   execvp(const char *file, char *const argv[]);
_Noreturn void _exit(int status);

unsigned int sleep(unsigned int seconds);
int          usleep(useconds_t usec);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_UNISTD_H */
