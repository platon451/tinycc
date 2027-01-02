// --allow-multiple-definition keeps the first definition of f (the one
// without -DB, which returns 0)
#ifdef B
int f(void) { return 1; }
#else
int f(void) { return 0; }
int printf(const char *, ...);
int main(void) { printf("%d\n", f()); return 0; }
#endif
