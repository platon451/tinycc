/* arm64 and x86_64 Windows must touch each page of large stack allocations */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#ifdef _WIN32
#include <malloc.h>
#else
#include <alloca.h>
#endif

struct big { char c[5000]; };
static jmp_buf jb;

int locals(int a, int b, double d)
{
    volatile char x[300000];
    x[0] = a, x[299999] = b;
    return x[0] + x[299999] + (int)d;
}

int vla(int n, int k)
{
    char x[n];
    memset(x, k, n);
    return x[0] + x[n - 1];
}

int alloc(int n)
{
    char *p = alloca(n);
    memset(p, 1, n);
    return p[0] + p[n - 1];
}

int args(int a, struct big b, int c, struct big d, int e, double f)
{
    return a + b.c[4999] * 10 + c * 100 + d.c[0] * 1000 + e * 10000 + (int)f * 100000;
}

void deep(int n)
{
    volatile char x[5000];
    x[0] = n;
    if (n)
        deep(n - 1);
    longjmp(jb, 7);
}

int main(void)
{
    static struct big b;
    int r;
    b.c[0] = 4, b.c[4999] = 2;
    printf("locals %d\n", locals(1, 2, 3.5));
    printf("vla %d\n", vla(400000, 2));
    printf("alloca %d\n", alloc(400000));
    printf("args %d\n", args(1, b, 3, b, 5, 6.5));
    r = setjmp(jb);
    if (!r)
        deep(20);
    printf("longjmp %d\n", r);
    return 0;
}
