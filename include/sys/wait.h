/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_WAIT_H_INCLUDED
#define _SYS_WAIT_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

#include <bits/wait.h>
/* exit: code << 8; killed: signal, bits 8..15 clear; stopped: signal << 8 | 0x7f */
#define WIFEXITED(s)   (!((s) & 0xff))
#define WEXITSTATUS(s) (((s) >> 8) & 0xff)
#define WIFSIGNALED(s) (((s) & 0xff) && !((s) & 0xff00))
#define WTERMSIG(s)    ((s) & 0x7f)
#define WIFSTOPPED(s)  (((s) & 0xff) == 0x7f && ((s) & 0xff00))
#define WSTOPSIG(s)    (((s) >> 8) & 0xff)

__QNX_BEGIN_DECLS
pid_t wait(int *status);
pid_t waitpid(pid_t pid, int *status, int options);
__QNX_END_DECLS

#endif /* _SYS_WAIT_H_INCLUDED */
