#include <windows.h>
#include <stdio.h>

static ULONGLONG value(FILETIME f)
{
    return (ULONGLONG)f.dwHighDateTime << 32 | f.dwLowDateTime;
}

int main(void)
{
    FILETIME a, b;
    LONGLONG d;

    GetSystemTimeAsFileTime(&a);
    GetSystemTimePreciseAsFileTime(&b);
    d = value(b) - value(a);
    /* 100ns units, allow for one second in between */
    printf("%s\n", d > -10000000 && d < 10000000 ? "ok" : "FAILED");
    return 0;
}
