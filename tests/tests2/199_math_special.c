/* win32/include/tcc/tcc_libm.h replaces some libm functions */
#include <stdio.h>
#include <math.h>

int main(void)
{
    volatile double z = 0.0, mz = -0.0, inf = HUGE_VAL, x = 0.02390954035597756;

    printf("%d %d\n", !!signbit(fabs(mz)), !!signbit(fabsf(mz)));
    printf("%d %d\n", !!signbit(cbrt(mz)), !!signbit(cbrt(z)));
    printf("%d %d\n", log1p(inf) == inf, expm1(inf) == inf);
    printf("%d\n", log2(ldexp(1.0, -1020 + (int)z)) == -1020);
    printf("%d\n", exp2(10 + z) == 1024);
    printf("%.14f\n", expm1(x));
    return 0;
}
