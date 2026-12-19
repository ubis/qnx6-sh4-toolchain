/* SPDX-License-Identifier: 0BSD */
#ifndef _NETINET_TCP_H_INCLUDED
#define _NETINET_TCP_H_INCLUDED

/* options at level IPPROTO_TCP */
#define TCP_NODELAY   0x01
#define TCP_MAXSEG    0x02
#define TCP_KEEPALIVE 0x04

#define TCP_MAXBURST     4
#define TCP_MAXWIN       65535
#define TCP_MAX_WINSHIFT 14
#define TCP_MSS          512

#endif /* _NETINET_TCP_H_INCLUDED */
