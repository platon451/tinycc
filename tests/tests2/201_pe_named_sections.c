/* named sections are PE sections: MSVC allocate() and section() attributes */
#include <stdio.h>
#include <string.h>
#include <windows.h>
#pragma section("PyRuntime", read, write)
__declspec(allocate("PyRuntime")) int rt = 42;
__attribute__((section("mysect"))) int ms = 7;
int plain = 9;
int main(void)
{
    IMAGE_DOS_HEADER *d = (void *)GetModuleHandle(NULL);
    IMAGE_NT_HEADERS *nt = (void *)((char *)d + d->e_lfanew);
    IMAGE_SECTION_HEADER *s = IMAGE_FIRST_SECTION(nt);
    int i, found = 0;
    for (i = 0; i < nt->FileHeader.NumberOfSections; i++, s++) {
        char *base = (char *)d + s->VirtualAddress;
        if (!strncmp((char *)s->Name, "PyRuntim", 8))
            found |= 1 * ((char *)&rt >= base && (char *)&rt < base + s->Misc.VirtualSize);
        if (!strncmp((char *)s->Name, "mysect", 6))
            found |= 2 * ((char *)&ms >= base && (char *)&ms < base + s->Misc.VirtualSize);
    }
    printf("%d %d\n", found, rt + ms + plain);
    return 0;
}
