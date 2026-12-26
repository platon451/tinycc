#include <stdio.h>
#include <stdarg.h>
typedef struct { double x; } S1;
typedef struct { double x, y; } S2;
typedef struct { float a, b; } F2;
double nine(double a, double b, double c, double d, double e, double f, double g, double h, double i)
{ return a+2*b+3*c+4*d+5*e+6*f+7*g+8*h+9*i; }
double mix(int a, double b, int c, double d, int e, double f, float g, double h)
{ return a+2*b+3*c+4*d+5*e+6*f+7*g+8*h; }
double var(int n, ...)
{ va_list ap; double s = 0; int i; va_start(ap, n);
  for (i = 1; i <= n; i++) s += i * va_arg(ap, double); va_end(ap); return s; }
double st(S1 a, S2 b, F2 c, double d, S1 e, S2 f, F2 g)
{ return a.x+2*b.x+3*b.y+4*c.a+5*c.b+6*d+7*e.x+8*f.x+9*f.y+10*g.a+11*g.b; }
S2 ret2(double a, double b, double c, double d, double e) { S2 r; r.x = a+c+e; r.y = b+d; return r; }
double one(double x) { return x; }
static int check(void)
{
    volatile double v = 1;
    double l[4]; S1 a = {1}, e = {5}; S2 b = {2,3}, f = {6,7}, r; F2 c = {4,5}, g = {8,9};
    double (*pn)() = 0; double (*pv)(int, ...) = var;
    int i;
    for (i = 0; i < 4; i++) l[i] = v + i;
    if (nine(1,2,3,4,5,6,7,8,9) != 285) return 1;
    if (nine(v,v+1,v+2,v+3,v+4,v+5,v+6,v+7,v+8) != 285) return 2;
    if (mix(1,2,3,4,5,6,7,8) != 204) return 3;
    if (var(8, 1.,2.,3.,4.,5.,6.,7.,8.) != 204) return 4;
    if (var(6, v,v+1,(float)v+2,l[3],v*5,one(6)) != 91) return 5;
    if (pv(5, one(1), one(2), one(3), one(4), one(5)) != 55) return 6;
    if (st(a,b,c,4+v-v+2-2 ? 6-2 : 0,e,f,g) == 0) return 7;
    if (st(a,b,c,6,e,f,g) != 1+4+9+16+25+36+35+48+63+80+99) return 8;
    r = ret2(1,2,3,4,5); if (r.x != 9 || r.y != 6) return 9;
    if (nine(one(1),l[1],v+2,one(v+3),5,l[1]*3,one(7),v*8,one(9)) != 285) return 10;
    if (v + one(v + one(v + one(v + one(v + one(v))))) != 6) return 11;
    if ((v+1)*(v+2) + (v+3)*(v+4) + one((v+5)*(v+6)) * (v+1) != 2*3+4*5+6*7*2) return 12;
    { long double q = v; int n = v + 2; double w[n]; w[2] = one(q + 2); if (w[2] != 3) return 13; }
    pn = (double(*)())nine; if (pn(1.,2.,3.,4.,5.,6.,7.,8.,9.) != 285) return 14;
    return 0;
}
int main(void)
{
    printf("%d\n", check());
    return 0;
}
