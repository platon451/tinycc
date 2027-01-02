#include <stdio.h>

typedef void fn(int);
__attribute__((noreturn)) fn die; /* must not change the typedef */

static void show(int x)
{
    printf("show %d\n", x);
}

int main(void)
{
    fn *p = show;
    __attribute__((noreturn)) fn die2;

    p(1);
    printf("after call\n");
    return 0;
}
