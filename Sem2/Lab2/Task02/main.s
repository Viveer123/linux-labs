	.file	"main.c"
	.text
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC0:
	.string	"Enter minimum value of x: "
.LC1:
	.string	"%lf"
.LC4:
	.string	"Invalid minimum value\n"
.LC5:
	.string	"Enter maximum value of x: "
.LC6:
	.string	"Invalid maximum value\n"
	.section	.rodata.str1.8,"aMS",@progbits,1
	.align 8
.LC7:
	.string	"Error: x_min must be less than x_max\n"
	.section	.rodata.str1.1
.LC8:
	.string	"Enter number of iterations: "
.LC9:
	.string	"%zu"
	.section	.rodata.str1.8
	.align 8
.LC10:
	.string	"Iterations must be between 2 and 10000000\n"
	.section	.rodata.str1.1
.LC11:
	.string	"Memory allocation error"
.LC12:
	.string	"Mutex initialization error\n"
.LC13:
	.string	"clock_gettime"
.LC14:
	.string	"Cannot create thread %zu: %d\n"
.LC15:
	.string	"funtion_data.txt"
	.section	.rodata.str1.8
	.align 8
.LC17:
	.string	"\nCalculation completed successfully!\n"
	.align 8
.LC18:
	.string	"Function: y = sin(5x + 1) - cos(x)\n"
	.section	.rodata.str1.1
.LC19:
	.string	"X range: %.4f ... %.4f\n"
.LC20:
	.string	"Number of iterations: %zu\n"
.LC21:
	.string	"Number of threads: %d\n"
.LC22:
	.string	"Data saved to %s\n"
.LC23:
	.string	"Execution time: %.9f seconds\n"
	.section	.text.unlikely,"ax",@progbits
.LCOLDB24:
	.section	.text.startup,"ax",@progbits
.LHOTB24:
	.p2align 4
	.globl	main
	.type	main, @function
main:
.LFB27:
	.cfi_startproc
	endbr64
	pushq	%r15
	.cfi_def_cfa_offset 16
	.cfi_offset 15, -16
	leaq	.LC0(%rip), %rsi
	movl	$2, %edi
	pushq	%r14
	.cfi_def_cfa_offset 24
	.cfi_offset 14, -24
	pushq	%r12
	.cfi_def_cfa_offset 32
	.cfi_offset 12, -32
	pushq	%rbp
	.cfi_def_cfa_offset 40
	.cfi_offset 6, -40
	pushq	%rbx
	.cfi_def_cfa_offset 48
	.cfi_offset 3, -48
	subq	$400, %rsp
	.cfi_def_cfa_offset 448
	movq	%fs:40, %rax
	movq	%rax, 392(%rsp)
	xorl	%eax, %eax
	call	__printf_chk@PLT
	xorl	%eax, %eax
	leaq	24(%rsp), %rsi
	leaq	.LC1(%rip), %rdi
	call	__isoc99_scanf@PLT
	cmpl	$1, %eax
	jne	.L2
	movsd	24(%rsp), %xmm0
	movsd	.LC3(%rip), %xmm2
	andpd	.LC2(%rip), %xmm0
	ucomisd	%xmm0, %xmm2
	jnb	.L32
.L2:
	movq	stderr(%rip), %rdi
	leaq	.LC4(%rip), %rdx
	movl	$2, %esi
	xorl	%eax, %eax
	call	__fprintf_chk@PLT
.L5:
	movl	$1, %ecx
.L1:
	movq	392(%rsp), %rax
	subq	%fs:40, %rax
	jne	.L38
	addq	$400, %rsp
	.cfi_remember_state
	.cfi_def_cfa_offset 48
	movl	%ecx, %eax
	popq	%rbx
	.cfi_def_cfa_offset 40
	popq	%rbp
	.cfi_def_cfa_offset 32
	popq	%r12
	.cfi_def_cfa_offset 24
	popq	%r14
	.cfi_def_cfa_offset 16
	popq	%r15
	.cfi_def_cfa_offset 8
	ret
.L32:
	.cfi_restore_state
	leaq	.LC5(%rip), %rsi
	movl	$2, %edi
	xorl	%eax, %eax
	call	__printf_chk@PLT
	xorl	%eax, %eax
	leaq	32(%rsp), %rsi
	leaq	.LC1(%rip), %rdi
	call	__isoc99_scanf@PLT
	subl	$1, %eax
	jne	.L6
	movsd	32(%rsp), %xmm0
	movsd	.LC3(%rip), %xmm3
	movapd	%xmm0, %xmm1
	andpd	.LC2(%rip), %xmm1
	ucomisd	%xmm1, %xmm3
	jb	.L6
	movsd	24(%rsp), %xmm1
	comisd	%xmm0, %xmm1
	jnb	.L39
	leaq	.LC8(%rip), %rsi
	movl	$2, %edi
	xorl	%eax, %eax
	call	__printf_chk@PLT
	xorl	%eax, %eax
	leaq	40(%rsp), %rsi
	leaq	.LC9(%rip), %rdi
	call	__isoc99_scanf@PLT
	subl	$1, %eax
	jne	.L12
	movq	40(%rsp), %rdi
	leaq	-2(%rdi), %rax
	cmpq	$9999998, %rax
	jbe	.L13
.L12:
	movq	stderr(%rip), %rdi
	leaq	.LC10(%rip), %rdx
	movl	$2, %esi
	xorl	%eax, %eax
	call	__fprintf_chk@PLT
	jmp	.L5
.L6:
	movq	stderr(%rip), %rdi
	leaq	.LC6(%rip), %rdx
	movl	$2, %esi
	xorl	%eax, %eax
	call	__fprintf_chk@PLT
	jmp	.L5
.L13:
	salq	$3, %rdi
	call	malloc@PLT
	movq	%rax, %r15
	testq	%rax, %rax
	je	.L29
	xorl	%esi, %esi
	leaq	112(%rsp), %rdi
	leaq	112(%rsp), %rbp
	call	pthread_mutex_init@PLT
	testl	%eax, %eax
	jne	.L40
	leaq	48(%rsp), %rsi
	movl	$1, %edi
	call	clock_gettime@PLT
	testl	%eax, %eax
	jne	.L31
	movq	40(%rsp), %xmm1
	leaq	160(%rsp), %rcx
	xorl	%r14d, %r14d
	xorl	%r9d, %r9d
	movq	%xmm1, %rax
	shrq	$2, %rax
	movq	%rax, %r12
.L18:
	movupd	24(%rsp), %xmm0
	movq	%r14, %xmm4
	leaq	80(%rsp,%r9,8), %rdi
	movups	%xmm0, (%rcx)
	movdqa	%xmm1, %xmm0
	punpcklqdq	%xmm4, %xmm0
	movups	%xmm0, 16(%rcx)
	cmpq	$3, %r9
	je	.L17
	leaq	(%r14,%r12), %rax
	movq	%r15, 40(%rcx)
	movq	thread_worker@GOTPCREL(%rip), %rdx
	xorl	%esi, %esi
	movq	%rax, 32(%rcx)
	movq	%rax, %r14
	movq	%rbp, 48(%rcx)
	movq	%r9, 8(%rsp)
	movq	%rcx, (%rsp)
	call	pthread_create@PLT
	movq	(%rsp), %rcx
	movq	8(%rsp), %r9
	addq	$56, %rcx
	testl	%eax, %eax
	jne	.L24
	movq	40(%rsp), %xmm1
	addq	$1, %r9
	jmp	.L18
.L39:
	movq	stderr(%rip), %rdi
	leaq	.LC7(%rip), %rdx
	movl	$2, %esi
	xorl	%eax, %eax
	call	__fprintf_chk@PLT
	jmp	.L5
.L17:
	movq	thread_worker@GOTPCREL(%rip), %rdx
	xorl	%esi, %esi
	movq	%r9, (%rsp)
	movq	%r15, 368(%rsp)
	movq	%rbp, 376(%rsp)
	movq	%xmm1, 360(%rsp)
	call	pthread_create@PLT
	movq	(%rsp), %r9
	testl	%eax, %eax
	jne	.L24
	movl	$4, %r9d
.L25:
	xorl	%edx, %edx
.L19:
	cmpq	%rdx, %r9
	je	.L41
	leaq	80(%rsp), %rax
	xorl	%esi, %esi
	movq	%r9, 8(%rsp)
	movq	(%rax,%rdx,8), %rdi
	movq	%rdx, (%rsp)
	call	pthread_join@PLT
	movq	(%rsp), %rdx
	movq	8(%rsp), %r9
	addq	$1, %rdx
	jmp	.L19
.L41:
	movq	%rbp, %rdi
	movq	%r9, (%rsp)
	call	pthread_mutex_destroy@PLT
	cmpq	$4, (%rsp)
	jne	.L36
	movq	40(%rsp), %rsi
	movsd	32(%rsp), %xmm1
	movq	%r15, %rdx
	leaq	.LC15(%rip), %rdi
	movsd	24(%rsp), %xmm0
	call	save_results@PLT
	testl	%eax, %eax
	jne	.L36
	leaq	64(%rsp), %rsi
	movl	$1, %edi
	call	clock_gettime@PLT
	testl	%eax, %eax
	jne	.L31
	movl	%eax, 8(%rsp)
	pxor	%xmm0, %xmm0
	movq	72(%rsp), %rax
	pxor	%xmm1, %xmm1
	subq	56(%rsp), %rax
	leaq	.LC17(%rip), %rsi
	movl	$2, %edi
	cvtsi2sdq	%rax, %xmm0
	movq	64(%rsp), %rax
	subq	48(%rsp), %rax
	divsd	.LC16(%rip), %xmm0
	cvtsi2sdq	%rax, %xmm1
	addsd	%xmm1, %xmm0
	xorl	%eax, %eax
	movsd	%xmm0, (%rsp)
	call	__printf_chk@PLT
	leaq	.LC18(%rip), %rsi
	movl	$2, %edi
	xorl	%eax, %eax
	call	__printf_chk@PLT
	movsd	32(%rsp), %xmm1
	movsd	24(%rsp), %xmm0
	leaq	.LC19(%rip), %rsi
	movl	$2, %edi
	movl	$2, %eax
	call	__printf_chk@PLT
	movq	40(%rsp), %rdx
	leaq	.LC20(%rip), %rsi
	xorl	%eax, %eax
	movl	$2, %edi
	call	__printf_chk@PLT
	movl	$4, %edx
	leaq	.LC21(%rip), %rsi
	xorl	%eax, %eax
	movl	$2, %edi
	call	__printf_chk@PLT
	leaq	.LC15(%rip), %rdx
	leaq	.LC22(%rip), %rsi
	xorl	%eax, %eax
	movl	$2, %edi
	call	__printf_chk@PLT
	movsd	(%rsp), %xmm0
	movl	$2, %edi
	leaq	.LC23(%rip), %rsi
	movl	$1, %eax
	call	__printf_chk@PLT
	movq	%r15, %rdi
	call	free@PLT
	movl	8(%rsp), %ecx
	jmp	.L1
.L36:
	movq	%r15, %rdi
	call	free@PLT
	jmp	.L5
.L40:
	movq	stderr(%rip), %rdi
	leaq	.LC12(%rip), %rdx
	movl	$2, %esi
	xorl	%eax, %eax
	call	__fprintf_chk@PLT
	movq	%r15, %rdi
	call	free@PLT
	jmp	.L5
.L24:
	movl	%eax, %r8d
	movq	stderr(%rip), %rdi
	movq	%r9, %rcx
	xorl	%eax, %eax
	leaq	.LC14(%rip), %rdx
	movl	$2, %esi
	movq	%r9, (%rsp)
	call	__fprintf_chk@PLT
	movq	(%rsp), %r9
	jmp	.L25
.L38:
	call	__stack_chk_fail@PLT
	.cfi_endproc
	.section	.text.unlikely
	.cfi_startproc
	.type	main.cold, @function
main.cold:
.LFSB27:
.L31:
	.cfi_def_cfa_offset 448
	.cfi_offset 3, -48
	.cfi_offset 6, -40
	.cfi_offset 12, -32
	.cfi_offset 14, -24
	.cfi_offset 15, -16
	leaq	.LC13(%rip), %rdi
	call	perror@PLT
	movq	%r15, %rdi
	call	free@PLT
	jmp	.L5
.L29:
	leaq	.LC11(%rip), %rdi
	call	perror@PLT
	jmp	.L5
	.cfi_endproc
.LFE27:
	.section	.text.startup
	.size	main, .-main
	.section	.text.unlikely
	.size	main.cold, .-main.cold
.LCOLDE24:
	.section	.text.startup
.LHOTE24:
	.section	.rodata.cst16,"aM",@progbits,16
	.align 16
.LC2:
	.long	-1
	.long	2147483647
	.long	0
	.long	0
	.section	.rodata.cst8,"aM",@progbits,8
	.align 8
.LC3:
	.long	-1
	.long	2146435071
	.align 8
.LC16:
	.long	0
	.long	1104006501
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
