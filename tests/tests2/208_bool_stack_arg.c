/* && and || as _Bool argument on the stack, which macOS packs by size */
#include <stdio.h>

void f(int a, int b, int c, int d, int e, int g, int h, int i,
       _Bool k, _Bool m, int o, char *p)
{
    printf("%d %d %d %s\n", k, m, o, p);
}

int main(void)
{
    int x = 3, y = 0;
    f(1, 2, 3, 4, 5, 6, 7, 8, 1, x && y, 9, "and");
    f(1, 2, 3, 4, 5, 6, 7, 8, 0, x || y, 9, "or");
    return 0;
}
