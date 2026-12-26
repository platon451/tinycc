/* dense switches use a jump table on some targets */
#include <stdio.h>

#define C(n) case n: r = #n; break;

static const char *s_int(int x)
{
    const char *r = "default";
    switch (x) { C(-3) C(-2) C(-1) C(0) C(1) C(2) C(4) C(5)
                 C(7) C(8) C(9) C(10) C(11) C(12) }
    return r;
}

static const char *s_min(int x)
{
    const char *r;
    switch (x) {
    case -2147483647 - 1: r = "min"; break;
    C(-2147483647) C(-2147483646) C(-2147483645) C(-2147483644) C(-2147483642)
    C(-2147483641) C(-2147483640) C(-2147483639) C(-2147483638) C(-2147483637)
    C(-2147483636)
    default: r = "default";
    }
    return r;
}

static const char *s_uns(unsigned x)
{
    const char *r = "default";
    switch (x) { C(0xfffffffau) C(0xfffffffbu) C(0xfffffffcu) C(0xfffffffeu)
                 C(0xffffffffu) C(0) C(1) C(2) C(3) C(4) C(5) C(6) C(7) }
    return r;
}

static const char *s_ll(long long x)
{
    const char *r = "default";
    switch (x) { C(-2) C(-1) C(0) C(1) C(3) C(4)
                 C(5) C(6) C(7) C(8) C(9) C(10) C(11) }
    return r;
}

static const char *s_big(unsigned long long x)
{
    const char *r = "default";
    switch (x) { C(0x100000000) C(0x100000001) C(0x100000002) C(0x100000003)
                 C(0x100000004) C(0x100000006)
                 C(0x100000007) C(0x100000008) C(0x100000009) C(0x10000000a)
                 C(0x10000000b) C(0x10000000c) }
    return r;
}

static const char *s_char(signed char x)
{
    const char *r = "default";
    switch (x) { C(-128) C(-127) C(-126) C(-125) C(-123) C(-122)
                 C(-121) C(-120) C(-119) C(-118) C(-117) C(-116)
                 C(116) C(117) C(118) C(119) C(120) C(121)
                 C(122) C(123) C(124) C(125) C(126) C(127) }
    return r;
}

/* ranges, fallthrough, an outlier, and default in the middle */
static int s_mix(int x)
{
    int r = 0;
    switch (x) {
    case 10 ... 14: r += 1;
    case 15: r += 10; break;
    case 17: r += 100;
    default: r += 1000;
    case 18: case 19: r += 10000; break;
    case 21: return -1;
    case 22: r = 6; break;
    case 24: r = 7; break;
    case 26: r = 8; break;
    case 27: r = 9; break;
    case 28: r = 10; break;
    case 30: r = 11; break;
    case 31: r = 12; break;
    case 32: r = 13; break;
    case 33: r = 14; break;
    case 34: r = 15;
    }
    return r;
}

/* the value is an expression, nested and in a loop */
static int s_loop(int n)
{
    int i, a = 0;
    for (i = 0; i < n; i++)
        switch ((char)(i * 7) & 15) {
        case 0: a += 3; continue;
        case 1: a ^= i; break;
        case 2: a -= 7; break;
        case 3: switch (i % 13) {
            case 0: a++; break;
            case 1: a += 2; break;
            case 2: a += 3; break;
            case 3: a += 4; break;
            case 4: a += 5; break;
            case 5: a += 6; break;
            case 6: a += 8; break;
            case 7: a -= 1; break;
            case 8: a -= 2; break;
            case 9: a -= 3; break;
            case 10: a -= 4; break;
            case 11: a -= 5; break;
            }
            break;
        case 4: a <<= 1; a &= 0xffff; break;
        case 5: a += ({ int q; switch (i & 15) { case 1: q = 1; break;
                        case 2: q = 2; break; case 3: q = 3; break;
                        case 4: q = 4; break; case 5: q = 5; break;
                        case 6: q = 7; break; case 7: q = 8; break;
                        case 8: q = 3; break; case 9: q = 4; break;
                        case 10: q = 6; break; case 11: q = 1; break;
                        case 12: q = 0; break;
                        default: q = 9; } q; }) * 2; break;
        case 6: a |= 1; break;
        case 7: a--; break;
        case 8: a += 11; break;
        case 9: a ^= 21; break;
        case 10: a += i; break;
        case 11: a -= i; break;
        case 12: a += 2;
        }
    return a;
}

int main(void)
{
    int i;

    for (i = -5; i < 15; i++)
        printf("%d: %s %s\n", i, s_int(i), s_ll(i));
    printf("%s %s\n", s_int(2147483647), s_int(-2147483647 - 1));
    for (i = 0; i < 16; i++)
        printf("%d: %s %s %s\n", i, s_min(-2147483647 - 1 + i),
               s_uns(i - 7), s_big(0xffffffffULL + i));
    printf("%s %s %s\n", s_min(2147483647), s_min(0), s_uns(2));
    /* only the upper half differs */
    printf("%s %s %s\n", s_ll(0x100000000LL), s_ll(-0x100000000LL), s_big(1));
    for (i = -130; i < 130; i++)
        if (i < -114 || i > 114)
            printf("%d: %s\n", i, s_char(i));
    for (i = 8; i < 37; i++)
        printf("%d: %d\n", i, s_mix(i));
    printf("%d %d\n", s_mix(1000000), s_mix(-1));
    printf("%d\n", s_loop(1000));
    return 0;
}
