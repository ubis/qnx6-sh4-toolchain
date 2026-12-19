/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_TIME_H_INCLUDED
#define _SYS_TIME_H_INCLUDED

#include <sys/types.h>
#include <time.h>
#include <_qnx.h>

struct timeval {
	time_t      tv_sec;
	suseconds_t tv_usec;
};

struct timezone {
	int tz_minuteswest;
	int tz_dsttime;
};

struct itimerval {
	struct timeval it_interval;
	struct timeval it_value;
};

#define ITIMER_REAL    0
#define ITIMER_VIRTUAL 1
#define ITIMER_PROF    2

__QNX_BEGIN_DECLS
int gettimeofday(struct timeval *__QNX_RESTRICT tv, void *__QNX_RESTRICT tz);
int settimeofday(const struct timeval *tv, const struct timezone *tz);
int getitimer(int which, struct itimerval *v);
int setitimer(int which, const struct itimerval *__QNX_RESTRICT v,
              struct itimerval *__QNX_RESTRICT old);
__QNX_END_DECLS

#endif /* _SYS_TIME_H_INCLUDED */
