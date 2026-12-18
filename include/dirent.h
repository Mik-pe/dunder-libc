#ifndef _DUNDER_LIBC_DIRENT_H
#define _DUNDER_LIBC_DIRENT_H

#include <stdint.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DT_UNKNOWN 0
#define DT_FIFO    1
#define DT_CHR     2
#define DT_DIR     4
#define DT_BLK     6
#define DT_REG     8
#define DT_LNK     10
#define DT_SOCK    12

/* Normalized dirent layout matching DlibcDirent in src/types.ddr */
struct dirent {
    uint64_t d_ino;
    int64_t  d_off;
    uint16_t d_reclen;
    uint8_t  d_type;
    uint8_t  d_pad;
    char     d_name[256];
};

typedef struct dlibc_DIR DIR;

DIR           *opendir(const char *name);
struct dirent *readdir(DIR *dirp);
void           rewinddir(DIR *dirp);
int            closedir(DIR *dirp);
int            dirfd(DIR *dirp);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_DIRENT_H */
