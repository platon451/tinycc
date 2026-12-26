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

static __inline__ unsigned int stdc_leading_zeros_uc(unsigned char x)
{
    return __stdc_clz(x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_leading_zeros_us(unsigned short x)
{
    return __stdc_clz(x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_leading_zeros_ui(unsigned int x)
{
    return __stdc_clz(x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_leading_zeros_ul(unsigned long x)
{
    return __stdc_clz(x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_leading_zeros_ull(unsigned long long x)
{
    return __stdc_clz(x, (unsigned)sizeof x * 8);
}

#define stdc_leading_zeros(x) _Generic((x), \
    unsigned char: stdc_leading_zeros_uc, \
    unsigned short: stdc_leading_zeros_us, \
    unsigned int: stdc_leading_zeros_ui, \
    unsigned long: stdc_leading_zeros_ul, \
    unsigned long long: stdc_leading_zeros_ull)(x)

static __inline__ unsigned int stdc_leading_ones_uc(unsigned char x)
{
    return __stdc_clz((unsigned char)~x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_leading_ones_us(unsigned short x)
{
    return __stdc_clz((unsigned short)~x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_leading_ones_ui(unsigned int x)
{
    return __stdc_clz((unsigned int)~x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_leading_ones_ul(unsigned long x)
{
    return __stdc_clz((unsigned long)~x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_leading_ones_ull(unsigned long long x)
{
    return __stdc_clz((unsigned long long)~x, (unsigned)sizeof x * 8);
}

#define stdc_leading_ones(x) _Generic((x), \
    unsigned char: stdc_leading_ones_uc, \
    unsigned short: stdc_leading_ones_us, \
    unsigned int: stdc_leading_ones_ui, \
    unsigned long: stdc_leading_ones_ul, \
    unsigned long long: stdc_leading_ones_ull)(x)

static __inline__ unsigned int stdc_trailing_zeros_uc(unsigned char x)
{
    return __stdc_ctz(x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_trailing_zeros_us(unsigned short x)
{
    return __stdc_ctz(x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_trailing_zeros_ui(unsigned int x)
{
    return __stdc_ctz(x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_trailing_zeros_ul(unsigned long x)
{
    return __stdc_ctz(x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_trailing_zeros_ull(unsigned long long x)
{
    return __stdc_ctz(x, (unsigned)sizeof x * 8);
}

#define stdc_trailing_zeros(x) _Generic((x), \
    unsigned char: stdc_trailing_zeros_uc, \
    unsigned short: stdc_trailing_zeros_us, \
    unsigned int: stdc_trailing_zeros_ui, \
    unsigned long: stdc_trailing_zeros_ul, \
    unsigned long long: stdc_trailing_zeros_ull)(x)

static __inline__ unsigned int stdc_trailing_ones_uc(unsigned char x)
{
    return __stdc_ctz((unsigned char)~x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_trailing_ones_us(unsigned short x)
{
    return __stdc_ctz((unsigned short)~x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_trailing_ones_ui(unsigned int x)
{
    return __stdc_ctz((unsigned int)~x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_trailing_ones_ul(unsigned long x)
{
    return __stdc_ctz((unsigned long)~x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_trailing_ones_ull(unsigned long long x)
{
    return __stdc_ctz((unsigned long long)~x, (unsigned)sizeof x * 8);
}

#define stdc_trailing_ones(x) _Generic((x), \
    unsigned char: stdc_trailing_ones_uc, \
    unsigned short: stdc_trailing_ones_us, \
    unsigned int: stdc_trailing_ones_ui, \
    unsigned long: stdc_trailing_ones_ul, \
    unsigned long long: stdc_trailing_ones_ull)(x)

static __inline__ unsigned int stdc_first_leading_zero_uc(unsigned char x)
{
    return (unsigned char)~x ? __stdc_clz((unsigned char)~x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_leading_zero_us(unsigned short x)
{
    return (unsigned short)~x ? __stdc_clz((unsigned short)~x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_leading_zero_ui(unsigned int x)
{
    return (unsigned int)~x ? __stdc_clz((unsigned int)~x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_leading_zero_ul(unsigned long x)
{
    return (unsigned long)~x ? __stdc_clz((unsigned long)~x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_leading_zero_ull(unsigned long long x)
{
    return (unsigned long long)~x ? __stdc_clz((unsigned long long)~x, (unsigned)sizeof x * 8) + 1 : 0;
}

#define stdc_first_leading_zero(x) _Generic((x), \
    unsigned char: stdc_first_leading_zero_uc, \
    unsigned short: stdc_first_leading_zero_us, \
    unsigned int: stdc_first_leading_zero_ui, \
    unsigned long: stdc_first_leading_zero_ul, \
    unsigned long long: stdc_first_leading_zero_ull)(x)

static __inline__ unsigned int stdc_first_leading_one_uc(unsigned char x)
{
    return x ? __stdc_clz(x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_leading_one_us(unsigned short x)
{
    return x ? __stdc_clz(x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_leading_one_ui(unsigned int x)
{
    return x ? __stdc_clz(x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_leading_one_ul(unsigned long x)
{
    return x ? __stdc_clz(x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_leading_one_ull(unsigned long long x)
{
    return x ? __stdc_clz(x, (unsigned)sizeof x * 8) + 1 : 0;
}

#define stdc_first_leading_one(x) _Generic((x), \
    unsigned char: stdc_first_leading_one_uc, \
    unsigned short: stdc_first_leading_one_us, \
    unsigned int: stdc_first_leading_one_ui, \
    unsigned long: stdc_first_leading_one_ul, \
    unsigned long long: stdc_first_leading_one_ull)(x)

static __inline__ unsigned int stdc_first_trailing_zero_uc(unsigned char x)
{
    return (unsigned char)~x ? __stdc_ctz((unsigned char)~x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_trailing_zero_us(unsigned short x)
{
    return (unsigned short)~x ? __stdc_ctz((unsigned short)~x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_trailing_zero_ui(unsigned int x)
{
    return (unsigned int)~x ? __stdc_ctz((unsigned int)~x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_trailing_zero_ul(unsigned long x)
{
    return (unsigned long)~x ? __stdc_ctz((unsigned long)~x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_trailing_zero_ull(unsigned long long x)
{
    return (unsigned long long)~x ? __stdc_ctz((unsigned long long)~x, (unsigned)sizeof x * 8) + 1 : 0;
}

#define stdc_first_trailing_zero(x) _Generic((x), \
    unsigned char: stdc_first_trailing_zero_uc, \
    unsigned short: stdc_first_trailing_zero_us, \
    unsigned int: stdc_first_trailing_zero_ui, \
    unsigned long: stdc_first_trailing_zero_ul, \
    unsigned long long: stdc_first_trailing_zero_ull)(x)

static __inline__ unsigned int stdc_first_trailing_one_uc(unsigned char x)
{
    return x ? __stdc_ctz(x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_trailing_one_us(unsigned short x)
{
    return x ? __stdc_ctz(x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_trailing_one_ui(unsigned int x)
{
    return x ? __stdc_ctz(x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_trailing_one_ul(unsigned long x)
{
    return x ? __stdc_ctz(x, (unsigned)sizeof x * 8) + 1 : 0;
}

static __inline__ unsigned int stdc_first_trailing_one_ull(unsigned long long x)
{
    return x ? __stdc_ctz(x, (unsigned)sizeof x * 8) + 1 : 0;
}

#define stdc_first_trailing_one(x) _Generic((x), \
    unsigned char: stdc_first_trailing_one_uc, \
    unsigned short: stdc_first_trailing_one_us, \
    unsigned int: stdc_first_trailing_one_ui, \
    unsigned long: stdc_first_trailing_one_ul, \
    unsigned long long: stdc_first_trailing_one_ull)(x)

static __inline__ unsigned int stdc_count_zeros_uc(unsigned char x)
{
    return (unsigned)sizeof x * 8 - __stdc_popcount(x);
}

static __inline__ unsigned int stdc_count_zeros_us(unsigned short x)
{
    return (unsigned)sizeof x * 8 - __stdc_popcount(x);
}

static __inline__ unsigned int stdc_count_zeros_ui(unsigned int x)
{
    return (unsigned)sizeof x * 8 - __stdc_popcount(x);
}

static __inline__ unsigned int stdc_count_zeros_ul(unsigned long x)
{
    return (unsigned)sizeof x * 8 - __stdc_popcount(x);
}

static __inline__ unsigned int stdc_count_zeros_ull(unsigned long long x)
{
    return (unsigned)sizeof x * 8 - __stdc_popcount(x);
}

#define stdc_count_zeros(x) _Generic((x), \
    unsigned char: stdc_count_zeros_uc, \
    unsigned short: stdc_count_zeros_us, \
    unsigned int: stdc_count_zeros_ui, \
    unsigned long: stdc_count_zeros_ul, \
    unsigned long long: stdc_count_zeros_ull)(x)

static __inline__ unsigned int stdc_count_ones_uc(unsigned char x)
{
    return __stdc_popcount(x);
}

static __inline__ unsigned int stdc_count_ones_us(unsigned short x)
{
    return __stdc_popcount(x);
}

static __inline__ unsigned int stdc_count_ones_ui(unsigned int x)
{
    return __stdc_popcount(x);
}

static __inline__ unsigned int stdc_count_ones_ul(unsigned long x)
{
    return __stdc_popcount(x);
}

static __inline__ unsigned int stdc_count_ones_ull(unsigned long long x)
{
    return __stdc_popcount(x);
}

#define stdc_count_ones(x) _Generic((x), \
    unsigned char: stdc_count_ones_uc, \
    unsigned short: stdc_count_ones_us, \
    unsigned int: stdc_count_ones_ui, \
    unsigned long: stdc_count_ones_ul, \
    unsigned long long: stdc_count_ones_ull)(x)

static __inline__ _Bool stdc_has_single_bit_uc(unsigned char x)
{
    return x && !(x & (x - 1));
}

static __inline__ _Bool stdc_has_single_bit_us(unsigned short x)
{
    return x && !(x & (x - 1));
}

static __inline__ _Bool stdc_has_single_bit_ui(unsigned int x)
{
    return x && !(x & (x - 1));
}

static __inline__ _Bool stdc_has_single_bit_ul(unsigned long x)
{
    return x && !(x & (x - 1));
}

static __inline__ _Bool stdc_has_single_bit_ull(unsigned long long x)
{
    return x && !(x & (x - 1));
}

#define stdc_has_single_bit(x) _Generic((x), \
    unsigned char: stdc_has_single_bit_uc, \
    unsigned short: stdc_has_single_bit_us, \
    unsigned int: stdc_has_single_bit_ui, \
    unsigned long: stdc_has_single_bit_ul, \
    unsigned long long: stdc_has_single_bit_ull)(x)

static __inline__ unsigned int stdc_bit_width_uc(unsigned char x)
{
    return (unsigned)sizeof x * 8 - __stdc_clz(x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_bit_width_us(unsigned short x)
{
    return (unsigned)sizeof x * 8 - __stdc_clz(x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_bit_width_ui(unsigned int x)
{
    return (unsigned)sizeof x * 8 - __stdc_clz(x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_bit_width_ul(unsigned long x)
{
    return (unsigned)sizeof x * 8 - __stdc_clz(x, (unsigned)sizeof x * 8);
}

static __inline__ unsigned int stdc_bit_width_ull(unsigned long long x)
{
    return (unsigned)sizeof x * 8 - __stdc_clz(x, (unsigned)sizeof x * 8);
}

#define stdc_bit_width(x) _Generic((x), \
    unsigned char: stdc_bit_width_uc, \
    unsigned short: stdc_bit_width_us, \
    unsigned int: stdc_bit_width_ui, \
    unsigned long: stdc_bit_width_ul, \
    unsigned long long: stdc_bit_width_ull)(x)

static __inline__ unsigned char stdc_bit_floor_uc(unsigned char x)
{
    return x ? (unsigned char)(1ULL << ((unsigned)sizeof x * 8 - 1 - __stdc_clz(x, (unsigned)sizeof x * 8))) : 0;
}

static __inline__ unsigned short stdc_bit_floor_us(unsigned short x)
{
    return x ? (unsigned short)(1ULL << ((unsigned)sizeof x * 8 - 1 - __stdc_clz(x, (unsigned)sizeof x * 8))) : 0;
}

static __inline__ unsigned int stdc_bit_floor_ui(unsigned int x)
{
    return x ? (unsigned int)(1ULL << ((unsigned)sizeof x * 8 - 1 - __stdc_clz(x, (unsigned)sizeof x * 8))) : 0;
}

static __inline__ unsigned long stdc_bit_floor_ul(unsigned long x)
{
    return x ? (unsigned long)(1ULL << ((unsigned)sizeof x * 8 - 1 - __stdc_clz(x, (unsigned)sizeof x * 8))) : 0;
}

static __inline__ unsigned long long stdc_bit_floor_ull(unsigned long long x)
{
    return x ? (unsigned long long)(1ULL << ((unsigned)sizeof x * 8 - 1 - __stdc_clz(x, (unsigned)sizeof x * 8))) : 0;
}

#define stdc_bit_floor(x) _Generic((x), \
    unsigned char: stdc_bit_floor_uc, \
    unsigned short: stdc_bit_floor_us, \
    unsigned int: stdc_bit_floor_ui, \
    unsigned long: stdc_bit_floor_ul, \
    unsigned long long: stdc_bit_floor_ull)(x)

static __inline__ unsigned char stdc_bit_ceil_uc(unsigned char x)
{
    return x <= 1 ? 1 : __stdc_clz(x - 1, (unsigned)sizeof x * 8) ? (unsigned char)(1ULL << ((unsigned)sizeof x * 8 - __stdc_clz(x - 1, (unsigned)sizeof x * 8))) : 0;
}

static __inline__ unsigned short stdc_bit_ceil_us(unsigned short x)
{
    return x <= 1 ? 1 : __stdc_clz(x - 1, (unsigned)sizeof x * 8) ? (unsigned short)(1ULL << ((unsigned)sizeof x * 8 - __stdc_clz(x - 1, (unsigned)sizeof x * 8))) : 0;
}

static __inline__ unsigned int stdc_bit_ceil_ui(unsigned int x)
{
    return x <= 1 ? 1 : __stdc_clz(x - 1, (unsigned)sizeof x * 8) ? (unsigned int)(1ULL << ((unsigned)sizeof x * 8 - __stdc_clz(x - 1, (unsigned)sizeof x * 8))) : 0;
}

static __inline__ unsigned long stdc_bit_ceil_ul(unsigned long x)
{
    return x <= 1 ? 1 : __stdc_clz(x - 1, (unsigned)sizeof x * 8) ? (unsigned long)(1ULL << ((unsigned)sizeof x * 8 - __stdc_clz(x - 1, (unsigned)sizeof x * 8))) : 0;
}

static __inline__ unsigned long long stdc_bit_ceil_ull(unsigned long long x)
{
    return x <= 1 ? 1 : __stdc_clz(x - 1, (unsigned)sizeof x * 8) ? (unsigned long long)(1ULL << ((unsigned)sizeof x * 8 - __stdc_clz(x - 1, (unsigned)sizeof x * 8))) : 0;
}

#define stdc_bit_ceil(x) _Generic((x), \
    unsigned char: stdc_bit_ceil_uc, \
    unsigned short: stdc_bit_ceil_us, \
    unsigned int: stdc_bit_ceil_ui, \
    unsigned long: stdc_bit_ceil_ul, \
    unsigned long long: stdc_bit_ceil_ull)(x)

#endif /* _STDBIT_H */
