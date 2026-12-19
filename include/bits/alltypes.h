/* SPDX-License-Identifier: 0BSD */
/* QNX 6.3 on SH-4, little-endian ILP32: the target's types. */
#ifndef _BITS_ALLTYPES_H
#define _BITS_ALLTYPES_H

/* 64-bit integers are 8-aligned in structures, passed like any long long */
#define __QNX_ALIGN64 __attribute__((__aligned__(8)))

typedef signed char                 _Int8t;
typedef unsigned char               _Uint8t;
typedef short                       _Int16t;
typedef unsigned short              _Uint16t;
typedef int                         _Int32t;
typedef unsigned int                _Uint32t;
typedef long long _Int64t           __QNX_ALIGN64;
typedef unsigned long long _Uint64t __QNX_ALIGN64;
typedef int                         _Intptrt;
typedef unsigned int                _Uintptrt;
/* in <stdint.h> and, as POSIX asks, <unistd.h> */
typedef int          intptr_t;
typedef unsigned int uintptr_t;

typedef int          ssize_t;
typedef int          pid_t;
typedef int          uid_t;
typedef int          gid_t;
typedef int          id_t;
typedef int          key_t;
typedef unsigned int mode_t;
typedef unsigned int dev_t;
typedef unsigned int nlink_t;
typedef unsigned int time_t;
typedef unsigned int clock_t;
typedef int          clockid_t;
typedef int          timer_t;
typedef unsigned int useconds_t;
typedef int          suseconds_t;
typedef unsigned int blksize_t;
typedef unsigned int paddr_t;
typedef _Uint64t     paddr64_t;
typedef _Int64t      off64_t;
typedef _Uint64t     ino64_t;
typedef _Uint64t     blkcnt64_t;
typedef long         off_t;
typedef unsigned int ino_t;
typedef unsigned int blkcnt_t;

/* mutex, condition variable, semaphore */
typedef struct _sync {
	int      __count;
	unsigned __owner;
} sync_t;

typedef int    pthread_t;
typedef int    pthread_key_t;
typedef sync_t pthread_mutex_t;
typedef sync_t pthread_cond_t;
typedef struct {
	int    __once;
	sync_t __mutex;
} pthread_once_t;

/* filled in by libc only: at least libc's size */
typedef struct {
	int __opaque[32];
} pthread_attr_t;
typedef struct {
	int __opaque[16];
} pthread_mutexattr_t;
typedef struct {
	int __opaque[16];
} pthread_condattr_t;
typedef struct {
	int __opaque[32];
} pthread_rwlock_t;
typedef struct {
	int __opaque[16];
} pthread_rwlockattr_t;
typedef struct {
	int __opaque[16];
} pthread_barrier_t;
typedef struct {
	sync_t   __spin;
	unsigned __pad[2];
} pthread_spinlock_t;

typedef struct {
	long bits[2];
} sigset_t;

struct timespec {
	time_t tv_sec;
	long   tv_nsec;
};

#endif /* _BITS_ALLTYPES_H */
