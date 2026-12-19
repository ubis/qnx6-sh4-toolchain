/* SPDX-License-Identifier: MIT */
/* libc.so.2's QNX-only entry points on top of glibc, for running the tests in qemu-sh4. */
extern int *__errno_location(void);
extern int  __cxa_atexit(void (*fn)(void *), void *arg, void *dso);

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
