/* SPDX-License-Identifier: 0BSD */
/* command word: data size in bits 16..29, direction in bits 30 (from) and 31 (to) */
#ifndef _DEVCTL_H_INCLUDED
#define _DEVCTL_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

#define _POSIX_DEVDIR_NONE     0
#define _POSIX_DEVDIR_TO       0x80000000
#define _POSIX_DEVDIR_FROM     0x40000000
#define _POSIX_DEVDIR_TOFROM   (_POSIX_DEVDIR_TO | _POSIX_DEVDIR_FROM)
#define _POSIX_DEVDIR_CMD_MASK 0x0000ffff

#define _DCMD_ALL   0x0001
#define _DCMD_FSYS  0x0002
#define _DCMD_BLK   _DCMD_FSYS
#define _DCMD_CHR   0x0003
#define _DCMD_NET   0x0004
#define _DCMD_MISC  0x0005
#define _DCMD_IP    0x0006
#define _DCMD_MIXER 0x0007
#define _DCMD_PROC  0x0008
#define _DCMD_MEM   0x0009
#define _DCMD_INPUT 0x000a
#define _DCMD_CAM   0x000c

#define __DCMD_WORD(dir, grp, nr, len) \
	((dir) | ((len) << 16) | ((grp) << 8) | (nr))
#define __DION(grp, nr) __DCMD_WORD(0, grp, nr, 0)
#define __DIOF(grp, nr, type) \
	__DCMD_WORD(_POSIX_DEVDIR_FROM, grp, nr, sizeof(type))
#define __DIOT(grp, nr, type) \
	__DCMD_WORD(_POSIX_DEVDIR_TO, grp, nr, sizeof(type))
#define __DIOTF(grp, nr, type) \
	__DCMD_WORD(_POSIX_DEVDIR_TOFROM, grp, nr, sizeof(type))

__QNX_BEGIN_DECLS
int devctl(int fd, int dcmd, void *data, size_t n, int *info);
__QNX_END_DECLS

#endif /* _DEVCTL_H_INCLUDED */
