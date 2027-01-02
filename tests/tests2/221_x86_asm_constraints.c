#include <stdio.h>

/* 'J' shift count constraint and clobbers written with a leading '%' or as x87 stack */
int main(void)
{
    long x = 1;

    __asm__("shl %1, %0" : "=r"(x) : "J"(5), "0"(x));
    printf("%ld\n", x);
    __asm__("shr %1, %0" : "=r"(x) : "J"(63), "0"(x));
    printf("%ld\n", x);
    __asm__("mov $7, %%eax" ::: "%eax");
    __asm__("nop" ::: "%st", "%st(1)");
    __asm__("nop" ::: "st");
    printf("done\n");
    return 0;
}
