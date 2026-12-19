/* SPDX-License-Identifier: 0BSD */
/* LC_ numbers are bits */
#ifndef _LOCALE_H_INCLUDED
#define _LOCALE_H_INCLUDED

#include <stddef.h>
#include <_qnx.h>

#define LC_COLLATE  0x01
#define LC_CTYPE    0x02
#define LC_MONETARY 0x04
#define LC_NUMERIC  0x08
#define LC_TIME     0x10
#define LC_MESSAGES 0x20
#define LC_ALL      0x3f

/* 120 bytes, with a private tail */
struct lconv {
	char *currency_symbol;
	char *int_curr_symbol;
	char *mon_decimal_point;
	char *mon_grouping;
	char *mon_thousands_sep;
	char *negative_sign;
	char *positive_sign;
	char  frac_digits;
	char  int_frac_digits;
	char  n_cs_precedes;
	char  n_sep_by_space;
	char  n_sign_posn;
	char  p_cs_precedes;
	char  p_sep_by_space;
	char  p_sign_posn;
	char  int_n_cs_precedes;
	char  int_n_sep_by_space;
	char  int_n_sign_posn;
	char  int_p_cs_precedes;
	char  int_p_sep_by_space;
	char  int_p_sign_posn;
	char *decimal_point;
	char *grouping;
	char *thousands_sep;
	void *__private[16];
};
__QNX_BEGIN_DECLS
char         *setlocale(int category, const char *locale);
struct lconv *localeconv(void);
__QNX_END_DECLS

#endif /* _LOCALE_H_INCLUDED */
