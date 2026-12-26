/* SPDX-License-Identifier: MIT */
/* libc.so.2's QNX-only entry points on top of glibc, for running the tests in qemu-sh4. */
extern int *__errno_location(void);
extern int  __cxa_atexit(void (*fn)(void *), void *arg, void *dso);
extern int  fork(void);
extern int  dup2(int fd, int to);
extern int  close(int fd);
extern int  execv(const char *path, char *const argv[]);
extern void _exit(int status);

void _init_libc(int argc, char **argv, char **envp, unsigned *auxv,
                void (*hook)(void))
{
	(void)argc;
	(void)argv;
	(void)envp;
	(void)auxv;
	(void)hook;
}

int *__get_errno_ptr(void)
{
	return __errno_location();
}

/* glibc keeps atexit() in its static part */
int atexit(void (*fn)(void))
{
	return __cxa_atexit((void (*)(void *))fn, 0, 0);
}

/* glibc's mutex has another layout, and the tests lock from one thread only */
int pthread_mutex_lock(void *m)
{
	(void)m;
	return 0;
}

int pthread_mutex_unlock(void *m)
{
	(void)m;
	return 0;
}

int spawn(const char *path, int n, const int *map, const void *inherit,
          char *const argv[], char *const envp[])
{
	int i, pid = fork();

	(void)inherit;
	(void)envp;

	if (pid) {
		return pid;
	}

	for (i = 0; i < n; i++) {
		dup2(map[i], i);
	}

	for (i = n; i < 64; i++) {
		close(i);
	}

	execv(path, argv);
	_exit(127);
}
