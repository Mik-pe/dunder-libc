/*
 * Minimal C11 variadic trampoline shim for dunder-libc.
 *
 * Dunder 2.7.4 can call variadic extern "C" functions, but cannot define them
 * or consume va_list. This file contains zero host libc calls; it only unpacks
 * C varargs and forwards straight into Dunder's @export'd dlibc_*_va / *3 fns.
 */

#include "dunder_libc.h"

#if defined(__APPLE__)
#define DLIBC_SHIM_O_CREAT   0x00000200
#define DLIBC_SHIM_O_TMPFILE 0
#define DLIBC_SHIM_F_GETFD   1
#define DLIBC_SHIM_F_GETFL   3
#define DLIBC_SHIM_F_GETOWN  5
#elif defined(__aarch64__)
#define DLIBC_SHIM_O_CREAT   0x00000040
#define DLIBC_SHIM_O_TMPFILE 0x00404000
#define DLIBC_SHIM_F_GETFD   1
#define DLIBC_SHIM_F_GETFL   3
#define DLIBC_SHIM_F_GETOWN  9
#else
#define DLIBC_SHIM_O_CREAT   0x00000040
#define DLIBC_SHIM_O_TMPFILE 0x00410000
#define DLIBC_SHIM_F_GETFD   1
#define DLIBC_SHIM_F_GETFL   3
#define DLIBC_SHIM_F_GETOWN  9
#endif

typedef struct {
    va_list ap;
} dlibc_va_ctx;

static void dlibc_va_next(void *raw_ctx, uint32_t kind, dlibc_va_val *out) {
    dlibc_va_ctx *ctx = (dlibc_va_ctx *)raw_ctx;
    uint64_t bits = 0;

    switch (kind) {
    case DLIBC_VA_I32: {
        int32_t v = (int32_t)va_arg(ctx->ap, int);
        bits = (uint64_t)(int64_t)v;
        break;
    }
    case DLIBC_VA_I64: {
        int64_t v = va_arg(ctx->ap, int64_t);
        bits = (uint64_t)v;
        break;
    }
    case DLIBC_VA_U32: {
        uint32_t v = (uint32_t)va_arg(ctx->ap, unsigned int);
        bits = (uint64_t)v;
        break;
    }
    case DLIBC_VA_U64: {
        uint64_t v = va_arg(ctx->ap, uint64_t);
        bits = v;
        break;
    }
    case DLIBC_VA_F64: {
        double v = va_arg(ctx->ap, double);
        __builtin_memcpy(&bits, &v, sizeof(bits));
        break;
    }
    case DLIBC_VA_PTR: {
        void *p = va_arg(ctx->ap, void *);
        bits = (uint64_t)(uintptr_t)p;
        break;
    }
    case DLIBC_VA_LONG_DBL: {
        double v = (double)va_arg(ctx->ap, long double);
        __builtin_memcpy(&bits, &v, sizeof(bits));
        break;
    }
    case DLIBC_VA_ISIZE: {
        ptrdiff_t v = va_arg(ctx->ap, ptrdiff_t);
        bits = (uint64_t)(int64_t)v;
        break;
    }
    case DLIBC_VA_USIZE: {
        size_t v = va_arg(ctx->ap, size_t);
        bits = (uint64_t)v;
        break;
    }
    case DLIBC_VA_CHAR_PTR: {
        const char *s = va_arg(ctx->ap, const char *);
        bits = (uint64_t)(uintptr_t)s;
        break;
    }
    default:
        bits = 0;
        break;
    }

    out->bits = bits;
    out->kind = kind;
    out->pad = 0;
}

static int32_t dlibc_open_dispatch(const char *path, int32_t flags, va_list ap) {
    dlibc_mode_t mode = 0;
    if ((flags & DLIBC_SHIM_O_CREAT) != 0 ||
        (DLIBC_SHIM_O_TMPFILE != 0 &&
         (flags & DLIBC_SHIM_O_TMPFILE) == DLIBC_SHIM_O_TMPFILE)) {
        mode = (dlibc_mode_t)va_arg(ap, unsigned int);
    }
    return dlibc_open3(path, flags, mode);
}

static int32_t dlibc_fcntl_dispatch(int32_t fd, int32_t cmd, va_list ap) {
    uintptr_t arg = 0;
    if (cmd != DLIBC_SHIM_F_GETFD &&
        cmd != DLIBC_SHIM_F_GETFL &&
        cmd != DLIBC_SHIM_F_GETOWN) {
        arg = va_arg(ap, uintptr_t);
    }
    return dlibc_fcntl3(fd, cmd, arg);
}

static int32_t dlibc_ioctl_dispatch(int32_t fd, unsigned long req, va_list ap) {
    void *arg = va_arg(ap, void *);
    return dlibc_ioctl3(fd, req, arg);
}

/* =========================================================================
 * Prefixed dlibc_* API
 * ========================================================================= */

int32_t dlibc_vprintf(const char *fmt, va_list ap) {
    dlibc_va_ctx ctx;
    va_copy(ctx.ap, ap);
    int32_t ret = dlibc_vprintf_va(fmt, dlibc_va_next, &ctx);
    va_end(ctx.ap);
    return ret;
}

int32_t dlibc_printf(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int32_t ret = dlibc_vprintf(fmt, ap);
    va_end(ap);
    return ret;
}

int32_t dlibc_vfprintf(dlibc_FILE *stream, const char *fmt, va_list ap) {
    dlibc_va_ctx ctx;
    va_copy(ctx.ap, ap);
    int32_t ret = dlibc_vfprintf_va(stream, fmt, dlibc_va_next, &ctx);
    va_end(ctx.ap);
    return ret;
}

int32_t dlibc_fprintf(dlibc_FILE *stream, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int32_t ret = dlibc_vfprintf(stream, fmt, ap);
    va_end(ap);
    return ret;
}

int32_t dlibc_vsprintf(char *str, const char *fmt, va_list ap) {
    dlibc_va_ctx ctx;
    va_copy(ctx.ap, ap);
    int32_t ret = dlibc_vsnprintf_va(str, SIZE_MAX, fmt, dlibc_va_next, &ctx);
    va_end(ctx.ap);
    return ret;
}

int32_t dlibc_sprintf(char *str, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int32_t ret = dlibc_vsprintf(str, fmt, ap);
    va_end(ap);
    return ret;
}

int32_t dlibc_vsnprintf(char *str, size_t size, const char *fmt, va_list ap) {
    dlibc_va_ctx ctx;
    va_copy(ctx.ap, ap);
    int32_t ret = dlibc_vsnprintf_va(str, size, fmt, dlibc_va_next, &ctx);
    va_end(ctx.ap);
    return ret;
}

int32_t dlibc_snprintf(char *str, size_t size, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int32_t ret = dlibc_vsnprintf(str, size, fmt, ap);
    va_end(ap);
    return ret;
}

int32_t dlibc_vdprintf(int32_t fd, const char *fmt, va_list ap) {
    dlibc_va_ctx ctx;
    va_copy(ctx.ap, ap);
    int32_t ret = dlibc_vdprintf_va(fd, fmt, dlibc_va_next, &ctx);
    va_end(ctx.ap);
    return ret;
}

int32_t dlibc_dprintf(int32_t fd, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int32_t ret = dlibc_vdprintf(fd, fmt, ap);
    va_end(ap);
    return ret;
}

int32_t dlibc_vasprintf(char **strp, const char *fmt, va_list ap) {
    dlibc_va_ctx ctx;
    va_copy(ctx.ap, ap);
    int32_t ret = dlibc_vasprintf_va(strp, fmt, dlibc_va_next, &ctx);
    va_end(ctx.ap);
    return ret;
}

int32_t dlibc_asprintf(char **strp, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int32_t ret = dlibc_vasprintf(strp, fmt, ap);
    va_end(ap);
    return ret;
}

int32_t dlibc_vsscanf(const char *str, const char *fmt, va_list ap) {
    dlibc_va_ctx ctx;
    va_copy(ctx.ap, ap);
    int32_t ret = dlibc_vsscanf_va(str, fmt, dlibc_va_next, &ctx);
    va_end(ctx.ap);
    return ret;
}

int32_t dlibc_sscanf(const char *str, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int32_t ret = dlibc_vsscanf(str, fmt, ap);
    va_end(ap);
    return ret;
}

int32_t dlibc_vfscanf(dlibc_FILE *stream, const char *fmt, va_list ap) {
    dlibc_va_ctx ctx;
    va_copy(ctx.ap, ap);
    int32_t ret = dlibc_vfscanf_va(stream, fmt, dlibc_va_next, &ctx);
    va_end(ctx.ap);
    return ret;
}

int32_t dlibc_fscanf(dlibc_FILE *stream, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int32_t ret = dlibc_vfscanf(stream, fmt, ap);
    va_end(ap);
    return ret;
}

int32_t dlibc_vscanf(const char *fmt, va_list ap) {
    dlibc_va_ctx ctx;
    va_copy(ctx.ap, ap);
    int32_t ret = dlibc_vscanf_va(fmt, dlibc_va_next, &ctx);
    va_end(ctx.ap);
    return ret;
}

int32_t dlibc_scanf(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int32_t ret = dlibc_vscanf(fmt, ap);
    va_end(ap);
    return ret;
}

int32_t dlibc_open_va(const char *path, int32_t flags, ...) {
    va_list ap;
    va_start(ap, flags);
    int32_t ret = dlibc_open_dispatch(path, flags, ap);
    va_end(ap);
    return ret;
}

int32_t dlibc_fcntl_va(int32_t fd, int32_t cmd, ...) {
    va_list ap;
    va_start(ap, cmd);
    int32_t ret = dlibc_fcntl_dispatch(fd, cmd, ap);
    va_end(ap);
    return ret;
}

int32_t dlibc_ioctl_va(int32_t fd, unsigned long req, ...) {
    va_list ap;
    va_start(ap, req);
    int32_t ret = dlibc_ioctl_dispatch(fd, req, ap);
    va_end(ap);
    return ret;
}

/* =========================================================================
 * Optional unprefixed standard C/POSIX exports (-DDLIBC_EXPORT_STD)
 * ========================================================================= */

#ifdef DLIBC_EXPORT_STD

int vprintf(const char *fmt, va_list ap) {
    return dlibc_vprintf(fmt, ap);
}

int printf(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int ret = dlibc_vprintf(fmt, ap);
    va_end(ap);
    return ret;
}

int vfprintf(dlibc_FILE *stream, const char *fmt, va_list ap) {
    return dlibc_vfprintf(stream, fmt, ap);
}

int fprintf(dlibc_FILE *stream, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int ret = dlibc_vfprintf(stream, fmt, ap);
    va_end(ap);
    return ret;
}

int vsprintf(char *str, const char *fmt, va_list ap) {
    return dlibc_vsprintf(str, fmt, ap);
}

int sprintf(char *str, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int ret = dlibc_vsprintf(str, fmt, ap);
    va_end(ap);
    return ret;
}

int vsnprintf(char *str, size_t size, const char *fmt, va_list ap) {
    return dlibc_vsnprintf(str, size, fmt, ap);
}

int snprintf(char *str, size_t size, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int ret = dlibc_vsnprintf(str, size, fmt, ap);
    va_end(ap);
    return ret;
}

int vdprintf(int fd, const char *fmt, va_list ap) {
    return dlibc_vdprintf(fd, fmt, ap);
}

int dprintf(int fd, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int ret = dlibc_vdprintf(fd, fmt, ap);
    va_end(ap);
    return ret;
}

int vasprintf(char **strp, const char *fmt, va_list ap) {
    return dlibc_vasprintf(strp, fmt, ap);
}

int asprintf(char **strp, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int ret = dlibc_vasprintf(strp, fmt, ap);
    va_end(ap);
    return ret;
}

int vsscanf(const char *str, const char *fmt, va_list ap) {
    return dlibc_vsscanf(str, fmt, ap);
}

int sscanf(const char *str, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int ret = dlibc_vsscanf(str, fmt, ap);
    va_end(ap);
    return ret;
}

int vfscanf(dlibc_FILE *stream, const char *fmt, va_list ap) {
    return dlibc_vfscanf(stream, fmt, ap);
}

int fscanf(dlibc_FILE *stream, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int ret = dlibc_vfscanf(stream, fmt, ap);
    va_end(ap);
    return ret;
}

int vscanf(const char *fmt, va_list ap) {
    return dlibc_vscanf(fmt, ap);
}

int scanf(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int ret = dlibc_vscanf(fmt, ap);
    va_end(ap);
    return ret;
}

int open(const char *path, int flags, ...) {
    va_list ap;
    va_start(ap, flags);
    int ret = dlibc_open_dispatch(path, flags, ap);
    va_end(ap);
    return ret;
}

int fcntl(int fd, int cmd, ...) {
    va_list ap;
    va_start(ap, cmd);
    int ret = dlibc_fcntl_dispatch(fd, cmd, ap);
    va_end(ap);
    return ret;
}

int ioctl(int fd, unsigned long req, ...) {
    va_list ap;
    va_start(ap, req);
    int ret = dlibc_ioctl_dispatch(fd, req, ap);
    va_end(ap);
    return ret;
}

#endif /* DLIBC_EXPORT_STD */
