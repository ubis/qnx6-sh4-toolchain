/* SPDX-License-Identifier: 0BSD */
#ifndef _STRING_H_INCLUDED
#define _STRING_H_INCLUDED

#include <stddef.h>
#include <_qnx.h>

__QNX_BEGIN_DECLS

void *memcpy(void *__QNX_RESTRICT dst, const void *__QNX_RESTRICT src,
             size_t n);
void *memmove(void *dst, const void *src, size_t n);
void *memset(void *dst, int c, size_t n);
int   memcmp(const void *a, const void *b, size_t n);
void *memchr(const void *s, int c, size_t n);
void *memccpy(void *__QNX_RESTRICT dst, const void *__QNX_RESTRICT src, int c,
              size_t n);

size_t strlen(const char *s);
char  *strcpy(char *__QNX_RESTRICT dst, const char *__QNX_RESTRICT src);
char  *strncpy(char *__QNX_RESTRICT dst, const char *__QNX_RESTRICT src,
               size_t n);
char  *strcat(char *__QNX_RESTRICT dst, const char *__QNX_RESTRICT src);
char  *strncat(char *__QNX_RESTRICT dst, const char *__QNX_RESTRICT src,
               size_t n);
int    strcmp(const char *a, const char *b);
int    strncmp(const char *a, const char *b, size_t n);
int    strcoll(const char *a, const char *b);
size_t strxfrm(char *__QNX_RESTRICT dst, const char *__QNX_RESTRICT src,
               size_t n);
char  *strchr(const char *s, int c);
char  *strrchr(const char *s, int c);
char  *strstr(const char *s, const char *needle);
char  *strpbrk(const char *s, const char *set);
size_t strspn(const char *s, const char *set);
size_t strcspn(const char *s, const char *set);
char  *strtok(char *__QNX_RESTRICT s, const char *__QNX_RESTRICT sep);
char  *strtok_r(char *__QNX_RESTRICT s, const char *__QNX_RESTRICT sep,
                char **__QNX_RESTRICT save);
char  *strdup(const char *s);
char  *strerror(int err);
char  *strsignal(int sig);
int    strcasecmp(const char *a, const char *b);
int    strncasecmp(const char *a, const char *b, size_t n);
char  *strsep(char **s, const char *sep);

__QNX_END_DECLS

#endif /* _STRING_H_INCLUDED */
