#ifndef _DUNDER_LIBC_TGMATH_H
#define _DUNDER_LIBC_TGMATH_H

#include <math.h>
#include <complex.h>

#if !defined(__cplusplus) && defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L

#define __DLIBC_TG1_RC(fn, x) \
    _Generic((x), \
        float _Complex:  c##fn##f, \
        double _Complex: c##fn, \
        float:           fn##f, \
        default:         fn)(x)

#define __DLIBC_TG1_R(fn, x) \
    _Generic((x), \
        float:   fn##f, \
        default: fn)(x)

#define __DLIBC_TG2_R(fn, x, y) \
    _Generic((x) + (y), \
        float:   fn##f, \
        default: fn)((x), (y))

#define acos(x)   __DLIBC_TG1_RC(acos, x)
#define asin(x)   __DLIBC_TG1_RC(asin, x)
#define atan(x)   __DLIBC_TG1_RC(atan, x)
#define acosh(x)  __DLIBC_TG1_RC(acosh, x)
#define asinh(x)  __DLIBC_TG1_RC(asinh, x)
#define atanh(x)  __DLIBC_TG1_RC(atanh, x)
#define cos(x)    __DLIBC_TG1_RC(cos, x)
#define sin(x)    __DLIBC_TG1_RC(sin, x)
#define tan(x)    __DLIBC_TG1_RC(tan, x)
#define cosh(x)   __DLIBC_TG1_RC(cosh, x)
#define sinh(x)   __DLIBC_TG1_RC(sinh, x)
#define tanh(x)   __DLIBC_TG1_RC(tanh, x)
#define exp(x)    __DLIBC_TG1_RC(exp, x)
#define log(x)    __DLIBC_TG1_RC(log, x)
#define sqrt(x)   __DLIBC_TG1_RC(sqrt, x)

#define fabs(x) \
    _Generic((x), \
        float _Complex:  cabsf, \
        double _Complex: cabs, \
        float:           fabsf, \
        default:         fabs)(x)

#define pow(x, y) \
    _Generic((x) + (y), \
        float _Complex:  cpowf, \
        double _Complex: cpow, \
        float:           powf, \
        default:         pow)((x), (y))

#define atan2(y, x)     __DLIBC_TG2_R(atan2, y, x)
#define cbrt(x)         __DLIBC_TG1_R(cbrt, x)
#define ceil(x)         __DLIBC_TG1_R(ceil, x)
#define copysign(x, y)  __DLIBC_TG2_R(copysign, x, y)
#define erf(x)          __DLIBC_TG1_R(erf, x)
#define erfc(x)         __DLIBC_TG1_R(erfc, x)
#define exp2(x)         __DLIBC_TG1_R(exp2, x)
#define expm1(x)        __DLIBC_TG1_R(expm1, x)
#define fdim(x, y)      __DLIBC_TG2_R(fdim, x, y)
#define floor(x)        __DLIBC_TG1_R(floor, x)
#define fmax(x, y)      __DLIBC_TG2_R(fmax, x, y)
#define fmin(x, y)      __DLIBC_TG2_R(fmin, x, y)
#define fmod(x, y)      __DLIBC_TG2_R(fmod, x, y)
#define hypot(x, y)     __DLIBC_TG2_R(hypot, x, y)
#define ilogb(x)        __DLIBC_TG1_R(ilogb, x)
#define lgamma(x)       __DLIBC_TG1_R(lgamma, x)
#define llrint(x)       __DLIBC_TG1_R(llrint, x)
#define llround(x)      __DLIBC_TG1_R(llround, x)
#define log10(x)        __DLIBC_TG1_R(log10, x)
#define log1p(x)        __DLIBC_TG1_R(log1p, x)
#define log2(x)         __DLIBC_TG1_R(log2, x)
#define logb(x)         __DLIBC_TG1_R(logb, x)
#define lrint(x)        __DLIBC_TG1_R(lrint, x)
#define lround(x)       __DLIBC_TG1_R(lround, x)
#define nearbyint(x)    __DLIBC_TG1_R(nearbyint, x)
#define nextafter(x, y) __DLIBC_TG2_R(nextafter, x, y)
#define remainder(x, y) __DLIBC_TG2_R(remainder, x, y)
#define rint(x)         __DLIBC_TG1_R(rint, x)
#define round(x)        __DLIBC_TG1_R(round, x)
#define tgamma(x)       __DLIBC_TG1_R(tgamma, x)
#define trunc(x)        __DLIBC_TG1_R(trunc, x)

#endif

#endif /* _DUNDER_LIBC_TGMATH_H */
