/* Memory of a VLA is used again after its scope: -b must not complain */
#include <stdio.h>
#include <stdarg.h>

typedef struct { double v[5]; int n; } A;
typedef struct { double a, b, c; } S3;

static A mk(double x)
{
    A a = { { x, x + 1, x + 2, x + 3, x + 4 }, 5 };
    return a;
}

static double sum(A a)
{
    double s = 0;
    int i;
    for (i = 0; i < a.n; i++)
        s += a.v[i];
    return s;
}

static double va(int n, ...)
{
    double s = 0;
    va_list ap;
    va_start(ap, n);
    while (n--) {
        S3 x = va_arg(ap, S3);
        s += x.a * x.b - x.c;
    }
    va_end(ap);
    return s;
}

static double after_block(int n)
{
    double x;
    { double w[n]; w[0] = 1; w[n - 1] = 2; x = w[0] + w[n - 1]; }
    { S3 s = { x, 2, 3 }; x += va(3, s, s, s); }
    return x + sum(mk(x));
}

static double nested(int n)
{
    double a[n], x = 0;
    int i;
    for (i = 0; i < n; i++)
        a[i] = i;
    for (i = 1; i < 6; i++) {
        double b[i * 3];
        b[i * 3 - 1] = i;
        x += b[i * 3 - 1];
        if (i == 2)
            continue;
        { char c[i]; c[i - 1] = i; x += c[i - 1]; }
        x += sum(mk(i));
        if (i == 4)
            break;
    }
    for (i = 0; i < n; i++)
        x += a[i];
    return x + sum(mk(a[n - 1]));
}

static double jump(int n)
{
    double x = 0;
again:
    {
        double w[n];
        w[n - 1] = n;
        x += w[n - 1];
        if (--n > 2)
            goto again;
        if (n == 2)
            goto out;
    }
out:
    return x + sum(mk(x));
}

/* copy of 'a' is next to the last parameter */
static double by_ref(A a, S3 b, S3 c, S3 d)
{
    return a.v[0] - a.v[4] + a.n + d.c;
}

static double by_ref2(A a, int b, int c, int d, int e)
{
    int *p = &e, *q = &d;
    return a.v[0] + a.v[3] + *p + *q;
}

/* returned values must survive leaving the scope */
static long long ret_int(int n) { long long w[n]; w[n - 1] = 1234567890123LL; return w[n - 1]; }
static double ret_dbl(int n) { double w[n]; w[n - 1] = 1.25; return w[n - 1]; }
static long double ret_ld(int n) { long double w[n]; w[n - 1] = 2.5; return w[n - 1]; }
static S3 ret_s3(int n) { S3 w[n]; w[n - 1].a = 1; w[n - 1].b = 2; w[n - 1].c = 3; return w[n - 1]; }

static int stmt_expr(int n)
{
    int a = ({ int w[n]; w[n - 1] = 7; w[n - 1]; });
    int b = ({ int w[n]; w[n - 1] = 7; w[n - 1] > n; });
    double d = 1.5 + ({ double w[n]; w[n - 1] = 7; w[n - 1]; });
    return a * 100 + b * 10 + (d == 8.5);
}

int main(void)
{
    int i;
    S3 s;
    for (i = 3; i < 60; i += 28) {
        printf("%g %g %g\n", after_block(i), nested(i), jump(i));
        s = ret_s3(i);
        printf("%lld %g %g %g\n", ret_int(i), ret_dbl(i), (double)ret_ld(i), s.a + s.b * s.c);
        printf("%d\n", stmt_expr(i));
        printf("%g %g\n", by_ref(mk(i), s, s, s), by_ref2(mk(i), 1, 2, 3, 4));
    }
    return 0;
}
