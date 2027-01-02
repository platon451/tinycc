// Mach-O linker options accepted by ld64: -no_pie, -single_module,
// -force_load (archive member pulled in even though nothing needs it before)
#ifdef LIB
int ext_fn(void) { return 7; }
#else
int ext_fn(void);
int printf(const char *, ...);
int main(void) { printf("%d\n", ext_fn()); return 0; }
#endif
