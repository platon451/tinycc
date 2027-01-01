/* declared in the headers, but not in msvcrt.dll */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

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

int usleep(unsigned usec)
{
    _sleep((usec + 999ULL) / 1000);
    return 0;
}

int ffs(int i)
{
    return __builtin_ffs(i);
}
