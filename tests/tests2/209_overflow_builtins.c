/* __builtin_xxx_overflow with mixed types, __has_builtin in macros */
#include <stdio.h>

#define HAS(x) __has_builtin(x)
#if HAS(__builtin_add_overflow) && !HAS(__builtin_no_such_thing)
# define OK 1
#else
# define OK 0
#endif

#ifndef __APPLE__
# define __private_extern__ extern
#endif

static int private_extern(void)
{
    __private_extern__ int shared;
    return shared;
}
int shared = 5;

#define T(op, a, b, r) \
    printf(#op " %d", __builtin_##op##_overflow(a, b, &r)), \
    printf(" %lld\n", (long long)r)

int main(void)
{
    unsigned long long max = -1, big = 1ULL << 40, u;
    long long l;
    unsigned short s;
    int i, m = -1;

    printf("%d %d\n", OK, private_extern());
    T(add, max, 1, u);
    T(add, m, max, u);
    T(add, max, max, u);
    T(add, max, 0, l);
    T(add, 65535, 1, s);
    T(add, 2147483647, 1, i);
    T(sub, m, 1, u);
    T(sub, 1u, 2u, i);
    T(sub, max, m, u);
    T(mul, m, 3, u);
    T(mul, big, 1 << 23, u);
    T(mul, big, 1 << 23, l);
    T(mul, big, 1 << 24, u);
    T(mul, m, m, s);
    return 0;
}
