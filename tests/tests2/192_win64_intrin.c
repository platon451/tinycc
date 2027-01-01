/* x86_64 only parts of intrin.h and winnt.h */
#include <stdio.h>
#include <windows.h>

#define T(x) printf("%s: %lld\n", #x, (long long)(x))

int main(void)
{
    unsigned long long hi;
    long long shi;

    T(UnsignedMultiply128(1ULL << 63, 6, &hi));
    T(hi);
    T(Multiply128(-2, 3, &shi));
    T(shi);
    T(__rdtsc() != 0);
    T((void *)NtCurrentTeb() == (void *)__readgsqword(0x30));
    T(sizeof(CONTEXT));
    return 0;
}
