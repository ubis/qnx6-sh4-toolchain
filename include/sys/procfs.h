/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_PROCFS_H_INCLUDED
#define _SYS_PROCFS_H_INCLUDED

#include <sys/types.h>
#include <signal.h>
#include <devctl.h>
#include <sys/syspage.h>
#include <_qnx.h>

typedef struct _debug_process_info {
	pid_t    pid;
	pid_t    parent;
	_Uint32t flags;
	_Uint32t umask;
	pid_t    child;
	pid_t    sibling;
	pid_t    pgrp;
	pid_t    sid;
	_Uint64t base_address;
	_Uint64t initial_stack;
	uid_t    uid;
	gid_t    gid;
	uid_t    euid;
	gid_t    egid;
	uid_t    suid;
	gid_t    sgid;
	sigset_t sig_ignore;
	sigset_t sig_queue;
	sigset_t sig_pending;
	_Uint32t num_chancons;
	_Uint32t num_fdcons;
	_Uint32t num_threads;
	_Uint32t num_timers;
	_Uint64t start_time;
	_Uint64t utime;
	_Uint64t stime;
	_Uint64t cutime;
	_Uint64t cstime;
	_Uint8t  priority;
	_Uint8t  reserved2[7];
	_Uint8t  extsched[8];
	_Uint64t pls;
	_Uint64t sigstub;
	_Uint64t canstub;
	_Uint64t reserved[10];
} debug_process_t;

typedef struct _debug_thread_info {
	pid_t     pid;
	pthread_t tid;
	_Uint32t  flags;
	_Uint16t  why;
	_Uint16t  what;
	_Uint64t  ip;
	_Uint64t  sp;
	_Uint64t  stkbase;
	_Uint64t  tls;
	_Uint32t  stksize;
	_Uint32t  tid_flags;
	_Uint8t   priority;
	_Uint8t   real_priority;
	_Uint8t   policy;
	_Uint8t   state;
	_Int16t   syscall;
	_Uint16t  last_cpu;
	_Uint32t  timeout;
	_Int32t   last_chid;
	sigset_t  sig_blocked;
	sigset_t  sig_pending;
	siginfo_t info;
	union {
		struct {
			pthread_t tid;
		} join;
		struct {
			_Int32t   id;
			_Uintptrt sync;
		} sync;
		struct {
			_Uint32t nd;
			pid_t    pid;
			_Int32t  coid;
			_Int32t  chid;
			_Int32t  scoid;
		} connect;
		struct {
			_Int32t chid;
		} channel;
		struct {
			pid_t     pid;
			_Uintptrt vaddr;
			_Uint32t  flags;
		} waitpage;
		struct {
			_Uint32t size;
		} stack;
		_Uint64t filler[4];
	} blocked;
	_Uint64t start_time;
	_Uint64t sutime;
	_Uint8t  extsched[8];
	_Uint64t reserved2[5];
} debug_thread_t;

typedef struct _debug_irq {
	pid_t     pid;
	pthread_t tid;
	const struct sigevent *(*handler)(void *area, int id);
	void           *area;
	unsigned        flags;
	unsigned        level;
	unsigned        mask_count;
	int             id;
	unsigned        vector;
	struct sigevent event;
} debug_irq_t;

typedef struct _procfs_map_info {
	_Uint64t vaddr;
	_Uint64t size;
	_Uint32t flags;
	dev_t    dev;
	off64_t  offset;
	ino64_t  ino;
	_Int64t  reserved;
} procfs_mapinfo;

typedef struct _procfs_debug_info {
	_Uint64t vaddr;
	char     path[1];
} procfs_debuginfo;

typedef debug_process_t      procfs_info;
typedef debug_thread_t       procfs_status;
typedef struct syspage_entry procfs_sysinfo;

typedef struct _procfs_signal {
	pthread_t tid;
	int       signo;
	int       code;
	int       value;
} procfs_signal;

#define DCMD_PROC_SYSINFO       __DIOF(_DCMD_PROC, 0, procfs_sysinfo)
#define DCMD_PROC_INFO          __DIOF(_DCMD_PROC, 1, procfs_info)
#define DCMD_PROC_MAPINFO       __DIOF(_DCMD_PROC, 2, procfs_mapinfo)
#define DCMD_PROC_MAPDEBUG      __DIOTF(_DCMD_PROC, 3, procfs_debuginfo)
#define DCMD_PROC_MAPDEBUG_BASE __DIOF(_DCMD_PROC, 3, procfs_debuginfo)
#define DCMD_PROC_SIGNAL        __DIOT(_DCMD_PROC, 4, procfs_signal)
#define DCMD_PROC_STOP          __DIOF(_DCMD_PROC, 5, procfs_status)
#define DCMD_PROC_WAITSTOP      __DIOF(_DCMD_PROC, 6, procfs_status)
#define DCMD_PROC_STATUS        __DIOF(_DCMD_PROC, 7, procfs_status)
#define DCMD_PROC_TIDSTATUS     __DIOTF(_DCMD_PROC, 7, procfs_status)
#define DCMD_PROC_CURTHREAD     __DIOT(_DCMD_PROC, 8, int)

#define STATE_DEAD        0
#define STATE_RUNNING     1
#define STATE_READY       2
#define STATE_STOPPED     3
#define STATE_SEND        4
#define STATE_RECEIVE     5
#define STATE_REPLY       6
#define STATE_STACK       7
#define STATE_WAITTHREAD  8
#define STATE_WAITPAGE    9
#define STATE_SIGSUSPEND  10
#define STATE_SIGWAITINFO 11
#define STATE_NANOSLEEP   12
#define STATE_MUTEX       13
#define STATE_CONDVAR     14
#define STATE_JOIN        15
#define STATE_INTR        16
#define STATE_SEM         17
#define STATE_WAITCTX     18
#define STATE_NET_SEND    19
#define STATE_NET_REPLY   20

#endif /* _SYS_PROCFS_H_INCLUDED */
