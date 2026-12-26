#ifndef _STDCKDINT_H
#define _STDCKDINT_H

/* ISO C23 checked integer arithmetic */

#define __STDC_VERSION_STDCKDINT_H__ 202311L

/* store the 65-bit number +-(carry:mag) in the result type, return true if it
   does not fit */
static __inline__ _Bool __ckd_store(void *__r, int __size, int __sign,
    int __neg, int __carry, unsigned long long __mag)
{
    unsigned long long __v = __neg ? -__mag : __mag;
    unsigned long long __max = ~0ULL >> (64 - __size * 8 + __sign);

    if (__size == 1)
        *(unsigned char *)__r = __v;
    else if (__size == 2)
        *(unsigned short *)__r = __v;
    else if (__size == 4)
        *(unsigned int *)__r = __v;
    else
        *(unsigned long long *)__r = __v;
    if (__neg)
        __max = __sign ? __max + 1 : 0;
    return __carry || __mag > __max;
}

static __inline__ _Bool __ckd_add(void *__r, int __size, int __sign,
    unsigned long long __a, int __an, unsigned long long __b, int __bn)
{
    __an = __an && (long long)__a < 0;
    __bn = __bn && (long long)__b < 0;
    if (__an)
        __a = -__a;
    if (__bn)
        __b = -__b;
    if (__an == __bn)
        return __ckd_store(__r, __size, __sign, __an, __a + __b < __a, __a + __b);
    if (__a >= __b)
        return __ckd_store(__r, __size, __sign, __an, 0, __a - __b);
    return __ckd_store(__r, __size, __sign, __bn, 0, __b - __a);
}

static __inline__ _Bool __ckd_sub(void *__r, int __size, int __sign,
    unsigned long long __a, int __an, unsigned long long __b, int __bn)
{
    __an = __an && (long long)__a < 0;
    __bn = !(__bn && (long long)__b < 0); /* sign of -b */
    if (__an)
        __a = -__a;
    if (!__bn)
        __b = -__b;
    if (__an == __bn)
        return __ckd_store(__r, __size, __sign, __an, __a + __b < __a, __a + __b);
    if (__a >= __b)
        return __ckd_store(__r, __size, __sign, __an, 0, __a - __b);
    return __ckd_store(__r, __size, __sign, __bn, 0, __b - __a);
}

static __inline__ _Bool __ckd_mul(void *__r, int __size, int __sign,
    unsigned long long __a, int __an, unsigned long long __b, int __bn)
{
    __an = __an && (long long)__a < 0;
    __bn = __bn && (long long)__b < 0;
    if (__an)
        __a = -__a;
    if (__bn)
        __b = -__b;
    return __ckd_store(__r, __size, __sign, __an != __bn,
                       __a && __b > ~0ULL / __a, __a * __b);
}

#define __ckd_signed(x) ((__typeof__(x))-1 < (__typeof__(x))1)
#define __ckd_op(f, r, a, b) \
    f((r), sizeof *(r), __ckd_signed(*(r)), \
      (a), __ckd_signed((a) + 0), (b), __ckd_signed((b) + 0))

#define ckd_add(r, a, b) __ckd_op(__ckd_add, r, a, b)
#define ckd_sub(r, a, b) __ckd_op(__ckd_sub, r, a, b)
#define ckd_mul(r, a, b) __ckd_op(__ckd_mul, r, a, b)

#endif /* _STDCKDINT_H */
