/* sibling scopes share stack slots; values still in use must survive */
#include <stdio.h>

struct S { long a, b, c; };
static struct S mk(int v) { struct S s = { v, v + 1, v + 2 }; return s; }
static int sum(struct S s) { return (int)(s.a + s.b + s.c); }

int main(void)
{
    int r, i;

    /* statement expression values from inner blocks stay pending */
    r = ({ int a = 5; a; }) + ({ int b = 7; b; });
    printf("%d\n", r);
    i = sum(({ struct S t = mk(1); t; })) + sum(({ struct S u = mk(10); u; }));
    printf("%d\n", i);
    printf("%d %d\n", ({ int a = 1; a; }), ({ int b = 2; b; }));

    {
        int a[100];
        for (i = 0; i < 100; i++)
            a[i] = i;
        printf("%d\n", a[99]);
    }
    {
        int b = 3, c = 4;
        struct S *p = &(struct S){ b, c, 0 };
        printf("%ld\n", p->a + p->b);
    }
    {
        long v1 = 11;
        printf("%ld\n", v1);
    }
    {
        long v2 = 22, v3 = 33;
        printf("%ld %ld\n", v2, v3);
    }
    {
        int k = 0;
    again:
        {
            int t = k * 2;
            printf("t=%d\n", t);
        }
        if (++k < 3)
            goto again;
    }
    switch (i) {
    case 100: {
        long q = 9;
        printf("%ld\n", q);
        break;
    }
    default:
        break;
    }
    {
        int c = 42;
        printf("in %d\n", c);
    }
    {
        /* the size slot of a VLA type outlives the scope creating it */
        static int buf[64];
        int n = 4;
        char *p = (char *)(({ (int (*)[n])buf; }) + ({ int k = 99; k > 0; }));
        printf("%d\n", (int)(p - (char *)buf));
    }
    return 0;
}
