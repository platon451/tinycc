#include <stdio.h>

/* add/sub/adds/subs/cmp/cmn with shifted and extended register operands */
int main(void)
{
    unsigned long long a = 0x100000005ULL, b = 0xFFFFFFFFULL, r;
    unsigned long long n = 0x8000000000000000ULL;

    __asm__("add %0, %1, %w2, uxtw #2" : "=r"(r) : "r"(a), "r"(b));
    printf("%llx\n", r);
    __asm__("add %0, %1, %w2, sxtw" : "=r"(r) : "r"(a), "r"(b));
    printf("%llx\n", r);
    __asm__("sub %0, %1, %2, lsl #3" : "=r"(r) : "r"(a), "r"(b));
    printf("%llx\n", r);
    __asm__("sub %0, %1, %2, asr #63" : "=r"(r) : "r"(a), "r"(n));
    printf("%llx\n", r);
    __asm__("add %0, %1, %w2, uxtb" : "=r"(r) : "r"(a), "r"(b));
    printf("%llx\n", r);
    __asm__("subs %0, %1, %w2, uxth #1" : "=r"(r) : "r"(a), "r"(b));
    printf("%llx\n", r);
    __asm__("add %0, sp, %1" : "=r"(r) : "r"(a));
    printf("%d\n", r != 0);
    /* cmp and cmn only set flags: check that they assemble and leave the register alone */
    r = a;
    __asm__("cmp %0, %w1, uxtw\n\t"
            "cmn %0, %w1, sxtw #1" : "+r"(r) : "r"(b));
    printf("%llx\n", r);
    return 0;
}
