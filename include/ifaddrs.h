/* SPDX-License-Identifier: 0BSD */
#ifndef _IFADDRS_H_INCLUDED
#define _IFADDRS_H_INCLUDED

#include <sys/socket.h>
#include <_qnx.h>

struct ifaddrs {
	struct ifaddrs  *ifa_next;
	char            *ifa_name;
	unsigned int     ifa_flags;
	struct sockaddr *ifa_addr;
	struct sockaddr *ifa_netmask;
	struct sockaddr *ifa_dstaddr;
	void            *ifa_data;
};

__QNX_BEGIN_DECLS
int  getifaddrs(struct ifaddrs **ifap);
void freeifaddrs(struct ifaddrs *ifa);
__QNX_END_DECLS

#endif /* _IFADDRS_H_INCLUDED */
