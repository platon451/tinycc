#include <stdio.h>
#include <math.h>

int main(void)
{
    volatile double d[] = { 1, 0, 5e-324, 2.2250738585072014e-308, 1e300 * 1e300 };
    volatile float f[] = { 1, 0, 1e-40f, 1.17549435e-38f };
    int i;

    for (i = 0; i < 5; i++)
        printf("%d%d%d ", !!isnormal(d[i]), !!isfinite(d[i]), !!isinf(d[i]));
    for (i = 0; i < 4; i++)
        printf("%d", !!isnormal(f[i]));
    printf("\n%d %d %d\n", !!isnan(d[4] - d[4]), !!signbit(-d[1]), !!isnan(d[0]));
    return 0;
}
