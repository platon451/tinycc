/* what libuv, libevent and curl need to build */
#include <stdio.h>
#include <errno.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <shlobj.h>
#pragma comment(lib, "ws2_32.lib")

#if __MINGW64_VERSION_MAJOR < 3
#error "mingw-w64 version"
#endif

int main()
{
    printf("%d %d\n", ENOTSUP, in6addr_any.s6_addr[0]);
    printf("%d\n", *gai_strerrorA(WSAHOST_NOT_FOUND) != 0);
    printf("%d\n", htons(0x102));
    return 0;
}
