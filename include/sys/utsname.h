/* SPDX-License-Identifier: 0BSD */
/* five 257-byte fields */
#ifndef _SYS_UTSNAME_H_INCLUDED
#define _SYS_UTSNAME_H_INCLUDED

#include <_qnx.h>

#define _SYSNAME_SIZE 257

struct utsname {
	char sysname[_SYSNAME_SIZE];
	char nodename[_SYSNAME_SIZE];
	char release[_SYSNAME_SIZE];
	char version[_SYSNAME_SIZE];
	char machine[_SYSNAME_SIZE];
};

__QNX_BEGIN_DECLS
int uname(struct utsname *u);
__QNX_END_DECLS

#endif /* _SYS_UTSNAME_H_INCLUDED */
