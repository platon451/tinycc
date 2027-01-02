#include <stdio.h>

static int vla_struct_size(int n)
{
#ifdef __TINYC__
    struct S { int x; char b[n]; } s;
    s.x = 23;
    s.b[n - 1] = 42;
    return sizeof s + s.x - 23 + s.b[n - 1] - 42;
#else
    return (4 + n + 3) & ~3;
#endif
}

int main(void)
{
    const int k = 16;
    size_t size = sizeof(struct { char b[k]; });

    printf("%zu %d %d\n", size, vla_struct_size(3), vla_struct_size(16));
    return size != 16 || vla_struct_size(3) != 8 || vla_struct_size(16) != 20;
}
