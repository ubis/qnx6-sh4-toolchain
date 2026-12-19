/* SPDX-License-Identifier: 0BSD */
/* wchar_t is the compiler's long int */
#ifndef _WCHAR_H_INCLUDED
#define _WCHAR_H_INCLUDED

#include <stddef.h>
#include <stdarg.h>
#include <stdio.h>
#include <time.h>
#include <_qnx.h>

typedef int wint_t;

typedef struct {
	unsigned long  __wc;
	unsigned short __rsvd;
	unsigned short __state;
} mbstate_t;

#define WEOF ((wint_t) - 1)
#ifndef WCHAR_MIN
#define WCHAR_MIN __WCHAR_MIN__
#define WCHAR_MAX __WCHAR_MAX__
#endif // !WCHAR_MIN

__QNX_BEGIN_DECLS
wint_t btowc(int c);
int    wctob(wint_t c);
int    mbsinit(const mbstate_t *ps);
size_t mbrlen(const char *__QNX_RESTRICT s, size_t n,
              mbstate_t *__QNX_RESTRICT ps);
size_t mbrtowc(wchar_t *__QNX_RESTRICT wc, const char *__QNX_RESTRICT s,
               size_t n, mbstate_t *__QNX_RESTRICT ps);
size_t wcrtomb(char *__QNX_RESTRICT s, wchar_t wc,
               mbstate_t *__QNX_RESTRICT ps);
size_t mbsrtowcs(wchar_t *__QNX_RESTRICT dst, const char **__QNX_RESTRICT src,
                 size_t n, mbstate_t *__QNX_RESTRICT ps);
size_t wcsrtombs(char *__QNX_RESTRICT dst, const wchar_t **__QNX_RESTRICT src,
                 size_t n, mbstate_t *__QNX_RESTRICT ps);

wint_t   fgetwc(FILE *f);
wchar_t *fgetws(wchar_t *__QNX_RESTRICT s, int n, FILE *__QNX_RESTRICT f);
wint_t   fputwc(wchar_t c, FILE *f);
int      fputws(const wchar_t *__QNX_RESTRICT s, FILE *__QNX_RESTRICT f);
int      fwide(FILE *f, int mode);
wint_t   getwc(FILE *f);
wint_t   getwchar(void);
wint_t   putwc(wchar_t c, FILE *f);
wint_t   putwchar(wchar_t c);
wint_t   ungetwc(wint_t c, FILE *f);
int fwprintf(FILE *__QNX_RESTRICT f, const wchar_t *__QNX_RESTRICT fmt, ...);
int fwscanf(FILE *__QNX_RESTRICT f, const wchar_t *__QNX_RESTRICT fmt, ...);
int swprintf(wchar_t *__QNX_RESTRICT s, size_t n,
             const wchar_t *__QNX_RESTRICT fmt, ...);
int swscanf(const wchar_t *__QNX_RESTRICT s, const wchar_t *__QNX_RESTRICT fmt,
            ...);
int vfwprintf(FILE *__QNX_RESTRICT f, const wchar_t *__QNX_RESTRICT fmt,
              __gnuc_va_list ap);
int vfwscanf(FILE *__QNX_RESTRICT f, const wchar_t *__QNX_RESTRICT fmt,
             __gnuc_va_list ap);
int vswprintf(wchar_t *__QNX_RESTRICT s, size_t n,
              const wchar_t *__QNX_RESTRICT fmt, __gnuc_va_list ap);
int vswscanf(const wchar_t *__QNX_RESTRICT s, const wchar_t *__QNX_RESTRICT fmt,
             __gnuc_va_list ap);
int vwprintf(const wchar_t *__QNX_RESTRICT fmt, __gnuc_va_list ap);
int vwscanf(const wchar_t *__QNX_RESTRICT fmt, __gnuc_va_list ap);
int wprintf(const wchar_t *__QNX_RESTRICT fmt, ...);
int wscanf(const wchar_t *__QNX_RESTRICT fmt, ...);

wchar_t *wcscat(wchar_t *__QNX_RESTRICT d, const wchar_t *__QNX_RESTRICT s);
wchar_t *wcschr(const wchar_t *s, wchar_t c);
int      wcscmp(const wchar_t *a, const wchar_t *b);
int      wcscoll(const wchar_t *a, const wchar_t *b);
wchar_t *wcscpy(wchar_t *__QNX_RESTRICT d, const wchar_t *__QNX_RESTRICT s);
size_t   wcscspn(const wchar_t *s, const wchar_t *reject);
size_t   wcsftime(wchar_t *__QNX_RESTRICT s, size_t n,
                  const wchar_t *__QNX_RESTRICT   fmt,
                  const struct tm *__QNX_RESTRICT tm);
size_t   wcslen(const wchar_t *s);
wchar_t *wcsncat(wchar_t *__QNX_RESTRICT d, const wchar_t *__QNX_RESTRICT s,
                 size_t n);
int      wcsncmp(const wchar_t *a, const wchar_t *b, size_t n);
wchar_t *wcsncpy(wchar_t *__QNX_RESTRICT d, const wchar_t *__QNX_RESTRICT s,
                 size_t n);
wchar_t *wcspbrk(const wchar_t *s, const wchar_t *accept);
wchar_t *wcsrchr(const wchar_t *s, wchar_t c);
size_t   wcsspn(const wchar_t *s, const wchar_t *accept);
wchar_t *wcsstr(const wchar_t *__QNX_RESTRICT s,
                const wchar_t *__QNX_RESTRICT needle);
double   wcstod(const wchar_t *__QNX_RESTRICT s, wchar_t **__QNX_RESTRICT end);
float    wcstof(const wchar_t *__QNX_RESTRICT s, wchar_t **__QNX_RESTRICT end);
long double wcstold(const wchar_t *__QNX_RESTRICT s,
                    wchar_t **__QNX_RESTRICT      end);
wchar_t  *wcstok(wchar_t *__QNX_RESTRICT s, const wchar_t *__QNX_RESTRICT delim,
                 wchar_t **__QNX_RESTRICT save);
long      wcstol(const wchar_t *__QNX_RESTRICT s, wchar_t **__QNX_RESTRICT end,
                 int base);
long long wcstoll(const wchar_t *__QNX_RESTRICT s, wchar_t **__QNX_RESTRICT end,
                  int base);
unsigned long      wcstoul(const wchar_t *__QNX_RESTRICT s,
                           wchar_t **__QNX_RESTRICT end, int base);
unsigned long long wcstoull(const wchar_t *__QNX_RESTRICT s,
                            wchar_t **__QNX_RESTRICT end, int base);
size_t   wcsxfrm(wchar_t *__QNX_RESTRICT d, const wchar_t *__QNX_RESTRICT s,
                 size_t n);
wchar_t *wmemchr(const wchar_t *s, wchar_t c, size_t n);
int      wmemcmp(const wchar_t *a, const wchar_t *b, size_t n);
wchar_t *wmemcpy(wchar_t *__QNX_RESTRICT d, const wchar_t *__QNX_RESTRICT s,
                 size_t n);
wchar_t *wmemmove(wchar_t *d, const wchar_t *s, size_t n);
wchar_t *wmemset(wchar_t *s, wchar_t c, size_t n);
__QNX_END_DECLS

#endif /* _WCHAR_H_INCLUDED */
