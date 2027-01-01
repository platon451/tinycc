/* what libuv, libevent and curl need to build */
#include <stdio.h>
#include <stdlib.h>

/* a data reference to an imported function, followed by a call */
void (*release)(void*) = free;

static const int one = 1, minus = -2;
static const unsigned char byte = 200;
static const int sum = one | 4;
static int copy = minus;
static int wide = byte + 1;

int main()
{
    free(malloc(1));
    release(malloc(1));
#ifdef __aarch64__
    __asm__ volatile("yield" ::: "memory");
#endif
    printf("%d %d %d\n", sum, copy, wide);
    printf("%x %x %llx\n", __builtin_bswap16(0x0102),
        __builtin_bswap32(0x01020304), __builtin_bswap64(0x0102030405060708ULL));
    return 0;
}
