//+---------------------------------------------------------------------------

#include "crtexe.c"

#ifdef _UNICODE
#define _twinstart _wwinstart
#define _runtwinmain _runwwinmain
int APIENTRY wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int);
#else
#define _twinstart _winstart
#define _runtwinmain _runwinmain
#endif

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

static int go_winmain(_TCHAR *szCmd)
{
    STARTUPINFO si;
    int fShow;
    int retval;

    GetStartupInfo(&si);
    if (si.dwFlags & STARTF_USESHOWWINDOW)
        fShow = si.wShowWindow;
    else
        fShow = SW_SHOWDEFAULT;

    _controlfp(_PC_53, _MCW_PC);
    run_ctors(__argc, __targv, _tenviron);
    retval = _tWinMain(GetModuleHandle(NULL), NULL, szCmd, fShow);
    run_dtors();
    return retval;
}

int _twinstart(void)
{
    _startupinfo start_info_con = {0};
    SetUnhandledExceptionFilter(catch_sig);
    __set_app_type(_GUI_APP);
    __tgetmainargs(&__argc, &__targv, &_tenviron, 0, &start_info_con);
    exit(go_winmain(skip_cmdline_exe()));
}

int _runtwinmain(int argc, /* as tcc passed in */ char **argv)
{
    int ret;
    _TCHAR *szCmd = NULL, *p = skip_cmdline_exe();
    run_args(argc, argv);
    /* skip the arguments for tcc */
    if (__argc > 1)
        szCmd = _tcsstr(p, __targv[1]);
    if (NULL == szCmd)
        szCmd = __T("");
    else if (szCmd > p && szCmd[-1] == __T('"'))
        --szCmd;
    ret = go_winmain(szCmd);
    fflush(stdout);
    fflush(stderr);
    __run_on_exit(ret);
    return ret;
}
