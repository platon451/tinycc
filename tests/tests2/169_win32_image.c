/* image header defaults, address randomization, weak undefined symbols */
#include <windows.h>
#include <stdio.h>
#include <stdint.h>

__attribute__((weak)) void undefined_func(void);
extern __attribute__((weak)) int undefined_var;
extern __attribute__((weak)) int undefined_arr[];
__attribute__((weak)) int defined_func(void) { return 42; }

static int var = 7;
static int *ptr = &var; /* needs a base relocation */
void (*weak_ptr)(void) = undefined_func; /* must not get one */

int main(void)
{
    char *base = (char *)GetModuleHandle(NULL);
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)base;
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + dos->e_lfanew);

    printf("os version %d.%d\n",
        nt->OptionalHeader.MajorOperatingSystemVersion,
        nt->OptionalHeader.MinorOperatingSystemVersion);
    printf("subsystem version %d.%d\n",
        nt->OptionalHeader.MajorSubsystemVersion,
        nt->OptionalHeader.MinorSubsystemVersion);
    printf("dll characteristics %04x\n", nt->OptionalHeader.DllCharacteristics);
    printf("relocs stripped %d\n",
        nt->FileHeader.Characteristics & IMAGE_FILE_RELOCS_STRIPPED);
    printf("above 4GB %d\n", (uintptr_t)base >> 32 != 0);
    printf("%d %d\n", *ptr, ptr == &var);
    printf("weak %d %d %d\n", undefined_func == NULL, &undefined_var == NULL,
        weak_ptr == NULL);
    printf("weak %d\n", (int)(uintptr_t)&undefined_arr[2000]);
    if (defined_func)
        printf("%d\n", defined_func());
    return 0;
}
