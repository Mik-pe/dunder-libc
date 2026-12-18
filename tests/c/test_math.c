#define _POSIX_C_SOURCE 200809L
#if defined(__APPLE__)
#define _DARWIN_C_SOURCE
#else
#define _GNU_SOURCE
#endif

#include <complex.h>
#include <fenv.h>
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <dunder_libc.h>

static int g_pass = 0;
static int g_fail = 0;

#define CHECK(cond) do { \
    if (cond) { \
        g_pass++; \
    } else { \
        g_fail++; \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
    } \
} while (0)

#define CHECK_NEAR(a, b, tol) do { \
    double _a = (a), _b = (b), _t = (tol); \
    double _diff = fabs(_a - _b); \
    double _scale = fabs(_b) > 1.0 ? fabs(_b) : 1.0; \
    if (isfinite(_a) && isfinite(_b) && _diff <= _t * _scale) { \
        g_pass++; \
    } else { \
        g_fail++; \
        fprintf(stderr, "FAIL %s:%d: %.17g vs %.17g (diff=%.3e, tol=%.3e)\n", \
                __FILE__, __LINE__, _a, _b, _diff, _t * _scale); \
    } \
} while (0)

static void test_classify_and_rounding(void) {
    double z = 0.0, nz = -0.0, inf = INFINITY, ninf = -INFINITY, qnan = NAN;
    double sub = 5e-324;

    CHECK(dlibc_isnan(qnan) != 0 && dlibc_isnan(1.0) == 0);
    CHECK(dlibc_isinf(inf) != 0 && dlibc_isinf(ninf) != 0 && dlibc_isinf(1.0) == 0);
    CHECK(dlibc_isfinite(1.0) != 0 && dlibc_isfinite(inf) == 0 && dlibc_isfinite(qnan) == 0);
    CHECK(dlibc_isnormal(1.0) != 0 && dlibc_isnormal(sub) == 0 && dlibc_isnormal(z) == 0);
    CHECK(dlibc_signbit(nz) != 0 && dlibc_signbit(z) == 0 && dlibc_signbit(ninf) != 0);
    CHECK(dlibc_fpclassify(z) == FP_ZERO);
    CHECK(dlibc_fpclassify(sub) == FP_SUBNORMAL);
    CHECK(dlibc_fpclassify(1.5) == FP_NORMAL);
    CHECK(dlibc_fpclassify(inf) == FP_INFINITE);
    CHECK(dlibc_fpclassify(qnan) == FP_NAN);

    CHECK(dlibc_isnanf(NAN) != 0 && dlibc_isinff(INFINITY) != 0);
    CHECK(dlibc_isfinitef(1.0f) != 0 && dlibc_signbitf(-0.0f) != 0);

    CHECK(dlibc_fabs(-3.5) == 3.5);
    CHECK(dlibc_signbit(dlibc_copysign(1.0, -0.0)) != 0);
    CHECK(dlibc_trunc(-2.9) == -2.0 && dlibc_floor(-2.1) == -3.0);
    CHECK(dlibc_ceil(2.1) == 3.0 && dlibc_round(2.5) == 3.0 && dlibc_round(-2.5) == -3.0);
    CHECK(dlibc_lround(-3.6) == -4 && dlibc_llround(3.6) == 4);
    CHECK(dlibc_fmax(1.0, qnan) == 1.0 && dlibc_fmin(qnan, 2.0) == 2.0);
    CHECK(dlibc_fdim(5.0, 2.0) == 3.0 && dlibc_fdim(2.0, 5.0) == 0.0);
    CHECK_NEAR(dlibc_fmod(5.3, 2.0), fmod(5.3, 2.0), 1e-14);
    CHECK_NEAR(dlibc_remainder(5.3, 2.0), remainder(5.3, 2.0), 1e-14);
    CHECK_NEAR(dlibc_fma(1.5, 2.5, -0.75), fma(1.5, 2.5, -0.75), 1e-15);

    int32_t exp = 0;
    double m = dlibc_frexp(12.0, &exp);
    CHECK_NEAR(m, 0.75, 1e-15);
    CHECK(exp == 4);
    CHECK(dlibc_ldexp(0.75, 4) == 12.0);
    CHECK(dlibc_ilogb(16.0) == 4);
    CHECK(dlibc_nextafter(1.0, 2.0) == 1.0 + DBL_EPSILON);

    double ip = 0.0;
    double fp = dlibc_modf(-3.25, &ip);
    CHECK(ip == -3.0 && fp == -0.25);
}

static void test_transcendentals(void) {
    const double trig_xs[] = { -1e6, -100.0, -3.141592653589793, -1.0, -0.25, 0.0, 0.25, 1.0, 2.5, 100.0, 1e6 };
    for (size_t i = 0; i < sizeof(trig_xs) / sizeof(trig_xs[0]); i++) {
        double x = trig_xs[i];
        CHECK_NEAR(dlibc_sin(x), sin(x), 1e-11);
        CHECK_NEAR(dlibc_cos(x), cos(x), 1e-11);
        double s = 0.0, c = 0.0;
        dlibc_sincos(x, &s, &c);
        CHECK_NEAR(s, sin(x), 1e-11);
        CHECK_NEAR(c, cos(x), 1e-11);
        CHECK_NEAR(s * s + c * c, 1.0, 1e-13);
    }
    CHECK_NEAR(dlibc_tan(0.7), tan(0.7), 1e-12);
    CHECK_NEAR(dlibc_asin(0.6), asin(0.6), 1e-12);
    CHECK_NEAR(dlibc_acos(0.6), acos(0.6), 1e-12);
    CHECK_NEAR(dlibc_atan(1.5), atan(1.5), 1e-12);
    CHECK_NEAR(dlibc_atan2(-1.0, -1.0), atan2(-1.0, -1.0), 1e-12);

    const double exp_xs[] = { -20.0, -1.0, -1e-8, 0.0, 1e-8, 0.5, 1.0, 10.0, 50.0 };
    for (size_t i = 0; i < sizeof(exp_xs) / sizeof(exp_xs[0]); i++) {
        double x = exp_xs[i];
        CHECK_NEAR(dlibc_exp(x), exp(x), 1e-12);
        CHECK_NEAR(dlibc_exp2(x), exp2(x), 1e-12);
        CHECK_NEAR(dlibc_expm1(x), expm1(x), 1e-12);
        CHECK_NEAR(dlibc_sinh(x), sinh(x), 1e-12);
        CHECK_NEAR(dlibc_cosh(x), cosh(x), 1e-12);
        CHECK_NEAR(dlibc_tanh(x), tanh(x), 1e-12);
    }

    const double log_xs[] = { 1e-100, 0.01, 0.5, 1.0, 2.718281828459045, 10.0, 1e50 };
    for (size_t i = 0; i < sizeof(log_xs) / sizeof(log_xs[0]); i++) {
        double x = log_xs[i];
        CHECK_NEAR(dlibc_log(x), log(x), 1e-12);
        CHECK_NEAR(dlibc_log2(x), log2(x), 1e-12);
        CHECK_NEAR(dlibc_log10(x), log10(x), 1e-12);
    }
    CHECK_NEAR(dlibc_log1p(1e-9), log1p(1e-9), 1e-12);
    CHECK_NEAR(dlibc_asinh(3.0), asinh(3.0), 1e-12);
    CHECK_NEAR(dlibc_acosh(3.0), acosh(3.0), 1e-12);
    CHECK_NEAR(dlibc_atanh(0.4), atanh(0.4), 1e-12);

    /* pow edge cases & normal values */
    CHECK_NEAR(dlibc_pow(2.5, 3.5), pow(2.5, 3.5), 1e-12);
    CHECK(dlibc_pow(-2.0, 3.0) == -8.0);
    CHECK(dlibc_pow(-2.0, 4.0) == 16.0);
    CHECK(dlibc_isnan(dlibc_pow(-2.0, 0.5)) != 0);
    CHECK(dlibc_pow(1.0, NAN) == 1.0);
    CHECK(dlibc_pow(NAN, 0.0) == 1.0);

    /* sqrt, cbrt, hypot overflow safety */
    CHECK_NEAR(dlibc_sqrt(2.0), sqrt(2.0), 1e-15);
    CHECK_NEAR(dlibc_cbrt(-27.0), -3.0, 1e-13);
    CHECK_NEAR(dlibc_hypot(3.0, 4.0), 5.0, 1e-14);
    CHECK_NEAR(dlibc_hypot(1e200, 1e200), hypot(1e200, 1e200), 1e-12);
    CHECK_NEAR(dlibc_hypot(1e-200, 1e-200), hypot(1e-200, 1e-200), 1e-12);

    /* Special functions */
    const double sp_xs[] = { -2.5, -0.5, 0.0, 0.5, 1.0, 2.5, 5.0 };
    for (size_t i = 0; i < sizeof(sp_xs) / sizeof(sp_xs[0]); i++) {
        double x = sp_xs[i];
        CHECK_NEAR(dlibc_erf(x), erf(x), 1e-12);
        CHECK_NEAR(dlibc_erfc(x), erfc(x), 1e-12);
    }
    CHECK_NEAR(dlibc_tgamma(0.5), tgamma(0.5), 1e-12);
    CHECK_NEAR(dlibc_tgamma(6.0), 120.0, 1e-12);
    CHECK_NEAR(dlibc_lgamma(5.5), lgamma(5.5), 1e-12);
    int32_t sg = 0;
    CHECK_NEAR(dlibc_lgamma_r(-2.5, &sg), lgamma(-2.5), 1e-11);
    CHECK(sg == -1);

    const double b_xs[] = { 0.5, 1.5, 5.0, 10.0 };
    for (size_t i = 0; i < sizeof(b_xs) / sizeof(b_xs[0]); i++) {
        double x = b_xs[i];
        CHECK_NEAR(dlibc_j0(x), j0(x), 1e-10);
        CHECK_NEAR(dlibc_j1(x), j1(x), 1e-10);
        CHECK_NEAR(dlibc_jn(3, x), jn(3, x), 1e-10);
        CHECK_NEAR(dlibc_y0(x), y0(x), 1e-10);
        CHECK_NEAR(dlibc_y1(x), y1(x), 1e-10);
        CHECK_NEAR(dlibc_yn(2, x), yn(2, x), 1e-10);
    }

    /* Single-precision spot checks */
    CHECK_NEAR(dlibc_sinf(0.5f), sinf(0.5f), 1e-6);
    CHECK_NEAR(dlibc_cosf(0.5f), cosf(0.5f), 1e-6);
    CHECK_NEAR(dlibc_expf(1.25f), expf(1.25f), 1e-6);
    CHECK_NEAR(dlibc_logf(3.0f), logf(3.0f), 1e-6);
    CHECK_NEAR(dlibc_powf(2.0f, 3.5f), powf(2.0f, 3.5f), 1e-5);
    CHECK_NEAR(dlibc_erff(1.0f), erff(1.0f), 1e-6);
    CHECK_NEAR(dlibc_tgammaf(4.0f), 6.0f, 1e-5);
}

static void test_complex_and_fenv(void) {
    dlibc_complex z = { 3.0, 4.0 };
    double _Complex hz = 3.0 + 4.0 * I;

    CHECK(dlibc_creal(z) == 3.0 && dlibc_cimag(z) == 4.0);
    CHECK(dlibc_conj(z).re == 3.0 && dlibc_conj(z).im == -4.0);
    CHECK_NEAR(dlibc_cabs(z), 5.0, 1e-14);
    CHECK_NEAR(dlibc_carg(z), carg(hz), 1e-13);

    dlibc_complex cs = dlibc_csqrt(z);
    double _Complex hcs = csqrt(hz);
    CHECK_NEAR(cs.re, creal(hcs), 1e-12);
    CHECK_NEAR(cs.im, cimag(hcs), 1e-12);

    dlibc_complex ce = dlibc_cexp((dlibc_complex){ 0.5, 1.2 });
    double _Complex hce = cexp(0.5 + 1.2 * I);
    CHECK_NEAR(ce.re, creal(hce), 1e-12);
    CHECK_NEAR(ce.im, cimag(hce), 1e-12);

    dlibc_complex cl = dlibc_clog(z);
    double _Complex hcl = clog(hz);
    CHECK_NEAR(cl.re, creal(hcl), 1e-12);
    CHECK_NEAR(cl.im, cimag(hcl), 1e-12);

    dlibc_complexf zf = { 3.0f, 4.0f };
    CHECK_NEAR(dlibc_cabsf(zf), 5.0f, 1e-5);

    /* fenv round-trip */
    int32_t orig = dlibc_fegetround();
    CHECK(orig >= 0);
    dlibc_fenv_t env;
    CHECK(dlibc_fegetenv(&env) == 0);
    CHECK(dlibc_feclearexcept(0) == 0);
#if defined(__x86_64__)
    CHECK(dlibc_feclearexcept(FE_ALL_EXCEPT) == 0);
#else
    CHECK(dlibc_feclearexcept(FE_ALL_EXCEPT) == -1);
#endif
    CHECK(dlibc_fesetround(orig) == 0);
    CHECK(dlibc_fesetenv(&env) == 0);
}

int main(void) {
    test_classify_and_rounding();
    test_transcendentals();
    test_complex_and_fenv();
    printf("test_math: %d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
