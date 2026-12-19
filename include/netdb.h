/* SPDX-License-Identifier: 0BSD */
/* Name and address lookup, libsocket.so.2 */
#ifndef _NETDB_H_INCLUDED
#define _NETDB_H_INCLUDED

#include <stdint.h>
#include <netinet/in.h>
#include <_qnx.h>

struct hostent {
	char  *h_name;
	char **h_aliases;
	int    h_addrtype;
	int    h_length;
	char **h_addr_list;
};
#define h_addr h_addr_list[0]

struct netent {
	char    *n_name;
	char   **n_aliases;
	int      n_addrtype;
	uint32_t n_net;
};

struct servent {
	char  *s_name;
	char **s_aliases;
	int    s_port;
	char  *s_proto;
};

struct protoent {
	char  *p_name;
	char **p_aliases;
	int    p_proto;
};

struct addrinfo {
	int              ai_flags;
	int              ai_family;
	int              ai_socktype;
	int              ai_protocol;
	size_t           ai_addrlen;
	char            *ai_canonname;
	struct sockaddr *ai_addr;
	struct addrinfo *ai_next;
};

#define AI_PASSIVE      0x001
#define AI_CANONNAME    0x002
#define AI_NUMERICHOST  0x004
#define AI_ALL          0x100
#define AI_V4MAPPED_CFG 0x200
#define AI_ADDRCONFIG   0x400
#define AI_V4MAPPED     0x800

/* the flags getaddrinfo() accepts, and its default */
#define AI_MASK    0x007
#define AI_DEFAULT 0x600

#define NI_MAXHOST     1025
#define NI_MAXSERV     32
#define NI_NOFQDN      0x00000001
#define NI_NUMERICHOST 0x00000002
#define NI_NAMEREQD    0x00000004
#define NI_NUMERICSERV 0x00000008
#define NI_DGRAM       0x00000010
#define NI_WITHSCOPEID 0x00000020

#define EAI_ADDRFAMILY 1
#define EAI_AGAIN      2
#define EAI_BADFLAGS   3
#define EAI_FAIL       4
#define EAI_FAMILY     5
#define EAI_MEMORY     6
#define EAI_NODATA     7
#define EAI_NONAME     8
#define EAI_SERVICE    9
#define EAI_SOCKTYPE   10
#define EAI_SYSTEM     11
#define EAI_BADHINTS   12
#define EAI_PROTOCOL   13
#define EAI_MAX        14

/* h_errno values */
#define NETDB_INTERNAL (-1)
#define NETDB_SUCCESS  0
#define HOST_NOT_FOUND 1
#define TRY_AGAIN      2
#define NO_RECOVERY    3
#define NO_DATA        4
#define NO_ADDRESS     NO_DATA

__QNX_BEGIN_DECLS
extern int h_errno;

int         getaddrinfo(const char *__QNX_RESTRICT            node,
                        const char *__QNX_RESTRICT            service,
                        const struct addrinfo *__QNX_RESTRICT hints,
                        struct addrinfo **__QNX_RESTRICT      res);
void        freeaddrinfo(struct addrinfo *ai);
const char *gai_strerror(int code);
int getnameinfo(const struct sockaddr *__QNX_RESTRICT addr, socklen_t addrlen,
                char *__QNX_RESTRICT host, socklen_t hostlen,
                char *__QNX_RESTRICT serv, socklen_t servlen, int flags);

struct hostent *gethostbyname(const char *name);
struct hostent *gethostbyname2(const char *name, int af);
struct hostent *gethostbyaddr(const void *addr, int len, int type);
struct hostent *gethostent(void);
void            sethostent(int stayopen);
void            endhostent(void);
struct hostent *gethostbyname_r(const char *name, struct hostent *result,
                                char *buf, int buflen, int *err);
struct hostent *gethostbyaddr_r(const void *addr, int len, int type,
                                struct hostent *result, char *buf, int buflen,
                                int *err);
void            herror(const char *s);
const char     *hstrerror(int err);

struct netent *getnetbyname(const char *name);
struct netent *getnetbyaddr(uint32_t net, int type);
struct netent *getnetent(void);
void           setnetent(int stayopen);
void           endnetent(void);

struct servent *getservbyname(const char *name, const char *proto);
struct servent *getservbyport(int port, const char *proto);
struct servent *getservent(void);
void            setservent(int stayopen);
void            endservent(void);

struct protoent *getprotobyname(const char *name);
struct protoent *getprotobynumber(int proto);
struct protoent *getprotoent(void);
void             setprotoent(int stayopen);
void             endprotoent(void);
__QNX_END_DECLS

#endif /* _NETDB_H_INCLUDED */
