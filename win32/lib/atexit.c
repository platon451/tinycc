/* ucrtbase.dll has atexit() only under this name */
int _crt_atexit(void (*)(void));
int atexit(void (*f)(void)) { return _crt_atexit(f); }
