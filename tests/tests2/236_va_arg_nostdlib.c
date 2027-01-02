/* va_arg needs only libtcc1 (no libc) when linking with -nostdlib */
#include <stdarg.h>

int f(int n, ...)
{
    va_list a;
    int x;
    va_start(a, n);
    x = va_arg(a, int);
    va_end(a);
    return x;
}

int main(void)
{
    return f(1, 2) == 2 ? 0 : 1;
}
