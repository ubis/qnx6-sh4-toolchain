/* SPDX-License-Identifier: 0BSD */
#ifndef _ERRNO_H_INCLUDED
#define _ERRNO_H_INCLUDED

#include <_qnx.h>

__QNX_BEGIN_DECLS
int *__get_errno_ptr(void) __attribute__((__const__));
__QNX_END_DECLS
#define errno (*__get_errno_ptr())

#include <bits/errno.h>
#define ENOTRECOVERABLE 286
#define EOWNERDEAD      287

#endif /* _ERRNO_H_INCLUDED */
