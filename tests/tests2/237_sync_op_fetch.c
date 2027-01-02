/* __sync_*_and_fetch and __sync_fetch_and_nand */
#include <stdio.h>

int main(void)
{
    int x = 1, y = 6, z = 0;
    printf("%d\n", __sync_add_and_fetch(&x, 2));
    printf("%d\n", __sync_sub_and_fetch(&x, 1));
    printf("%d\n", __sync_and_and_fetch(&y, 3));
    printf("%d\n", __sync_or_and_fetch(&y, 8));
    printf("%d\n", __sync_xor_and_fetch(&y, 2));
    printf("%d\n", __sync_nand_and_fetch(&z, 0xff));
    printf("%d\n", __sync_fetch_and_nand(&z, 0xff));
    printf("%d %d %d\n", x, y, z);
    return 0;
}
