/* <stddef.h> defines only the parts that a __need_X macro asks for */

#if defined test_ptrdiff_t_with_size_t
#define __need_size_t
#include <stddef.h>
ptrdiff_t p;
#elif defined test_wchar_t_with_size_t
#define __need_size_t
#include <stddef.h>
wchar_t w;
#elif defined test_offsetof_from_stdio
#include <stdio.h>
int o = offsetof(struct { int a, b; }, b);
#else
#define __need_size_t
#include <stddef.h>
#define __need_ptrdiff_t
#include <stddef.h>
#include <stdio.h>
int main(void)
{
    size_t s = sizeof(ptrdiff_t);
    return s == sizeof(void *) ? 0 : 1;
}
#endif
