#ifndef _STDBIT_H
#define _STDBIT_H

/* ISO C23 bit and byte utilities */

#define __STDC_VERSION_STDBIT_H__ 202311L

#define __STDC_ENDIAN_LITTLE__ 1234
#define __STDC_ENDIAN_BIG__ 4321
#define __STDC_ENDIAN_NATIVE__ __STDC_ENDIAN_LITTLE__

static __inline__ unsigned int __stdc_popcount(unsigned long long x)
{
    x -= x >> 1 & 0x5555555555555555ULL;
    x = (x & 0x3333333333333333ULL) + (x >> 2 & 0x3333333333333333ULL);
    x = (x + (x >> 4)) & 0x0f0f0f0f0f0f0f0fULL;
    return x * 0x0101010101010101ULL >> 56;
}

/* 'w' is the width of the type, also the result for zero */
static __inline__ unsigned int __stdc_clz(unsigned long long x, unsigned int w)
{
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    x |= x >> 32;
    return w - __stdc_popcount(x);
}

static __inline__ unsigned int __stdc_ctz(unsigned long long x, unsigned int w)
{
    return x ? __stdc_popcount(~x & (x - 1)) : w;
}

/* define a function for each type: __v is the value, __n the inverted value,
   __w the width of the type */
#define __STDC_BIT1(f, R, T, expr) \
static __inline__ R f(T __x) \
{ \
    unsigned long long __v = __x, __n = (T)~__x; \
    unsigned int __w = sizeof(T) * 8; \
    return expr; \
}
#define __STDC_BIT(f, R, expr) \
    __STDC_BIT1(f##_uc, R(unsigned char), unsigned char, expr) \
    __STDC_BIT1(f##_us, R(unsigned short), unsigned short, expr) \
    __STDC_BIT1(f##_ui, R(unsigned int), unsigned int, expr) \
    __STDC_BIT1(f##_ul, R(unsigned long), unsigned long, expr) \
    __STDC_BIT1(f##_ull, R(unsigned long long), unsigned long long, expr)
#define __STDC_UI(T) unsigned int
#define __STDC_BOOL(T) _Bool
#define __STDC_SAME(T) T

__STDC_BIT(stdc_leading_zeros, __STDC_UI, __stdc_clz(__v, __w))
__STDC_BIT(stdc_leading_ones, __STDC_UI, __stdc_clz(__n, __w))
__STDC_BIT(stdc_trailing_zeros, __STDC_UI, __stdc_ctz(__v, __w))
__STDC_BIT(stdc_trailing_ones, __STDC_UI, __stdc_ctz(__n, __w))
__STDC_BIT(stdc_first_leading_zero, __STDC_UI, __n ? __stdc_clz(__n, __w) + 1 : 0)
__STDC_BIT(stdc_first_leading_one, __STDC_UI, __v ? __stdc_clz(__v, __w) + 1 : 0)
__STDC_BIT(stdc_first_trailing_zero, __STDC_UI, __n ? __stdc_ctz(__n, __w) + 1 : 0)
__STDC_BIT(stdc_first_trailing_one, __STDC_UI, __v ? __stdc_ctz(__v, __w) + 1 : 0)
__STDC_BIT(stdc_count_zeros, __STDC_UI, __stdc_popcount(__n))
__STDC_BIT(stdc_count_ones, __STDC_UI, __stdc_popcount(__v))
__STDC_BIT(stdc_has_single_bit, __STDC_BOOL, __stdc_popcount(__v) == 1)
__STDC_BIT(stdc_bit_width, __STDC_UI, __w - __stdc_clz(__v, __w))
__STDC_BIT(stdc_bit_floor, __STDC_SAME, __v ? 1ULL << (__w - 1 - __stdc_clz(__v, __w)) : 0)
__STDC_BIT(stdc_bit_ceil, __STDC_SAME, __v <= 1 ? 1 : __v > 1ULL << (__w - 1) ? 0 \
    : 1ULL << (__w - __stdc_clz(__v - 1, __w)))

#define __stdc_bit(f, x) _Generic((x), \
    unsigned char: f##_uc, \
    unsigned short: f##_us, \
    unsigned int: f##_ui, \
    unsigned long: f##_ul, \
    unsigned long long: f##_ull)(x)

#define stdc_leading_zeros(x) __stdc_bit(stdc_leading_zeros, x)
#define stdc_leading_ones(x) __stdc_bit(stdc_leading_ones, x)
#define stdc_trailing_zeros(x) __stdc_bit(stdc_trailing_zeros, x)
#define stdc_trailing_ones(x) __stdc_bit(stdc_trailing_ones, x)
#define stdc_first_leading_zero(x) __stdc_bit(stdc_first_leading_zero, x)
#define stdc_first_leading_one(x) __stdc_bit(stdc_first_leading_one, x)
#define stdc_first_trailing_zero(x) __stdc_bit(stdc_first_trailing_zero, x)
#define stdc_first_trailing_one(x) __stdc_bit(stdc_first_trailing_one, x)
#define stdc_count_zeros(x) __stdc_bit(stdc_count_zeros, x)
#define stdc_count_ones(x) __stdc_bit(stdc_count_ones, x)
#define stdc_has_single_bit(x) __stdc_bit(stdc_has_single_bit, x)
#define stdc_bit_width(x) __stdc_bit(stdc_bit_width, x)
#define stdc_bit_floor(x) __stdc_bit(stdc_bit_floor, x)
#define stdc_bit_ceil(x) __stdc_bit(stdc_bit_ceil, x)

#endif /* _STDBIT_H */
