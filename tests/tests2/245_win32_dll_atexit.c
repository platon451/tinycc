/* atexit() in a DLL runs on FreeLibrary(), not at process exit;
   atexit() in an EXE still runs at exit */
#ifdef DLL
#include <stdio.h>
#include <stdlib.h>

static void first(void) { printf("dll atexit 1\n"); }
static void second(void) { printf("dll atexit 2\n"); }

__declspec(dllexport) void register_handlers(void)
{
    atexit(first);
    atexit(second);
}
#else
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

static void at_exit(void) { printf("exe atexit\n"); }

int main(void)
{
    HMODULE h = LoadLibraryA("245_win32_dll_atexit.d\\245_win32_dll_atexit.dll");
    void (*fn)(void) = h ? (void (*)(void))GetProcAddress(h, "register_handlers") : NULL;
    if (!fn) return 1;
    atexit(at_exit);
    fn();
    FreeLibrary(h);
    printf("after FreeLibrary\n");
    return 0;
}
#endif
