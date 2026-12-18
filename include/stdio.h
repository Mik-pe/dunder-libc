#ifndef _DUNDER_LIBC_STDIO_H
#define _DUNDER_LIBC_STDIO_H

#include <stddef.h>
#include <stdarg.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct dlibc_FILE FILE;
typedef int64_t fpos_t;

#ifndef _DUNDER_LIBC_OFF_T_DEFINED
#define _DUNDER_LIBC_OFF_T_DEFINED
typedef int64_t off_t;
#endif

#ifndef _DUNDER_LIBC_SSIZE_T_DEFINED
#define _DUNDER_LIBC_SSIZE_T_DEFINED
typedef long ssize_t;
#endif

#define EOF          (-1)
#define BUFSIZ       8192
#define _IOFBF       0
#define _IOLBF       1
#define _IONBF       2
#define SEEK_SET     0
#define SEEK_CUR     1
#define SEEK_END     2
#define FILENAME_MAX 1024
#define FOPEN_MAX    64
#define L_tmpnam     32
#define TMP_MAX      10000

extern FILE *const stdin;
extern FILE *const stdout;
extern FILE *const stderr;

/* File operations */
FILE *fopen(const char *restrict path, const char *restrict mode);
FILE *freopen(const char *restrict path, const char *restrict mode,
              FILE *restrict stream);
FILE *fdopen(int fd, const char *mode);
FILE *fmemopen(void *restrict buf, size_t size, const char *restrict mode);
int   fclose(FILE *stream);
int   fflush(FILE *stream);
void  setbuf(FILE *restrict stream, char *restrict buf);
int   setvbuf(FILE *restrict stream, char *restrict buf, int mode, size_t size);
int   fileno(FILE *stream);

int   remove(const char *path);
int   rename(const char *oldpath, const char *newpath);
FILE *tmpfile(void);
char *tmpnam(char *s);

/* Character & string I/O */
int   fgetc(FILE *stream);
int   getc(FILE *stream);
int   getchar(void);
char *fgets(char *restrict s, int size, FILE *restrict stream);
int   fputc(int c, FILE *stream);
int   putc(int c, FILE *stream);
int   putchar(int c);
int   fputs(const char *restrict s, FILE *restrict stream);
int   puts(const char *s);
int   ungetc(int c, FILE *stream);

/* Direct I/O */
size_t fread(void *restrict ptr, size_t size, size_t nmemb, FILE *restrict stream);
size_t fwrite(const void *restrict ptr, size_t size, size_t nmemb, FILE *restrict stream);
ssize_t getline(char **restrict lineptr, size_t *restrict n, FILE *restrict stream);
ssize_t getdelim(char **restrict lineptr, size_t *restrict n, int delim,
                 FILE *restrict stream);

/* Positioning */
int   fseek(FILE *stream, long offset, int whence);
int   fseeko(FILE *stream, off_t offset, int whence);
long  ftell(FILE *stream);
off_t ftello(FILE *stream);
void  rewind(FILE *stream);
int   fgetpos(FILE *restrict stream, fpos_t *restrict pos);
int   fsetpos(FILE *stream, const fpos_t *pos);

/* Error handling */
void clearerr(FILE *stream);
int  feof(FILE *stream);
int  ferror(FILE *stream);
void perror(const char *s);

/* Formatted output */
int printf(const char *restrict fmt, ...);
int fprintf(FILE *restrict stream, const char *restrict fmt, ...);
int sprintf(char *restrict str, const char *restrict fmt, ...);
int snprintf(char *restrict str, size_t size, const char *restrict fmt, ...);
int dprintf(int fd, const char *restrict fmt, ...);
int asprintf(char **restrict strp, const char *restrict fmt, ...);

int vprintf(const char *restrict fmt, va_list ap);
int vfprintf(FILE *restrict stream, const char *restrict fmt, va_list ap);
int vsprintf(char *restrict str, const char *restrict fmt, va_list ap);
int vsnprintf(char *restrict str, size_t size, const char *restrict fmt, va_list ap);
int vdprintf(int fd, const char *restrict fmt, va_list ap);
int vasprintf(char **restrict strp, const char *restrict fmt, va_list ap);

/* Formatted input */
int scanf(const char *restrict fmt, ...);
int fscanf(FILE *restrict stream, const char *restrict fmt, ...);
int sscanf(const char *restrict str, const char *restrict fmt, ...);

int vscanf(const char *restrict fmt, va_list ap);
int vfscanf(FILE *restrict stream, const char *restrict fmt, va_list ap);
int vsscanf(const char *restrict str, const char *restrict fmt, va_list ap);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_STDIO_H */
