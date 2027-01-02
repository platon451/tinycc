/* backtrace through a system DLL, which does not keep frame pointers */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

static int compare(const void *a, const void *b)
{
    return *(int *)a - *(int *)0;
}

static void sort(void)
{
    int a[2] = { 2, 1 };
    qsort(a, 2, sizeof *a, compare);
}

int main(void)
{
    OutputDebugStringA("raises an exception which is not an error");
    printf("sort\n"), fflush(stdout);
    sort();
    return 0;
}
