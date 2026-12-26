/* ---------------------------------------------- */
/* alloca-bt.S */

#ifdef __leading_underscore
# define _(s) _##s
#else
# define _(s) s
#endif

/* ---------------------------------------------- */
#if defined __x86_64__

.globl _(__bound_alloca)
_(__bound_alloca):
#ifdef _WIN32
    inc %rcx            # add one extra to separate regions
    jmp _(alloca)
.globl _(__bound_alloca_nr)
_(__bound_alloca_nr):
    dec     %rcx
    push    %rax
    mov     %rcx,%rdx
    mov     %rax,%rcx
    sub     $32,%rsp
    call    _(__bound_new_region)
    add     $32,%rsp
    pop     %rax
    ret
#else
    pop     %rdx
    mov     %rdi,%rax
    and     %eax,%eax
    jz      p3
    mov     %rax,%rsi	# size, a second parm to the __bound_new_region
    add     $15 + 1,%rax  # add one extra to separate regions
    and     $-16,%rax

    sub     %rax,%rsp
    mov     %rsp,%rdi	# pointer, a first parm to the __bound_new_region
    mov     %rsp,%rax

    push    %rdx
    push    %rax
    call    _(__bound_new_region)
    pop     %rax
    pop     %rdx

p3:
    push    %rdx
    ret
#endif

/* Called after the stack pointer was restored at the end of the scope of a VLA.
   %rax is the lowest address still in use.  Preserves all registers. */
.globl _(__bound_vla_leave)
_(__bound_vla_leave):
    pushf
    push    %rcx
    push    %rdx
    push    %rsi
    push    %rdi
    push    %r8
    push    %r9
    push    %r10
    push    %r11
    push    %rbx
    mov     %rsp,%rbx
    sub     $160,%rsp
    and     $-16,%rsp
    movaps  %xmm0,32(%rsp)
    movaps  %xmm1,48(%rsp)
    movaps  %xmm2,64(%rsp)
    movaps  %xmm3,80(%rsp)
    movaps  %xmm4,96(%rsp)
    movaps  %xmm5,112(%rsp)
    movaps  %xmm6,128(%rsp)
    movaps  %xmm7,144(%rsp)
#ifdef _WIN32
    mov     %rax,%rcx
#else
    mov     %rax,%rdi
#endif
    call    _(__bound_delete_regions)
    movaps  32(%rsp),%xmm0
    movaps  48(%rsp),%xmm1
    movaps  64(%rsp),%xmm2
    movaps  80(%rsp),%xmm3
    movaps  96(%rsp),%xmm4
    movaps  112(%rsp),%xmm5
    movaps  128(%rsp),%xmm6
    movaps  144(%rsp),%xmm7
    mov     %rbx,%rsp
    pop     %rbx
    pop     %r11
    pop     %r10
    pop     %r9
    pop     %r8
    pop     %rdi
    pop     %rsi
    pop     %rdx
    pop     %rcx
    popf
    ret

/* ---------------------------------------------- */
#elif defined __aarch64__ || defined __arm64__

.globl _(__bound_alloca)
_(__bound_alloca):
#ifdef __TINYC__
    .int 0xaa0003e1
    .int 0x91004000
    .int 0x927cec00
#ifdef _WIN32
    .int 0xb4000160
    .int 0xd2820002
    .int 0xeb02001f
    .int 0x540000c3
    .int 0xcb2263e3
    .int 0xf940007f
    .int 0xcb2263ff
    .int 0xcb020000
    .int 0x17fffffa
    .int 0xb4000040
#endif
    .int 0xcb2063ff
    .int 0x910003e0
    .int 0xa9bf7bfd
    .reloc ., R_AARCH64_CALL26,  _(__bound_new_region)
    .int 0x94000000
    .int 0xa8c17bfd
    .int 0x910003e0
    .int 0xd65f03c0
#else
    mov x1, x0
    add x0, x0, #16     // Round up to 16-byte boundary
    and x0, x0, #-16    // Ensure 16-byte alignment
#ifdef _WIN32
    cbz x0, p100        // If size is 0, skip to return
    // Windows requires page-wise allocation with stack probing
    mov x2, #4096       // Page size = 4096 bytes

p101:
    cmp x0, x2          // Compare remaining size with page size
    b.lo    p102        // If less than page, jump to remainder

    // Probe first, then allocate
    sub x3, sp, x2      // Calculate guard page address (sp - 4096)
    ldr xzr, [x3]       // Touch guard page FIRST
    sub sp, sp, x2      // THEN allocate the page

    sub x0, x0, x2      // Decrement remaining size
    b   p101            // Continue loop

p102:
    // Allocate remaining bytes (less than one page)
    cbz x0, p100        // If no remaining bytes, skip
    sub sp, sp, x0      // Allocate remaining space
#else
    // Non-Windows: simple one-time allocation
    sub sp, sp, x0      // Allocate space on stack
#endif

p100:
    mov x0, sp          // Return allocated address
    stp x29, x30, [sp, #-16]!
    bl _(__bound_new_region)
    ldp x29, x30, [sp], #16
    mov x0, sp          // Return allocated address
    ret                 // Return to caller
#endif

/* Called after the stack pointer was restored at the end of the scope of a VLA.
   Preserves all registers except x30. */
.globl _(__bound_vla_leave)
_(__bound_vla_leave):
#ifdef __TINYC__
    .int 0xd103c3ff
    .int 0xa90007e0
    .int 0xa9010fe2
    .int 0xa90217e4
    .int 0xa9031fe6
    .int 0xa90427e8
    .int 0xa9052fea
    .int 0xa90637ec
    .int 0xa9073fee
    .int 0xa90847f0
    .int 0xa9097bf2
    .int 0x6d0a07e0
    .int 0x6d0b0fe2
    .int 0x6d0c17e4
    .int 0x6d0d1fe6
    .int 0xd53b4200
    .int 0xf90073e0
    .int 0x9103c3e0
    .reloc ., R_AARCH64_CALL26,  _(__bound_delete_regions)
    .int 0x94000000
    .int 0xf94073e0
    .int 0xd51b4200
    .int 0xa94007e0
    .int 0xa9410fe2
    .int 0xa94217e4
    .int 0xa9431fe6
    .int 0xa94427e8
    .int 0xa9452fea
    .int 0xa94637ec
    .int 0xa9473fee
    .int 0xa94847f0
    .int 0xa9497bf2
    .int 0x6d4a07e0
    .int 0x6d4b0fe2
    .int 0x6d4c17e4
    .int 0x6d4d1fe6
    .int 0x9103c3ff
    .int 0xd65f03c0
#else
    sub sp, sp, #240
    stp x0, x1, [sp]
    stp x2, x3, [sp, #16]
    stp x4, x5, [sp, #32]
    stp x6, x7, [sp, #48]
    stp x8, x9, [sp, #64]
    stp x10, x11, [sp, #80]
    stp x12, x13, [sp, #96]
    stp x14, x15, [sp, #112]
    stp x16, x17, [sp, #128]
    stp x18, x30, [sp, #144]
    stp d0, d1, [sp, #160]
    stp d2, d3, [sp, #176]
    stp d4, d5, [sp, #192]
    stp d6, d7, [sp, #208]
    mrs x0, nzcv
    str x0, [sp, #224]
    add x0, sp, #240
    bl _(__bound_delete_regions)
    ldr x0, [sp, #224]
    msr nzcv, x0
    ldp x0, x1, [sp]
    ldp x2, x3, [sp, #16]
    ldp x4, x5, [sp, #32]
    ldp x6, x7, [sp, #48]
    ldp x8, x9, [sp, #64]
    ldp x10, x11, [sp, #80]
    ldp x12, x13, [sp, #96]
    ldp x14, x15, [sp, #112]
    ldp x16, x17, [sp, #128]
    ldp x18, x30, [sp, #144]
    ldp d0, d1, [sp, #160]
    ldp d2, d3, [sp, #176]
    ldp d4, d5, [sp, #192]
    ldp d6, d7, [sp, #208]
    add sp, sp, #240
    ret
#endif

/* ---------------------------------------------- */
#endif
