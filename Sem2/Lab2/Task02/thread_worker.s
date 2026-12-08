	.file	"thread_worker.c"
	.text
	.p2align 4
	.globl	thread_worker
	.type	thread_worker, @function
thread_worker:
.LFB1:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	pushq	%rbx
	.cfi_def_cfa_offset 24
	.cfi_offset 3, -24
	subq	$24, %rsp
	.cfi_def_cfa_offset 48
	movq	24(%rdi), %rbp
	cmpq	32(%rdi), %rbp
	jnb	.L2
	movq	%rdi, %rbx
	jmp	.L7
	.p2align 4,,10
	.p2align 3
.L11:
	movq	16(%rbx), %rax
	pxor	%xmm0, %xmm0
	cvtsi2sdq	%rbp, %xmm0
	mulsd	%xmm1, %xmm0
	subq	$1, %rax
	js	.L5
.L12:
	pxor	%xmm1, %xmm1
	cvtsi2sdq	%rax, %xmm1
.L6:
	divsd	%xmm1, %xmm0
	addsd	%xmm2, %xmm0
	call	calculate_function@PLT
	movq	48(%rbx), %rdi
	movsd	%xmm0, 8(%rsp)
	call	pthread_mutex_lock@PLT
	movq	40(%rbx), %rax
	movsd	8(%rsp), %xmm0
	movq	48(%rbx), %rdi
	movsd	%xmm0, (%rax,%rbp,8)
	addq	$1, %rbp
	call	pthread_mutex_unlock@PLT
	cmpq	32(%rbx), %rbp
	jnb	.L2
.L7:
	movsd	(%rbx), %xmm2
	movsd	8(%rbx), %xmm1
	subsd	%xmm2, %xmm1
	testq	%rbp, %rbp
	jns	.L11
	movq	%rbp, %rax
	movq	%rbp, %rdx
	pxor	%xmm0, %xmm0
	shrq	%rax
	andl	$1, %edx
	orq	%rdx, %rax
	cvtsi2sdq	%rax, %xmm0
	addsd	%xmm0, %xmm0
	movq	16(%rbx), %rax
	mulsd	%xmm1, %xmm0
	subq	$1, %rax
	jns	.L12
.L5:
	movq	%rax, %rdx
	andl	$1, %eax
	pxor	%xmm1, %xmm1
	shrq	%rdx
	orq	%rax, %rdx
	cvtsi2sdq	%rdx, %xmm1
	addsd	%xmm1, %xmm1
	jmp	.L6
	.p2align 4,,10
	.p2align 3
.L2:
	addq	$24, %rsp
	.cfi_def_cfa_offset 24
	xorl	%eax, %eax
	popq	%rbx
	.cfi_def_cfa_offset 16
	popq	%rbp
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE1:
	.size	thread_worker, .-thread_worker
	.ident	"GCC: (Ubuntu 15.2.0-16ubuntu1) 15.2.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	1f - 0f
	.long	4f - 1f
	.long	5
0:
	.string	"GNU"
1:
	.align 8
	.long	0xc0000002
	.long	3f - 2f
2:
	.long	0x3
3:
	.align 8
4:
