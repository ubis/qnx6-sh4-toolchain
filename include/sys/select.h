/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_SELECT_H_INCLUDED
#define _SYS_SELECT_H_INCLUDED

#include <sys/types.h>
#include <sys/time.h>
#include <string.h>
#include <_qnx.h>

#define FD_SETSIZE 256
typedef struct fd_set {
	unsigned fds_bits[FD_SETSIZE / 32];
} fd_set;
#define FD_SET(fd, set) \
	((set)->fds_bits[(unsigned)(fd) / 32] |= 1u << ((unsigned)(fd) % 32))
#define FD_CLR(fd, set) \
	((set)->fds_bits[(unsigned)(fd) / 32] &= ~(1u << ((unsigned)(fd) % 32)))
#define FD_ISSET(fd, set) \
	(((set)->fds_bits[(unsigned)(fd) / 32] >> ((unsigned)(fd) % 32)) & 1u)
#define FD_ZERO(set) memset((set), 0, sizeof(fd_set))

__QNX_BEGIN_DECLS
int select(int n, fd_set *__QNX_RESTRICT r, fd_set *__QNX_RESTRICT w,
           fd_set *__QNX_RESTRICT e, struct timeval *__QNX_RESTRICT timeout);
__QNX_END_DECLS

#endif /* _SYS_SELECT_H_INCLUDED */
