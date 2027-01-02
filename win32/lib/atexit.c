/* ucrtbase.dll has atexit() only under this name; dllcrt1.c overrides it */
int _crt_atexit(void (*)(void));
__attribute__((weak)) int atexit(void (*f)(void)) { return _crt_atexit(f); }
