/* SPDX-License-Identifier: 0BSD */
/* Internet addresses: POSIX names, 4.4BSD layouts (sin_len first) */
#ifndef _NETINET_IN_H_INCLUDED
#define _NETINET_IN_H_INCLUDED

#include <stdint.h>
#include <sys/socket.h>
#include <_qnx.h>

typedef uint16_t in_port_t;
typedef uint32_t in_addr_t;

/* byte-aligned, so ip_mreq is too and sockaddr_in 2-aligned */
struct in_addr {
	in_addr_t s_addr;
} __attribute__((__packed__));

struct sockaddr_in {
	uint8_t        sin_len;
	sa_family_t    sin_family;
	in_port_t      sin_port;
	struct in_addr sin_addr;
	char           sin_zero[8];
};

struct in6_addr {
	union {
		uint8_t  __b[16];
		uint16_t __h[8];
		uint32_t __w[4];
	} __in6_u;
};
#define s6_addr __in6_u.__b

struct sockaddr_in6 {
	uint8_t         sin6_len;
	sa_family_t     sin6_family;
	in_port_t       sin6_port;
	uint32_t        sin6_flowinfo;
	struct in6_addr sin6_addr;
	uint32_t        sin6_scope_id;
};

struct ip_mreq {
	struct in_addr imr_multiaddr;
	struct in_addr imr_interface;
};

#define IPPROTO_IP   0
#define IPPROTO_ICMP 1
#define IPPROTO_IGMP 2
#define IPPROTO_TCP  6
#define IPPROTO_UDP  17
#define IPPROTO_IPV6 41
#define IPPROTO_RAW  255

#define INADDR_ANY       ((in_addr_t)0x00000000)
#define INADDR_BROADCAST ((in_addr_t)0xffffffff)
#define INADDR_LOOPBACK  ((in_addr_t)0x7f000001)
#define INADDR_NONE      ((in_addr_t)0xffffffff)

#define INET_ADDRSTRLEN  16
#define INET6_ADDRSTRLEN 46

#define IP_OPTIONS                1
#define IP_HDRINCL                2
#define IP_TOS                    3
#define IP_TTL                    4
#define IP_RECVOPTS               5
#define IP_RECVRETOPTS            6
#define IP_RECVDSTADDR            7
#define IP_RETOPTS                8
#define IP_MULTICAST_IF           9
#define IP_MULTICAST_TTL          10
#define IP_MULTICAST_LOOP         11
#define IP_ADD_MEMBERSHIP         12
#define IP_DROP_MEMBERSHIP        13
#define IP_PORTRANGE              19
#define IP_RECVIF                 20
#define IP_ERRORMTU               21
#define IP_IPSEC_POLICY           22
#define IP_DEFAULT_MULTICAST_TTL  1
#define IP_DEFAULT_MULTICAST_LOOP 1
#define IP_MAX_MEMBERSHIPS        20

/* IPv6 names; the stack is IPv4 only */
#define IPV6_OPTIONS        1
#define IPV6_UNICAST_HOPS   4
#define IPV6_RECVOPTS       5
#define IPV6_RECVRETOPTS    6
#define IPV6_RECVDSTADDR    7
#define IPV6_RETOPTS        8
#define IPV6_MULTICAST_IF   9
#define IPV6_MULTICAST_HOPS 10
#define IPV6_MULTICAST_LOOP 11
#define IPV6_JOIN_GROUP     12
#define IPV6_LEAVE_GROUP    13
#define IPV6_PORTRANGE      14
#define IPV6_PKTINFO        19
#define IPV6_HOPLIMIT       20
#define IPV6_NEXTHOP        21
#define IPV6_HOPOPTS        22
#define IPV6_DSTOPTS        23
#define IPV6_RTHDR          24
#define IPV6_PKTOPTIONS     25
#define IPV6_CHECKSUM       26
#define IPV6_V6ONLY         27
#define IPV6_IPSEC_POLICY   28
#define IPV6_FAITH          29

struct ipv6_mreq {
	struct in6_addr ipv6mr_multiaddr;
	unsigned int    ipv6mr_interface;
};

#define IN6ADDR_ANY_INIT \
	{ \
		{{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }} \
	}
#define IN6ADDR_LOOPBACK_INIT \
	{ \
		{{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 }} \
	}

__QNX_BEGIN_DECLS
extern const struct in6_addr in6addr_any;
extern const struct in6_addr in6addr_loopback;
uint32_t                     htonl(uint32_t x);
uint16_t                     htons(uint16_t x);
uint32_t                     ntohl(uint32_t x);
uint16_t                     ntohs(uint16_t x);
int                          bindresvport(int fd, struct sockaddr_in *sin);
__QNX_END_DECLS

#endif /* _NETINET_IN_H_INCLUDED */
