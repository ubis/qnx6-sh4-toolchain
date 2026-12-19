/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_UN_H_INCLUDED
#define _SYS_UN_H_INCLUDED

#include <string.h>
#include <sys/socket.h>

struct sockaddr_un {
	_Uint8t     sun_len;
	sa_family_t sun_family;
	char        sun_path[104];
};

#define SUN_LEN(su) \
	(sizeof(*(su)) - sizeof((su)->sun_path) + strlen((su)->sun_path))

#endif /* _SYS_UN_H_INCLUDED */
