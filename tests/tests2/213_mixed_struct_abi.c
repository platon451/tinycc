#include <stdarg.h>
#include <stdio.h>

struct IS { long x; double y; };
struct SI { double y; long x; };
struct II { long a, b; };
struct SS { double a, b; };
struct SM { int a; float b; };
struct FS { float f; long l; };

#ifdef HELPER
double f_is(struct IS b) { return b.x * 1000 + b.y; }
double f_si(struct SI b) { return b.y * 1000 + b.x; }
long f_ii(struct II b) { return b.a * 1000 + b.b; }
double f_ss(struct SS b) { return b.a * 1000 + b.b; }
double f_sm(struct SM b) { return b.a * 1000 + b.b; }
double f_fs(struct FS b) { return b.f * 1000 + b.l; }

double f_many(int a, double b, struct IS c, struct SI d, long e,
              double f, struct IS g, double h, struct SI i,
              double j, double k, double l)
{
    return b + c.y + d.y + d.x + e + f + g.y + g.x + h + i.y + i.x
        + j + k + l;
}

struct IS r_is(struct IS b) { b.x += 1; b.y += 2; return b; }
struct SI r_si(struct SI b) { b.y += 2; b.x += 1; return b; }

double f_va(int n, ...)
{
    va_list ap;
    struct IS a;
    va_start(ap, n);
    a = va_arg(ap, struct IS);
    va_end(ap);
    return a.x * 100 + a.y;
}
#else
double f_is(struct IS b);
double f_si(struct SI b);
long f_ii(struct II b);
double f_ss(struct SS b);
double f_sm(struct SM b);
double f_fs(struct FS b);
double f_many(int a, double b, struct IS c, struct SI d, long e,
              double f, struct IS g, double h, struct SI i,
              double j, double k, double l);
struct IS r_is(struct IS b);
struct SI r_si(struct SI b);
double f_va(int n, ...);

int main(void)
{
    struct IS is = { 3, 4.5 };
    struct SI si = { 4.5, 3 };
    struct II ii = { 3, 4 };
    struct SS ss = { 3.0, 4.0 };
    struct SM sm = { 3, 4.5f };
    struct FS fs = { 4.5f, 3 };
    struct IS ris = r_is(is);
    struct SI rsi = r_si(si);

    printf("is=%.1f si=%.1f ii=%ld ss=%.1f sm=%.1f fs=%.1f\n",
           f_is(is), f_si(si), f_ii(ii), f_ss(ss), f_sm(sm), f_fs(fs));
    printf("ris=%ld:%.1f rsi=%.1f:%ld\n", ris.x, ris.y, rsi.y, rsi.x);
    printf("many=%.1f\n",
           f_many(1, 1.5, is, si, 2, 2.5, is, 3.5, si, 4.5, 5.5, 6.5));
    printf("va=%.1f\n", f_va(1, is));
    return 0;
}
#endif
