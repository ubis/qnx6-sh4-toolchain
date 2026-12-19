/* SPDX-License-Identifier: 0BSD */
/* DT_INIT and DT_FINI of a shared library */
#include "ctors.h"

void __sh4qnx_so_init(void) __attribute__((visibility("hidden")));
void __sh4qnx_so_fini(void) __attribute__((visibility("hidden")));

void __sh4qnx_so_init(void)
{
	run_ctors();
}

void __sh4qnx_so_fini(void)
{
	run_dtors();
}
