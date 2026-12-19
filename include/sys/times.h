/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_TIMES_H_INCLUDED
#define _SYS_TIMES_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

struct tms {
	clock_t tms_utime;
	clock_t tms_stime;
	clock_t tms_cutime;
	clock_t tms_cstime;
};

__QNX_BEGIN_DECLS
clock_t times(struct tms *t);
__QNX_END_DECLS

#endif /* _SYS_TIMES_H_INCLUDED */
