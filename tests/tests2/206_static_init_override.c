#include <stdio.h>

struct S { unsigned a, b; };

static struct S x[1] = {
    [0] = { .a = 1u, .b = 10u },
    [0] = { .a = 2u }
};
static struct S y[1] = {
    [0] = { .a = 1u, .b = 10u },
    [0].a = 2u
};
static char z[1][8] = {
    [0] = "abcdefg",
    [0] = "xy"
};

int main(void)
{
    struct S lx[1] = {
        [0] = { .a = 1u, .b = 10u },
        [0] = { .a = 2u }
    };
    char lz[1][8] = { [0] = "abcdefg", [0] = "xy" };

    printf("%u %u\n", x[0].a, x[0].b);
    printf("%u %u\n", y[0].a, y[0].b);
    printf("%s %d %d\n", z[0], z[0][2], z[0][7]);
    printf("%u %u\n", lx[0].a, lx[0].b);
    printf("%s %d %d\n", lz[0], lz[0][2], lz[0][7]);
    return 0;
}
