/* SPDX-License-Identifier: 0BSD */
#ifndef _SCHED_H_INCLUDED
#define _SCHED_H_INCLUDED

#include <sys/types.h>
#include <time.h>
#include <_qnx.h>

#include <bits/sched.h>

__QNX_BEGIN_DECLS
int sched_yield(void);
int sched_get_priority_max(int policy);
int sched_get_priority_min(int policy);
int sched_getparam(pid_t pid, struct sched_param *param);
int sched_setparam(pid_t pid, const struct sched_param *param);
int sched_getscheduler(pid_t pid);
int sched_setscheduler(pid_t pid, int policy, const struct sched_param *param);
/* QNX: a process's priority */
int getprio(pid_t pid);
int setprio(pid_t pid, int prio);
__QNX_END_DECLS

#endif /* _SCHED_H_INCLUDED */
