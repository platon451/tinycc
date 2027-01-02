#include <stdio.h>
#include <stdarg.h>

/* like the UCRT headers: return -1 for any failure */
static int minus1(int r) { return r < 0 ? -1 : r; }

/* option 4: %s is a wide string, as in MSVC */

int vfwprintf(FILE *f, const wchar_t *fmt, va_list ap)
{
    return __stdio_common_vfwprintf(4, f, fmt, NULL, ap);
}

int vwprintf(const wchar_t *fmt, va_list ap)
{
    return vfwprintf(stdout, fmt, ap);
}

int fwprintf(FILE *f, const wchar_t *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = vfwprintf(f, fmt, ap);
    va_end(ap);
    return r;
}

int wprintf(const wchar_t *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = vfwprintf(stdout, fmt, ap);
    va_end(ap);
    return r;
}

int vswprintf(wchar_t *s, size_t n, const wchar_t *fmt, va_list ap)
{
    return minus1(__stdio_common_vswprintf(4, s, n, fmt, NULL, ap));
}

int swprintf(wchar_t *s, size_t n, const wchar_t *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = vswprintf(s, n, fmt, ap);
    va_end(ap);
    return r;
}

int _vswprintf(wchar_t *s, const wchar_t *fmt, va_list ap)
{
    return minus1(__stdio_common_vswprintf(5, s, (size_t)-1, fmt, NULL, ap));
}

int _swprintf(wchar_t *s, const wchar_t *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = _vswprintf(s, fmt, ap);
    va_end(ap);
    return r;
}

int _vsnwprintf(wchar_t *s, size_t n, const wchar_t *fmt, va_list ap)
{
    return minus1(__stdio_common_vswprintf(5, s, n, fmt, NULL, ap));
}

int _snwprintf(wchar_t *s, size_t n, const wchar_t *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = _vsnwprintf(s, n, fmt, ap);
    va_end(ap);
    return r;
}

int _vscwprintf(const wchar_t *fmt, va_list ap)
{
    return minus1(__stdio_common_vswprintf(6, NULL, 0, fmt, NULL, ap));
}

int _scwprintf(const wchar_t *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = _vscwprintf(fmt, ap);
    va_end(ap);
    return r;
}
