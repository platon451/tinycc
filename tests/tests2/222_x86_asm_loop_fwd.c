#include <stdio.h>

/* jecxz and loop to a forward local label */
int main(void)
{
    long r = 7;

    __asm__ volatile("xor %%ecx, %%ecx\n\t"
                     "jecxz 1f\n\t"
                     "movq $99, %0\n"
                     "1:" : "+r"(r) : : "rcx");
    printf("%ld\n", r);
    __asm__ volatile("movl $3, %%ecx\n\t"
                     "loop 1f\n\t"
                     "movq $99, %0\n"
                     "1:" : "+r"(r) : : "rcx");
    printf("%ld\n", r);
    __asm__ volatile("movl $1, %%ecx\n\t"
                     "loop 1f\n\t"
                     "movq $98, %0\n"
                     "1:" : "+r"(r) : : "rcx");
    printf("%ld\n", r);
    return 0;
}
