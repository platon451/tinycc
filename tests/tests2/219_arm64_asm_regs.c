#include <stdio.h>

typedef unsigned long long u64;
u64 g = 1;

/* read, modify and write a variable bound to a register */
#define T(r) { \
    register u64 v __asm__("x"#r) = 5; \
    u64 o; \
    __asm__("add x"#r", x"#r", %1" : "+r"(v) : "r"(g)); \
    __asm__("add %0, %1, #1" : "=r"(o) : "r"(v)); \
    if (v != 6 || o != 7) \
        printf("x"#r" wrong\n"); }

int main(void)
{
    u64 a[20], r = 0;
    double d = 1.5, e = 0;
    int i;

    T(0) T(7) T(8) T(9) T(15) T(16) T(17) T(19) T(20) T(21) T(27) T(28) T(30)

#ifndef _WIN32 /* only x0..x17 are allocated there */
    /* more operands than caller-saved registers */
    for (i = 0; i < 20; i++)
        a[i] = i;
    __asm__("add %0, %0, %1\n add %0, %0, %2\n add %0, %0, %3\n"
            "add %0, %0, %4\n add %0, %0, %5\n add %0, %0, %6\n"
            "add %0, %0, %7\n add %0, %0, %8\n add %0, %0, %9\n"
            "add %0, %0, %10\n add %0, %0, %11\n add %0, %0, %12\n"
            "add %0, %0, %13\n add %0, %0, %14\n add %0, %0, %15\n"
            "add %0, %0, %16\n add %0, %0, %17\n add %0, %0, %18\n"
            "str %d19, [%20]"
            : "+r"(r)
            : "r"(a[1]), "r"(a[2]), "r"(a[3]), "r"(a[4]), "r"(a[5]),
              "r"(a[6]), "r"(a[7]), "r"(a[8]), "r"(a[9]), "r"(a[10]),
              "r"(a[11]), "r"(a[12]), "r"(a[13]), "r"(a[14]), "r"(a[15]),
              "r"(a[16]), "r"(a[17]), "r"(a[18]), "w"(d), "r"(&e)
            : "memory");
#else
    r = 171, e = d;
#endif
    printf("%llu %g\n", r, e);
    return 0;
}
