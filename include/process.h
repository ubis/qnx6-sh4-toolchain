/* SPDX-License-Identifier: 0BSD */
#ifndef _PROCESS_H_INCLUDED
#define _PROCESS_H_INCLUDED

#include <sys/types.h>
#include <sys/wait.h>
#include <_qnx.h>

#define P_WAIT    0
#define P_NOWAIT  1
#define P_OVERLAY 2
#define P_NOWAITO 3

__QNX_BEGIN_DECLS
int spawnl(int mode, const char *path, const char *arg0, ...);
int spawnle(int mode, const char *path, const char *arg0, ...);
int spawnv(int mode, const char *path, char *const argv[]);
int spawnvp(int mode, const char *file, char *const argv[]);
int execlpe(const char *file, const char *arg0, ...);
int execvpe(const char *file, char *const argv[], char *const envp[]);
__QNX_END_DECLS

#endif /* _PROCESS_H_INCLUDED */
