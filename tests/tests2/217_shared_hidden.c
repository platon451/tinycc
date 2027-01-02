#include <stdio.h>

#ifdef DLL
#define hidden __attribute__((visibility("hidden")))
extern hidden long _DYNAMIC[];

/* must not be replaced by h() of the executable */
hidden int h(void) { return 1; }

int call_h(void) { return h(); }

int asm_call_h(void)
{
    int r;
    asm("call h@PLT" : "=a"(r) : : "rcx", "rdx", "rsi", "rdi", "memory");
    return r;
}

int have_dynamic(void) { return _DYNAMIC[0] != 0; }
#else
int call_h(void), asm_call_h(void), have_dynamic(void);
int h(void) { return 2; }

int main(void)
{
    printf("%d %d %d %d\n", call_h(), asm_call_h(), h(), have_dynamic());
    return 0;
}
#endif
