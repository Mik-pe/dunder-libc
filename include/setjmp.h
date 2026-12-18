#ifndef _DUNDER_LIBC_SETJMP_H
#define _DUNDER_LIBC_SETJMP_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 256 bytes, 16-byte aligned: enough for arm64 (x19-x30, sp, d8-d15) and x86_64. */
typedef struct __attribute__((__aligned__(16))) {
    uint64_t __regs[32];
} jmp_buf[1];

typedef jmp_buf sigjmp_buf;

int setjmp(jmp_buf env) __attribute__((__returns_twice__));
_Noreturn void longjmp(jmp_buf env, int val);

int _setjmp(jmp_buf env) __attribute__((__returns_twice__));
_Noreturn void _longjmp(jmp_buf env, int val);

int sigsetjmp(sigjmp_buf env, int savemask) __attribute__((__returns_twice__));
_Noreturn void siglongjmp(sigjmp_buf env, int val);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_SETJMP_H */
