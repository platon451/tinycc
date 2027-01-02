#include <stdio.h>

/* the .extern directive in top-level assembly */
__asm__(".extern ext_fn\n"
        ".globl call_ext\n"
        "call_ext:\n"
        "    jmp ext_fn\n");

int ext_fn(void)
{
    return 42;
}

int call_ext(void);

int main(void)
{
    printf("%d\n", call_ext());
    return 0;
}
