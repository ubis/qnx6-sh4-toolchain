/* SPDX-License-Identifier: 0BSD */
#include "ctors.h"

extern void _init_libc(int argc, char **argv, char **envp, void *auxv,
                       void (*exit_hook)(void));
extern int  atexit(void (*fn)(void));
extern void exit(int status) __attribute__((noreturn));
extern int  main(int argc, char **argv, char **envp);

void __sh4qnx_start(int *sp, void (*exit_hook)(void))
	__attribute__((noreturn, visibility("hidden")));

void __sh4qnx_start(int *sp, void (*exit_hook)(void))
{
	int    argc = sp[0];
	char **argv = (char **)(sp + 1);
	char **envp = argv + argc + 1;
	char **auxv = envp;

	/* auxv follows the NULL that ends envp */
	while (*auxv++) {
	}

	_init_libc(argc, argv, envp, auxv, exit_hook);
	atexit(run_dtors);
	run_ctors();
	exit(main(argc, argv, envp));
}
