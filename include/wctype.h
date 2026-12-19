/* SPDX-License-Identifier: 0BSD */
#ifndef _WCTYPE_H_INCLUDED
#define _WCTYPE_H_INCLUDED

#include <wchar.h>
#include <_qnx.h>

typedef unsigned long wctype_t;
typedef unsigned int  wctrans_t;

__QNX_BEGIN_DECLS
int       iswalnum(wint_t c);
int       iswalpha(wint_t c);
int       iswblank(wint_t c);
int       iswcntrl(wint_t c);
int       iswdigit(wint_t c);
int       iswgraph(wint_t c);
int       iswlower(wint_t c);
int       iswprint(wint_t c);
int       iswpunct(wint_t c);
int       iswspace(wint_t c);
int       iswupper(wint_t c);
int       iswxdigit(wint_t c);
int       iswctype(wint_t c, wctype_t type);
wctype_t  wctype(const char *name);
wint_t    towlower(wint_t c);
wint_t    towupper(wint_t c);
wint_t    towctrans(wint_t c, wctrans_t t);
wctrans_t wctrans(const char *name);
__QNX_END_DECLS

#endif /* _WCTYPE_H_INCLUDED */
