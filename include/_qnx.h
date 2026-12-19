/* SPDX-License-Identifier: 0BSD */
#ifndef _QNX_H_INCLUDED
#define _QNX_H_INCLUDED

#ifdef __cplusplus
#define __QNX_BEGIN_DECLS extern "C" {
#define __QNX_END_DECLS   }
#else
#define __QNX_BEGIN_DECLS
#define __QNX_END_DECLS
#endif // __cplusplus

#if !defined(__cplusplus) && \
	(!defined(__STDC_VERSION__) || __STDC_VERSION__ < 199901L)
#define __QNX_RESTRICT
#else
#define __QNX_RESTRICT __restrict
#endif // C before C99

#define __QNX_NORETURN     __attribute__((__noreturn__))
#define __QNX_PRINTF(f, a) __attribute__((__format__(__printf__, f, a)))
#define __QNX_SCANF(f, a)  __attribute__((__format__(__scanf__, f, a)))

#endif /* _QNX_H_INCLUDED */
