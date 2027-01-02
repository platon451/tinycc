// =============================================
// crt1.c

#include "crtexe.c"
#include <io.h>

#ifdef _UNICODE
#define _tstart _wstart
#define _tmain wmain
#define _runtmain _runwmain
#else
#define _tstart _start
#define _tmain main
#define _runtmain _runmain
#endif

extern int _tmain(int argc, _TCHAR * argv[], _TCHAR * env[]);

/* Allow command-line globbing with "int _dowildcard = 1;" in the user source */
int _dowildcard;

/* and binary files with "unsigned int _CRT_fmode = _O_BINARY;" */
unsigned int _CRT_fmode;

static void init_stdio(void)
{
    int i;
    if (_CRT_fmode) {
        _set_fmode(_CRT_fmode);
        for (i = 0; i < 3; ++i)
            _setmode(i, _CRT_fmode);
    }
}

void _tstart(void)
{
    int ret;

    SetUnhandledExceptionFilter(catch_sig);
    // Sets the current application type
    _set_app_type(_CONSOLE_APP);
    init_args(_dowildcard);
    init_stdio();
    run_ctors(__argc, __targv, _tenviron);
    ret = _tmain(__argc, __targv, _tenviron);
    run_dtors();
    exit(ret);
}

// =============================================
// for 'tcc -run ,,,'

int _runtmain(int argc, /* as tcc passed in */ char **argv)
{
    int ret;
    run_args(argc, argv);
    init_stdio();
    run_ctors(__argc, __targv, _tenviron);
    ret = _tmain(__argc, __targv, _tenviron);
    fflush(stdout);
    fflush(stderr);
    __run_on_exit(ret);
    run_dtors();
    return ret;
}

// =============================================
