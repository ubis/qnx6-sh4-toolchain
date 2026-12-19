/* SPDX-License-Identifier: 0BSD */
#ifndef _SPAWN_H_INCLUDED
#define _SPAWN_H_INCLUDED

#include <sys/types.h>
#include <signal.h>
#include <sched.h>
#include <_qnx.h>

#define SPAWN_SETGROUP       0x00000001
#define SPAWN_SETSIGMASK     0x00000002
#define SPAWN_SETSIGDEF      0x00000004
#define SPAWN_TCSETPGROUP    0x00000080
#define SPAWN_DEBUG          0x00004000
#define SPAWN_HOLD           0x00008000
#define SPAWN_EXEC           0x00010000
#define SPAWN_SETSID         0x00000200
#define SPAWN_EXPLICIT_SCHED 0x00000400
#define SPAWN_SEARCH_PATH    0x00020000
#define SPAWN_CHECK_SCRIPT   0x00040000
#define SPAWN_ALIGN_DEFAULT  0x00000000
#define SPAWN_SETND          0x00000100
#define SPAWN_NOZOMBIE       0x00002000
#define SPAWN_NEWPGROUP      0
#define SPAWN_FDCLOSED       (-1)

struct inheritance {
	unsigned long      flags;
	pid_t              pgroup;
	sigset_t           sigmask;
	sigset_t           sigdefault;
	sigset_t           sigignore;
	unsigned long      stack_max;
	int                policy;
	unsigned long      nd;
	unsigned long      runmask;
	struct sched_param param;
};

__QNX_BEGIN_DECLS
pid_t spawn(const char *path, int fd_count, const int fd_map[],
            const struct inheritance *inherit, char *const argv[],
            char *const envp[]);
pid_t spawnp(const char *file, int fd_count, const int fd_map[],
             const struct inheritance *inherit, char *const argv[],
             char *const envp[]);
__QNX_END_DECLS

#endif /* _SPAWN_H_INCLUDED */
