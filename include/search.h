#ifndef _DUNDER_LIBC_SEARCH_H
#define _DUNDER_LIBC_SEARCH_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct entry {
    char *key;
    void *data;
} ENTRY;

typedef enum {
    FIND,
    ENTER
} ACTION;

typedef enum {
    preorder,
    postorder,
    endorder,
    leaf
} VISIT;

void *lfind(const void *key, const void *base, size_t *nmemb, size_t size,
            int (*compar)(const void *, const void *));
void *lsearch(const void *key, void *base, size_t *nmemb, size_t size,
              int (*compar)(const void *, const void *));

int    hcreate(size_t nel);
void   hdestroy(void);
ENTRY *hsearch(ENTRY item, ACTION action);

void *tsearch(const void *key, void **rootp,
              int (*compar)(const void *, const void *));
void *tfind(const void *key, void *const *rootp,
            int (*compar)(const void *, const void *));
void *tdelete(const void *restrict key, void **restrict rootp,
              int (*compar)(const void *, const void *));
void  twalk(const void *root,
            void (*action)(const void *nodep, VISIT which, int depth));

void insque(void *elem, void *prev);
void remque(void *elem);

#ifdef __cplusplus
}
#endif

#endif /* _DUNDER_LIBC_SEARCH_H */
