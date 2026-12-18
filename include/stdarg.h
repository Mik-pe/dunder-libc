#ifndef _DUNDER_LIBC_STDARG_H
#define _DUNDER_LIBC_STDARG_H

#ifndef _DUNDER_LIBC_VA_LIST_DEFINED
#define _DUNDER_LIBC_VA_LIST_DEFINED
typedef __builtin_va_list va_list;
#endif

#define va_start(ap, param) __builtin_va_start(ap, param)
#define va_end(ap)          __builtin_va_end(ap)
#define va_arg(ap, type)    __builtin_va_arg(ap, type)
#define va_copy(dest, src)  __builtin_va_copy(dest, src)
#define __va_copy(dest, src) __builtin_va_copy(dest, src)

#endif /* _DUNDER_LIBC_STDARG_H */
