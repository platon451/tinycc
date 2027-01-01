/* operators on _Atomic objects are atomic */
#include <stdio.h>
#include <stdatomic.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <pthread.h>
#endif

#ifdef __STDC_NO_ATOMICS__
#error "atomics"
#endif

static atomic_int n;
static _Atomic long long l;
static _Atomic short s;
static _Atomic float f;
static _Atomic long double ld = 1.5L;
static _Atomic(char *) ptr;
static char buf[40001];
static const char paren[] = ("paren");
static struct { int n; char s[8]; int m; } nest = { 1, ("nest"), 2 };

#ifdef _WIN32
static DWORD WINAPI run(void *arg)
#else
static void *run(void *arg)
#endif
{
    int i;
    for (i = 0; i < 10000; i++) {
        n++;
        l += 2;
        ++s;
        f += 1;
        ptr++;
    }
    return 0;
}

int main()
{
    int i, x;
    ptr = buf;
#ifdef _WIN32
    HANDLE th[4];
    for (i = 0; i < 4; i++)
        th[i] = CreateThread(0, 0, run, 0, 0, 0);
    WaitForMultipleObjects(4, th, TRUE, INFINITE);
#else
    pthread_t th[4];
    for (i = 0; i < 4; i++)
        pthread_create(&th[i], 0, run, 0);
    for (i = 0; i < 4; i++)
        pthread_join(th[i], 0);
#endif
    printf("%d %lld %d %.0f %d\n", n, l, s, f, (int)(ptr - buf));
    x = n++;
    printf("%d %d %d\n", x, ++n, n -= 2);
    n = 12;
    n *= 3, n /= 2, n <<= 1, n |= 1, n ^= 2, n &= 30, n %= 7;
    printf("%d %s %s\n", n, paren, __VERSION__ ? "ok" : "");
    printf("%s %d\n", nest.s, nest.m);
    ld += 1, ld++;
    printf("%.1f\n", (double)ld);
    return 0;
}
