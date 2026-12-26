/* two libraries which need each other, linked with --start-group */
#if defined A
int b(int);
int a(int i) { return i ? b(i - 1) : 42; }
#elif defined B
int a(int);
int b(int i) { return a(i - 1); }
#else
#include <stdio.h>
int a(int);
int main()
{
    printf("%d\n", a(4));
    return 0;
}
#endif
