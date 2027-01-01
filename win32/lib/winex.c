/* ------------------------------------------------------------------------- */
/* winex.c : extra stuff */

#ifdef __aarch64__
#include <stdlib.h>
/* arm64 msvcrt.dll does not have _environ, and has problems with the others */
void _get_environ(char ***);
void _get_wenviron(wchar_t ***);
char ***__p__environ(void)
{
    static char **p;
    _get_environ(&p);
    return &p;
}
wchar_t ***__p__wenviron(void)
{
    static wchar_t **p;
    _get_wenviron(&p);
    return &p;
}
int __argc;
char **__argv;
wchar_t **__wargv;
/* nor _getpid */
unsigned long __stdcall GetCurrentProcessId(void);
int _getpid(void) { return GetCurrentProcessId(); }
int __attribute__((weak)) getpid(void) { return _getpid(); }
#else
/* MSVC x64 intrinsic */
void __faststorefence(void)
{
    /* x86-64: lock prefix to flush store buffer */
    __asm__("lock; orl $0,(%%rsp)" ::: "memory");
}
#endif
