/*
 * x86_64 (SysV AMD64 ABI) setjmp / longjmp implementation.
 * Saves/restores callee-saved rbx, rbp, r12-r15, caller rsp, and return rip.
 * Buffer layout (64 bytes used of 256 reserved):
 *   [0]  rbx
 *   [8]  rbp
 *   [16] r12
 *   [24] r13
 *   [32] r14
 *   [40] r15
 *   [48] rsp (caller stack pointer after return)
 *   [56] rip (return address)
 */

#ifdef __APPLE__
#define SYM(name) _##name
#else
#define SYM(name) name
#endif

.text

.p2align 4
.globl SYM(dlibc_setjmp)
.globl SYM(dlibc__setjmp)
.globl SYM(dlibc_sigsetjmp)
#ifdef DLIBC_EXPORT_STD
.globl SYM(setjmp)
.globl SYM(_setjmp)
.globl SYM(sigsetjmp)
#endif
#if defined(__linux__) && defined(__ELF__)
.type SYM(dlibc_setjmp), @function
.type SYM(dlibc__setjmp), @function
.type SYM(dlibc_sigsetjmp), @function
#ifdef DLIBC_EXPORT_STD
.type SYM(setjmp), @function
.type SYM(_setjmp), @function
.type SYM(sigsetjmp), @function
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
    movq %rbx, 0(%rdi)
    movq %rbp, 8(%rdi)
    movq %r12, 16(%rdi)
    movq %r13, 24(%rdi)
    movq %r14, 32(%rdi)
    movq %r15, 40(%rdi)
    leaq 8(%rsp), %rdx
    movq %rdx, 48(%rdi)
    movq 0(%rsp), %rdx
    movq %rdx, 56(%rdi)
    xorl %eax, %eax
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

.p2align 4
.globl SYM(dlibc_longjmp)
.globl SYM(dlibc__longjmp)
.globl SYM(dlibc_siglongjmp)
#ifdef DLIBC_EXPORT_STD
.globl SYM(longjmp)
.globl SYM(_longjmp)
.globl SYM(siglongjmp)
#endif
#if defined(__linux__) && defined(__ELF__)
.type SYM(dlibc_longjmp), @function
.type SYM(dlibc__longjmp), @function
.type SYM(dlibc_siglongjmp), @function
#ifdef DLIBC_EXPORT_STD
.type SYM(longjmp), @function
.type SYM(_longjmp), @function
.type SYM(siglongjmp), @function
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
    movq 0(%rdi), %rbx
    movq 8(%rdi), %rbp
    movq 16(%rdi), %r12
    movq 24(%rdi), %r13
    movq 32(%rdi), %r14
    movq 40(%rdi), %r15
    movq 48(%rdi), %rsp
    movq 56(%rdi), %rdx
    movl %esi, %eax
    testl %eax, %eax
    jnz 1f
    movl $1, %eax
1:
    jmp *%rdx
#if defined(__linux__) && defined(__ELF__)
.size SYM(dlibc_longjmp), .-SYM(dlibc_longjmp)
.size SYM(dlibc__longjmp), .-SYM(dlibc__longjmp)
.size SYM(dlibc_siglongjmp), .-SYM(dlibc_siglongjmp)
#ifdef DLIBC_EXPORT_STD
.size SYM(longjmp), .-SYM(longjmp)
.size SYM(_longjmp), .-SYM(_longjmp)
.size SYM(siglongjmp), .-SYM(siglongjmp)
#endif
.section .note.GNU-stack,"",@progbits
#endif
