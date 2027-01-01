/* thread-local variables in a linked program */
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <pthread.h>
#endif

static _Thread_local int a = 5;
_Thread_local char b[100];
static __thread long c[3] = { 1, 2, 3 };

#ifdef _WIN32
static DWORD WINAPI run(void *arg)
#else
static void *run(void *arg)
#endif
{
    printf("%d %d %ld\n", a, b[70], c[2]);
    a = 7, b[70] = 8, c[2] = 9;
    return 0;
}

int main()
{
    int i, x = 11, y = 22;
    a = 6;
    b[70] = x + y;
    for (i = 0; i < 2; i++) {
#ifdef _WIN32
        HANDLE t = CreateThread(0, 0, run, 0, 0, 0);
        WaitForSingleObject(t, INFINITE);
#else
        pthread_t t;
        pthread_create(&t, 0, run, 0);
        pthread_join(t, 0);
#endif
    }
    printf("%d %d %ld %d\n", a, b[70], c[2] + x, y);
    return 0;
}
