/*  tccdefs.h

    Nothing is defined before this file except target machine, target os
    and the few things related to option settings in tccpp.c:tcc_predefs().

    This file is either included at runtime as is, or converted and
    included as C-strings at compile-time (depending on CONFIG_TCC_PREDEFS).

    Note that line indent matters:

    - in lines starting at column 1, platform macros are replaced by
      corresponding TCC target compile-time macros.  See conftest.c for
      the list of platform macros supported in lines starting at column 1.

    - only lines indented >= 4 are actually included into the executable,
      check tccdefs_.h.
*/

#if __SIZEOF_LONG__ == 4
    /* 64bit Windows. */
    #define __SIZE_TYPE__ unsigned long long
    #define __PTRDIFF_TYPE__ long long
    #define __LLP64__ 1
    #define __INT64_TYPE__ long long
#else
    /* Other 64bit systems. */
    #define __SIZE_TYPE__ unsigned long
    #define __PTRDIFF_TYPE__ long
    #define __LP64__ 1
# if defined __linux__
    #define __INT64_TYPE__ long
# else /* APPLE */
    #define __INT64_TYPE__ long long
# endif
#endif
    #define __SIZEOF_INT__ 4
    #define __INT_MAX__ 0x7fffffff
#if __SIZEOF_LONG__ == 4
    #define __LONG_MAX__ 0x7fffffffL
#else
    #define __LONG_MAX__ 0x7fffffffffffffffL
#endif
    #define __SIZEOF_LONG_LONG__ 8
    #define __LONG_LONG_MAX__ 0x7fffffffffffffffLL
    #define __CHAR_BIT__ 8
    #define __BITINT_MAXWIDTH__ 64
    #define __ATOMIC_RELAXED 0
    #define __ATOMIC_CONSUME 1
    #define __ATOMIC_ACQUIRE 2
    #define __ATOMIC_RELEASE 3
    #define __ATOMIC_ACQ_REL 4
    #define __ATOMIC_SEQ_CST 5
    #define __CHAR16_TYPE__ unsigned short
    #define __CHAR32_TYPE__ unsigned int
    #define __STDC_UTF_16__ 1
    #define __STDC_UTF_32__ 1
    #define __ORDER_LITTLE_ENDIAN__ 1234
    #define __ORDER_BIG_ENDIAN__ 4321
    #define __ORDER_PDP_ENDIAN__ 3412
    #define __BYTE_ORDER__ __ORDER_LITTLE_ENDIAN__
#if defined _WIN32
    #define __WCHAR_TYPE__ unsigned short
    #define __WINT_TYPE__ unsigned short
#elif defined __linux__
    #define __WCHAR_TYPE__ int
    #define __WINT_TYPE__ unsigned int
#else
    #define __WCHAR_TYPE__ int
    #define __WINT_TYPE__ int
#endif

    #if __STDC_VERSION__ >= 201112L
    # define __STDC_NO_COMPLEX__ 1
    # define __STDC_NO_THREADS__ 1
#if !defined _WIN32
    # define __STDC_UTF_16__ 1
    # define __STDC_UTF_32__ 1
#endif
    #endif

#if defined _WIN32
    #define __declspec(x) __attribute((x))
    #define __cdecl
    /* keep programs from removing it for compilers other than gcc */
    #define __attribute__ __attribute__

#elif defined __APPLE__
    /* tested by TargetConditionals.h */
    #define __has_extension(x) 0
    /* emulate APPLE-GCC to make libc's headerfiles compile: */
    #define __GNUC__ 4   /* darwin emits warning on GCC<4 */
    #define __APPLE_CC__ 1 /* for <TargetConditionals.h> */
    #define __LITTLE_ENDIAN__ 1
    #define _DONT_USE_CTYPE_INLINE_ 1
    /* used by math.h */
    #define __FINITE_MATH_ONLY__ 0
    #define __FLT_MIN__ 1.17549435e-38F
    #define __DBL_MIN__ 2.2250738585072014e-308
    #define __LDBL_MIN__ 2.2250738585072014e-308L
    #define _FORTIFY_SOURCE 0
    //#define __has_builtin(x) 0
    #define _Float16 short unsigned int /* fake type just for size & alignment (macOS Sequoia) */
    #define __private_extern__ extern __attribute__((visibility("hidden")))

#elif defined __ANDROID__
    #define  BIONIC_IOCTL_NO_SIGNEDNESS_OVERLOAD

#else
    /* Linux */

#endif

    /* Some derived integer types needed to get stdint.h to compile correctly on some platforms */
    #define __UINTPTR_TYPE__ unsigned __PTRDIFF_TYPE__
    #define __INTPTR_TYPE__ __PTRDIFF_TYPE__
    #define __INT32_TYPE__ int

#if !defined _WIN32
    /* glibc defines. We do not support __USER_NAME_PREFIX__ */
    #define __REDIRECT(name, proto, alias) name proto __asm__ (#alias)
    #define __REDIRECT_NTH(name, proto, alias) name proto __asm__ (#alias) __THROW
    #define __REDIRECT_NTHNL(name, proto, alias) name proto __asm__ (#alias) __THROWNL
#endif

    /* not implemented */
    #define  __PRETTY_FUNCTION__ __FUNCTION__
    #define __has_feature(x) 0
    #define __has_attribute(x) 0 /* see macro_subst_tok() */
    /* C23 Keywords */
    #define _Nonnull
    #define _Nullable
    #define _Nullable_result
    #define _Null_unspecified

    /* skip __builtin... with -E */
    #ifndef __TCC_PP__

    #define __builtin_offsetof(type, field) ((__SIZE_TYPE__)&((type*)0)->field)
    #define __builtin_extract_return_addr(x) x
#if !defined __linux__ && !defined _WIN32
    /* used by math.h */
    #define __builtin_huge_val() 1e500
    #define __builtin_huge_valf() 1e50f
    #define __builtin_huge_vall() 1e5000L
# if defined __APPLE__
    #define __builtin_inf() 1e500
    #define __builtin_inff() 1e50f
    #define __builtin_infl() 1e5000L
    #define __builtin_nanf(ignored_string) (0.0F/0.0F)
    /* used by floats.h to implement FLT_ROUNDS C99 macro. 1 == to nearest */
    #define __builtin_flt_rounds() 1
    /* used by _fd_def.h */
    #define __builtin_bzero(p, ignored_size) bzero(p, sizeof(*(p)))
# else
    #define __builtin_nanf(ignored_string) (0.0F/0.0F)
# endif
#endif

    /* GCC's __uint128_t appears in some Linux/OSX header files.
       Just make it some type with same size and alignment. */
    struct __uint128__ { char x[16]; } __attribute((__aligned__(16)));
    #define __int128_t struct __uint128__
    #define __uint128_t struct __uint128__

    /* __builtin_va_list */
#if defined __x86_64__
#if !defined _WIN32
    /* GCC compatible definition of va_list. */
    /* This should be in sync with the declaration in our lib/va_list.c */
    typedef struct {
        unsigned gp_offset, fp_offset;
        union {
            unsigned overflow_offset;
            char *overflow_arg_area;
        };
        char *reg_save_area;
    } __builtin_va_list[1];

    void *__va_arg(__builtin_va_list ap, int arg_type, int size, int align);
    #define __builtin_va_start(ap, last) \
       (*(ap) = *(__builtin_va_list)((char*)__builtin_frame_address(0) - 24))
    #define __builtin_va_arg(ap, t)   \
       (*(t *)(__va_arg(ap, __builtin_va_arg_types(t), sizeof(t), __alignof__(t))))
    #define __builtin_va_copy(dest, src) (*(dest) = *(src))

#else /* _WIN64 */
    typedef char *__builtin_va_list;
    #define __builtin_va_arg(ap, t) ((sizeof(t) > 8 || (sizeof(t) & (sizeof(t) - 1))) \
        ? **(t **)((ap += 8) - 8) : *(t  *)((ap += 8) - 8))
#endif

#elif defined __aarch64__
#ifdef _WIN32
    typedef char *__builtin_va_list;
#else
    typedef struct {
        void *__stack;
    } __builtin_va_list;
#endif

#endif
    #define __builtin_va_end(ap) (void)(ap)
    #ifndef __builtin_va_copy
    # define __builtin_va_copy(dest, src) (dest) = (src)
    #endif

    /* TCC BBUILTIN AND BOUNDS ALIASES */
    #ifdef __leading_underscore
    # define __RENAME(X) __asm__("_"X)
    #else
    # define __RENAME(X) __asm__(X)
    #endif

    #ifdef __TCC_BCHECK__
    # define __BUILTINBC(ret,name,params) ret __builtin_##name params __RENAME("__bound_"#name);
    # define __BOUND(ret,name,params) ret name params __RENAME("__bound_"#name);
    #else
    # define __BUILTINBC(ret,name,params) ret __builtin_##name params __RENAME(#name);
    # define __BOUND(ret,name,params)
    #endif
    #define __BOTH(ret,name,params) __BUILTINBC(ret,name,params)__BOUND(ret,name,params)
    #define __BUILTIN(ret,name,params) ret __builtin_##name params __RENAME(#name);

    __BOTH(void*, memcpy, (void *, const void*, __SIZE_TYPE__))
    __BOTH(void*, memmove, (void *, const void*, __SIZE_TYPE__))
    __BOTH(void*, memset, (void *, int, __SIZE_TYPE__))
    __BOTH(int, memcmp, (const void *, const void*, __SIZE_TYPE__))
    __BOTH(__SIZE_TYPE__, strlen, (const char *))
    __BOTH(char*, strcpy, (char *, const char *))
    __BOTH(char*, strncpy, (char *, const char*, __SIZE_TYPE__))
    __BOTH(int, strcmp, (const char*, const char*))
    __BOTH(int, strncmp, (const char*, const char*, __SIZE_TYPE__))
    __BOTH(char*, strcat, (char*, const char*))
    __BOTH(char*, strncat, (char*, const char*, __SIZE_TYPE__))
    __BOTH(char*, strchr, (const char*, int))
    __BOTH(char*, strrchr, (const char*, int))
    __BOTH(char*, strdup, (const char*))

#if defined __linux__ || defined __APPLE__ // HAVE MALLOC_REDIR
    #define __MAYBE_REDIR __BUILTIN
#else
    #define __MAYBE_REDIR __BOTH
#endif
    __MAYBE_REDIR(void*, malloc, (__SIZE_TYPE__))
    __MAYBE_REDIR(void*, realloc, (void *, __SIZE_TYPE__))
    __MAYBE_REDIR(void*, calloc, (__SIZE_TYPE__, __SIZE_TYPE__))
    __MAYBE_REDIR(void*, memalign, (__SIZE_TYPE__, __SIZE_TYPE__))
    __MAYBE_REDIR(void, free, (void*))
    __BOTH(void*, alloca, (__SIZE_TYPE__))
    void *alloca(__SIZE_TYPE__);
    __BUILTIN(void, abort, (void))
#if defined __APPLE__ /* used by math.h */
    __BUILTIN(float, fabsf, (float))
    __BUILTIN(double, fabs, (double))
    __BUILTIN(long double, fabsl, (long double))
#endif
    __BOUND(void, longjmp, ())
#if !defined _WIN32
    __BOUND(void*, mmap, ())
    __BOUND(int, munmap, ())
#endif
    void __atomic_thread_fence(int) __RENAME("atomic_thread_fence");
    void __atomic_signal_fence(int) __RENAME("atomic_signal_fence");
    _Bool __atomic_test_and_set(volatile void *, int) __RENAME("atomic_flag_test_and_set_explicit");
    void __atomic_clear(volatile void *, int) __RENAME("atomic_flag_clear_explicit");
    #define __sync_lock_test_and_set(p, v) __atomic_exchange_n((p), (v), __ATOMIC_ACQUIRE)
    #define __sync_lock_release(p) __atomic_store_n((p), 0, __ATOMIC_RELEASE)
    #define __sync_synchronize() __atomic_thread_fence(__ATOMIC_SEQ_CST)
    #define __sync_bool_compare_and_swap(p, o, n) \
        ({ __typeof__(*(p)) __tcc_o = (o); \
           __atomic_compare_exchange_n((p), &__tcc_o, (n), 0, \
                                       __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); })
    #define __sync_val_compare_and_swap(p, o, n) \
        ({ __typeof__(*(p)) __tcc_o = (o); \
           __atomic_compare_exchange_n((p), &__tcc_o, (n), 0, \
                                       __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); \
           __tcc_o; })
    #define __sync_fetch_and_add(p, v) __atomic_fetch_add((p), (v), __ATOMIC_SEQ_CST)
    #define __sync_fetch_and_sub(p, v) __atomic_fetch_sub((p), (v), __ATOMIC_SEQ_CST)
    #define __sync_fetch_and_and(p, v) __atomic_fetch_and((p), (v), __ATOMIC_SEQ_CST)
    #define __sync_fetch_and_or(p, v) __atomic_fetch_or((p), (v), __ATOMIC_SEQ_CST)
    #define __sync_fetch_and_xor(p, v) __atomic_fetch_xor((p), (v), __ATOMIC_SEQ_CST)
    #define __sync_add_and_fetch(p, v) __atomic_add_fetch((p), (v), __ATOMIC_SEQ_CST)
    #define __sync_sub_and_fetch(p, v) __atomic_sub_fetch((p), (v), __ATOMIC_SEQ_CST)
    #define __sync_and_and_fetch(p, v) __atomic_and_fetch((p), (v), __ATOMIC_SEQ_CST)
    #define __sync_or_and_fetch(p, v) __atomic_or_fetch((p), (v), __ATOMIC_SEQ_CST)
    #define __sync_xor_and_fetch(p, v) __atomic_xor_fetch((p), (v), __ATOMIC_SEQ_CST)
    #define __sync_nand_and_fetch(p, v) __atomic_nand_fetch((p), (v), __ATOMIC_SEQ_CST)
    #define __sync_fetch_and_nand(p, v) __atomic_fetch_nand((p), (v), __ATOMIC_SEQ_CST)
    #undef __BUILTINBC
    #undef __BUILTIN
    #undef __BOUND
    #undef __BOTH
    #undef __MAYBE_REDIR
    #undef __RENAME

    #define __BUILTIN_EXTERN(name,u) 		\
        int __builtin_##name(u int);		\
        int __builtin_##name##l(u long);	\
        int __builtin_##name##ll(u long long);
    __BUILTIN_EXTERN(ffs,)
    __BUILTIN_EXTERN(clz, unsigned)
    __BUILTIN_EXTERN(ctz, unsigned)
    __BUILTIN_EXTERN(clrsb,)
    __BUILTIN_EXTERN(popcount, unsigned)
    __BUILTIN_EXTERN(parity, unsigned)
    #undef __BUILTIN_EXTERN
    unsigned short __builtin_bswap16(unsigned short);
    unsigned int __builtin_bswap32(unsigned int);
    unsigned long long __builtin_bswap64(unsigned long long);
    #define __builtin_assume_aligned(p, ...) ((void*)(p))
    _Bool __ckd_addsub(int, void *, int, int, unsigned long long, int, unsigned long long, int);
    _Bool __ckd_mul1(int, void *, int, int, unsigned long long, int, unsigned long long, int);
    #define __ckd_signed(x) ((__typeof__(x))-1 < (__typeof__(x))1)
    #define __ckd_op(f, sub, r, a, b) \
        f(sub, (r), sizeof *(r), __ckd_signed(*(r)), \
          (a), __ckd_signed((a) + 0), (b), __ckd_signed((b) + 0))
    #define __builtin_add_overflow(a, b, r) __ckd_op(__ckd_addsub, 0, r, a, b)
    #define __builtin_sub_overflow(a, b, r) __ckd_op(__ckd_addsub, 1, r, a, b)
    #define __builtin_mul_overflow(a, b, r) __ckd_op(__ckd_mul1, 0, r, a, b)
    /* no prefetch, but evaluate the arguments */
    #define __builtin_prefetch(...) ((void)(__VA_ARGS__))
#if defined __x86_64__
    #define __builtin_trap() ({ __asm__(".byte 0x0f, 0x0b"); __builtin_unreachable(); }) /* ud2 */
#elif defined __aarch64__
    #define __builtin_trap() ({ __asm__(".int 0xd4200020"); __builtin_unreachable(); }) /* brk #1 */
#endif

    #endif /* ndef __TCC_PP__ */
