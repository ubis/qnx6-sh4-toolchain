/* SPDX-License-Identifier: 0BSD */
/* BSD sockets as in QNX 6.3's libsocket.so.2: 4.4BSD layout (sa_len first), NetBSD numbering */
#ifndef _SYS_SOCKET_H_INCLUDED
#define _SYS_SOCKET_H_INCLUDED

#include <sys/types.h>
#include <sys/uio.h>
#include <_qnx.h>

typedef int     socklen_t;
typedef _Uint8t sa_family_t;

struct sockaddr {
	_Uint8t     sa_len;
	sa_family_t sa_family;
	char        sa_data[14];
};

/* 128 bytes, 8-aligned: holds any address */
struct sockaddr_storage {
	_Uint8t     ss_len;
	sa_family_t ss_family;
	char        __ss_pad1[6];
	_Int64t     __ss_align;
	char        __ss_pad2[112];
};

struct linger {
	int l_onoff;
	int l_linger;
};

struct msghdr {
	void         *msg_name;
	socklen_t     msg_namelen;
	struct iovec *msg_iov;
	int           msg_iovlen;
	void         *msg_control;
	socklen_t     msg_controllen;
	int           msg_flags;
};

struct cmsghdr {
	socklen_t cmsg_len;
	int       cmsg_level;
	int       cmsg_type;
};

#define SOCK_STREAM    1
#define SOCK_DGRAM     2
#define SOCK_RAW       3
#define SOCK_RDM       4
#define SOCK_SEQPACKET 5

#define SOL_SOCKET      0xffff
#define SO_DEBUG        0x0001
#define SO_ACCEPTCONN   0x0002
#define SO_REUSEADDR    0x0004
#define SO_KEEPALIVE    0x0008
#define SO_DONTROUTE    0x0010
#define SO_BROADCAST    0x0020
#define SO_USELOOPBACK  0x0040
#define SO_LINGER       0x0080
#define SO_OOBINLINE    0x0100
#define SO_REUSEPORT    0x0200
#define SO_TIMESTAMP    0x0400
#define SO_BINDTODEVICE 0x0800
#define SO_SNDBUF       0x1001
#define SO_RCVBUF       0x1002
#define SO_SNDLOWAT     0x1003
#define SO_RCVLOWAT     0x1004
#define SO_SNDTIMEO     0x1005
#define SO_RCVTIMEO     0x1006
#define SO_ERROR        0x1007
#define SO_TYPE         0x1008

#define AF_UNSPEC 0
#define AF_LOCAL  1
#define AF_UNIX   AF_LOCAL
#define AF_INET   2
#define AF_ROUTE  17
#define AF_LINK   18
#define AF_INET6  24
#define AF_MAX    31
#define PF_UNSPEC AF_UNSPEC
#define PF_LOCAL  AF_LOCAL
#define PF_UNIX   AF_UNIX
#define PF_INET   AF_INET
#define PF_ROUTE  AF_ROUTE
#define PF_LINK   AF_LINK
#define PF_INET6  AF_INET6

#define SOMAXCONN 128

#define MSG_OOB          0x0001
#define MSG_PEEK         0x0002
#define MSG_DONTROUTE    0x0004
#define MSG_EOR          0x0008
#define MSG_TRUNC        0x0010
#define MSG_CTRUNC       0x0020
#define MSG_WAITALL      0x0040
#define MSG_DONTWAIT     0x0080
#define MSG_BCAST        0x0100
#define MSG_MCAST        0x0200
#define MSG_NOTIFICATION 0x0400

#define SCM_RIGHTS 0x01

#define SHUT_RD   0
#define SHUT_WR   1
#define SHUT_RDWR 2

/* ancillary data: libsocket.so.2 reports the alignment, minus one */
#define __CMSG_ALIGN(n) \
	(((n) + __cmsg_alignbytes()) & ~(size_t)__cmsg_alignbytes())
#define CMSG_DATA(c) \
	((unsigned char *)(c) + __CMSG_ALIGN(sizeof(struct cmsghdr)))
#define CMSG_LEN(n)   (__CMSG_ALIGN(sizeof(struct cmsghdr)) + (n))
#define CMSG_SPACE(n) (__CMSG_ALIGN(sizeof(struct cmsghdr)) + __CMSG_ALIGN(n))
#define CMSG_FIRSTHDR(m) \
	(((m)->msg_controllen >= sizeof(struct cmsghdr)) ? \
	         (struct cmsghdr *)(m)->msg_control : \
	         (struct cmsghdr *)0)
#define CMSG_NXTHDR(m, c) __cmsg_next((m), (c))

__QNX_BEGIN_DECLS
int __cmsg_alignbytes(void);

static __inline__ struct cmsghdr *__cmsg_next(const struct msghdr  *m,
                                              const struct cmsghdr *c)
{
	char *next = (char *)c + __CMSG_ALIGN(c->cmsg_len);
	char *end  = (char *)m->msg_control + m->msg_controllen;

	if (next + __CMSG_ALIGN(sizeof(struct cmsghdr)) > end) {
		return (struct cmsghdr *)0;
	}

	return (struct cmsghdr *)next;
}

int     socket(int domain, int type, int protocol);
int     socketpair(int domain, int type, int protocol, int fds[2]);
int     bind(int fd, const struct sockaddr *addr, socklen_t len);
int     connect(int fd, const struct sockaddr *addr, socklen_t len);
int     listen(int fd, int backlog);
int     accept(int fd, struct sockaddr *__QNX_RESTRICT addr,
               socklen_t *__QNX_RESTRICT len);
int     shutdown(int fd, int how);
int     getsockname(int fd, struct sockaddr *__QNX_RESTRICT addr,
                    socklen_t *__QNX_RESTRICT len);
int     getpeername(int fd, struct sockaddr *__QNX_RESTRICT addr,
                    socklen_t *__QNX_RESTRICT len);
int     getsockopt(int fd, int level, int name, void *__QNX_RESTRICT val,
                   socklen_t *__QNX_RESTRICT len);
int     setsockopt(int fd, int level, int name, const void *val, socklen_t len);
ssize_t send(int fd, const void *buf, size_t n, int flags);
ssize_t sendto(int fd, const void *buf, size_t n, int flags,
               const struct sockaddr *to, socklen_t len);
ssize_t sendmsg(int fd, const struct msghdr *msg, int flags);
ssize_t recv(int fd, void *buf, size_t n, int flags);
ssize_t recvfrom(int fd, void *__QNX_RESTRICT buf, size_t n, int flags,
                 struct sockaddr *__QNX_RESTRICT from,
                 socklen_t *__QNX_RESTRICT       len);
ssize_t recvmsg(int fd, struct msghdr *msg, int flags);
int     sockatmark(int fd);
int     isfdtype(int fd, int type);
__QNX_END_DECLS

#endif /* _SYS_SOCKET_H_INCLUDED */
