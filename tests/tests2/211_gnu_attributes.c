#include <stdio.h>

struct __attribute__((__packed__)) packed_s {
    char a;
    short b;
};

static void cleanup_fn(int *p)
{
    printf("cleanup %d\n", *p);
}

int main(void)
{
    int x __attribute__((cleanup(cleanup_fn))) = 42;

    printf("%zu %d\n", sizeof(struct packed_s), x);
    return sizeof(struct packed_s) != 3;
}
