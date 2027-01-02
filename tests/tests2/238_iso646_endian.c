/* <iso646.h> is available without Windows headers; __ORDER_PDP_ENDIAN__ is predefined */
#include <iso646.h>
#include <stdio.h>

#if __ORDER_PDP_ENDIAN__ != 3412
# error __ORDER_PDP_ENDIAN__
#endif

int main(void)
{
    int a = 1, b = 0;
    printf("%d\n", a and not b);
    return 0;
}
