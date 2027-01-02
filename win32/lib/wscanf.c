#include <stdio.h>
#include <stdarg.h>

/* option 2: %s is a wide string, as in MSVC */

int vfwscanf(FILE *f, const wchar_t *fmt, va_list ap)
{
    return __stdio_common_vfwscanf(2, f, fmt, NULL, ap);
}

int vwscanf(const wchar_t *fmt, va_list ap)
{
    return vfwscanf(stdin, fmt, ap);
}

int vswscanf(const wchar_t *s, const wchar_t *fmt, va_list ap)
{
    return __stdio_common_vswscanf(2, s, (size_t)-1, fmt, NULL, ap);
}

int fwscanf(FILE *f, const wchar_t *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = vfwscanf(f, fmt, ap);
    va_end(ap);
    return r;
}

int wscanf(const wchar_t *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = vfwscanf(stdin, fmt, ap);
    va_end(ap);
    return r;
}

int swscanf(const wchar_t *s, const wchar_t *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = vswscanf(s, fmt, ap);
    va_end(ap);
    return r;
}
