/* C23, and the same names as identifiers without -std=c23 */
#if __STDC_VERSION__ >= 202311L
#include <stdio.h>
#include <limits.h>
#include <stddef.h>
#include <stdbit.h>
#include <stdckdint.h>
#include <stdbool.h>
#include <stdalign.h>
#include <assert.h>

#ifdef bool
# error bool is not a macro
#endif
#if !true || false
# error true
#endif
#ifdef NOT_DEFINED
# error ifdef
#elifdef NOT_DEFINED
# error elifdef
#elifndef NOT_DEFINED
# define ELIFNDEF_OK 1
#else
# error else
#endif
#if 1
#elifdef INT_MAX
# error elifdef after #if 1
#endif
#if 0
    1'000 skipped, u8'x'
#endif

static_assert(1);
static_assert(true, "message");
struct al { char c; alignas(16) char d; static_assert(sizeof(int) == 4); };
static_assert(alignof(struct al) == 16 && offsetof(struct al, d) == 16);

static int unnamed(int, double x, char *) { return x * 2; }
static int noargs();
static int noargs() { return 5; }

#define STR(x) #x

static int unr(int x)
{
    if (x == 1)
        return 10;
    unreachable();
}

#define CKD(op, T, a, b) do { \
    T r = 0; bool o = ckd_##op(&r, a, b); \
    printf(#op " " #T " %d %lld\n", o, (long long)r); } while (0)

int main(void)
{
    bool b = 5;
    int side = 0, r;

    printf("%d %d %d\n", b, true + true, (int)sizeof(bool));
    printf("%s %s\n", _Generic(true, bool: "bool", default: "other"),
           _Generic(false, bool: "bool", default: "other"));
    printf("%d %d %d\n", 1'000'000, 0xff'ff, 0b1'0'1);
    printf("%g %s %d\n", 1'0.2'5e0'1, STR(1'0), 'a' + 1'0);
    printf("%d %d %d\n", unnamed(1, 2.5, 0), noargs(), unr(1));
    printf("%s\n", _Generic(&noargs, int (*)(void): "void", default: "other"));
    printf("%d\n", ELIFNDEF_OK);
    printf("%d %d %d %d\n", CHAR_WIDTH, INT_WIDTH, ULLONG_WIDTH,
           LONG_WIDTH == sizeof(long) * 8);

    CKD(add, int, INT_MAX, 1);
    CKD(add, int, INT_MAX, 0);
    CKD(add, unsigned, -1, 0);
    CKD(add, unsigned, -1, 2u);
    CKD(add, long long, LLONG_MIN, -1);
    CKD(add, long long, ULLONG_MAX, LLONG_MIN);
    CKD(add, signed char, 100, 27);
    CKD(add, signed char, 100, 28);
    CKD(sub, unsigned long long, 0, 1);
    CKD(sub, long long, 0, LLONG_MIN);
    CKD(sub, long long, -1, LLONG_MIN);
    CKD(sub, int, 5u, 7u);
    CKD(mul, long long, LLONG_MIN, -1);
    CKD(mul, long long, LLONG_MIN, 1);
    CKD(mul, unsigned long long, ULLONG_MAX, 1);
    CKD(mul, unsigned long long, 1ull << 32, 1ull << 32);
    CKD(mul, short, -256, 128);
    CKD(mul, short, 256, 128);
    ckd_add(&r, side++, 1);
    printf("side %d\n", side);

    printf("%u %u %u\n", stdc_leading_zeros((unsigned char)1),
           stdc_leading_ones(0xf0000000u), stdc_leading_zeros(0ull));
    printf("%u %u %u\n", stdc_trailing_zeros(8u), stdc_trailing_ones(7ull),
           stdc_trailing_zeros((unsigned short)0));
    printf("%u %u %u %u\n", stdc_first_leading_zero((unsigned char)0xe0),
           stdc_first_leading_one(1u), stdc_first_trailing_zero(0xffffffffu),
           stdc_first_trailing_one(0x10ull));
    printf("%u %u %d %d\n", stdc_count_zeros((unsigned char)3),
           stdc_count_ones(~0ull), stdc_has_single_bit(64u),
           stdc_has_single_bit(65u));
    printf("%u %u %u\n", stdc_bit_width(0u), stdc_bit_width(255u),
           stdc_bit_width(1ull << 63));
    printf("%u %u %u %u\n", stdc_bit_floor(100u), stdc_bit_ceil(100u),
           stdc_bit_ceil(64u), stdc_bit_floor(0u));
    printf("%llu %d\n", stdc_bit_ceil((1ull << 40) + 1),
           __STDC_ENDIAN_NATIVE__ == __STDC_ENDIAN_LITTLE__);
    return 0;
}
#else
#define NUM(x) 1
int printf(const char *, ...);
int bool = 1, true = 2, false = 3;
int static_assert(int thread_local) { return thread_local; }
int main(void)
{
    int alignas = 4, alignof = 5;
    printf("%d %d\n", bool + true + false + static_assert(alignas) + alignof,
           NUM(0'a'));
    return 0;
}
#endif
