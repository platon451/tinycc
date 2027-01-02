#include <stdio.h>

/* the result of a comma expression is not an lvalue, but arrays and
   structs in comma expressions keep working */

struct S { int x, y; };
struct S gs = { 5, 6 };

int main(void)
{
    struct S s = { 1, 2 };
    int arr[3] = { 7, 8, 9 };
    int *p = (0, arr);
    int r = 0;

    r += (1, s).x;
    r += (0, arr)[1];
    r += p[2];
    r += (0, gs).y;
    r += (0, s.y);
    r += *(0, arr + 1);
    printf("%d\n", r);
    return 0;
}
