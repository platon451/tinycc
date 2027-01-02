#include <stdio.h>

typedef struct { long long tag, val; } V;
typedef struct { long long n; V at[2]; } F;

void one(void) { }

void see(V a, V b)
{
    printf("%lld:%lld %lld:%lld\n", a.tag, a.val, b.tag, b.val);
}

void f(F *s)
{
    ({ one(); for (int i = 0; i < 1; i++) see(s->at[0], s->at[1]); });
}

int main(void)
{
    F s = { 2, { { 1, 10 }, { 2, 20 } } };
    f(&s);
    return 0;
}
