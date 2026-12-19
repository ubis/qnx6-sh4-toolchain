/* SPDX-License-Identifier: 0BSD */
/* ldqnx.so.2 leaves argc, argv, envp and auxv on the stack and its exit hook in r0 */
	.text
	.globl	_start
	.type	_start, @function
_start:
	mov.l	1f, r1
	lds	r1, fpscr
	mov	r15, r4
	mov.l	2f, r1
	mov	r0, r5
	jsr	@r1
	 mov	#0, r14
	.align	2
1:	.long	0x000c0000	! PR | DN, as QNX's own entry code sets it
2:	.long	__sh4qnx_start
	.size	_start, .-_start

	.section .note.GNU-stack,"",@progbits
