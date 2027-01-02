//+---------------------------------------------------------------------------

#ifdef __leading_underscore
# define _(s) s
#else
# define _(s) _##s
#endif

extern void (*_(_init_array_start)[]) (int argc, _TCHAR **argv, _TCHAR **envp);
extern void (*_(_init_array_end)[]) (int argc, _TCHAR **argv, _TCHAR **envp);
extern void (*_(_fini_array_start)[]) (void);
extern void (*_(_fini_array_end)[]) (void);

static void run_ctors(int argc, _TCHAR **argv, _TCHAR **env)
{
    void (**p)(int, _TCHAR **, _TCHAR **) = _(_init_array_start);
    while (p != _(_init_array_end))
        (*p++)(argc, argv, env);
}

static void run_dtors(void)
{
    void (**p)(void) = _(_fini_array_end);
    while (p != _(_fini_array_start))
        (*--p)();
}
