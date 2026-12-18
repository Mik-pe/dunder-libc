#ifndef _DUNDER_LIBC_FCNTL_H
#define _DUNDER_LIBC_FCNTL_H

#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define O_RDONLY   0
#define O_WRONLY   1
#define O_RDWR     2
#define O_ACCMODE  3

#if defined(__APPLE__)
#define O_NONBLOCK  0x00000004
#define O_APPEND    0x00000008
#define O_NOFOLLOW  0x00000100
#define O_CREAT     0x00000200
#define O_TRUNC     0x00000400
#define O_EXCL      0x00000800
#define O_NOCTTY    0x00020000
#define O_DIRECTORY 0x00100000
#define O_CLOEXEC   0x01000000

#define F_DUPFD         0
#define F_GETFD         1
#define F_SETFD         2
#define F_GETFL         3
#define F_SETFL         4
#define F_GETOWN        5
#define F_SETOWN        6
#define F_GETLK         7
#define F_SETLK         8
#define F_SETLKW        9
#define F_DUPFD_CLOEXEC 67
#elif defined(__aarch64__) /* Linux arm64 */
#define O_CREAT     0x00000040
#define O_EXCL      0x00000080
#define O_NOCTTY    0x00000100
#define O_TRUNC     0x00000200
#define O_APPEND    0x00000400
#define O_NONBLOCK  0x00000800
#define O_DIRECTORY 0x00004000
#define O_NOFOLLOW  0x00008000
#define O_CLOEXEC   0x00080000

#define F_DUPFD         0
#define F_GETFD         1
#define F_SETFD         2
#define F_GETFL         3
#define F_SETFL         4
#define F_GETLK         5
#define F_SETLK         6
#define F_SETLKW        7
#define F_SETOWN        8
#define F_GETOWN        9
#define F_DUPFD_CLOEXEC 1030
#else /* Linux x86_64 */
#define O_CREAT     0x00000040
#define O_EXCL      0x00000080
#define O_NOCTTY    0x00000100
#define O_TRUNC     0x00000200
#define O_APPEND    0x00000400
#define O_NONBLOCK  0x00000800
#define O_DIRECTORY 0x00010000
#define O_NOFOLLOW  0x00020000
#define O_CLOEXEC   0x00080000

#define F_DUPFD         0
#define F_GETFD         1
#define F_SETFD         2
#define F_GETFL         3
#define F_SETFL         4
#define F_GETLK         5
#define F_SETLK         6
#define F_SETLKW        7
#define F_SETOWN        8
#define F_GETOWN        9
#define F_DUPFD_CLOEXEC 1030
#endif

#define FD_CLOEXEC 1
#define AT_FDCWD   (-100)

int open(const char *path, int oflag, ...);
int creat(const char *path, mode_t mode);
int fcntl(int fd, int cmd, ...);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_FCNTL_H */
