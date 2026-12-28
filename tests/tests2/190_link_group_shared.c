/* a shared library given by path inside --start-group stays needed */
#if defined LIB
int group_lib(void) { return 40; }
#else
#include <stdio.h>
int group_lib(void);
int main(void)
{
    printf("%d\n", group_lib());
    return 0;
}
#endif
