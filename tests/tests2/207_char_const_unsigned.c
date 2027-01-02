#include <stdio.h>

int main(void)
{
    printf("%d %d %d %d\n", '\201', '\377', '\377\377', '\x80');
    return 0;
}
