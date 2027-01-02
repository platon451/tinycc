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
/* rax: size. Touches the new stack pages, the caller changes rsp.
   May modify r10 and r11 only. As a leaf function which does not change rsp
   it needs no unwind data */
    lea     8(%rsp),%r11    /* original rsp before call */
    mov     %r11,%r10
    sub     %rax,%r10
    jae     1f
    xor     %r10,%r10
1:  and     $-4096,%r10
    and     $-4096,%r11
2:  cmp     %r10,%r11
    je      3f
    sub     $4096,%r11
    test    %r11,(%r11)
    jmp     2b
3:  ret
#endif

/* ---------------------------------------------- */
/* ---------------------------------------------- */
