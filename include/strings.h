/* SPDX-License-Identifier: 0BSD */
#ifndef _STRINGS_H_INCLUDED
#define _STRINGS_H_INCLUDED

#include <stddef.h>
#include <_qnx.h>

__QNX_BEGIN_DECLS

int  strcasecmp(const char *a, const char *b);
int  strncasecmp(const char *a, const char *b, size_t n);
int  ffs(int v);
void bzero(void *p, size_t n);
void bcopy(const void *src, void *dst, size_t n);
int  bcmp(const void *a, const void *b, size_t n);

char *index(const char *s, int c);
char *rindex(const char *s, int c);
__QNX_END_DECLS

#endif /* _STRINGS_H_INCLUDED */
