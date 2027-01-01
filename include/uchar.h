#ifdef __linux__
# include_next <uchar.h>
# if __STDC_VERSION__ >= 202311L
typedef unsigned char char8_t; /* missing in glibc before 2.36 */
# endif
#elif !defined _INC_UCHAR
#define _INC_UCHAR

/* macOS 11 and msvcrt have neither this header nor its functions */
#if __STDC_VERSION__ >= 201112L
#include <errno.h>
#include <wchar.h>
typedef __CHAR16_TYPE__ char16_t;
typedef __CHAR32_TYPE__ char32_t;

#ifdef _WIN32
/* wchar_t is UTF-16, and msvcrt locales have no characters beyond it */
static inline size_t mbrtoc16(char16_t *pc, const char *s, size_t n, mbstate_t *ps)
{
    return mbrtowc((wchar_t *)pc, s, n, ps);
}

static inline size_t c16rtomb(char *s, char16_t c, mbstate_t *ps)
{
    return wcrtomb(s, c, ps);
}

static inline size_t mbrtoc32(char32_t *pc, const char *s, size_t n, mbstate_t *ps)
{
    wchar_t w = 0;
    size_t r = mbrtowc(&w, s, n, ps);
    if (pc && s && r < (size_t)-2)
        *pc = w;
    return r;
}

static inline size_t c32rtomb(char *s, char32_t c, mbstate_t *ps)
{
    if (s && c > 0xffff) {
        errno = EILSEQ;
        return -1;
    }
    return wcrtomb(s, c, ps);
}
#else
/* wchar_t is UTF-32; a pending surrogate is kept at the end of the state */
static inline size_t mbrtoc32(char32_t *pc, const char *s, size_t n, mbstate_t *ps)
{
    static mbstate_t st;
    return mbrtowc((wchar_t *)pc, s, n, ps ? ps : &st);
}

static inline size_t c32rtomb(char *s, char32_t c, mbstate_t *ps)
{
    static mbstate_t st;
    return wcrtomb(s, c, ps ? ps : &st);
}

static inline size_t mbrtoc16(char16_t *pc, const char *s, size_t n, mbstate_t *ps)
{
    static mbstate_t st;
    char16_t *low;
    wchar_t w = 0;
    size_t r;

    if (!ps)
        ps = &st;
    low = (char16_t *)(ps + 1) - 1;
    if (!s)
        s = "", n = 1, pc = 0;
    if (*low) {
        if (pc)
            *pc = *low;
        *low = 0;
        return -3;
    }
    r = mbrtowc(&w, s, n, ps);
    if (r < (size_t)-2) {
        if (w > 0xffff)
            *low = 0xdc00 | (w & 0x3ff), w = 0xd7c0 + (w >> 10);
        if (pc)
            *pc = w;
    }
    return r;
}

static inline size_t c16rtomb(char *s, char16_t c, mbstate_t *ps)
{
    static mbstate_t st;
    char16_t *high;
    wchar_t w = c;

    if (!ps)
        ps = &st;
    high = (char16_t *)(ps + 1) - 1;
    if (!s)
        return *high = 0, 1;
    if (*high) {
        if ((c & 0xfc00) != 0xdc00) {
            errno = EILSEQ;
            return -1;
        }
        w = 0x10000 + ((*high - 0xd800) << 10) + (c - 0xdc00);
        *high = 0;
    } else if ((c & 0xfc00) == 0xd800) {
        *high = c;
        return 0;
    }
    return wcrtomb(s, w, ps);
}
#endif
#endif
#if __STDC_VERSION__ >= 202311L
typedef unsigned char char8_t;
#endif

#endif /* _INC_UCHAR */
