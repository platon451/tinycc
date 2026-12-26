/* C99 math functions that msvcrt.dll does not have */
#include <stdio.h>
#include <math.h>

#define D(x) printf("%-28s %.12g\n", #x, (double)(x))
#define A(x) printf("%-28s %s\n", #x, (x) ? "ok" : "FAILED")

/* fma, fmaf and remquo are exact, so that the results for pseudo random
   arguments must be the same everywhere */
typedef unsigned long long u64;
static u64 seed = 88172645463325252ULL, hash;

static u64 rnd(void)
{
    seed ^= seed << 13, seed ^= seed >> 7, seed ^= seed << 17;
    return seed;
}

static double rnd_double(void)
{
    union { u64 i; double f; } u;
    int mode = rnd() % 4;
    u.i = rnd();
    if (mode) /* few exponents only: normal, normal, subnormal */
        u.i = (u.i & 0x800fffffffffffffULL)
            | (mode == 3 ? rnd() % 2 : 1000 + rnd() % 50) << 52;
    return u.f;
}

static void add(double d)
{
    union { double f; u64 i; } u;
    u.f = d;
    if (d != d)
        u.i = 1; /* any nan */
    hash = (hash ^ u.i) * 1099511628211ULL;
    hash ^= hash >> 29;
}

static void check_random(void)
{
    int i, q;
    for (i = 0; i < 20000; ++i) {
        double x = rnd_double(), y = rnd_double(), z = rnd_double();
        float a = (rnd() >> 40) * 0x1p-24f, b = (rnd() >> 40) * 0x1p-20f;
        float c = (i & 1) ? -(a * b) : (rnd() >> 40) * 0x1p-30f;
        if (i % 4 == 0)
            z = -(x * y);
        add(fma(x, y, z));
        add(fmaf(a, b, c));
        if (i % 8 == 0) {
            q = 0;
            add(remquo(x, y, &q));
            if (x == x && y == y && x - x == 0 && y != 0)
                add(q & 7);
        }
    }
    printf("random: %08x%08x\n", (unsigned)(hash >> 32), (unsigned)hash);
}

int main(void)
{
    volatile double zero = 0, one = 1, big = 1e300, eps = 0x1p-52;
    volatile float feps = 0x1p-23f, fone = 1;
    int q;

    D(erf(0.5)); D(erf(-1.0)); D(erf(2.0)); D(erf(7.0));
    D(erfc(0.1)); D(erfc(0.5)); D(erfc(-1.0)); D(erfc(2.0));
    A(fabs(erfc(10.0) / 2.088487583762545e-45 - 1) < 1e-13);
    A(erf(one / zero) == 1 && erfc(-one / zero) == 2);
    A(isnan(erf(zero / zero)));
    A(fabs(erff(0.5f) - 0.5204998778) < 1e-7);
    A(fabs(erfcf(0.5f) - 0.4795001222) < 1e-7);
    A(fabs(erfl(0.5L) - 0.5204998778130465) < 1e-15);
    A(fabs(erfcl(0.5L) - 0.4795001221869535) < 1e-15);

    D(remainder(5.0, 3.0)); D(remainder(-5.0, 3.0));
    D(remainder(5.0, 2.0)); D(remainder(7.0, 2.0));
    D(remainder(1e300, 7.0));
    A(isnan(remainder(one, zero)));
    A(remainderf(5.0f, 3.0f) == -1 && remainderl(5.0L, 3.0L) == -1);
    D(remquo(29.0, 3.0, &q)); A((q & 7) == 2);
    D(remquo(-29.0, 3.0, &q)); A(q < 0 && (-q & 7) == 2);
    A(remquof(29.0f, 3.0f, &q) == -1 && (q & 7) == 2);
    A(remquol(29.0L, 3.0L, &q) == -1 && (q & 7) == 2);

    D(fma(2.0, 3.0, 4.0));
    /* these need a single rounding */
    A(fma(one + eps, one + eps, -(one + 2 * eps)) == 0x1p-104);
    A(fma(big, big, -one / zero) == -one / zero);
    A(fma(0x1p-1074, 0.5, 0x1p-1074) == 0x1p-1073);
    A(fmaf(fone + feps, fone + feps, -(fone + 2 * feps)) == 0x1p-46f);
    A(fmaf(0x1p-60f, 0x1p-1f, 0x1.000002p0f) == 0x1.000002p0f);
    A(fmaf(0x1.000002p0f, 0x1.8p-1f, 0x1p-70f) == 0x1.800004p-1f);
    A(fmal(2.0L, 3.0L, 4.0L) == 10);

    D(nearbyint(2.5)); D(nearbyint(3.5)); D(nearbyint(-1.2));
    A(signbit(nearbyint(-0.3)));
    A(nearbyintf(2.5f) == 2 && nearbyintl(2.5L) == 2);

    A(copysignl(3.0L, -1.0L) == -3);
    A(fabs(atan2l(1.0L, 1.0L) - 0.785398163397448) < 1e-14);
    check_random();
    return 0;
}
