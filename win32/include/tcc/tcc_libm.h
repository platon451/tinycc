#ifndef _TCC_LIBM_H_
#define _TCC_LIBM_H_

#include "../math.h"
#include "../stdint.h"

/* TCC uses 8 bytes for double and long double, so effectively the l variants
 * are never used. For now, they just run the normal (double) variant.
 */

/*
 * most of the code in this file is taken from MUSL rs-1.0 (MIT license)
 * - musl-libc: http://git.musl-libc.org/cgit/musl/tree/src/math?h=rs-1.0
 * - License:   http://git.musl-libc.org/cgit/musl/tree/COPYRIGHT?h=rs-1.0
 */

/*******************************************************************************
  Start of code based on MUSL
*******************************************************************************/
/*
musl as a whole is licensed under the following standard MIT license:

----------------------------------------------------------------------
Copyright © 2005-2014 Rich Felker, et al.

Permission is hereby granted, free of charge, to any person obtaining
a copy of this software and associated documentation files (the
"Software"), to deal in the Software without restriction, including
without limitation the rights to use, copy, modify, merge, publish,
distribute, sublicense, and/or sell copies of the Software, and to
permit persons to whom the Software is furnished to do so, subject to
the following conditions:

The above copyright notice and this permission notice shall be
included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
----------------------------------------------------------------------
*/

/* fpclassify */

__CRT_INLINE int __cdecl __fpclassify (double x) {
  union {double f; uint64_t i;} u = {.f = x};
  int e = u.i>>52 & 0x7ff;
  if (!e) return u.i<<1 ? FP_SUBNORMAL : FP_ZERO;
  if (e==0x7ff) return u.i<<12 ? FP_NAN : FP_INFINITE;
  return FP_NORMAL;
}

__CRT_INLINE int __cdecl __fpclassifyf (float x) {
  union {float f; uint32_t i;} u = {.f = x};
  int e = u.i>>23 & 0xff;
  if (!e) return u.i<<1 ? FP_SUBNORMAL : FP_ZERO;
  if (e==0xff) return u.i<<9 ? FP_NAN : FP_INFINITE;
  return FP_NORMAL;
}

__CRT_INLINE int __cdecl __fpclassifyl (long double x) {
  return __fpclassify(x);
}


/* signbit */

__CRT_INLINE int __cdecl __signbit (double x) {
  union {double f; uint64_t i;} u = {.f = x};
  return u.i>>63;
}

__CRT_INLINE int __cdecl __signbitf (float x) {
  union {float f; uint32_t i; } u = {.f = x};
  return u.i>>31;
}

__CRT_INLINE int __cdecl __signbitl (long double x) {
  return __signbit(x);
}


/* fmin*, fmax* */

#define TCCFP_FMIN_EVAL (isnan(x) ? y :                                      \
                         isnan(y) ? x :                                      \
                         (signbit(x) != signbit(y)) ? (signbit(x) ? x : y) : \
                         x < y ? x : y)

__CRT_INLINE double __cdecl fmin (double x, double y) {
  return TCCFP_FMIN_EVAL;
}

__CRT_INLINE float __cdecl fminf (float x, float y) {
  return TCCFP_FMIN_EVAL;
}

__CRT_INLINE long double __cdecl fminl (long double x, long double y) {
  return TCCFP_FMIN_EVAL;
}

#define TCCFP_FMAX_EVAL (isnan(x) ? y :                                      \
                         isnan(y) ? x :                                      \
                         (signbit(x) != signbit(y)) ? (signbit(x) ? y : x) : \
                         x < y ? y : x)

__CRT_INLINE double __cdecl fmax (double x, double y) {
  return TCCFP_FMAX_EVAL;
}

__CRT_INLINE float __cdecl fmaxf (float x, float y) {
  return TCCFP_FMAX_EVAL;
}

__CRT_INLINE long double __cdecl fmaxl (long double x, long double y) {
  return TCCFP_FMAX_EVAL;
}


/* *round* */

#define TCCFP_FORCE_EVAL(x) do {  \
  volatile typeof(x) __x;         \
  __x = (x);                      \
} while(0)

__CRT_INLINE double __cdecl round (double x) {
  union {double f; uint64_t i;} u = {.f = x};
  int e = u.i >> 52 & 0x7ff;
  double y;

  if (e >= 0x3ff+52)
    return x;
  if (u.i >> 63)
    x = -x;
  if (e < 0x3ff-1) {
    /* raise inexact if x!=0 */
    TCCFP_FORCE_EVAL(x + 0x1p52);
    return 0*u.f;
  }
  y = (double)(x + 0x1p52) - 0x1p52 - x;
  y = y + x - (y > 0.5) + (y <= -0.5); /* branchless */
  return (u.i >> 63) ? -y : y;
}

__CRT_INLINE long __cdecl lround (double x) {
  return round(x);
}

__CRT_INLINE long long __cdecl llround (double x) {
  return round(x);
}

__CRT_INLINE float __cdecl roundf (float x) {
  return round(x);
}

__CRT_INLINE long __cdecl lroundf (float x) {
  return round(x);
}

__CRT_INLINE long long __cdecl llroundf (float x) {
  return round(x);
}

__CRT_INLINE long double __cdecl roundl (long double x) {
  return round(x);
}

__CRT_INLINE long __cdecl lroundl (long double x) {
  return round(x);
}

__CRT_INLINE long long __cdecl llroundl (long double x) {
  return round(x);
}


/* MUSL asinh, acosh, atanh */

__CRT_INLINE double __cdecl asinh(double x) {
  union {double f; uint64_t i;} u = {.f = x};
  unsigned e = u.i >> 52 & 0x7ff, s = u.i >> 63;
  u.i &= -1ull / 2, x = u.f;
  if (e >= 0x3ff + 26) x = log(x) + 0.693147180559945309;
  else if (e >= 0x3ff + 1) x = log(2*x + 1 / (sqrt(x*x + 1) + x)); /* |x|>=2 */
  else if (e >= 0x3ff - 26) x = log1p(x + x*x / (sqrt(x*x + 1) + 1));
  else TCCFP_FORCE_EVAL(x + 0x1p120f);
  return s ? -x : x;
}

__CRT_INLINE double __cdecl acosh(double x) {
  union {double f; uint64_t i;} u = {.f = x};
  unsigned e = u.i >> 52 & 0x7ff;
  if (e < 0x3ff + 1) return --x, log1p(x + sqrt(x*x + 2*x)); /* |x|<2 */
  if (e < 0x3ff + 26) return log(2*x - 1 / (x + sqrt(x*x - 1)));
  return log(x) + 0.693147180559945309;
}

__CRT_INLINE double __cdecl atanh(double x) {
  union {double f; uint64_t i;} u = {.f = x};
  unsigned e = u.i >> 52 & 0x7ff, s = u.i >> 63;
  u.i &= -1ull / 2, x = u.f;
  if (e < 0x3ff - 1) {
    if (e < 0x3ff - 32) { if (e == 0) TCCFP_FORCE_EVAL((float)x); }
    else x = 0.5 * log1p(2*x + 2*x*x / (1 - x)); /* |x| < 0.5 */
  } else x = 0.5 * log1p(2*(x / (1 - x))); /* avoid overflow */
  return s ? -x : x;
}

/* MUSL scalbn */

__CRT_INLINE double __cdecl scalbn(double x, int n) {
  union {double f; uint64_t i;} u;
  if (n > 1023) {
    x *= 0x1p1023, n -= 1023;
    if (n > 1023) {
      x *= 0x1p1023, n -= 1023;
      if (n > 1023) n = 1023;
    }
  } else if (n < -1022) {
    x *= 0x1p-1022 * 0x1p53, n += 1022 - 53;
    if (n < -1022) {
      x *= 0x1p-1022 * 0x1p53, n += 1022 - 53;
      if (n < -1022) n = -1022;
    }
  }
  u.i = (0x3ffull + n) << 52;
  return x * u.f;
}

/* MUSL: Override msvcrt frexp(): 4.5x speedup! */

__CRT_INLINE double __cdecl frexp(double x, int *e) {
  union {double f; uint64_t i;} u = {.f = x};
  int ee = u.i>>52 & 0x7ff;
  if (!ee) {
    if (x) x = frexp(x*0x1p64, e), *e -= 64;
    else *e = 0;
    return x;
  } else if (ee == 0x7ff)
    return x;
  *e = ee - 0x3fe;
  u.i &= 0x800fffffffffffffull;
  u.i |= 0x3fe0000000000000ull;
  return u.f;
}

/* MUSL nan */

__CRT_INLINE double __cdecl nan(const char* s) {
  return NAN;
}
__CRT_INLINE float __cdecl nanf(const char* s) {
  return NAN;
}
__CRT_INLINE long double __cdecl nanl(const char* s) {
  return NAN;
}


/* MUSL remquo, remainder */

__CRT_INLINE double __cdecl remquo(double x, double y, int *quo)
{
  union {double f; uint64_t i;} ux = {.f = x}, uy = {.f = y};
  int ex = ux.i>>52 & 0x7ff;
  int ey = uy.i>>52 & 0x7ff;
  int sx = ux.i>>63;
  int sy = uy.i>>63;
  uint32_t q;
  uint64_t i;
  uint64_t uxi = ux.i;

  *quo = 0;
  if (uy.i<<1 == 0 || isnan(y) || ex == 0x7ff)
    return (x*y)/(x*y);
  if (ux.i<<1 == 0)
    return x;

  /* normalize x and y */
  if (!ex) {
    for (i = uxi<<12; i>>63 == 0; ex--, i <<= 1);
    uxi <<= -ex + 1;
  } else {
    uxi &= -1ULL >> 12;
    uxi |= 1ULL << 52;
  }
  if (!ey) {
    for (i = uy.i<<12; i>>63 == 0; ey--, i <<= 1);
    uy.i <<= -ey + 1;
  } else {
    uy.i &= -1ULL >> 12;
    uy.i |= 1ULL << 52;
  }

  q = 0;
  if (ex < ey) {
    if (ex+1 == ey)
      goto end;
    return x;
  }

  /* x mod y */
  for (; ex > ey; ex--) {
    i = uxi - uy.i;
    if (i >> 63 == 0) {
      uxi = i;
      q++;
    }
    uxi <<= 1;
    q <<= 1;
  }
  i = uxi - uy.i;
  if (i >> 63 == 0) {
    uxi = i;
    q++;
  }
  if (uxi == 0)
    ex = -60;
  else
    for (; uxi>>52 == 0; uxi <<= 1, ex--);
end:
  /* scale result and decide between |x| and |x|-|y| */
  if (ex > 0) {
    uxi -= 1ULL << 52;
    uxi |= (uint64_t)ex << 52;
  } else {
    uxi >>= -ex + 1;
  }
  ux.i = uxi;
  x = ux.f;
  if (sy)
    y = -y;
  if (ex == ey || (ex+1 == ey && (2*x > y || (2*x == y && q%2)))) {
    x -= y;
    q++;
  }
  q &= 0x7fffffff;
  *quo = sx^sy ? -(int)q : (int)q;
  return sx ? -x : x;
}
__CRT_INLINE float __cdecl remquof(float x, float y, int *quo) {
  return remquo(x, y, quo); /* exact */
}
__CRT_INLINE long double __cdecl remquol(long double x, long double y, int *quo) {
  return remquo(x, y, quo);
}

__CRT_INLINE double __cdecl remainder(double x, double y) {
  int q;
  return remquo(x, y, &q);
}
__CRT_INLINE float __cdecl remainderf(float x, float y) {
  int q;
  return remquo(x, y, &q);
}
__CRT_INLINE long double __cdecl remainderl(long double x, long double y) {
  int q;
  return remquo(x, y, &q);
}

/* MUSL fma */

struct __tcc_fma_num { uint64_t m; int e; int sign; };

__CRT_INLINE struct __tcc_fma_num __cdecl __tcc_fma_norm(double x)
{
  union {double f; uint64_t i;} u = {.f = x};
  uint64_t ix = u.i;
  int e = ix>>52;
  int sign = e & 0x800;
  e &= 0x7ff;
  if (!e) {
    u.f = x*0x1p63;
    ix = u.i;
    e = ix>>52 & 0x7ff;
    e = e ? e-63 : 0x800;
  }
  ix &= (1ull<<52)-1;
  ix |= 1ull<<52;
  ix <<= 1;
  e -= 0x3ff + 52 + 1;
  return (struct __tcc_fma_num){ix,e,sign};
}

__CRT_INLINE void __cdecl __tcc_fma_mul(uint64_t *hi, uint64_t *lo, uint64_t x, uint64_t y)
{
  uint64_t t1,t2,t3;
  uint64_t xlo = (uint32_t)x, xhi = x>>32;
  uint64_t ylo = (uint32_t)y, yhi = y>>32;

  t1 = xlo*ylo;
  t2 = xlo*yhi + xhi*ylo;
  t3 = xhi*yhi;
  *lo = t1 + (t2<<32);
  *hi = t3 + (t2>>32) + (t1 > *lo);
}

__CRT_INLINE double __cdecl fma(double x, double y, double z)
{
  /* normalize so top 10bits and last bit are 0 */
  struct __tcc_fma_num nx, ny, nz;
  nx = __tcc_fma_norm(x);
  ny = __tcc_fma_norm(y);
  nz = __tcc_fma_norm(z);

  if (nx.e >= (0x7ff-0x3ff-52-1) || ny.e >= (0x7ff-0x3ff-52-1))
    return x*y + z;
  if (nz.e >= (0x7ff-0x3ff-52-1)) {
    if (nz.e > (0x7ff-0x3ff-52-1)) /* z==0 */
      return x*y;
    return z;
  }

  /* mul: r = x*y */
  uint64_t rhi, rlo, zhi, zlo;
  __tcc_fma_mul(&rhi, &rlo, nx.m, ny.m);
  /* either top 20 or 21 bits of rhi and last 2 bits of rlo are 0 */

  /* align exponents */
  int e = nx.e + ny.e;
  int d = nz.e - e;
  /* shift bits z<<=kz, r>>=kr, so kz+kr == d, set e = e+kr (== ez-kz) */
  if (d > 0) {
    if (d < 64) {
      zlo = nz.m<<d;
      zhi = nz.m>>64-d;
    } else {
      zlo = 0;
      zhi = nz.m;
      e = nz.e - 64;
      d -= 64;
      if (d == 0) {
      } else if (d < 64) {
        rlo = rhi<<64-d | rlo>>d | !!(rlo<<64-d);
        rhi = rhi>>d;
      } else {
        rlo = 1;
        rhi = 0;
      }
    }
  } else {
    zhi = 0;
    d = -d;
    if (d == 0) {
      zlo = nz.m;
    } else if (d < 64) {
      zlo = nz.m>>d | !!(nz.m<<64-d);
    } else {
      zlo = 1;
    }
  }

  /* add */
  int sign = nx.sign^ny.sign;
  int samesign = !(sign^nz.sign);
  int nonzero = 1;
  if (samesign) {
    /* r += z */
    rlo += zlo;
    rhi += zhi + (rlo < zlo);
  } else {
    /* r -= z */
    uint64_t t = rlo;
    rlo -= zlo;
    rhi = rhi - zhi - (t < rlo);
    if (rhi>>63) {
      rlo = -rlo;
      rhi = -rhi-!!rlo;
      sign = !sign;
    }
    nonzero = !!rhi;
  }

  /* set rhi to top 63bit of the result (last bit is sticky) */
  if (nonzero) {
    e += 64;
    d = __builtin_clzll(rhi)-1;
    /* note: d > 0 */
    rhi = rhi<<d | rlo>>64-d | !!(rlo<<d);
  } else if (rlo) {
    d = __builtin_clzll(rlo)-1;
    if (d < 0)
      rhi = rlo>>1 | (rlo&1);
    else
      rhi = rlo<<d;
  } else {
    /* exact +-0 */
    return x*y + z;
  }
  e -= d;

  /* convert to double */
  int64_t i = rhi; /* i is in [1<<62,(1<<63)-1] */
  if (sign)
    i = -i;
  double r = i; /* |r| is in [0x1p62,0x1p63] */

  if (e < -1022-62) {
    /* result is subnormal before rounding */
    if (e == -1022-63) {
      double c = 0x1p63;
      if (sign)
        c = -c;
      if (r == c) /* min normal after rounding */
        return sign ? -0x1p-1022 : 0x1p-1022;
      /* one bit is lost when scaled, add another top bit to
         only round once at conversion if it is inexact */
      if (rhi << 53) {
        i = rhi>>1 | (rhi&1) | 1ull<<62;
        if (sign)
          i = -i;
        r = i;
        r = 2*r - c; /* remove top bit */
      }
    } else {
      /* only round once when scaled */
      d = 10;
      i = ( rhi>>d | !!(rhi<<64-d) ) << d;
      if (sign)
        i = -i;
      r = i;
    }
  }
  return scalbn(r, e);
}
__CRT_INLINE long double __cdecl fmal(long double x, long double y, long double z) {
  return fma(x, y, z);
}

/* MUSL erf, erfc */

/* origin: FreeBSD /usr/src/lib/msun/src/s_erf.c */
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

__CRT_INLINE double __cdecl __tcc_erfc1(double x)
{
  static const double
    erx = 8.45062911510467529297e-01,
    pa0 = -2.36211856075265944077e-03,
    pa1 = 4.14856118683748331666e-01,
    pa2 = -3.72207876035701323847e-01,
    pa3 = 3.18346619901161753674e-01,
    pa4 = -1.10894694282396677476e-01,
    pa5 = 3.54783043256182359371e-02,
    pa6 = -2.16637559486879084300e-03,
    qa1 = 1.06420880400844228286e-01,
    qa2 = 5.40397917702171048937e-01,
    qa3 = 7.18286544141962662868e-02,
    qa4 = 1.26171219808761642112e-01,
    qa5 = 1.36370839120290507362e-02,
    qa6 = 1.19844998467991074170e-02;
  double s,P,Q;

  s = fabs(x) - 1;
  P = pa0+s*(pa1+s*(pa2+s*(pa3+s*(pa4+s*(pa5+s*pa6)))));
  Q = 1+s*(qa1+s*(qa2+s*(qa3+s*(qa4+s*(qa5+s*qa6)))));
  return 1 - erx - P/Q;
}

__CRT_INLINE double __cdecl __tcc_erfc2(uint32_t ix, double x)
{
  static const double
    ra0 = -9.86494403484714822705e-03,
    ra1 = -6.93858572707181764372e-01,
    ra2 = -1.05586262253232909814e+01,
    ra3 = -6.23753324503260060396e+01,
    ra4 = -1.62396669462573470355e+02,
    ra5 = -1.84605092906711035994e+02,
    ra6 = -8.12874355063065934246e+01,
    ra7 = -9.81432934416914548592e+00,
    sa1 = 1.96512716674392571292e+01,
    sa2 = 1.37657754143519042600e+02,
    sa3 = 4.34565877475229228821e+02,
    sa4 = 6.45387271733267880336e+02,
    sa5 = 4.29008140027567833386e+02,
    sa6 = 1.08635005541779435134e+02,
    sa7 = 6.57024977031928170135e+00,
    sa8 = -6.04244152148580987438e-02,
    rb0 = -9.86494292470009928597e-03,
    rb1 = -7.99283237680523006574e-01,
    rb2 = -1.77579549177547519889e+01,
    rb3 = -1.60636384855821916062e+02,
    rb4 = -6.37566443368389627722e+02,
    rb5 = -1.02509513161107724954e+03,
    rb6 = -4.83519191608651397019e+02,
    sb1 = 3.03380607434824582924e+01,
    sb2 = 3.25792512996573918826e+02,
    sb3 = 1.53672958608443695994e+03,
    sb4 = 3.19985821950859553908e+03,
    sb5 = 2.55305040643316442583e+03,
    sb6 = 4.74528541206955367215e+02,
    sb7 = -2.24409524465858183362e+01;
  double s,R,S;
  union {double f; uint64_t i;} z;

  if (ix < 0x3ff40000)  /* |x| < 1.25 */
    return __tcc_erfc1(x);

  x = fabs(x);
  s = 1/(x*x);
  if (ix < 0x4006db6d) {  /* |x| < 1/.35 ~ 2.85714 */
    R = ra0+s*(ra1+s*(ra2+s*(ra3+s*(ra4+s*(
         ra5+s*(ra6+s*ra7))))));
    S = 1.0+s*(sa1+s*(sa2+s*(sa3+s*(sa4+s*(
         sa5+s*(sa6+s*(sa7+s*sa8)))))));
  } else {                /* |x| > 1/.35 */
    R = rb0+s*(rb1+s*(rb2+s*(rb3+s*(rb4+s*(
         rb5+s*rb6)))));
    S = 1.0+s*(sb1+s*(sb2+s*(sb3+s*(sb4+s*(
         sb5+s*(sb6+s*sb7))))));
  }
  z.f = x;
  z.i &= 0xffffffff00000000ull;
  return exp(-z.f*z.f-0.5625)*exp((z.f-x)*(z.f+x)+R/S)/x;
}

__CRT_INLINE double __cdecl erf(double x)
{
  static const double
    efx8 = 1.02703333676410069053e+00,
    pp0 = 1.28379167095512558561e-01,
    pp1 = -3.25042107247001499370e-01,
    pp2 = -2.84817495755985104766e-02,
    pp3 = -5.77027029648944159157e-03,
    pp4 = -2.37630166566501626084e-05,
    qq1 = 3.97917223959155352819e-01,
    qq2 = 6.50222499887672944485e-02,
    qq3 = 5.08130628187576562776e-03,
    qq4 = 1.32494738004321644526e-04,
    qq5 = -3.96022827877536812320e-06;
  double r,s,z,y;
  union {double f; uint64_t i;} u = {.f = x};
  uint32_t ix = u.i>>32;
  int sign;

  sign = ix>>31;
  ix &= 0x7fffffff;
  if (ix >= 0x7ff00000) {
    /* erf(nan)=nan, erf(+-inf)=+-1 */
    return 1-2*sign + 1/x;
  }
  if (ix < 0x3feb0000) {  /* |x| < 0.84375 */
    if (ix < 0x3e300000) {  /* |x| < 2**-28 */
      /* avoid underflow */
      return 0.125*(8*x + efx8*x);
    }
    z = x*x;
    r = pp0+z*(pp1+z*(pp2+z*(pp3+z*pp4)));
    s = 1.0+z*(qq1+z*(qq2+z*(qq3+z*(qq4+z*qq5))));
    y = r/s;
    return x + x*y;
  }
  if (ix < 0x40180000)  /* 0.84375 <= |x| < 6 */
    y = 1 - __tcc_erfc2(ix,x);
  else
    y = 1 - 0x1p-1022;
  return sign ? -y : y;
}
__CRT_INLINE float __cdecl erff(float x) {
  return erf(x);
}
__CRT_INLINE long double __cdecl erfl(long double x) {
  return erf(x);
}

__CRT_INLINE double __cdecl erfc(double x)
{
  static const double
    pp0 = 1.28379167095512558561e-01,
    pp1 = -3.25042107247001499370e-01,
    pp2 = -2.84817495755985104766e-02,
    pp3 = -5.77027029648944159157e-03,
    pp4 = -2.37630166566501626084e-05,
    qq1 = 3.97917223959155352819e-01,
    qq2 = 6.50222499887672944485e-02,
    qq3 = 5.08130628187576562776e-03,
    qq4 = 1.32494738004321644526e-04,
    qq5 = -3.96022827877536812320e-06;
  double r,s,z,y;
  union {double f; uint64_t i;} u = {.f = x};
  uint32_t ix = u.i>>32;
  int sign;

  sign = ix>>31;
  ix &= 0x7fffffff;
  if (ix >= 0x7ff00000) {
    /* erfc(nan)=nan, erfc(+-inf)=0,2 */
    return 2*sign + 1/x;
  }
  if (ix < 0x3feb0000) {  /* |x| < 0.84375 */
    if (ix < 0x3c700000)  /* |x| < 2**-56 */
      return 1.0 - x;
    z = x*x;
    r = pp0+z*(pp1+z*(pp2+z*(pp3+z*pp4)));
    s = 1.0+z*(qq1+z*(qq2+z*(qq3+z*(qq4+z*qq5))));
    y = r/s;
    if (sign || ix < 0x3fd00000) {  /* x < 1/4 */
      return 1.0 - (x+x*y);
    }
    return 0.5 - (x - 0.5 + x*y);
  }
  if (ix < 0x403c0000) {  /* 0.84375 <= |x| < 28 */
    return sign ? 2 - __tcc_erfc2(ix,x) : __tcc_erfc2(ix,x);
  }
  return sign ? 2 - 0x1p-1022 : 0x1p-1022*0x1p-1022;
}
__CRT_INLINE float __cdecl erfcf(float x) {
  return erfc(x);
}
__CRT_INLINE long double __cdecl erfcl(long double x) {
  return erfc(x);
}


/*******************************************************************************
  End of code based on MUSL
*******************************************************************************/


/* Following are math functions missing from msvcrt.dll, and not defined
 * in math.h or above.
 * In <stdlib.h>, still remaining: lldiv().
 */

/* The product is exact in double.  Force the sum to odd when it is inexact,
 * so that the conversion to float does not round twice. */

__CRT_INLINE float __cdecl fmaf(float x, float y, float z) {
  union {double f; uint64_t i;} s;
  double p = (double)x * y, t, a, b;
  s.f = p + z;
  if ((s.i >> 52 & 0x7ff) == 0x7ff) return s.f;
  t = s.f - p;
  a = s.f - t;
  a = p - a;
  b = z - t;
  a = a + b; /* rounding error of s.f */
  if (a != 0 && !(s.i & 1)) {
    if ((a > 0) == (s.f > 0)) ++s.i;
    else --s.i;
  }
  return s.f;
}

__CRT_INLINE float __cdecl scalbnf(float x, int n) {
  return scalbn(x, n);
}
__CRT_INLINE long double __cdecl scalbnl(long double x, int n) {
  return scalbn(x, n);
}

__CRT_INLINE double __cdecl scalbln(double x, long n) {
  return scalbn(x, n);
}
__CRT_INLINE float __cdecl scalblnf(float x, long n) {
  return scalbn(x, n);
}
__CRT_INLINE long double __cdecl scalblnl(long double x, long n) {
  return scalbn(x, n);
}

/* Override msvcrt ldexp(): 7.3x speedup! */

__CRT_INLINE double __cdecl ldexp(double x, int expn) {
  return scalbn(x, expn);
}
__CRT_INLINE float __cdecl ldexpf(float x, int expn) {
  return scalbn(x, expn);
}
__CRT_INLINE long double __cdecl ldexpl(long double x, int expn) {
  return scalbn(x, expn);
}

__CRT_INLINE float __cdecl frexpf(float x, int *y) {
  return frexp(x, y);
}
__CRT_INLINE long double __cdecl frexpl (long double x, int* y) {
  return frexp(x, y);
}


__CRT_INLINE double __cdecl rint(double x) {
double retval;
  __asm__ (
    "fldl    %1\n"
    "frndint   \n"
    "fstpl    %0\n" : "=m" (retval) : "m" (x));
  return retval;
}

__CRT_INLINE float __cdecl rintf(float x) {
  float retval;
  __asm__ (
    "flds    %1\n"
    "frndint   \n"
    "fstps    %0\n" : "=m" (retval) : "m" (x));
   return retval;
}
__CRT_INLINE long double __cdecl rintl (long double x) {
  return rint(x);
}

/* same as rint(), except that FE_INEXACT should not be raised */
__CRT_INLINE double __cdecl nearbyint(double x) {
  return rint(x);
}
__CRT_INLINE float __cdecl nearbyintf(float x) {
  return rintf(x);
}
__CRT_INLINE long double __cdecl nearbyintl(long double x) {
  return rint(x);
}


/* 7.12.9.5 */
__CRT_INLINE long __cdecl lrint(double x) {
  long retval;
  __asm__ __volatile__
    ("fldl   %1\n"
     "fistpl %0"  : "=m" (retval) : "m" (x));
  return retval;
}

__CRT_INLINE long __cdecl lrintf(float x) {
  long retval;
  __asm__ __volatile__
    ("flds   %1\n"
     "fistpl %0"  : "=m" (retval) : "m" (x));
  return retval;
}

__CRT_INLINE long __cdecl lrintl (long double x) {
  return lrint(x);
}


__CRT_INLINE long long __cdecl llrint(double x) {
long long retval;
  __asm__ __volatile__
    ("fldl    %1\n"
     "fistpll %0"  : "=m" (retval) : "m" (x));
  return retval;
}

__CRT_INLINE long long __cdecl llrintf(float x) {
  long long retval;
  __asm__ __volatile__
    ("flds   %1\n"
     "fistpll %0"  : "=m" (retval) : "m" (x));
  return retval;
}

__CRT_INLINE long long __cdecl llrintl (long double x) {
  return llrint(x);
}


__CRT_INLINE double __cdecl trunc(double _x) {
  double retval;
  unsigned short saved_cw;
  unsigned short tmp_cw;
  __asm__ ("fnstcw %0;" : "=m" (saved_cw)); /* save FPU control word */
  tmp_cw = (saved_cw & ~(FE_TONEAREST | FE_DOWNWARD | FE_UPWARD | FE_TOWARDZERO))
    | FE_TOWARDZERO;
  __asm__ ("fldcw %0;" : : "m" (tmp_cw));
  __asm__ ("fldl  %1;"
           "frndint;"
           "fstpl  %0;" : "=m" (retval)  : "m" (_x)); /* round towards zero */
  __asm__ ("fldcw %0;" : : "m" (saved_cw) ); /* restore saved control word */
  return retval;
}

__CRT_INLINE float __cdecl truncf(float x) {
  return (float) ((intptr_t) x);
}
__CRT_INLINE long double __cdecl truncl(long double x) {
  return trunc(x);
}


__CRT_INLINE long double __cdecl nextafterl(long double x, long double to) {
  return nextafter(x, to);
}

__CRT_INLINE double __cdecl nexttoward(double x, long double to) {
  return nextafter(x, to);
}
__CRT_INLINE float __cdecl nexttowardf(float x, long double to) {
  return nextafterf(x, to);
}
__CRT_INLINE long double __cdecl nexttowardl(long double x, long double to) {
  return nextafter(x, to);
}

/* Override msvcrt fabs(): 6.3x speedup! */

__CRT_INLINE double __cdecl fabs(double x) {
  return x < 0 ? -x : x;
}
__CRT_INLINE float __cdecl fabsf(float x) {
  return x < 0 ? -x : x;
}
__CRT_INLINE long double __cdecl fabsl(long double x) {
  return x < 0 ? -x : x;
}


#if defined(_WIN32) && !defined(_WIN64) && !defined(__ia64__)
  __CRT_INLINE float acosf(float x) { return acos(x); }
  __CRT_INLINE float asinf(float x) { return asin(x); }
  __CRT_INLINE float atanf(float x) { return atan(x); }
  __CRT_INLINE float atan2f(float x, float y) { return atan2(x, y); }
  __CRT_INLINE float ceilf(float x) { return ceil(x); }
  __CRT_INLINE float cosf(float x) { return cos(x); }
  __CRT_INLINE float coshf(float x) { return cosh(x); }
  __CRT_INLINE float expf(float x) { return exp(x); }
  __CRT_INLINE float floorf(float x) { return floor(x); }
  __CRT_INLINE float fmodf(float x, float y) { return fmod(x, y); }
  __CRT_INLINE float logf(float x) { return log(x); }
  __CRT_INLINE float logbf(float x) { return logb(x); }
  __CRT_INLINE float log10f(float x) { return log10(x); }
  __CRT_INLINE float modff(float x, float *y) { double di, df = modf(x, &di); *y = di; return df; }
  __CRT_INLINE float powf(float x, float y) { return pow(x, y); }
  __CRT_INLINE float sinf(float x) { return sin(x); }
  __CRT_INLINE float sinhf(float x) { return sinh(x); }
  __CRT_INLINE float sqrtf(float x) { return sqrt(x); }
  __CRT_INLINE float tanf(float x) { return tan(x); }
  __CRT_INLINE float tanhf(float x) { return tanh(x); }
#endif
__CRT_INLINE float __cdecl asinhf(float x) { return asinh(x); }
__CRT_INLINE float __cdecl acoshf(float x) { return acosh(x); }
__CRT_INLINE float __cdecl atanhf(float x) { return atanh(x); }

__CRT_INLINE long double __cdecl asinhl(long double x) { return asinh(x); }
__CRT_INLINE long double __cdecl acoshl(long double x) { return acosh(x); }
__CRT_INLINE long double __cdecl atanhl(long double x) { return atanh(x); }
__CRT_INLINE long double __cdecl asinl(long double x) { return asin(x); }
__CRT_INLINE long double __cdecl acosl(long double x) { return acos(x); }
__CRT_INLINE long double __cdecl atanl(long double x) { return atan(x); }
__CRT_INLINE long double __cdecl atan2l(long double x, long double y) { return atan2(x, y); }
__CRT_INLINE long double __cdecl copysignl(long double x, long double y) { return copysign(x, y); }
__CRT_INLINE long double __cdecl ceill(long double x) { return ceil(x); }
__CRT_INLINE long double __cdecl coshl(long double x) { return cosh(x); }
__CRT_INLINE long double __cdecl cosl(long double x) { return cos(x); }
__CRT_INLINE long double __cdecl expl(long double x) { return exp(x); }
__CRT_INLINE long double __cdecl floorl(long double x) { return floor(x); }
__CRT_INLINE long double __cdecl fmodl(long double x, long double y) { return fmod(x, y); }
__CRT_INLINE long double __cdecl hypotl(long double x, long double y) { return hypot(x, y); }
__CRT_INLINE long double __cdecl logl(long double x) { return log(x); }
__CRT_INLINE long double __cdecl logbl(long double x) { return logb(x); }
__CRT_INLINE long double __cdecl log10l(long double x) { return log10(x); }
__CRT_INLINE long double __cdecl modfl(long double x, long double* y) { double y1 = *y; x = modf(x, &y1); *y = y1; return x; }
__CRT_INLINE long double __cdecl powl(long double x, long double y) { return pow(x, y); }
__CRT_INLINE long double __cdecl sinhl(long double x) { return sinh(x); }
__CRT_INLINE long double __cdecl sinl(long double x) { return sin(x); }
__CRT_INLINE long double __cdecl sqrtl(long double x) { return sqrt(x); }
__CRT_INLINE long double __cdecl tanhl(long double x) { return tanh(x); }
__CRT_INLINE long double __cdecl tanl(long double x) { return tan(x); }

/* Following are accurate, but much shorter implementations than MUSL lib. */

__CRT_INLINE double __cdecl log1p(double x) {
  double u = 1.0 + x;
  return u == 1.0 ? x : log(u)*(x / (u - 1.0));
}
__CRT_INLINE float __cdecl log1pf(float x) {
  float u = 1.0f + x;
  return u == 1.0f ? x : logf(u)*(x / (u - 1.0f));
}
__CRT_INLINE long double __cdecl log1pl(long double x) {
  return log1p(x);
}


__CRT_INLINE double __cdecl expm1(double x) {
  if (x > 0.0024 || x < -0.0024) return exp(x) - 1.0;
  return x*(1.0 + 0.5*x*(1.0 + (1/3.0)*x*(1.0 + 0.25*x*(1.0 + 0.2*x))));
}
__CRT_INLINE float __cdecl expm1f(float x) {
  if (x > 0.085f || x < -0.085f) return expf(x) - 1.0f;
  return x*(1.0f + 0.5f*x*(1.0f + (1/3.0f)*x*(1.0f + 0.25f*x)));
}
__CRT_INLINE long double __cdecl expm1l(long double x) {
  return expm1(x);
}


__CRT_INLINE double __cdecl cbrt(double x) {
  return x < 0.0 ? -pow(-x, 1/3.0) : pow(x, 1/3.0);
}
__CRT_INLINE float __cdecl cbrtf(float x) {
  return x < 0.0f ? -pow(-x, 1/3.0) : pow(x, 1/3.0);
}
__CRT_INLINE long double __cdecl cbrtl(long double x) {
  return cbrt(x);
}


__CRT_INLINE double __cdecl log2(double x) {
  return log(x) * 1.442695040888963407;
}
__CRT_INLINE float __cdecl log2f(float x) {
  return log(x) * 1.442695040888963407;
}
__CRT_INLINE long double __cdecl log2l(long double x) {
  return log(x) * 1.442695040888963407;
}


__CRT_INLINE double __cdecl exp2(double x) {
  return exp(x * 0.693147180559945309);
}
__CRT_INLINE float __cdecl exp2f(float x) {
  return exp(x * 0.693147180559945309);
}
__CRT_INLINE long double __cdecl exp2l(long double x) {
  return exp(x * 0.693147180559945309);
}


__CRT_INLINE int __cdecl ilogb(double x) {
  return (int) logb(x);
}
__CRT_INLINE int __cdecl ilogbf(float x) {
  return (int) logbf(x);
}
__CRT_INLINE int __cdecl ilogbl(long double x) {
  return (int) logb(x);
}


__CRT_INLINE double __cdecl fdim(double x, double y) {
  if (isnan(x) || isnan(y)) return NAN;
  return x > y ? x - y : 0;
}
__CRT_INLINE float __cdecl fdimf(float x, float y) {
  if (isnan(x) || isnan(y)) return NAN;
  return x > y ? x - y : 0;
}
__CRT_INLINE long double __cdecl fdiml(long double x, long double y) {
  if (isnan(x) || isnan(y)) return NAN;
  return x > y ? x - y : 0;
}


/* tgamma and lgamma: Lanczos approximation
 * https://rosettacode.org/wiki/Gamma_function
 * https://www.johndcook.com/blog/cpp_gamma
 */

__CRT_INLINE double __cdecl tgamma(double x) {
  double m = 1.0, t = 3.14159265358979323;
  if (x == floor(x)) {
    if (x == 0) return INFINITY;
    if (x < 0) return NAN;
    if (x < 26) { for (double k = 2; k < x; ++k) m *= k; return m; }
  }
  if (x < 0.5)
    return t / (sin(t*x)*tgamma(1.0 - x));
  if (x > 12.0)
    return exp(lgamma(x));

  static const double c[8] = {676.5203681218851, -1259.1392167224028,
                              771.32342877765313, -176.61502916214059,
                              12.507343278686905, -0.13857109526572012,
                              9.9843695780195716e-6, 1.5056327351493116e-7};
  m = 0.99999999999980993, t = x + 6.5; /* x-1+8-.5 */
  for (int k = 0; k < 8; ++k) m += c[k] / (x + k);
  return 2.50662827463100050 * pow(t, x - 0.5)*exp(-t)*m; /* C=sqrt(2pi) */
}


__CRT_INLINE double __cdecl lgamma(double x) {
  if (x < 12.0) {
    if (x <= 0.0 && x == floor(x)) return INFINITY;
    x = tgamma(x);
    return log(x < 0.0 ? -x : x);
  }
  static const double c[7] = {1.0/12.0, -1.0/360.0, 1.0/1260.0, -1.0/1680.0,
                              1.0/1188.0, -691.0/360360.0, 1.0/156.0};
  double m = -3617.0/122400.0, t = 1.0 / (x*x);
  for (int k = 6; k >= 0; --k) m = m*t + c[k];
  return (x - 0.5)*log(x) - x + 0.918938533204672742 + m / x; /* C=log(2pi)/2 */
}

__CRT_INLINE float __cdecl tgammaf(float x) {
  return tgamma(x);
}
__CRT_INLINE float __cdecl lgammaf(float x) {
  return lgamma(x);
}
__CRT_INLINE long double __cdecl tgammal(long double x) {
  return tgamma(x);
}
__CRT_INLINE long double __cdecl lgammal(long double x) {
  return lgamma(x);
}

#endif /* _TCC_LIBM_H_ */
