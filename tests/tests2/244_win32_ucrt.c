/* the Windows C library, ucrtbase.dll */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <math.h>
#include <fenv.h>
#include <time.h>
#include <locale.h>
#include <uchar.h>

static void first(void) { printf("atexit 1\n"); }
static void second(void) { printf("atexit 2\n"); }

int main(int argc, char **argv)
{
    char s[8];
    wchar_t w[4], wc = 0;
    /* the guards catch a library that writes more than the headers say */
    struct { char name[L_tmpnam]; int guard; } tmp = { "", 1234 };
    struct { mbstate_t state; int guard; } mb = { {0}, 1234 };
    char32_t c32 = 0;
    volatile double x = 2.5, zero = 0;
    double d = 0;
    int i = 0, r;

    printf("%zu %lld %e %f\n", sizeof(int), -9000000000LL, 1.0, 1 / zero);
    r = snprintf(s, 4, "%s", "abcdef");
    printf("%d %s %d\n", r, s, _scprintf("%d", 12345));
    i = swprintf(w, 4, L"%d", 123456);
    r = swprintf(w, 4, L"%d", 12);
    wprintf(L"%d %d %s %s\n", i, r, w, L"wide");
    r = sscanf("42 abc 1.5", "%d %7s %lf", &i, s, &d);
    printf("%d %d %s %g\n", r, i, s, d);
    printf("%g %lld\n", strtof("0.5", 0), strtoll("-9000000000", 0, 10));

    fesetround(FE_UPWARD);
    printf("%g ", rint(x));
    fesetround(FE_TONEAREST);
    printf("%g\n", rint(x));
    fesetround(FE_UPWARD);
    {
        const fenv_t *dfl = FE_DFL_ENV;
        printf("%d %d ", dfl == FE_DFL_ENV, fegetround() == FE_UPWARD);
        fesetenv(dfl);
        printf("%d %d\n", fegetround() == FE_TONEAREST, fetestexcept(FE_ALL_EXCEPT));
    }
    {
        fenv_t env;
        feraiseexcept(FE_OVERFLOW);
        printf("%d ", fetestexcept(FE_ALL_EXCEPT) == FE_OVERFLOW);
        fesetround(FE_DOWNWARD);
        feholdexcept(&env);
        printf("%d ", fetestexcept(FE_ALL_EXCEPT));
        feraiseexcept(FE_DIVBYZERO);
        fesetround(FE_UPWARD);
        feupdateenv(&env);
        printf("%d %d\n", fegetround() == FE_DOWNWARD,
            fetestexcept(FE_ALL_EXCEPT) == (FE_OVERFLOW | FE_DIVBYZERO));
        fesetenv(FE_DFL_ENV);
    }

    _putenv("TZ=XYZ1");
    _tzset();
    printf("%ld\n", _timezone);

    _putenv("TCC_UCRT=ok");
    printf("%s %d\n", getenv("TCC_UCRT"), _environ[0] != NULL);
    printf("%d\n", __argc == argc && !strcmp(__argv[0], argv[0]));

    r = tmpnam(tmp.name) != NULL;
    printf("%d %d\n", r, tmp.guard);
    r = mbrtowc(&wc, "A", 1, &mb.state);
    printf("%d %c %d\n", r, wc, mb.guard);
    setlocale(LC_CTYPE, ".UTF8");
    r = mbrtoc32(&c32, "\xf0\x9f\x98\x80", 4, &mb.state);
    printf("%d %d %x %d\n", MB_CUR_MAX, r, (unsigned)c32, mb.guard);

    atexit(first);
    atexit(second);
    exit(0);
}
