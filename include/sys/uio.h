/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_UIO_H_INCLUDED
#define _SYS_UIO_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

typedef struct iovec {
	void  *iov_base;
	size_t iov_len;
} iov_t;

static __inline__ void __iov_set(iov_t *v, void *base, size_t n)
{
	v->iov_base = base;
	v->iov_len  = n;
}

#define SETIOV(v, base, n) __iov_set((v), (void *)(base), (n))
#define GETIOVBASE(v)      ((v)[0].iov_base)
#define GETIOVLEN(v)       ((v)[0].iov_len)

__QNX_BEGIN_DECLS
ssize_t readv(int fd, const struct iovec *iov, int n);
ssize_t writev(int fd, const struct iovec *iov, int n);
__QNX_END_DECLS

#endif /* _SYS_UIO_H_INCLUDED */
