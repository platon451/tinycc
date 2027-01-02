#include <stdio.h>

/* GNU __auto_type: the declared type is that of the initializer */

int calls;
int g(void) { calls++; return 42; }

int main(void)
{
    __auto_type x = g();
    __auto_type y = 1.5;
    const int c = 3;
    __auto_type z = c;
    __auto_type s = "abc";
    printf("%d %g %d %d calls=%d\n", x, y, z, (int)sizeof(z), calls);
    printf("%s %d\n", s, (int)sizeof(s));
    return 0;
}
