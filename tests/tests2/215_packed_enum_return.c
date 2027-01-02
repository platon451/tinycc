#include <stdio.h>

enum e { A, B = 200 } __attribute__((packed));
enum s { C = -3, D } __attribute__((packed));

static enum e f(int x) { return x; }
static enum s g(int x) { return x; }

int main(void)
{
    printf("%d %d\n", f(456) == B, g(253) + 1);
    return 0;
}
