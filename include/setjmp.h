/* SPDX-License-Identifier: 0BSD */
/* _setjmp() saves 44 bytes of registers; the mask flag and mask are at 64..76 */
#ifndef _SETJMP_H_INCLUDED
#define _SETJMP_H_INCLUDED

#include <_qnx.h>

typedef struct {
	unsigned long __words[19];
} __qnx_jmpbuf;
typedef __qnx_jmpbuf jmp_buf[1];
typedef __qnx_jmpbuf sigjmp_buf[1];

__QNX_BEGIN_DECLS
int                 _setjmp(jmp_buf env);
__QNX_NORETURN void _longjmp(jmp_buf env, int val);
void                __sigjmp_prolog(sigjmp_buf env, int savemask);
__QNX_NORETURN void siglongjmp(sigjmp_buf env, int val);
__QNX_END_DECLS

/* The registers must be saved in the caller's frame: libc.so.2's sigsetjmp() saves them in its own,
 * which is gone when it returns. setjmp() saves the signal mask too; longjmp() is siglongjmp(). */
#define sigsetjmp(env, savemask) \
	(__sigjmp_prolog((env), (savemask)), _setjmp(env))
#define setjmp(env)       sigsetjmp((env), 1)
#define longjmp(env, val) siglongjmp((env), (val))

#endif /* _SETJMP_H_INCLUDED */
