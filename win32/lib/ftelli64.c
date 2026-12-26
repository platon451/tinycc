/* declared in stdio.h, but not in msvcrt.dll */
#include <stdio.h>

__int64 _ftelli64(FILE *f)
{
    fpos_t pos;
    return fgetpos(f, &pos) ? -1 : pos;
}
