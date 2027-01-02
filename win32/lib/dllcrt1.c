//+---------------------------------------------------------------------------

#include <tchar.h>
#include <windows.h>
#include "crtinit.c"

typedef struct {
    void (**_first)(void);
    void (**_last)(void);
    void (**_end)(void);
} _onexit_table_t;

int _initialize_onexit_table(_onexit_table_t *);
int _register_onexit_function(_onexit_table_t *, int (*)(void));
int _execute_onexit_table(_onexit_table_t *);

static _onexit_table_t onexit_table;

/* run this DLL's atexit() handlers on unload instead of at process exit */
int atexit(void (*f)(void))
{
    return _register_onexit_function(&onexit_table, (int (*)(void))f);
}

BOOL WINAPI DllMain (HINSTANCE hDll, DWORD dwReason, LPVOID lpReserved);

BOOL WINAPI _dllstart(HINSTANCE hDll, DWORD dwReason, LPVOID lpReserved)
{
    BOOL bRet;
    if (dwReason == DLL_PROCESS_ATTACH) { /* ignore DLL_THREAD_ATTACH */
        _initialize_onexit_table(&onexit_table);
        run_ctors(0, 0, 0);
    }
    bRet = DllMain (hDll, dwReason, lpReserved);
    if (dwReason == DLL_PROCESS_DETACH) { /* ignore  DLL_THREAD_DETACH */
        run_dtors();
        _execute_onexit_table(&onexit_table);
    }
    return bRet;
}
