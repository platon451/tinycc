/* ------------------------------------------------------------------------- */
/* winex.c : extra stuff */

#ifdef __x86_64__
/* MSVC x64 intrinsic */
void __faststorefence(void)
{
    /* x86-64: lock prefix to flush store buffer */
    __asm__("lock; orl $0,(%%rsp)" ::: "memory");
}
#endif
