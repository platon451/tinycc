// -undefined dynamic_lookup: the executable links with ext_fn unresolved
// and binds it at run time to the dylib loaded with DYLD_INSERT_LIBRARIES
#ifdef LIB
int ext_fn(void) { return 7; }
#else
int ext_fn(void);
int printf(const char *, ...);
int main(void) { printf("%d\n", ext_fn()); return 0; }
#endif
