/* SPDX-License-Identifier: 0BSD */
/* sem_t: 8 bytes, the count then a sync word */
#ifndef _SEMAPHORE_H_INCLUDED
#define _SEMAPHORE_H_INCLUDED

#include <sys/types.h>
#include <fcntl.h>
#include <time.h>
#include <_qnx.h>

typedef sync_t sem_t;

#define SEM_FAILED    ((sem_t *)-1)
#define SEM_VALUE_MAX 0x3fffffff

__QNX_BEGIN_DECLS
int    sem_init(sem_t *sem, int pshared, unsigned value);
int    sem_destroy(sem_t *sem);
sem_t *sem_open(const char *name, int oflag, ...);
int    sem_close(sem_t *sem);
int    sem_unlink(const char *name);
int    sem_wait(sem_t *sem);
int    sem_trywait(sem_t *sem);
int    sem_timedwait(sem_t *__QNX_RESTRICT                 sem,
                     const struct timespec *__QNX_RESTRICT abstime);
int    sem_post(sem_t *sem);
int    sem_getvalue(sem_t *__QNX_RESTRICT sem, int *__QNX_RESTRICT value);
__QNX_END_DECLS

#endif /* _SEMAPHORE_H_INCLUDED */
