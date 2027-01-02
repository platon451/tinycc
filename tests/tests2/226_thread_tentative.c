/* file-scope tentative definitions of thread-local variables */

#include <stdio.h>

__thread int q;
__thread int q;
__thread int r = 4;
__thread int r;
__thread int s;
__thread int s = 5;

int main(void)
{
    printf("%d %d %d\n", q, r, s);
    return 0;
}
