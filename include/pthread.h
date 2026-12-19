/* SPDX-License-Identifier: 0BSD */
#ifndef _PTHREAD_H_INCLUDED
#define _PTHREAD_H_INCLUDED

#include <sys/types.h>
#include <sched.h>
#include <time.h>
#include <_qnx.h>

#include <bits/pthread.h>

#define PTHREAD_CANCELED ((void *)-1)

__QNX_BEGIN_DECLS

int       pthread_create(pthread_t *__QNX_RESTRICT            t,
                         const pthread_attr_t *__QNX_RESTRICT attr,
                         void *(*fn)(void *), void *__QNX_RESTRICT arg);
int       pthread_join(pthread_t t, void **ret);
int       pthread_detach(pthread_t t);
pthread_t pthread_self(void);
int       pthread_equal(pthread_t a, pthread_t b);
__QNX_NORETURN void pthread_exit(void *ret);
int                 pthread_cancel(pthread_t t);
int                 pthread_setcancelstate(int state, int *old);
int                 pthread_setcanceltype(int type, int *old);
int                 pthread_once(pthread_once_t *once, void (*fn)(void));
int pthread_getschedparam(pthread_t t, int *__QNX_RESTRICT policy,
                          struct sched_param *__QNX_RESTRICT param);
int pthread_setschedparam(pthread_t t, int policy,
                          const struct sched_param *param);
int pthread_setname_np(pthread_t t, const char *name);
int pthread_getname_np(pthread_t t, char *name, int len);

int pthread_attr_init(pthread_attr_t *a);
int pthread_attr_destroy(pthread_attr_t *a);
int pthread_attr_setdetachstate(pthread_attr_t *a, int state);
int pthread_attr_getdetachstate(const pthread_attr_t *a, int *state);
int pthread_attr_setinheritsched(pthread_attr_t *a, int inherit);
int pthread_attr_setschedpolicy(pthread_attr_t *a, int policy);
int pthread_attr_getschedpolicy(const pthread_attr_t *__QNX_RESTRICT a,
                                int *__QNX_RESTRICT                  policy);
int pthread_attr_setschedparam(pthread_attr_t *__QNX_RESTRICT           a,
                               const struct sched_param *__QNX_RESTRICT p);
int pthread_attr_getschedparam(const pthread_attr_t *__QNX_RESTRICT a,
                               struct sched_param *__QNX_RESTRICT   p);
int pthread_attr_setstacksize(pthread_attr_t *a, size_t size);
int pthread_attr_getstacksize(const pthread_attr_t *__QNX_RESTRICT a,
                              size_t *__QNX_RESTRICT               size);
int pthread_attr_setscope(pthread_attr_t *a, int scope);

int pthread_mutex_init(pthread_mutex_t *__QNX_RESTRICT           m,
                       const pthread_mutexattr_t *__QNX_RESTRICT attr);
int pthread_mutex_destroy(pthread_mutex_t *m);
int pthread_mutex_lock(pthread_mutex_t *m);
int pthread_mutex_trylock(pthread_mutex_t *m);
int pthread_mutex_unlock(pthread_mutex_t *m);
int pthread_mutex_timedlock(pthread_mutex_t *__QNX_RESTRICT       m,
                            const struct timespec *__QNX_RESTRICT abstime);
int pthread_mutexattr_init(pthread_mutexattr_t *a);
int pthread_mutexattr_destroy(pthread_mutexattr_t *a);
int pthread_mutexattr_settype(pthread_mutexattr_t *a, int type);
int pthread_mutexattr_gettype(const pthread_mutexattr_t *a, int *type);
int pthread_mutexattr_setrecursive(pthread_mutexattr_t *a, int recursive);

int pthread_rwlock_init(pthread_rwlock_t *__QNX_RESTRICT           l,
                        const pthread_rwlockattr_t *__QNX_RESTRICT attr);
int pthread_rwlock_destroy(pthread_rwlock_t *l);
int pthread_rwlock_rdlock(pthread_rwlock_t *l);
int pthread_rwlock_tryrdlock(pthread_rwlock_t *l);
int pthread_rwlock_timedrdlock(pthread_rwlock_t *__QNX_RESTRICT      l,
                               const struct timespec *__QNX_RESTRICT abstime);
int pthread_rwlock_wrlock(pthread_rwlock_t *l);
int pthread_rwlock_trywrlock(pthread_rwlock_t *l);
int pthread_rwlock_timedwrlock(pthread_rwlock_t *__QNX_RESTRICT      l,
                               const struct timespec *__QNX_RESTRICT abstime);
int pthread_rwlock_unlock(pthread_rwlock_t *l);
int pthread_rwlockattr_init(pthread_rwlockattr_t *a);
int pthread_rwlockattr_destroy(pthread_rwlockattr_t *a);
int pthread_rwlockattr_getpshared(const pthread_rwlockattr_t *__QNX_RESTRICT a,
                                  int *__QNX_RESTRICT pshared);
int pthread_rwlockattr_setpshared(pthread_rwlockattr_t *a, int pshared);
int pthread_cond_init(pthread_cond_t *__QNX_RESTRICT           c,
                      const pthread_condattr_t *__QNX_RESTRICT attr);
int pthread_cond_destroy(pthread_cond_t *c);
int pthread_cond_wait(pthread_cond_t *__QNX_RESTRICT  c,
                      pthread_mutex_t *__QNX_RESTRICT m);
int pthread_cond_timedwait(pthread_cond_t *__QNX_RESTRICT        c,
                           pthread_mutex_t *__QNX_RESTRICT       m,
                           const struct timespec *__QNX_RESTRICT abstime);
int pthread_cond_signal(pthread_cond_t *c);
int pthread_cond_broadcast(pthread_cond_t *c);
int pthread_condattr_init(pthread_condattr_t *a);
int pthread_condattr_destroy(pthread_condattr_t *a);
int pthread_condattr_setclock(pthread_condattr_t *a, clockid_t id);

int   pthread_key_create(pthread_key_t *key, void (*dtor)(void *));
int   pthread_key_delete(pthread_key_t key);
void *pthread_getspecific(pthread_key_t key);
int   pthread_setspecific(pthread_key_t key, const void *value);

__QNX_END_DECLS

#endif /* _PTHREAD_H_INCLUDED */
