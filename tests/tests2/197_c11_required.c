%:include <stdio.h>
??=include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdlib.h>
#include <locale.h>
#include <float.h>
#include <uchar.h>

%:define STR(x) %: x
%:define CAT(a, b) a %:%: b
%:if 0
??=error not reached
%:endif
#if 0
  %:else
%:define SKIP_ELSE 1
  %:endif

static void digraphs(void) <%
    int CAT(arr, ay)<:3:> = <% 1, 2, 3 %>;
    int m = 17;
    m %= 5;
    printf("%d %d %d %s %d\n", array<:0:>, array<:2:>, m % 2, STR(hi), SKIP_ELSE);
%>

static void trigraphs(void)
??<
    char t??(??) = "??= ??( ??) ??' ??< ??> ??! ??- ??/" ??/? ?? ??x";
    printf("%s %d\n", t, (6 ??' 3) ??! 8 & ??-0);
??>

struct wide { char c; _Alignas(64) char x[3]; };

static int misaligned(const void *p, int a)
{
    return ((uintptr_t)p & (a - 1)) != 0;
}

/* by value, after an argument on the stack, and as a variable argument */
static void copy(int a, int b, int c, int d, int e, int f, int g,
                 struct wide w, ...)
{
    struct wide v;
    va_list ap;
    va_start(ap, w);
    v = va_arg(ap, struct wide);
    va_end(ap);
    printf("%s %s %c %d\n", w.x, v.x, v.c, g);
}

static int aligned(int depth)
{
    char pad = depth;
    _Alignas(32) char a = 'a';
    _Alignas(64) char b[100] = "hello";
    _Alignas(128) int n[4] = { 1, 2, [3] = depth };
    _Alignas(256) double d;
    struct wide w = { 'w', "ok" }, w2;
    static struct { void *self; } dummy;
    _Alignas(64) struct { void *self; int v; } s = { &s, 7 };
    int bad = misaligned(&a, 32) + misaligned(b, 64) + misaligned(&n, 128)
        + misaligned(n + 0, 128) + misaligned(&d, 256) + misaligned(&w, 64)
        + misaligned(w.x, 64) + misaligned(&s, 64) + (s.self != &s);
    d = 1.5;
    w2 = w;
    b[sizeof b - 1] = n[3] + pad;
    memset(&n, 0, sizeof n);
    if (depth)
        bad += aligned(depth - 1);
    else
        copy(1, 2, 3, 4, 5, 6, 7, w2, w2);
    return bad + (a != 'a') + strcmp(b, "hello") + n[3] + (int)(d * 2) - 3
        + s.v - 7 + (sizeof b != 100) + (b[99] != 2 * depth);
}

int main()
{
    char16_t c16[2] = { 0 };
    char32_t c32 = 0;
    char buf[16];
    mbstate_t st;
    digraphs();
    trigraphs();
    printf("aligned %d\n", aligned(3));
    printf("%d %d %d %d\n", FLT_EVAL_METHOD, FLT_DECIMAL_DIG, DBL_DECIMAL_DIG,
        LDBL_DECIMAL_DIG == DECIMAL_DIG && FLT_HAS_SUBNORM);
    printf("%d %d %d\n", FLT_TRUE_MIN > 0 && FLT_TRUE_MIN < FLT_MIN,
        DBL_TRUE_MIN > 0 && DBL_TRUE_MIN < DBL_MIN,
        /* 0 if tcc was built by a compiler without 80-bit long double */
        LDBL_MIN == 0 || (LDBL_TRUE_MIN > 0 && LDBL_TRUE_MIN < LDBL_MIN));
    memset(&st, 0, sizeof st);
    printf("%d %d", (int)mbrtoc16(c16, "x", 1, &st), c16[0]);
    printf(" %d %d", (int)mbrtoc32(&c32, "y", 1, NULL), (int)c32);
    printf(" %d %c", (int)c16rtomb(buf, 'z', &st), buf[0]);
    printf(" %d %c\n", (int)c32rtomb(buf, 'w', NULL), buf[0]);
    /* beyond UTF-16, where there is a UTF-8 locale */
    if (setlocale(LC_CTYPE, "en_US.UTF-8") || setlocale(LC_CTYPE, "C.UTF-8")) {
        const char *s = "\U0001F600";
        int r1 = mbrtoc16(&c16[0], s, 4, &st), r2 = mbrtoc16(&c16[1], s + 4, 1, &st);
        int r3 = c16rtomb(buf, c16[0], NULL), r4 = c16rtomb(buf, c16[1], NULL);
        if (MB_CUR_MAX > 2 && (r1 != 4 || r2 != -3 || c16[0] != 0xd83d
            || c16[1] != 0xde00 || r3 || r4 != 4 || memcmp(buf, s, 4)))
            printf("utf-8: %d %d %x %x %d %d\n", r1, r2, c16[0], c16[1], r3, r4);
    }
    return 0;
}
