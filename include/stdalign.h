#ifndef _DUNDER_LIBC_STDALIGN_H
#define _DUNDER_LIBC_STDALIGN_H

#ifndef __cplusplus
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ < 202311L
#define alignas _Alignas
#define alignof _Alignof
#endif
#endif

#define __alignas_is_defined 1
#define __alignof_is_defined 1

#endif /* _DUNDER_LIBC_STDALIGN_H */
