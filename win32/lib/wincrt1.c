//+---------------------------------------------------------------------------

// _UNICODE for tchar.h, UNICODE for API
#include <tchar.h>

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

#define __UNKNOWN_APP    0
#define __CONSOLE_APP    1
#define __GUI_APP        2
void __set_app_type(int);
#ifdef __x86_64__
void _controlfp(unsigned a, unsigned b);
#else
#define _controlfp(a, b)
#endif

#ifdef _UNICODE
#define __tgetmainargs __wgetmainargs
#define _twinstart _wwinstart
#define _runtwinmain _runwwinmain
int APIENTRY wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int);
#else
#define __tgetmainargs __getmainargs
#define _twinstart _winstart
#define _runtwinmain _runwinmain
#endif

typedef struct { int newmode; } _startupinfo;
int __cdecl __tgetmainargs(int *pargc, _TCHAR ***pargv, _TCHAR ***penv, int globb, _startupinfo*);

#include "crtinit.c"

static TCHAR *skip_cmdline_exe(void)
{
    _TCHAR *p = GetCommandLine();
    while (*p == __T(' ') || *p == __T('\t'))
        ++p;
    if (*p == __T('"')) {
        ++p;
        while (*p && *p != __T('"'))
            ++p;
        if (*p == __T('"'))
            ++p;
    } else {
        while (*p && *p != __T(' ') && *p != __T('\t'))
            ++p;
    }
    while (*p == __T(' ') || *p == __T('\t'))
        ++p;
    return p;
}

static int go_winmain(TCHAR *arg1)
{
    STARTUPINFO si;
    _TCHAR *szCmd, *p;
    int fShow;
    int retval;

    GetStartupInfo(&si);
    if (si.dwFlags & STARTF_USESHOWWINDOW)
        fShow = si.wShowWindow;
    else
        fShow = SW_SHOWDEFAULT;

    p = szCmd = skip_cmdline_exe();
    if (arg1) {
        szCmd = _tcsstr(p, arg1);
        if (NULL == szCmd)
            szCmd = __T("");
        else if (szCmd > p && szCmd[-1] == __T('"'))
            --szCmd;
    }
    _controlfp(0x10000, 0x30000);
    run_ctors(__argc, __targv, _tenviron);
    retval = _tWinMain(GetModuleHandle(NULL), NULL, szCmd, fShow);
    run_dtors();
    return retval;
}

static LONG WINAPI catch_sig(EXCEPTION_POINTERS *ex)
{
  return _XcptFilter(ex->ExceptionRecord->ExceptionCode, ex);
}

int _twinstart(void)
{
    _startupinfo start_info_con = {0};
    SetUnhandledExceptionFilter(catch_sig);
    __set_app_type(__GUI_APP);
    __tgetmainargs(&__argc, &__targv, &_tenviron, 0, &start_info_con);
    exit(go_winmain(__argc > 1 ? __targv[1] : NULL));
}

__attribute__((weak)) extern int __run_on_exit();

int _runtwinmain(int argc, /* as tcc passed in */ char **argv)
{
    int ret;
    _startupinfo start_info = {0};
    __tgetmainargs(&__argc, &__targv, &_tenviron, 0, &start_info);
#ifdef UNICODE
    /* may be wrong when tcc has received wildcards (*.c) */
    if (argc < __argc)
        __targv += __argc - argc, __argc = argc;
#else
    __argc = argc, __targv = argv;
#endif
    ret = go_winmain(__argc > 1 ? __targv[1] : NULL);
    fflush(stdout);
    fflush(stderr);
    __run_on_exit(ret);
    return ret;
}
