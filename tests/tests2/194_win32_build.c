/* what libuv, libevent, curl and CPython need to build */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <wchar.h>
#include <signal.h>
#ifdef SIGBUS
#error "msvcrt has no such signal"
#endif
#include <sys/stat.h>
#include <errno.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <shlobj.h>
#include <pathcch.h>
#include <ws2bth.h>
#include <hvsocket.h>
#include <processsnapshot.h>
#pragma comment(lib, "ws2_32.lib")

#if __MINGW64_VERSION_MAJOR < 3
#error "mingw-w64 version"
#endif

int main()
{
    printf("%d %d\n", ENOTSUP, in6addr_any.s6_addr[0]);
    printf("%d\n", *gai_strerrorA(WSAHOST_NOT_FOUND) != 0);
    printf("%d\n", htons(0x102));
    printf("%d\n", sys_nerr > 1 && sys_errlist[1][0] != 0);
    printf("%d\n", sizeof(SOCKADDR_BTH) && sizeof(SOCKADDR_HV) && PATHCCH_MAX_CCH);
    {
        struct tm tm;
        struct _stat64i32 st;
        time_t t = 0;
        gmtime_s(&tm, &t);
        printf("%d %d %d\n", tm.tm_year, (int)wcsnlen_s(L"abc", 9),
            _wstat64i32(L"c:/windows", &st));
        printf("%d %d\n", SIGABRT, signal(SIGABRT, SIG_IGN) != SIG_ERR);
        printf("%d\n", (void *)PssCaptureSnapshot != NULL);
    }
    return 0;
}
