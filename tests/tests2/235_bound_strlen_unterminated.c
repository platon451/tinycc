/* -b must report the overrun before strlen reads bytes outside the block */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char *p = malloc(4);
    memset(p, 'a', 4); /* no terminating NUL inside the block */
    printf("%d\n", (int)strlen(p));
    free(p);
    return 0;
}
