#include <stdio.h>

/* typeof evaluates an operand of VLA type, but no other operand */

int undefined_fn(void);
int calls;
int g(void) { calls++; return 3; }

int f(int n)
{
    int rows[2][n];
    int (*p)[n] = rows;
    typeof(*p++) row;
    typeof(*(int (*)[n++])p) row2;
    typeof(g(), rows) q = rows;
    printf("%d %d %d %d\n", (int)(p - rows), (int)sizeof row, (int)sizeof row2, n);
    typeof(q++) q2 = q;
    printf("%d %d\n", (int)(q - rows), q == q2);
    return 0;
}

int main(void)
{
    int a[3], *q = a;
    typeof(g()) x = 1;
    typeof(*q++) y = 2;
    typeof(undefined_fn()) z = 3;
    printf("%d %d %d %d\n", x + y + z, calls, (int)(q - a), (int)sizeof(undefined_fn()));
    return f(3);
}
