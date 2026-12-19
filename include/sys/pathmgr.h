/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_PATHMGR_H_INCLUDED
#define _SYS_PATHMGR_H_INCLUDED

#include <_qnx.h>

__QNX_BEGIN_DECLS
int pathmgr_symlink(const char *path, const char *symlink);
int pathmgr_unlink(const char *path);
__QNX_END_DECLS

#endif /* _SYS_PATHMGR_H_INCLUDED */
