/* declared in the headers, but not in msvcrt.dll */
#include <stdio.h>
#include <stdlib.h>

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
