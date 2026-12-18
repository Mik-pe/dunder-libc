#ifndef _DUNDER_LIBC_MATH_H
#define _DUNDER_LIBC_MATH_H

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__FLT_EVAL_METHOD__) && __FLT_EVAL_METHOD__ == 1
typedef double float_t;
typedef double double_t;
#else
typedef float  float_t;
typedef double double_t;
#endif

#define HUGE_VAL   __builtin_huge_val()
#define HUGE_VALF  __builtin_huge_valf()
#define HUGE_VALL  __builtin_huge_vall()
#define INFINITY   __builtin_inff()
#define NAN        __builtin_nanf("")

#define FP_NAN       0
#define FP_INFINITE  1
#define FP_ZERO      2
#define FP_SUBNORMAL 3
#define FP_NORMAL    4

#define FP_ILOGB0    (-2147483647 - 1)
#define FP_ILOGBNAN  (-2147483647 - 1)

#define MATH_ERRNO        1
#define MATH_ERREXCEPT    2
#define math_errhandling  MATH_ERRNO

#define M_E        2.71828182845904523536
#define M_LOG2E    1.44269504088896340736
#define M_LOG10E   0.434294481903251827651
#define M_LN2      0.693147180559945309417
#define M_LN10     2.30258509299404568402
#define M_PI       3.14159265358979323846
#define M_PI_2     1.57079632679489661923
#define M_PI_4     0.785398163397448309616
#define M_1_PI     0.318309886183790671538
#define M_2_PI     0.636619772367581343076
#define M_2_SQRTPI 1.12837916709551257390
#define M_SQRT2    1.41421356237309504880
#define M_SQRT1_2  0.707106781186547524401

/* Classification helpers */
int __dlibc_fpclassify(double x);
int __dlibc_fpclassifyf(float x);
int __dlibc_isfinite(double x);
int __dlibc_isfinitef(float x);
int __dlibc_isinf(double x);
int __dlibc_isinff(float x);
int __dlibc_isnan(double x);
int __dlibc_isnanf(float x);
int __dlibc_isnormal(double x);
int __dlibc_isnormalf(float x);
int __dlibc_signbit(double x);
int __dlibc_signbitf(float x);

#define fpclassify(x) (sizeof(x) == sizeof(float) ? __dlibc_fpclassifyf(x) : __dlibc_fpclassify((double)(x)))
#define isfinite(x)   (sizeof(x) == sizeof(float) ? __dlibc_isfinitef(x)   : __dlibc_isfinite((double)(x)))
#define isinf(x)      (sizeof(x) == sizeof(float) ? __dlibc_isinff(x)      : __dlibc_isinf((double)(x)))
#define isnan(x)      (sizeof(x) == sizeof(float) ? __dlibc_isnanf(x)      : __dlibc_isnan((double)(x)))
#define isnormal(x)   (sizeof(x) == sizeof(float) ? __dlibc_isnormalf(x)   : __dlibc_isnormal((double)(x)))
#define signbit(x)    (sizeof(x) == sizeof(float) ? __dlibc_signbitf(x)    : __dlibc_signbit((double)(x)))

/* Comparison macros */
#define isgreater(x, y)      __builtin_isgreater((x), (y))
#define isgreaterequal(x, y) __builtin_isgreaterequal((x), (y))
#define isless(x, y)         __builtin_isless((x), (y))
#define islessequal(x, y)    __builtin_islessequal((x), (y))
#define islessgreater(x, y)  __builtin_islessgreater((x), (y))
#define isunordered(x, y)    __builtin_isunordered((x), (y))

/* Double-precision functions */
double fabs(double x);
double copysign(double x, double y);
double fmod(double x, double y);
double remainder(double x, double y);
double remquo(double x, double y, int *quo);
double trunc(double x);
double floor(double x);
double ceil(double x);
double round(double x);
double rint(double x);
double nearbyint(double x);
long      lrint(double x);
long long llrint(double x);
long      lround(double x);
long long llround(double x);
double fmax(double x, double y);
double fmin(double x, double y);
double fdim(double x, double y);
double fma(double x, double y, double z);
double sqrt(double x);
double cbrt(double x);
double hypot(double x, double y);

double frexp(double x, int *exp);
double ldexp(double x, int exp);
double scalbn(double x, int exp);
double scalbln(double x, long exp);
double modf(double x, double *iptr);
int    ilogb(double x);
double logb(double x);
double nextafter(double x, double y);
double nexttoward(double x, long double y);
double nan(const char *tagp);

double exp(double x);
double exp2(double x);
double expm1(double x);
double log(double x);
double log2(double x);
double log10(double x);
double log1p(double x);
double pow(double x, double y);

double sin(double x);
double cos(double x);
double tan(double x);
void   sincos(double x, double *sinp, double *cosp);
double asin(double x);
double acos(double x);
double atan(double x);
double atan2(double y, double x);

double sinh(double x);
double cosh(double x);
double tanh(double x);
double asinh(double x);
double acosh(double x);
double atanh(double x);

double erf(double x);
double erfc(double x);
double tgamma(double x);
double lgamma(double x);
double lgamma_r(double x, int *signp);
double j0(double x);
double j1(double x);
double jn(int n, double x);
double y0(double x);
double y1(double x);
double yn(int n, double x);

/* Single-precision functions */
float fabsf(float x);
float copysignf(float x, float y);
float fmodf(float x, float y);
float remainderf(float x, float y);
float remquof(float x, float y, int *quo);
float truncf(float x);
float floorf(float x);
float ceilf(float x);
float roundf(float x);
float rintf(float x);
float nearbyintf(float x);
long      lrintf(float x);
long long llrintf(float x);
long      lroundf(float x);
long long llroundf(float x);
float fmaxf(float x, float y);
float fminf(float x, float y);
float fdimf(float x, float y);
float fmaf(float x, float y, float z);
float sqrtf(float x);
float cbrtf(float x);
float hypotf(float x, float y);

float frexpf(float x, int *exp);
float ldexpf(float x, int exp);
float scalbnf(float x, int exp);
float scalblnf(float x, long exp);
float modff(float x, float *iptr);
int   ilogbf(float x);
float logbf(float x);
float nextafterf(float x, float y);
float nanf(const char *tagp);

float expf(float x);
float exp2f(float x);
float expm1f(float x);
float logf(float x);
float log2f(float x);
float log10f(float x);
float log1pf(float x);
float powf(float x, float y);

float sinf(float x);
float cosf(float x);
float tanf(float x);
void  sincosf(float x, float *sinp, float *cosp);
float asinf(float x);
float acosf(float x);
float atanf(float x);
float atan2f(float y, float x);

float sinhf(float x);
float coshf(float x);
float tanhf(float x);
float asinhf(float x);
float acoshf(float x);
float atanhf(float x);

float erff(float x);
float erfcf(float x);
float tgammaf(float x);
float lgammaf(float x);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_MATH_H */
