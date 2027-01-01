/* compiler intrinsics used by the Windows headers, for TinyCC */
#ifndef __INTRIN_H_
#define __INTRIN_H_

#include <_mingw.h>

#define __INTERLOCKED(T, S) \
__CRT_INLINE T _InterlockedExchange##S(T volatile *p, T v) { __atomic_exchange(p, &v, &v, 5); return v; } \
__CRT_INLINE T _InterlockedExchangeAdd##S(T volatile *p, T v) { return __atomic_fetch_add(p, v, 5); } \
__CRT_INLINE T _InterlockedAdd##S(T volatile *p, T v) { return __atomic_add_fetch(p, v, 5); } \
__CRT_INLINE T _InterlockedIncrement##S(T volatile *p) { return __atomic_add_fetch(p, 1, 5); } \
__CRT_INLINE T _InterlockedDecrement##S(T volatile *p) { return __atomic_sub_fetch(p, 1, 5); } \
__CRT_INLINE T _InterlockedAnd##S(T volatile *p, T v) { return __atomic_fetch_and(p, v, 5); } \
__CRT_INLINE T _InterlockedOr##S(T volatile *p, T v) { return __atomic_fetch_or(p, v, 5); } \
__CRT_INLINE T _InterlockedXor##S(T volatile *p, T v) { return __atomic_fetch_xor(p, v, 5); } \
__CRT_INLINE T _InterlockedCompareExchange##S(T volatile *p, T v, T c) \
{ __atomic_compare_exchange(p, &c, &v, 0, 5, 5); return c; }
__INTERLOCKED(char, 8)
__INTERLOCKED(short, 16)
__INTERLOCKED(long,)
__INTERLOCKED(long long, 64)
#undef __INTERLOCKED

#define _InterlockedExchangePointer(p, v) \
    ((void *)_InterlockedExchange64((long long volatile *)(p), (long long)(v)))
#define _InterlockedCompareExchangePointer(p, v, c) \
    ((void *)_InterlockedCompareExchange64((long long volatile *)(p), (long long)(v), (long long)(c)))

#define __BITS(T, U, S, B) \
__CRT_INLINE unsigned char _bittest##S(T const *p, T n) { return p[n / B] >> n % B & 1; } \
__CRT_INLINE unsigned char _bittestandset##S(T *p, T n) \
{ unsigned char r = _bittest##S(p, n); p[n / B] |= (U)1 << n % B; return r; } \
__CRT_INLINE unsigned char _bittestandreset##S(T *p, T n) \
{ unsigned char r = _bittest##S(p, n); p[n / B] &= ~((U)1 << n % B); return r; } \
__CRT_INLINE unsigned char _bittestandcomplement##S(T *p, T n) \
{ unsigned char r = _bittest##S(p, n); p[n / B] ^= (U)1 << n % B; return r; } \
__CRT_INLINE unsigned char _interlockedbittestandset##S(T volatile *p, T n) \
{ return _InterlockedOr##S(p + n / B, (U)1 << n % B) >> n % B & 1; } \
__CRT_INLINE unsigned char _interlockedbittestandreset##S(T volatile *p, T n) \
{ return _InterlockedAnd##S(p + n / B, ~((U)1 << n % B)) >> n % B & 1; } \
__CRT_INLINE unsigned char _interlockedbittestandcomplement##S(T volatile *p, T n) \
{ return _InterlockedXor##S(p + n / B, (U)1 << n % B) >> n % B & 1; } \
__CRT_INLINE unsigned char _BitScanForward##S(unsigned long *i, U m) \
{ return m ? *i = __builtin_ctzll(m), 1 : 0; } \
__CRT_INLINE unsigned char _BitScanReverse##S(unsigned long *i, U m) \
{ return m ? *i = 63 - __builtin_clzll(m), 1 : 0; }
__BITS(long, unsigned long,, 32)
__BITS(long long, unsigned long long, 64, 64)
#undef __BITS

#define InterlockedBitTestAndSet _interlockedbittestandset
#define InterlockedBitTestAndReset _interlockedbittestandreset
#define InterlockedBitTestAndComplement _interlockedbittestandcomplement
#define InterlockedBitTestAndSet64 _interlockedbittestandset64
#define InterlockedBitTestAndReset64 _interlockedbittestandreset64
#define InterlockedBitTestAndComplement64 _interlockedbittestandcomplement64

#define _ReadWriteBarrier() __asm__ __volatile__("" : : : "memory")
#ifdef __x86_64__
#define _mm_mfence() __asm__ __volatile__("mfence" : : : "memory")
#define _mm_lfence() __asm__ __volatile__("lfence" : : : "memory")
#define _mm_sfence() __asm__ __volatile__("sfence" : : : "memory")
#define _mm_pause() __asm__ __volatile__("rep; nop")
#define __faststorefence _mm_mfence
#define __int2c() __asm__ __volatile__("int $0x2c")

__CRT_INLINE unsigned long long __rdtsc(void)
{
    unsigned lo, hi;
    __asm__ __volatile__("rdtsc" : "=a" (lo), "=d" (hi));
    return (unsigned long long)hi << 32 | lo;
}
__CRT_INLINE unsigned long long _umul128(unsigned long long a, unsigned long long b, unsigned long long *hi)
{
    unsigned long long lo, h;
    __asm__("mulq %3" : "=a" (lo), "=d" (h) : "0" (a), "r" (b));
    *hi = h;
    return lo;
}
__CRT_INLINE long long _mul128(long long a, long long b, long long *hi)
{
    long long lo, h;
    __asm__("imulq %3" : "=a" (lo), "=d" (h) : "0" (a), "r" (b));
    *hi = h;
    return lo;
}

#define __SEGMENT(T, S, I) \
__CRT_INLINE T __readgs##S(unsigned long o) \
{ T r; __asm__ __volatile__("mov" I " %%gs:(%1),%0" : "=r" (r) : "r" ((long long)o)); return r; } \
__CRT_INLINE void __writegs##S(unsigned long o, T v) \
{ __asm__ __volatile__("mov" I " %0,%%gs:(%1)" : : "r" (v), "r" ((long long)o)); }
__SEGMENT(unsigned char, byte, "b")
__SEGMENT(unsigned short, word, "w")
__SEGMENT(unsigned long, dword, "l")
__SEGMENT(unsigned long long, qword, "q")
#undef __SEGMENT
#else
#define __prefetch(p)
#define __faststorefence() __asm__ __volatile__("dmb ish" : : : "memory")
#endif

#endif
