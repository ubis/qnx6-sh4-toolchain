/* SPDX-License-Identifier: 0BSD */
#ifndef _ARPA_INET_H_INCLUDED
#define _ARPA_INET_H_INCLUDED

#include <netinet/in.h>
#include <_qnx.h>

__QNX_BEGIN_DECLS
in_addr_t   inet_addr(const char *cp);
int         inet_aton(const char *cp, struct in_addr *addr);
char       *inet_ntoa(struct in_addr in);
char       *inet_ntoa_r(struct in_addr in, char *buf, int len);
const char *inet_ntop(int af, const void *__QNX_RESTRICT src,
                      char *__QNX_RESTRICT dst, socklen_t len);
int inet_pton(int af, const char *__QNX_RESTRICT src, void *__QNX_RESTRICT dst);
in_addr_t      inet_lnaof(struct in_addr in);
in_addr_t      inet_netof(struct in_addr in);
struct in_addr inet_makeaddr(in_addr_t net, in_addr_t host);
in_addr_t      inet_network(const char *cp);
char *inet_net_ntop(int af, const void *src, int bits, char *dst, size_t len);
int   inet_net_pton(int af, const char *src, void *dst, size_t len);
__QNX_END_DECLS

#endif /* _ARPA_INET_H_INCLUDED */
