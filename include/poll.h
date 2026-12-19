/* SPDX-License-Identifier: 0BSD */
#ifndef _POLL_H_INCLUDED
#define _POLL_H_INCLUDED

#include <_qnx.h>

typedef unsigned int nfds_t;

struct pollfd {
	int   fd;
	short events;
	short revents;
};

/* QNX's own bits, not BSD's */
#define POLLRDNORM   0x0001
#define POLLWRNORM   0x0002
#define POLLRDBAND   0x0004
#define POLLPRI      0x0008
#define POLLWRBAND   0x0010
#define POLLERR      0x0020
#define POLLHUP      0x0040
#define POLLNVAL     0x1000
#define POLLRESERVED 0x8000
#define INFTIM       (-1)
#define POLLIN       (POLLRDNORM | POLLRDBAND)
#define POLLOUT      POLLWRNORM

__QNX_BEGIN_DECLS
int poll(struct pollfd *fds, nfds_t n, int timeout);
__QNX_END_DECLS

#endif /* _POLL_H_INCLUDED */
