// -Xlinker passes one option to the linker (-export-dynamic is accepted)
int printf(const char *, ...);
int main(void) { printf("ok\n"); return 0; }
