/*
 * ARM64 (AAPCS64 / Apple Darwin ARM64) setjmp / longjmp implementation.
 * Saves/restores callee-saved x19-x30, sp, and d8-d15.
 * Buffer layout (16-byte aligned, >= 176 bytes):
 *   [0..95]    x19-x30
 *   [96..103]  sp
 *   [104..111] reserved
 *   [112..175] d8-d15
 */

#ifdef __APPLE__
#define SYM(name) _##name
#else
#define SYM(name) name
#endif

.text

.p2align 2
.globl SYM(dlibc_setjmp)
.globl SYM(dlibc__setjmp)
.globl SYM(dlibc_sigsetjmp)
#ifdef DLIBC_EXPORT_STD
.globl SYM(setjmp)
.globl SYM(_setjmp)
.globl SYM(sigsetjmp)
#endif
#if defined(__linux__) && defined(__ELF__)
.type SYM(dlibc_setjmp), %function
.type SYM(dlibc__setjmp), %function
.type SYM(dlibc_sigsetjmp), %function
#ifdef DLIBC_EXPORT_STD
.type SYM(setjmp), %function
.type SYM(_setjmp), %function
.type SYM(sigsetjmp), %function
#endif
#endif
SYM(dlibc_setjmp):
SYM(dlibc__setjmp):
SYM(dlibc_sigsetjmp):
#ifdef DLIBC_EXPORT_STD
SYM(setjmp):
SYM(_setjmp):
SYM(sigsetjmp):
#endif
    stp x19, x20, [x0, #0]
    stp x21, x22, [x0, #16]
    stp x23, x24, [x0, #32]
    stp x25, x26, [x0, #48]
    stp x27, x28, [x0, #64]
    stp x29, x30, [x0, #80]
    mov x2, sp
    str x2, [x0, #96]
    stp d8, d9, [x0, #112]
    stp d10, d11, [x0, #128]
    stp d12, d13, [x0, #144]
    stp d14, d15, [x0, #160]
    mov w0, #0
    ret
#if defined(__linux__) && defined(__ELF__)
.size SYM(dlibc_setjmp), .-SYM(dlibc_setjmp)
.size SYM(dlibc__setjmp), .-SYM(dlibc__setjmp)
.size SYM(dlibc_sigsetjmp), .-SYM(dlibc_sigsetjmp)
#ifdef DLIBC_EXPORT_STD
.size SYM(setjmp), .-SYM(setjmp)
.size SYM(_setjmp), .-SYM(_setjmp)
.size SYM(sigsetjmp), .-SYM(sigsetjmp)
#endif
#endif

.p2align 2
.globl SYM(dlibc_longjmp)
.globl SYM(dlibc__longjmp)
.globl SYM(dlibc_siglongjmp)
#ifdef DLIBC_EXPORT_STD
.globl SYM(longjmp)
.globl SYM(_longjmp)
.globl SYM(siglongjmp)
#endif
#if defined(__linux__) && defined(__ELF__)
.type SYM(dlibc_longjmp), %function
.type SYM(dlibc__longjmp), %function
.type SYM(dlibc_siglongjmp), %function
#ifdef DLIBC_EXPORT_STD
.type SYM(longjmp), %function
.type SYM(_longjmp), %function
.type SYM(siglongjmp), %function
#endif
#endif
SYM(dlibc_longjmp):
SYM(dlibc__longjmp):
SYM(dlibc_siglongjmp):
#ifdef DLIBC_EXPORT_STD
SYM(longjmp):
SYM(_longjmp):
SYM(siglongjmp):
#endif
    ldp x19, x20, [x0, #0]
    ldp x21, x22, [x0, #16]
    ldp x23, x24, [x0, #32]
    ldp x25, x26, [x0, #48]
    ldp x27, x28, [x0, #64]
    ldp x29, x30, [x0, #80]
    ldr x2, [x0, #96]
    mov sp, x2
    ldp d8, d9, [x0, #112]
    ldp d10, d11, [x0, #128]
    ldp d12, d13, [x0, #144]
    ldp d14, d15, [x0, #160]
    cmp w1, #0
    csinc w0, w1, wzr, ne
    ret
#if defined(__linux__) && defined(__ELF__)
.size SYM(dlibc_longjmp), .-SYM(dlibc_longjmp)
.size SYM(dlibc__longjmp), .-SYM(dlibc__longjmp)
.size SYM(dlibc_siglongjmp), .-SYM(dlibc_siglongjmp)
#ifdef DLIBC_EXPORT_STD
.size SYM(longjmp), .-SYM(longjmp)
.size SYM(_longjmp), .-SYM(_longjmp)
.size SYM(siglongjmp), .-SYM(siglongjmp)
#endif
.section .note.GNU-stack,"",%progbits
#endif
