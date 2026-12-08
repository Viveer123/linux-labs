	.file	"function.c"
	.text
	.p2align 4
	.globl	calculate_function
	.type	calculate_function, @function
calculate_function:
.LFB0:
	.cfi_startproc
	endbr64
	pushq	%rbx
	.cfi_def_cfa_offset 16
	.cfi_offset 3, -16
	subq	$16, %rsp
	.cfi_def_cfa_offset 32
	movsd	%xmm0, 8(%rsp)
	mulsd	.LC0(%rip), %xmm0
	addsd	.LC1(%rip), %xmm0
	call	sin@PLT
	movq	%xmm0, %rbx
	movsd	8(%rsp), %xmm0
	call	cos@PLT
	addq	$16, %rsp
	.cfi_def_cfa_offset 16
	movapd	%xmm0, %xmm1
	movq	%rbx, %xmm0
	popq	%rbx
	.cfi_def_cfa_offset 8
	subsd	%xmm1, %xmm0
	ret
	.cfi_endproc
.LFE0:
	.size	calculate_function, .-calculate_function
	.section	.rodata.cst8,"aM",@progbits,8
	.align 8
.LC0:
	.long	0
	.long	1075052544
	.align 8
.LC1:
	.long	0
	.long	1072693248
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
