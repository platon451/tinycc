#ifdef HELPER
#include <stdio.h>
void print_stderr(void)
{
    fprintf(stderr, "pic object ok\n");
}
#else
void print_stderr(void);
int main(void)
{
    print_stderr();
    return 0;
}
#endif
