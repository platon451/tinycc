#include <stdio.h>

struct __attribute__((__packed__)) packed_s {
    char a;
    short b;
};

static void cleanup_fn(int *p)
{
    printf("cleanup %d\n", *p);
}

int ga, __attribute__((aligned(64))) gb[2];

int main(void)
{
    int a = 1, __attribute__((aligned(64))) b = 2;
    char __attribute__((aligned(32))) c[4];
    int x __attribute__((cleanup(cleanup_fn))) = 42;

    printf("%zu %d\n", sizeof(struct packed_s), x);
    printf("%d %d %d\n", a, b, (int)(__SIZE_TYPE__)&b % 64);
    printf("%d %d %d %d\n", (int)__alignof__(a), (int)__alignof__(b),
           (int)__alignof__(c), (int)__alignof__(c[1]));
    printf("%d %d %d %d\n", (int)__alignof__(ga), (int)__alignof__(gb),
           (int)__alignof__(gb[1]), (int)__alignof__(int));
    return sizeof(struct packed_s) != 3;
}
