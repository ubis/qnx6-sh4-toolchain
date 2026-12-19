/* SPDX-License-Identifier: 0BSD */
/* tables from qnx-exe.ld / qnx-so.ld */
#ifndef SH4QNX_CTORS_H
#define SH4QNX_CTORS_H

typedef void (*sh4qnx_fn)(void);

extern sh4qnx_fn __sh4qnx_ctors_start[] __attribute__((visibility("hidden")));
extern sh4qnx_fn __sh4qnx_ctors_end[] __attribute__((visibility("hidden")));
extern sh4qnx_fn __sh4qnx_dtors_start[] __attribute__((visibility("hidden")));
extern sh4qnx_fn __sh4qnx_dtors_end[] __attribute__((visibility("hidden")));

static void run_ctors(void)
{
	sh4qnx_fn *fn;

	for (fn = __sh4qnx_ctors_start; fn < __sh4qnx_ctors_end; fn++) {
		(*fn)();
	}
}

static void run_dtors(void)
{
	sh4qnx_fn *fn;

	for (fn = __sh4qnx_dtors_end; fn > __sh4qnx_dtors_start;) {
		(*--fn)();
	}
}

#endif /* SH4QNX_CTORS_H */
