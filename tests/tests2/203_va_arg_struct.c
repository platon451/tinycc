/* structs at each position of the arguments, read by another function */
#include <stdio.h>
#include <stdarg.h>

struct s9 { char c[9]; };
struct s12 { int a, b, c; };
struct s16 { long long a, b; };

static void show(int n, va_list ap)
{
    struct s9 a;
    struct s12 b;
    struct s16 c;
    while (n--)
        printf(" %d", va_arg(ap, int));
    a = va_arg(ap, struct s9);
    printf(" %.9s", a.c);
    printf(" %d", va_arg(ap, int));
    b = va_arg(ap, struct s12);
    printf(" %d %d %d", b.a, b.b, b.c);
    c = va_arg(ap, struct s16);
    printf(" %lld %lld", c.a, c.b);
    printf(" %.1f\n", va_arg(ap, double));
}

static void test(int n, ...)
{
    va_list ap;
    va_start(ap, n);
    show(n, ap);
    va_end(ap);
}

static void named(int a, int b, int c, int d, int e, int f, int g,
                  struct s16 s, ...)
{
    va_list ap;
    va_start(ap, s);
    printf("%d %lld %lld", g, s.a, s.b);
    show(0, ap);
    va_end(ap);
}

int main(void)
{
    struct s9 a = { "abcdefghi" };
    struct s12 b = { 11, 12, 13 };
    struct s16 c = { 1LL << 40, -2 };
#define ARGS a, 10, b, c, 1.5
    test(0, ARGS);
    test(1, 1, ARGS);
    test(2, 1, 2, ARGS);
    test(3, 1, 2, 3, ARGS);
    test(4, 1, 2, 3, 4, ARGS);
    test(5, 1, 2, 3, 4, 5, ARGS);
    test(6, 1, 2, 3, 4, 5, 6, ARGS);
    test(7, 1, 2, 3, 4, 5, 6, 7, ARGS);
    named(1, 2, 3, 4, 5, 6, 7, c, ARGS);
    return 0;
}
