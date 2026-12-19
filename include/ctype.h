/* SPDX-License-Identifier: 0BSD */
/* calls into libc.so.2, never its _Ctype table */
#ifndef _CTYPE_H_INCLUDED
#define _CTYPE_H_INCLUDED

#include <_qnx.h>

__QNX_BEGIN_DECLS

int isalnum(int c);
int isalpha(int c);
int isblank(int c);
int iscntrl(int c);
int isdigit(int c);
int isgraph(int c);
int islower(int c);
int isprint(int c);
int ispunct(int c);
int isspace(int c);
int isupper(int c);
int isxdigit(int c);
int isascii(int c);
int tolower(int c);
int toupper(int c);

__QNX_END_DECLS

#endif /* _CTYPE_H_INCLUDED */
