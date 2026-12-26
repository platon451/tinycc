/* C23: _BitInt; C99: _Pragma, universal character names */
#include <stdio.h>
#include <limits.h>

#define T(x) _Generic((x), int: "int", unsigned: "unsigned", \
    long long: "long long", unsigned long long: "unsigned long long", \
    _BitInt(2): "s2", _BitInt(4): "s4", unsigned _BitInt(2): "u2", \
    unsigned _BitInt(3): "u3", unsigned _BitInt(5): "u5", _BitInt(20): "s20", \
    unsigned _BitInt(20): "u20", unsigned _BitInt(40): "u40", default: "other")

typedef unsigned _BitInt(5) u5;
struct s { char c; _BitInt(20) a; u5 b, arr[3]; unsigned _BitInt(40) e : 35; };
unsigned _BitInt(12) global = 0xfffwb;
_BitInt(7) garr[] = { 1, -64, 63 };
constexpr u5 CU = 31;

static u5 inc(u5 x) { return x + 1; }
static _BitInt(40) mul(_BitInt(40) a, int b) { return a * b; }

/* _Pragma */
#define PACK(n) _Pragma("pack(push, 1)") struct n { char c; int i; }; _Pragma("pack(pop)")
PACK(packed)
struct normal { char c; int i; };
_Pragma("STDC FP_CONTRACT OFF") _Pragma("once")

/* universal character names */
int caf\u00e9 = 5, \U000000fcber = 6;
#define NAME\u00c4 7

int main(void)
{
    u5 a = 31, b = 1, *p = &a;
    _BitInt(20) s = -5;
    unsigned _BitInt(20) us = 5;
    unsigned _BitInt(40) w = (unsigned _BitInt(40))1 << 39;
    unsigned _BitInt(33) c33 = -1;
    _BitInt(64) full = LLONG_MIN;
    struct s st = { 1, -524288, 33, { 1, 2, 31 }, 0x7ffffffff };
    volatile int one = 1;

    printf("%d %d %d\n", (int)sizeof(a), (int)sizeof(s), (int)sizeof(w));
    printf("%s %s %s %s\n", T(a), T(a + b), T(a + 1), T(a + us));
    printf("%s %s %s %s\n", T(s + us), T(w + 1), T(w + 1ll), T(~a));
    printf("%s %s %s %s %s\n", T(-a), T(+a), T(a << 1), T(a == b), T(one ? a : us));
    printf("%s %s %s %s\n", T(1wb), T(-7wb), T(7uwb), T(0x1FuWB));
    printf("%d %d %d\n", (int)(a + b), (int)(a + 1), a + b == 0);
    printf("%d %d %d\n", (int)-b, (int)~b, (int)(a * a));
    printf("%d %d %d\n", (int)(a << one), (int)(a >> one), (int)(s >> one));
    printf("%d %d\n", s < us, (int)((s + us) == 0));
    printf("%d %d\n", (int)inc(31), (int)inc(5));
    printf("%lld %lld\n", (long long)mul(-3, 7), (long long)mul(1ll << 35, 4));
    printf("%llu %llu\n", (unsigned long long)w, (unsigned long long)(w << one));
    printf("%llu %lld\n", (unsigned long long)c33, (long long)full);
    a++, a++, *p += 3, b -= 3, --b;
    printf("%d %d\n", (int)a, (int)b);
    a = one * 100, us = 3.9 + one, s = 0xfffff;
    printf("%d %d %d\n", (int)a, (int)us, (int)s);
    printf("%d %d %d %d\n", (int)global, (int)++global, (int)garr[1], (int)sizeof(garr));
    printf("%d %d %d %llu\n", (int)st.a, (int)st.b, (int)st.arr[2], (unsigned long long)st.e);
    printf("%d %g %d\n", (int)(CU + 1uwb), (double)garr[1], (int)(us / b));
    printf("%d %d\n", BITINT_MAXWIDTH >= 64, a ? 1 : 2);
    switch (b) { case 29: printf("29\n"); }

    printf("%d %d\n", (int)sizeof(struct packed), (int)sizeof(struct normal));
    printf("%d %d %d\n", café, über, NAMEÄ);
    return 0;
}
