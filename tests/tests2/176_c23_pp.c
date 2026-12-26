/* C23: __VA_OPT__, #embed, variadic functions without named parameter */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

/* __VA_OPT__ */
#define STR_(...) #__VA_ARGS__
#define STR(...) STR_(__VA_ARGS__)
#define EMPTY
#define F(...) f(0 __VA_OPT__(,) __VA_ARGS__)
#define G(X, ...) f(0, X __VA_OPT__(,) __VA_ARGS__)
#define SDEF(sname, ...) S sname __VA_OPT__(= { __VA_ARGS__ })
#define H2(X, Y, ...) __VA_OPT__(X ## Y,) __VA_ARGS__
#define H3(X, ...) #__VA_OPT__(X##X X##X)
#define H4(X, ...) __VA_OPT__(a X ## X) ## b
#define H5A(...) __VA_OPT__()/**/__VA_OPT__()
#define H5B(X) a ## X ## b
#define H5C(X) H5B(X)
#define N(x, ...) x ## __VA_OPT__(_more) end
#define P(fmt, ...) printf(fmt "\n" __VA_OPT__(, (__VA_ARGS__)))
#define EMP(...) __VA_OPT__(not) empty

/* functions without named parameters */
static int sum(...)
{
    va_list ap;
    int s = 0, n;
    va_start(ap);
    while ((n = va_arg(ap, int)) != 0)
        s += n;
    va_end(ap);
    return s;
}

struct big { double d[4]; };
static struct big mixed(...)
{
    va_list ap;
    struct big b = {}, c;
    int i;
    va_start(ap, i);
    for (i = 0; i < 4; i++)
        b.d[i] = va_arg(ap, int) + va_arg(ap, double);
    c = va_arg(ap, struct big);
    b.d[0] += c.d[3];
    va_end(ap);
    return b;
}

static int named(int a, double b, ...)
{
    va_list ap, aq;
    int r;
    va_start(ap, b);
    va_copy(aq, ap);
    r = va_arg(ap, int) * 10 + va_arg(aq, int);
    va_end(ap);
    va_end(aq);
    return r;
}

/* #embed */
static const unsigned char all[] = {
#embed "176_c23_pp.dat"
};
static const char text[] = {
#embed "176_c23_pp.dat" limit(5) suffix(, '!', 0)
};
#define LIM 2
#define DATA "176_c23_pp.dat"
static const int nums[] = {
    1000,
#embed DATA limit(LIM * 2 - 1) prefix(1, 2,) suffix(, 3)
    , 2000
};
static const int empty[] = {
#embed "176_c23_pp.dat" limit(0) if_empty(77, 78) prefix(1,) suffix(,2)
};
static const int one =
#embed "176_c23_pp.dat" __limit__(1)
;

#if __has_embed("176_c23_pp.dat") != __STDC_EMBED_FOUND__
# error found
#endif
#if __has_embed("176_c23_pp.dat" limit(0)) != __STDC_EMBED_EMPTY__
# error empty
#endif
#if __has_embed("not_there.dat") != __STDC_EMBED_NOT_FOUND__
# error not found
#endif
#if __has_embed("176_c23_pp.dat" vendor::unknown(1)) != __STDC_EMBED_NOT_FOUND__
# error unknown
#endif
#if !__has_embed(DATA)
# error macro
#endif
#ifndef __has_embed
# error defined
#endif

int main(void)
{
    struct big b = { { 1, 2, 3, 4.5 } };
    int i;

    puts(STR(F(a, b, c)));
    puts(STR(F()));
    puts(STR(F(EMPTY)));
    puts(STR(G(a, b, c)));
    puts(STR(G(a, )));
    puts(STR(G(a)));
    puts(STR(SDEF(foo)));
    puts(STR(SDEF(bar, 1, 2)));
    puts(STR(H2(a, b, c, d)));
    puts(H3(, 0));
    puts(H3(x, 0));
    puts(H3(x));
    puts(STR(H4(, 1)));
    puts(STR(H5C(H5A())));
    puts(STR(N(x, 1)));
    puts(STR(N(x)));
    puts(STR(EMP()));
    puts(STR(EMP(EMPTY EMPTY)));
    puts(STR(EMP(1)));
    P("plain");
    P("%d", 5);

    printf("%d %d %d\n", sum(0), sum(1, 2, 3, 0),
           sum(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0));
    b = mixed(1, 0.5, 2, 0.25, 3, 0.125, 4, 1.5, b);
    printf("%g %g %g %g\n", b.d[0], b.d[1], b.d[2], b.d[3]);
    printf("%d\n", named(1, 2.0, 7));

    printf("%d %s %d\n", (int)sizeof all, text, one);
    for (i = 0; i < (int)(sizeof all); i++)
        printf(" %d", all[i]);
    printf("\n");
    for (i = 0; i < (int)(sizeof nums / sizeof *nums); i++)
        printf(" %d", nums[i]);
    printf("\n%d %d %d\n", (int)(sizeof empty / sizeof *empty), empty[0], empty[1]);
    return 0;
}
