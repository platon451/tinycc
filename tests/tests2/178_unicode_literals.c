/* C11: u"", U"", u8"", u'', U''; C23: u8'' and char8_t */
#include <stdio.h>
#include <stddef.h>
#include <uchar.h>

#define T(x) _Generic((x), char: "char", int: "int", \
    unsigned char: "unsigned char", unsigned short: "unsigned short", \
    unsigned: "unsigned", char *: "char *", \
    unsigned char *: "unsigned char *", unsigned short *: "unsigned short *", \
    unsigned *: "unsigned *", default: "other")
#define N(a) (int)(sizeof (a) / sizeof *(a))
#define SHOW(a) show(#a, a, sizeof *(a), N(a))
#define STR(x) #x
#define u8x u8"mac" "ro"
#define LONGSTR U"a long string, more than sixteen bytes"

static void show(const char *name, const void *p, int size, int n)
{
    int i;
    printf("%s %d:", name, size);
    for (i = 0; i < n; i++)
        printf(" %x", size == 1 ? ((unsigned char *)p)[i]
               : size == 2 ? ((unsigned short *)p)[i] : ((unsigned *)p)[i]);
    printf("\n");
}

char16_t g16[] = u"g\u00e4\U0001F600";
static const char32_t g32[] = U"g\u00e4\U0001F600";
const char g8[] = u8"g\u00e4\U0001F600";
unsigned char gu8[] = u8"uc";
char16_t fixed[6] = u"abc", nonul[3] = { u"abc" };
static const char16_t *ptrs[] = { u"one", u"two" u"three" };
struct { char16_t a[4]; char32_t b[3]; } st = { u"ab", { U"cd" } };
wchar_t wide[] = L"a" "bc", wide2[] = "x\u00e9" L"y" "z";
char16_t mix[] = "\u20ac" u"\u20ac" "€";

int main(void)
{
    char16_t l16[] = u"é" "\x41" u"\xffff";
    char32_t l32[] = "€" U"😀";
    char8_t l8[] = u8"é" "\xff";
    const char32_t *p = U"ptr";
    int u = 1, U = 2, u8 = 3, L = 4;

    SHOW(g16); SHOW(g32); SHOW(g8); SHOW(gu8);
    SHOW(fixed); SHOW(nonul); SHOW(st.a); SHOW(st.b); SHOW(mix);
    SHOW(l16); SHOW(l32); SHOW(l8);
    SHOW(u"x" "y"); SHOW("x" U"y"); SHOW(u8""); SHOW(u"");
    printf("%d %d %d\n", ptrs[1][3], p[2], N(LONGSTR));
    printf("%d %d %d %d %d %d\n", N(wide), wide[1], wide[2],
           N(wide2), wide2[1], wide2[3]);
    printf("%s, %s, %s, %s\n", T(u'a'), T(U'a'), T(u"a"), T(U"a"));
    printf("%s, %s\n", T('a'), T("a"));
#if __STDC_VERSION__ >= 202311L
    printf("%s, %s, %d\n", T(u8'a'), T(u8"a"), u8'\xff');
#endif
    printf("%x %x %x %x\n", u'€', U'😀', u'\xffff', U'\U0001F600');
    printf("%s %s\n", STR(u"a\n" U'b'), u8x);
    printf("%d %c\n", u + U + u8 + L, u"abc"[1]);
#if u'a' != 97 || U'\u20ac' != 0x20ac
# error
#endif
    return 0;
}
