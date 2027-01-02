#include <stdio.h>
#include <stdarg.h>

/* like the UCRT headers: return -1 for any failure */
static int minus1(int r) { return r < 0 ? -1 : r; }

int vsprintf(char *s, const char *fmt, va_list ap)
{
    return minus1(__stdio_common_vsprintf(1, s, (size_t)-1, fmt, NULL, ap));
}

int sprintf(char *s, const char *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = vsprintf(s, fmt, ap);
    va_end(ap);
    return r;
}

int vsnprintf(char *s, size_t n, const char *fmt, va_list ap)
{
    return minus1(__stdio_common_vsprintf(2, s, n, fmt, NULL, ap));
}

int snprintf(char *s, size_t n, const char *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = vsnprintf(s, n, fmt, ap);
    va_end(ap);
    return r;
}

int _vsnprintf(char *s, size_t n, const char *fmt, va_list ap)
{
    return minus1(__stdio_common_vsprintf(1, s, n, fmt, NULL, ap));
}

int _snprintf(char *s, size_t n, const char *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = _vsnprintf(s, n, fmt, ap);
    va_end(ap);
    return r;
}

int _vscprintf(const char *fmt, va_list ap)
{
    return minus1(__stdio_common_vsprintf(2, NULL, 0, fmt, NULL, ap));
}

int _scprintf(const char *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = _vscprintf(fmt, ap);
    va_end(ap);
    return r;
}
