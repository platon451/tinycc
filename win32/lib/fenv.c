/* default floating-point environment for FE_DFL_ENV */
#include <fenv.h>
#include <windows.h>

static INIT_ONCE fe_dfl_once = INIT_ONCE_STATIC_INIT;
static fenv_t fe_dfl;

static BOOL WINAPI init_fe_dfl(PINIT_ONCE once, PVOID param, PVOID *ctx)
{
    fenv_t cur;
    (void)once;
    (void)param;
    (void)ctx;
    fegetenv(&cur);
    fesetround(FE_TONEAREST);
    feclearexcept(FE_ALL_EXCEPT);
    fegetenv(&fe_dfl);
    fesetenv(&cur);
    return TRUE;
}

const fenv_t *__cdecl __fe_dfl_env(void)
{
    InitOnceExecuteOnce(&fe_dfl_once, init_fe_dfl, NULL, NULL);
    return &fe_dfl;
}
