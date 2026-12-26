/* SPDX-License-Identifier: 0BSD */
/* QNX has popen() in its static library only, libc.so.2 lacks it */
#include <errno.h>
#include <pthread.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define HIDDEN __attribute__((visibility("hidden")))

struct proc {
	struct proc *next;
	FILE        *f;
	pid_t        pid;
};

HIDDEN FILE *popen(const char *cmd, const char *mode);
HIDDEN int   pclose(FILE *f);

static struct proc    *procs;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

/* fd becomes the child's descriptor to; it gets no others but 0 to 2 */
static pid_t run_shell(const char *cmd, int fd, int to)
{
	char *const        argv[] = {"sh", "-c", (char *)cmd, NULL};
	int                map[] = {STDIN_FILENO, STDOUT_FILENO, STDERR_FILENO};
	struct inheritance inherit;

	memset(&inherit, 0, sizeof(inherit));
	map[to] = fd;

	return spawn("/bin/sh", 3, map, &inherit, argv, NULL);
}

static int start(struct proc *p, const char *cmd, const char *mode)
{
	int reading = mode[0] == 'r';
	int fds[2], ours, theirs;

	if (pipe(fds) == -1) {
		return -1;
	}

	ours   = fds[!reading];
	theirs = fds[reading];

	p->f = fdopen(ours, mode);
	if (!p->f) {
		close(ours);
		close(theirs);
		return -1;
	}

	p->pid = run_shell(cmd, theirs, reading);
	close(theirs);

	if (p->pid == -1) {
		int err = errno;

		fclose(p->f);
		errno = err;
		return -1;
	}

	return 0;
}

FILE *popen(const char *cmd, const char *mode)
{
	struct proc *p;

	if (mode[0] != 'r' && mode[0] != 'w') {
		errno = EINVAL;
		return NULL;
	}

	p = malloc(sizeof(*p));
	if (!p) {
		return NULL;
	}

	if (start(p, cmd, mode) == -1) {
		free(p);
		return NULL;
	}

	pthread_mutex_lock(&lock);
	p->next = procs;
	procs   = p;
	pthread_mutex_unlock(&lock);

	return p->f;
}

static struct proc *take(FILE *f)
{
	struct proc **at, *p;

	pthread_mutex_lock(&lock);

	for (at = &procs; *at && (*at)->f != f; at = &(*at)->next) {
	}

	p = *at;
	if (p) {
		*at = p->next;
	}

	pthread_mutex_unlock(&lock);

	return p;
}

int pclose(FILE *f)
{
	struct proc *p = take(f);
	pid_t        pid, got;
	int          status;

	if (!p) {
		errno = EINVAL;
		return -1;
	}

	pid = p->pid;
	free(p);
	fclose(f);

	do {
		got = waitpid(pid, &status, 0);
	} while (got == -1 && errno == EINTR);

	return (got == -1) ? -1 : status;
}
