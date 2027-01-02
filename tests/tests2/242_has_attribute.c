/* __has_attribute is true for the attributes that tcc accepts */
#include <stdio.h>

#ifndef __has_attribute
# error __has_attribute
#endif
#define HAS(x) __has_attribute(x)

#if HAS(packed) && HAS(__aligned__) && HAS(noinline) && HAS(const) \
    && __has_attribute(__mode__) && __has_attribute(visibility)
# define KNOWN 1
#else
# define KNOWN 0
#endif

#if HAS(vector_size) || HAS(no_such_attribute) || __has_attribute(int)
# define UNKNOWN 1
#else
# define UNKNOWN 0
#endif

int main(void)
{
    printf("%d %d\n", KNOWN, UNKNOWN);
    /* also outside of #if, as with clang */
    printf("%d %d\n", HAS( weak ), HAS(no_such_attribute));
    return 0;
}
