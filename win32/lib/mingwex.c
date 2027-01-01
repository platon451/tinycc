/* declared in the headers, but not in msvcrt.dll */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ws2tcpip.h>

const struct in6_addr in6addr_any = IN6ADDR_ANY_INIT;
const struct in6_addr in6addr_loopback = IN6ADDR_LOOPBACK_INIT;

char *gai_strerrorA(int e)
{
    static char buf[GAI_STRERROR_BUFFER_SIZE];
    FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS
        | FORMAT_MESSAGE_MAX_WIDTH_MASK, 0, e, 0, buf, sizeof buf, 0);
    return buf;
}

__int64 _ftelli64(FILE *f)
{
    fpos_t pos;
    return fgetpos(f, &pos) ? -1 : pos;
}

lldiv_t lldiv(long long n, long long d)
{
    lldiv_t r = { n / d, n % d };
    return r;
}

int ftruncate(int fd, long long size)
{
    return _chsize_s(fd, size) ? -1 : 0;
}

/* arm64 msvcrt.dll does not have _sleep */
int usleep(unsigned usec)
{
    Sleep((usec + 999ULL) / 1000);
    return 0;
}

int ffs(int i)
{
    return __builtin_ffs(i);
}
