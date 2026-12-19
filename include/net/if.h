/* SPDX-License-Identifier: 0BSD */
#ifndef _NET_IF_H_INCLUDED
#define _NET_IF_H_INCLUDED

#include <sys/socket.h>
#include <_qnx.h>

#define IFNAMSIZ    16
#define IF_NAMESIZE IFNAMSIZ

#define IFF_UP          0x0001
#define IFF_BROADCAST   0x0002
#define IFF_DEBUG       0x0004
#define IFF_LOOPBACK    0x0008
#define IFF_POINTOPOINT 0x0010
#define IFF_NOTRAILERS  0x0020
#define IFF_RUNNING     0x0040
#define IFF_NOARP       0x0080
#define IFF_PROMISC     0x0100
#define IFF_ALLMULTI    0x0200
#define IFF_OACTIVE     0x0400
#define IFF_SIMPLEX     0x0800
#define IFF_LINK0       0x1000
#define IFF_LINK1       0x2000
#define IFF_LINK2       0x4000
#define IFF_MULTICAST   0x8000

struct if_nameindex {
	unsigned int if_index;
	char        *if_name;
};

struct ifreq {
	char ifr_name[IFNAMSIZ];
	union {
		struct sockaddr __ifr_sa;
		int             __ifr_int;
		caddr_t         __ifr_data;
	} __ifr_u;
};
#define ifr_addr      __ifr_u.__ifr_sa
#define ifr_dstaddr   __ifr_u.__ifr_sa
#define ifr_broadaddr __ifr_u.__ifr_sa
#define ifr_flags     __ifr_u.__ifr_int
#define ifr_metric    __ifr_u.__ifr_int
#define ifr_mtu       __ifr_u.__ifr_int
#define ifr_data      __ifr_u.__ifr_data

/* ifr_flags is an int, ifc_len a short */
struct ifconf {
	short ifc_len;
	union {
		caddr_t       __ifc_buf;
		struct ifreq *__ifc_req;
	} __ifc_u;
};
#define ifc_buf __ifc_u.__ifc_buf
#define ifc_req __ifc_u.__ifc_req

__QNX_BEGIN_DECLS
unsigned int         if_nametoindex(const char *name);
char                *if_indextoname(unsigned int index, char *name);
struct if_nameindex *if_nameindex(void);
void                 if_freenameindex(struct if_nameindex *p);
__QNX_END_DECLS

#endif /* _NET_IF_H_INCLUDED */
