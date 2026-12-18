#ifndef _DUNDER_LIBC_SYS_TYPES_H
#define _DUNDER_LIBC_SYS_TYPES_H

#include <stddef.h>
#include <stdint.h>

#ifndef _DUNDER_LIBC_SSIZE_T_DEFINED
#define _DUNDER_LIBC_SSIZE_T_DEFINED
typedef long ssize_t;
#endif

#ifndef _DUNDER_LIBC_OFF_T_DEFINED
#define _DUNDER_LIBC_OFF_T_DEFINED
typedef int64_t off_t;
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

typedef int32_t  pid_t;
typedef uint32_t uid_t;
typedef uint32_t gid_t;
typedef uint32_t mode_t;
typedef uint64_t dev_t;
typedef uint64_t ino_t;
typedef uint64_t nlink_t;
typedef int64_t  blksize_t;
typedef int64_t  blkcnt_t;
typedef int64_t  suseconds_t;
typedef uint32_t useconds_t;
typedef int32_t  id_t;

#endif /* _DUNDER_LIBC_SYS_TYPES_H */
