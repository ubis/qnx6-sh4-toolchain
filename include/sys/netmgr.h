/* SPDX-License-Identifier: 0BSD */
/* node descriptors (Qnet) */
#ifndef _SYS_NETMGR_H_INCLUDED
#define _SYS_NETMGR_H_INCLUDED

#include <_qnx.h>

#define ND_LOCAL_NODE     0
#define ND_NODE_CMP(a, b) (((a) & 0xffff) - ((b) & 0xffff))

__QNX_BEGIN_DECLS
int netmgr_ndtostr(unsigned flags, int nd, char *buf, unsigned n);
int netmgr_strtond(const char *name, char **end);
int netmgr_remote_nd(int remote_nd, int local_nd);
__QNX_END_DECLS

#endif /* _SYS_NETMGR_H_INCLUDED */
