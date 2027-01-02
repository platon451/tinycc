#ifdef HELPER
#include <stdio.h>
void print_stderr(void)
{
    fprintf(stderr, "pie object ok\n");
}
#else
void print_stderr(void);
int main(void)
{
    print_stderr();
    return 0;
}
#endif
