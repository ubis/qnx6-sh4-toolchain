/* SPDX-License-Identifier: 0BSD */
/* POSIX message queues (the mqueue server) */
#ifndef _MQUEUE_H_INCLUDED
#define _MQUEUE_H_INCLUDED

#include <sys/types.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>
#include <_qnx.h>

typedef int mqd_t;

#define MQ_PRIO_MAX  32
#define MQ_SEMAPHORE 8

struct mq_attr {
	long mq_maxmsg;
	long mq_msgsize;
	long mq_flags;
	long mq_curmsgs;
	long mq_sendwait;
	long mq_recvwait;
};

__QNX_BEGIN_DECLS
mqd_t   mq_open(const char *name, int oflag, ...);
int     mq_close(mqd_t q);
int     mq_unlink(const char *name);
int     mq_getattr(mqd_t q, struct mq_attr *attr);
int     mq_setattr(mqd_t q, const struct mq_attr *__QNX_RESTRICT attr,
                   struct mq_attr *__QNX_RESTRICT old);
int     mq_send(mqd_t q, const char *msg, size_t len, unsigned prio);
int     mq_timedsend(mqd_t q, const char *msg, size_t len, unsigned prio,
                     const struct timespec *abstime);
ssize_t mq_receive(mqd_t q, char *msg, size_t len, unsigned *prio);
ssize_t mq_timedreceive(mqd_t q, char *__QNX_RESTRICT msg, size_t len,
                        unsigned *__QNX_RESTRICT              prio,
                        const struct timespec *__QNX_RESTRICT abstime);
int     mq_notify(mqd_t q, const struct sigevent *ev);
__QNX_END_DECLS

#endif /* _MQUEUE_H_INCLUDED */
