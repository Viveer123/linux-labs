	.file	"file_handler.c"
	.text
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC0:
	.string	"w"
.LC1:
	.string	"Cannot create result file"
.LC2:
	.string	"%.10f %.10f\n"
.LC3:
	.string	"Error writing results\n"
.LC4:
	.string	"Error closing result file"
	.section	.text.unlikely,"ax",@progbits
.LCOLDB5:
	.text
.LHOTB5:
	.p2align 4
	.globl	save_results
	.type	save_results, @function
save_results:
.LFB16:
	.cfi_startproc
	endbr64
	pushq	%r13
	.cfi_def_cfa_offset 16
	.cfi_offset 13, -16
	pushq	%r12
	.cfi_def_cfa_offset 24
	.cfi_offset 12, -24
	movq	%rdx, %r12
	pushq	%rbp
	.cfi_def_cfa_offset 32
	.cfi_offset 6, -32
	pushq	%rbx
	.cfi_def_cfa_offset 40
	.cfi_offset 3, -40
	movq	%rsi, %rbx
	leaq	.LC0(%rip), %rsi
	subq	$40, %rsp
	.cfi_def_cfa_offset 80
	movsd	%xmm0, 8(%rsp)
	movsd	%xmm1, 16(%rsp)
	call	fopen@PLT
	testq	%rax, %rax
	je	.L2
	testq	%rbx, %rbx
	movsd	16(%rsp), %xmm1
	movq	%rax, %rbp
	je	.L11
	subsd	8(%rsp), %xmm1
	movq	%rbx, %rax
	movsd	%xmm1, 16(%rsp)
	subq	$1, %rax
	js	.L7
	pxor	%xmm6, %xmm6
	cvtsi2sdq	%rax, %xmm6
	movsd	%xmm6, 24(%rsp)
.L8:
	xorl	%r13d, %r13d
	jmp	.L10
	.p2align 4,,10
	.p2align 3
.L9:
	addq	$1, %r13
	cmpq	%r13, %rbx
	je	.L11
.L10:
	pxor	%xmm0, %xmm0
	movsd	(%r12,%r13,8), %xmm1
	movl	$2, %esi
	movq	%rbp, %rdi
	cvtsi2sdq	%r13, %xmm0
	mulsd	16(%rsp), %xmm0
	movl	$2, %eax
	leaq	.LC2(%rip), %rdx
	divsd	24(%rsp), %xmm0
	addsd	8(%rsp), %xmm0
	call	__fprintf_chk@PLT
	testl	%eax, %eax
	jns	.L9
	movq	stderr(%rip), %rdi
	leaq	.LC3(%rip), %rdx
	movl	$2, %esi
	xorl	%eax, %eax
	call	__fprintf_chk@PLT
	movq	%rbp, %rdi
	call	fclose@PLT
.L6:
	movl	$-1, %eax
	jmp	.L1
	.p2align 4,,10
	.p2align 3
.L11:
	movq	%rbp, %rdi
	call	fclose@PLT
	testl	%eax, %eax
	jne	.L15
.L1:
	addq	$40, %rsp
	.cfi_remember_state
	.cfi_def_cfa_offset 40
	popq	%rbx
	.cfi_def_cfa_offset 32
	popq	%rbp
	.cfi_def_cfa_offset 24
	popq	%r12
	.cfi_def_cfa_offset 16
	popq	%r13
	.cfi_def_cfa_offset 8
	ret
	.p2align 4,,10
	.p2align 3
.L7:
	.cfi_restore_state
	movq	%rax, %rdx
	andl	$1, %eax
	pxor	%xmm0, %xmm0
	shrq	%rdx
	orq	%rax, %rdx
	cvtsi2sdq	%rdx, %xmm0
	addsd	%xmm0, %xmm0
	movsd	%xmm0, 24(%rsp)
	jmp	.L8
.L15:
	jmp	.L4
	.cfi_endproc
	.section	.text.unlikely
	.cfi_startproc
	.type	save_results.cold, @function
save_results.cold:
.LFSB16:
.L2:
	.cfi_def_cfa_offset 80
	.cfi_offset 3, -40
	.cfi_offset 6, -32
	.cfi_offset 12, -24
	.cfi_offset 13, -16
	leaq	.LC1(%rip), %rdi
	call	perror@PLT
	jmp	.L6
.L4:
	leaq	.LC4(%rip), %rdi
	call	perror@PLT
	jmp	.L6
	.cfi_endproc
.LFE16:
	.text
	.size	save_results, .-save_results
	.section	.text.unlikely
	.size	save_results.cold, .-save_results.cold
.LCOLDE5:
	.text
.LHOTE5:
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
