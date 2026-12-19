/* SPDX-License-Identifier: 0BSD */
#ifndef _SEARCH_H_INCLUDED
#define _SEARCH_H_INCLUDED

#include <stddef.h>
#include <_qnx.h>

typedef struct {
	char *key;
	void *data;
} ENTRY;

typedef enum {
	FIND,
	ENTER
} ACTION;

__QNX_BEGIN_DECLS
int    hcreate(size_t n);
void   hdestroy(void);
ENTRY *hsearch(ENTRY item, ACTION action);
void  *lsearch(const void *key, void *base, size_t *n, size_t size,
               int (*cmp)(const void *, const void *));
void  *lfind(const void *key, const void *base, size_t *n, size_t size,
             int (*cmp)(const void *, const void *));
__QNX_END_DECLS

#endif /* _SEARCH_H_INCLUDED */
