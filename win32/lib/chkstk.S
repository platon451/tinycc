/* ---------------------------------------------- */
/* chkstk86.s */

#ifdef __leading_underscore
# define _(s) _##s
#else
# define _(s) s
#endif

/* ---------------------------------------------- */

#ifdef __aarch64__
/* x15: size / 16. Touches the new stack pages, the caller changes sp */
.globl _(__chkstk)
_(__chkstk):
    mov     x16, sp
    lsl     x17, x15, 4
    sub     x17, x16, x17
P0: sub     x16, x16, 4096
    subs    xzr, x16, x17
    bls     P1
    ldr     xzr, [x16]
    b       P0
P1: ldr     xzr, [x17]
    ret
#else
.globl _(__chkstk)
_(__chkstk):
    xchg    (%rsp),%rbp     /* store ebp, get ret.addr */
    push    %rbp            /* push ret.addr */
    lea     8(%rsp),%rbp    /* setup frame ptr */
    push    %rcx            /* save ecx */
    mov     %rbp,%rcx
    movslq  %eax,%rax
P0:
    sub     $4096,%rcx
    test    %rax,(%rcx)
    sub     $4096,%rax
    cmp     $4096,%rax
    jge     P0
    sub     %rax,%rcx
    test    %rax,(%rcx)

    mov     %rsp,%rax
    mov     %rcx,%rsp
    mov     (%rax),%rcx     /* restore ecx */
    jmp     *8(%rax)
#endif

/* ---------------------------------------------- */
/* ---------------------------------------------- */
