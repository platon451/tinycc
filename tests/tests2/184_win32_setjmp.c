/* setjmp needs a 16 byte aligned jmp_buf, mempcpy and strnlen declarations;
   __declspec(dllimport) must survive the #define too */
#include <stdio.h>
#include <string.h>
#define __attribute__(x) /* as some programs do for unknown compilers */
#include <setjmp.h>
#include <time.h>

static void jump(jmp_buf j)
{
    longjmp(j, 1);
}

int main(void)
{
    char c = 0, buf[8];
    struct { jmp_buf j; } l;
    if (!setjmp(l.j))
        jump(l.j);
    printf("jumped %d %d\n", c, (int)((size_t)&l & 15));
    *(char *)mempcpy(buf, "abc", 3) = 0;
    printf("%s %d\n", buf, (int)strnlen(buf, 2));
    tzset();
    printf("%d\n", _timezone % 900 == 0);
    return 0;
}
