/* A __need_X macro selects only that part, as in gcc; without one, all of it. */
#if !defined _STDDEF_H && !defined __need_size_t && !defined __need_ptrdiff_t \
    && !defined __need_wchar_t && !defined __need_NULL && !defined __need_offsetof \
    && !defined __need_wint_t
#define _STDDEF_H

typedef __SIZE_TYPE__ size_t;
typedef __PTRDIFF_TYPE__ ssize_t;
typedef __WCHAR_TYPE__ wchar_t;
typedef __PTRDIFF_TYPE__ ptrdiff_t;
#if defined _WIN32 /* the mingw headers expect these here */
typedef __PTRDIFF_TYPE__ intptr_t;
typedef __SIZE_TYPE__ uintptr_t;
#endif

#if __STDC_VERSION__ >= 201112L
typedef union { long long __ll; long double __ld; } max_align_t;
#endif

#if __STDC_VERSION__ >= 202311L
#define unreachable() __builtin_unreachable()
typedef __typeof__(nullptr) nullptr_t;
#endif

#ifndef NULL
#define NULL ((void*)0)
#endif

#undef offsetof
#define offsetof(type, field) __builtin_offsetof(type, field)

void *alloca(size_t size);

#endif

#if defined __need_size_t
typedef __SIZE_TYPE__ size_t;
#undef __need_size_t
#endif

#if defined __need_ptrdiff_t
typedef __PTRDIFF_TYPE__ ptrdiff_t;
#undef __need_ptrdiff_t
#endif

#if defined __need_wchar_t
typedef __WCHAR_TYPE__ wchar_t;
#undef __need_wchar_t
#endif

#if defined __need_NULL
#undef NULL
#define NULL ((void*)0)
#undef __need_NULL
#endif

#if defined __need_offsetof
#undef offsetof
#define offsetof(type, field) __builtin_offsetof(type, field)
#undef __need_offsetof
#endif

/* Older glibc require a wint_t from <stddef.h> (when requested
   by __need_wint_t, as otherwise stddef.h isn't allowed to
   define this type).   Note that this must be outside the normal
   _STDDEF_H guard, so that it works even when we've included the file
   already (without requiring wint_t).  Some other libs define _WINT_T
   if they've already provided that type, so we can use that as guard.
   TCC defines __WINT_TYPE__ for us.  */
#if defined (__need_wint_t)
#ifndef _WINT_T
#define _WINT_T
typedef __WINT_TYPE__ wint_t;
#endif
#undef __need_wint_t
#endif
