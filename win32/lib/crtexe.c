/* common parts of crt1.c and wincrt1.c */

// _UNICODE for tchar.h, UNICODE for API
#include <tchar.h>

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

#define _UNKNOWN_APP    0
#define _CONSOLE_APP    1
#define _GUI_APP        2

#ifdef _UNICODE
#define _configure_targv _configure_wide_argv
#define _initialize_tenvironment _initialize_wide_environment
#else
#define _configure_targv _configure_narrow_argv
#define _initialize_tenvironment _initialize_narrow_environment
#endif
int _configure_targv(int mode); /* 1: as is, 2: expand wildcards */
int _initialize_tenvironment(void);
void _set_app_type(int);
int _seh_filter_exe(unsigned long, EXCEPTION_POINTERS *);

static void init_args(int glob)
{
    _configure_targv(1 + !!glob);
    _initialize_tenvironment();
}

#include "crtinit.c"

static LONG WINAPI catch_sig(EXCEPTION_POINTERS *ex)
{
  return _seh_filter_exe(ex->ExceptionRecord->ExceptionCode, ex);
}

/* in runmain.c, for 'tcc -run' */
__attribute__((weak)) extern int __run_on_exit();

/* set __argc etc. for 'tcc -run', with the arguments as tcc passed in */
static void run_args(int argc, char **argv)
{
    init_args(0);
#ifdef UNICODE
    /* may be wrong when tcc has received wildcards (*.c) */
    if (argc < __argc) {
        __targv += __argc - argc;
        __argc = argc;
    }
#else
    __argc = argc;
    __targv = argv;
#endif
}
