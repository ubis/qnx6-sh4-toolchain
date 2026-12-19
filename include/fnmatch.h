/* SPDX-License-Identifier: 0BSD */
#ifndef _FNMATCH_H_INCLUDED
#define _FNMATCH_H_INCLUDED

#include <_qnx.h>

#define FNM_NOMATCH  1
#define FNM_PATHNAME 0x01
#define FNM_PERIOD   0x02
#define FNM_NOESCAPE 0x04

__QNX_BEGIN_DECLS
int fnmatch(const char *pattern, const char *string, int flags);
__QNX_END_DECLS

#endif /* _FNMATCH_H_INCLUDED */
