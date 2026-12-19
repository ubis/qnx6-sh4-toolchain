/* SPDX-License-Identifier: 0BSD */
#ifndef _SIGNAL_H_INCLUDED
#define _SIGNAL_H_INCLUDED

#include <sys/types.h>
#include <time.h>
#include <_qnx.h>

#include <bits/signal.h>

typedef int sig_atomic_t;

#define SIG_ERR  ((void (*)(int)) - 1)
#define SIG_DFL  ((void (*)(int))0)
#define SIG_IGN  ((void (*)(int))1)
#define SIG_HOLD ((void (*)(int))2)

__QNX_BEGIN_DECLS

void (*signal(int sig, void (*handler)(int)))(int);
int raise(int sig);
int kill(pid_t pid, int sig);
int sigaction(int sig, const struct sigaction *__QNX_RESTRICT act,
              struct sigaction *__QNX_RESTRICT old);
int sigprocmask(int how, const sigset_t *__QNX_RESTRICT set,
                sigset_t *__QNX_RESTRICT old);
int pthread_sigmask(int how, const sigset_t *__QNX_RESTRICT set,
                    sigset_t *__QNX_RESTRICT old);
int pthread_kill(pthread_t t, int sig);
int sigemptyset(sigset_t *set);
int sigfillset(sigset_t *set);
int sigaddset(sigset_t *set, int sig);
int sigdelset(sigset_t *set, int sig);
int sigismember(const sigset_t *set, int sig);
int sigwait(const sigset_t *__QNX_RESTRICT set, int *__QNX_RESTRICT sig);
int sigwaitinfo(const sigset_t *__QNX_RESTRICT set,
                siginfo_t *__QNX_RESTRICT      info);
int sigtimedwait(const sigset_t *__QNX_RESTRICT        set,
                 siginfo_t *__QNX_RESTRICT             info,
                 const struct timespec *__QNX_RESTRICT timeout);
int sigsuspend(const sigset_t *set);

int sigpending(sigset_t *set);
int sigqueue(pid_t pid, int sig, const union sigval value);
int killpg(pid_t pgrp, int sig);
__QNX_END_DECLS

#endif /* _SIGNAL_H_INCLUDED */
