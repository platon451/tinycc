#ifdef __linux__
# include_next <uchar.h>
# if __STDC_VERSION__ >= 202311L
typedef unsigned char char8_t; /* missing in glibc before 2.36 */
# endif
#elif !defined _INC_UCHAR
#define _INC_UCHAR

/* macOS 11 and msvcrt have neither this header nor its functions */
#if __STDC_VERSION__ >= 201112L
typedef __CHAR16_TYPE__ char16_t;
typedef __CHAR32_TYPE__ char32_t;
#endif
#if __STDC_VERSION__ >= 202311L
typedef unsigned char char8_t;
#endif

#endif /* _INC_UCHAR */
