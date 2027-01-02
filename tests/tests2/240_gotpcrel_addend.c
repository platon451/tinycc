/* gcc uses the addend -5 for GOTPCREL if an immediate follows the address */
#ifdef DEFS
int defined;
int test(void)
{
    char a, b;
    __asm__(".weak undefined\n\t"
            "cmpq $0, undefined@GOTPCREL(%%rip); sete %0\n\t"
            "cmpq $0, defined@GOTPCREL(%%rip); sete %1" : "=q"(a), "=q"(b));
    return a * 10 + b;
}
#else
#include <stdio.h>
int test(void);
int main(void)
{
    printf("%d\n", test());
    return 0;
}
#endif
