/* SPDX-License-Identifier: 0BSD */
/* rlim_t is 32-bit, each in an 8-byte slot of struct rlimit (16 bytes) */
#ifndef _SYS_RESOURCE_H_INCLUDED
#define _SYS_RESOURCE_H_INCLUDED

#include <sys/types.h>
#include <sys/time.h>
#include <_qnx.h>

typedef unsigned long rlim_t;
typedef _Uint64t      rlim64_t;

#define RLIM_INFINITY    ((rlim_t)0x7fffffff)
#define RLIM_SAVED_MAX   ((rlim_t)0x7ffffffe)
#define RLIM_SAVED_CUR   ((rlim_t)0x7ffffffd)
#define RLIM64_INFINITY  ((rlim64_t) - 3)
#define RLIM64_SAVED_MAX ((rlim64_t) - 2)
#define RLIM64_SAVED_CUR ((rlim64_t) - 1)

#define RLIMIT_CPU     0
#define RLIMIT_FSIZE   1
#define RLIMIT_DATA    2
#define RLIMIT_STACK   3
#define RLIMIT_CORE    4
#define RLIMIT_NOFILE  5
#define RLIMIT_OFILE   RLIMIT_NOFILE
#define RLIMIT_AS      6
#define RLIMIT_VMEM    RLIMIT_AS
#define RLIMIT_RSS     6
#define RLIMIT_MEMLOCK 7
#define RLIMIT_NPROC   8
#define RLIMIT_NTHR    9
#define RLIM_NLIMITS   10

struct rlimit {
	rlim_t        rlim_cur;
	unsigned long __cur_hi;
	rlim_t        rlim_max;
	unsigned long __max_hi;
};

struct rlimit64 {
	rlim64_t rlim_cur;
	rlim64_t rlim_max;
};

#define RUSAGE_SELF     0
#define RUSAGE_CHILDREN (-1)

struct rusage {
	struct timeval ru_utime;
	struct timeval ru_stime;
	long           ru_maxrss;
	long           ru_ixrss;
	long           ru_idrss;
	long           ru_isrss;
	long           ru_minflt;
	long           ru_majflt;
	long           ru_nswap;
	long           ru_inblock;
	long           ru_oublock;
	long           ru_msgsnd;
	long           ru_msgrcv;
	long           ru_nsignals;
	long           ru_nvcsw;
	long           ru_nivcsw;
};

#define PRIO_PROCESS 0
#define PRIO_PGRP    1
#define PRIO_USER    2

__QNX_BEGIN_DECLS
int getrlimit(int resource, struct rlimit *r);
int setrlimit(int resource, const struct rlimit *r);
int getrlimit64(int resource, struct rlimit64 *r);
int setrlimit64(int resource, const struct rlimit64 *r);
int getrusage(int who, struct rusage *r);
int getpriority(int which, id_t who);
int setpriority(int which, id_t who, int prio);
__QNX_END_DECLS

#endif /* _SYS_RESOURCE_H_INCLUDED */
