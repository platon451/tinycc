/* "_CRT_fmode" makes files and the standard streams binary, as with MinGW */
#include <stdio.h>
#include <io.h>
#include <fcntl.h>

unsigned int _CRT_fmode = _O_BINARY;

int main()
{
    FILE *f = fopen("fmode.tmp", "w");
    fputs("a\n", f);
    printf("%ld\n", ftell(f));
    fclose(f);
    remove("fmode.tmp");
    printf("%d\n", _setmode(1, _O_BINARY) == _O_BINARY);
    return 0;
}
