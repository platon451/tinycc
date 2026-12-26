/* conditional jumps, near and far, and comparisons used as values */
#include <stdio.h>

#define R(x) x x x x
#define FAR(x) R(R(R(R(R(R(R(R(x))))))))

/* the jumps over the blocks are longer than 1 MB */
static unsigned far_jump(unsigned a, unsigned b)
{
    unsigned x = 1;
    int i;
    for (i = 0; i < 2; i++) {
        if (a < b) {
            FAR(x += a; x ^= b;)
        } else
            x += 7;
    }
    return x;
}

#define CMP(a, b) \
    printf(" %d%d%d%d%d%d", a < b, a <= b, a > b, a >= b, a == b, a != b); \
    printf(" %d%d%d%d%d%d", !(a < b), !(a <= b), !(a > b), !(a >= b), \
           !(a == b), !(a != b)); \
    printf(" %d%d%d%d%d%d\n", a < b ? 1 : 0, a <= b ? 1 : 0, a > b ? 1 : 0, \
           a >= b ? 1 : 0, a == b ? 1 : 0, a != b ? 1 : 0)

#define TEST(name, type, x, y) \
static void name(type a, type b) \
{ \
    printf(#name); CMP(a, b); \
    printf(#name " const"); CMP(a, x); \
    printf(#name " const"); CMP(y, b); \
}

TEST(t_int, int, -5, 4095)
TEST(t_uint, unsigned, 0xfffffffbu, 4096)
TEST(t_llong, long long, -4096, 0x7fffffffffffffffLL)
TEST(t_ullong, unsigned long long, 0x8000000000000000ULL, 0)
TEST(t_float, float, 1.5f, 0.0f)
TEST(t_double, double, 1.5, 0.0)
TEST(t_ldouble, long double, 1.5L, 0.0L)

int main(void)
{
    volatile double zero = 0;
    double nan = zero / zero;

    printf("%u %u\n", far_jump(1, 2), far_jump(2, 1));
    t_int(-5, 4095);
    t_int(3, 3);
    t_uint(0xfffffffbu, 4096);
    t_uint(1, 0x80000000u);
    t_llong(-4096, -4097);
    t_llong(1LL << 32, 0);
    t_ullong(1ULL << 63, 1);
    t_ullong(0, 0);
    t_float(1.5f, nan);
    t_float(nan, 0);
    t_double(nan, nan);
    t_double(1.5, 0);
    t_ldouble(nan, 0);
    t_ldouble(1, 2);
    return 0;
}
