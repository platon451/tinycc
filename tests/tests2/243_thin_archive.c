/* thin archives contain only the names of their members */
#if defined A
int a(void) { return 1; }
#elif defined B
int b(void) { return 2; }
#else
#include <stdio.h>
int a(void);
int b(void);
int main(void)
{
    printf("%d %d\n", a(), b());
    return 0;
}
#endif
