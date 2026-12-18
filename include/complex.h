#ifndef _DUNDER_LIBC_COMPLEX_H
#define _DUNDER_LIBC_COMPLEX_H

#ifndef __cplusplus
#define complex   _Complex
#define _Complex_I ((const float _Complex)__extension__(1.0fi))
#define I         _Complex_I
#endif

#ifdef __cplusplus
extern "C" {
#endif

double         creal(double _Complex z);
double         cimag(double _Complex z);
double _Complex conj(double _Complex z);
double         cabs(double _Complex z);
double         carg(double _Complex z);
double _Complex cproj(double _Complex z);
double _Complex csqrt(double _Complex z);
double _Complex cexp(double _Complex z);
double _Complex clog(double _Complex z);
double _Complex cpow(double _Complex x, double _Complex y);
double _Complex csin(double _Complex z);
double _Complex ccos(double _Complex z);
double _Complex ctan(double _Complex z);
double _Complex csinh(double _Complex z);
double _Complex ccosh(double _Complex z);
double _Complex ctanh(double _Complex z);
double _Complex casin(double _Complex z);
double _Complex cacos(double _Complex z);
double _Complex catan(double _Complex z);
double _Complex casinh(double _Complex z);
double _Complex cacosh(double _Complex z);
double _Complex catanh(double _Complex z);

float          crealf(float _Complex z);
float          cimagf(float _Complex z);
float _Complex conjf(float _Complex z);
float          cabsf(float _Complex z);
float          cargf(float _Complex z);
float _Complex cprojf(float _Complex z);
float _Complex csqrtf(float _Complex z);
float _Complex cexpf(float _Complex z);
float _Complex clogf(float _Complex z);
float _Complex cpowf(float _Complex x, float _Complex y);
float _Complex csinf(float _Complex z);
float _Complex ccosf(float _Complex z);
float _Complex ctanf(float _Complex z);
float _Complex csinhf(float _Complex z);
float _Complex ccoshf(float _Complex z);
float _Complex ctanhf(float _Complex z);
float _Complex casinf(float _Complex z);
float _Complex cacosf(float _Complex z);
float _Complex catanf(float _Complex z);
float _Complex casinhf(float _Complex z);
float _Complex cacoshf(float _Complex z);
float _Complex catanhf(float _Complex z);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_COMPLEX_H */
