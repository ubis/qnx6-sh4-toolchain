/* SPDX-License-Identifier: 0BSD */
#ifndef _FCNTL_H_INCLUDED
#define _FCNTL_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

#include <bits/fcntl.h>

#ifndef SEEK_SET
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#endif // !SEEK_SET

__QNX_BEGIN_DECLS
int open(const char *path, int flags, ...);
int creat(const char *path, mode_t mode);
int fcntl(int fd, int cmd, ...);
__QNX_END_DECLS

#endif /* _FCNTL_H_INCLUDED */
