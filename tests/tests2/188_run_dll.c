/* -run finds a DLL next to its .def file in a -L directory */
#ifdef DLL
__declspec(dllexport) int answer(void) { return 42; }
#else
#include <stdio.h>
int answer(void);
int main()
{
    printf("%d\n", answer());
    return 0;
}
#endif
