/* SPDX-License-Identifier: 0BSD */
#ifndef _STDLIB_H_INCLUDED
#define _STDLIB_H_INCLUDED

#include <stddef.h>
#include <_qnx.h>

__QNX_BEGIN_DECLS

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#define RAND_MAX     32767
#define MB_CUR_MAX   1

typedef struct {
	int quot;
	int rem;
} div_t;
typedef struct {
	long quot;
	long rem;
} ldiv_t;
typedef struct {
	long long quot;
	long long rem;
} lldiv_t;

void *malloc(size_t size);
void *calloc(size_t n, size_t size);
void *realloc(void *p, size_t size);
void  free(void *p);
void *memalign(size_t align, size_t size);
int   posix_memalign(void **p, size_t align, size_t size);
void *alloca(size_t size);
#define alloca(n) __builtin_alloca(n)

__QNX_NORETURN void abort(void);
__QNX_NORETURN void exit(int status);
__QNX_NORETURN void _Exit(int status);
int                 atexit(void (*fn)(void));
char               *getenv(const char *name);
int                 setenv(const char *name, const char *value, int overwrite);
void                unsetenv(const char *name);
int                 putenv(char *s);
int                 system(const char *cmd);

int       atoi(const char *s);
long      atol(const char *s);
long long atoll(const char *s);
double    atof(const char *s);
long strtol(const char *__QNX_RESTRICT s, char **__QNX_RESTRICT end, int base);
unsigned long strtoul(const char *__QNX_RESTRICT s, char **__QNX_RESTRICT end,
                      int base);
long long     strtoll(const char *__QNX_RESTRICT s, char **__QNX_RESTRICT end,
                      int base);
unsigned long long strtoull(const char *__QNX_RESTRICT s,
                            char **__QNX_RESTRICT end, int base);
double strtod(const char *__QNX_RESTRICT s, char **__QNX_RESTRICT end);
float  strtof(const char *__QNX_RESTRICT s, char **__QNX_RESTRICT end);

int  rand(void);
void srand(unsigned seed);
int  rand_r(unsigned *seed);
long lrand48(void);
void srand48(long seed);

void  qsort(void *base, size_t n, size_t size,
            int (*cmp)(const void *, const void *));
void *bsearch(const void *key, const void *base, size_t n, size_t size,
              int (*cmp)(const void *, const void *));

int    abs(int v);
long   labs(long v);
div_t  div(int n, int d);
ldiv_t ldiv(long n, long d);

char *realpath(const char *__QNX_RESTRICT path, char *__QNX_RESTRICT resolved);
char *mktemp(char *tmpl);
int   mkstemp(char *tmpl);

lldiv_t     lldiv(long long n, long long d);
long double strtold(const char *__QNX_RESTRICT s, char **__QNX_RESTRICT end);
double      drand48(void);
double      erand48(unsigned short x[3]);
long        nrand48(unsigned short x[3]);
long        mrand48(void);
long        jrand48(unsigned short x[3]);
unsigned short *seed48(unsigned short x[3]);
void            lcong48(unsigned short p[7]);
int             mblen(const char *s, size_t n);
int mbtowc(wchar_t *__QNX_RESTRICT wc, const char *__QNX_RESTRICT s, size_t n);
int wctomb(char *s, wchar_t wc);
size_t mbstowcs(wchar_t *__QNX_RESTRICT dst, const char *__QNX_RESTRICT src,
                size_t n);
size_t wcstombs(char *__QNX_RESTRICT dst, const wchar_t *__QNX_RESTRICT src,
                size_t n);
__QNX_END_DECLS

#endif /* _STDLIB_H_INCLUDED */
