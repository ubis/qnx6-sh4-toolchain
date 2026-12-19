/* SPDX-License-Identifier: 0BSD */
#ifndef _UTIME_H_INCLUDED
#define _UTIME_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

struct utimbuf {
	time_t actime;
	time_t modtime;
};

__QNX_BEGIN_DECLS
int utime(const char *path, const struct utimbuf *times);
__QNX_END_DECLS

#endif /* _UTIME_H_INCLUDED */
