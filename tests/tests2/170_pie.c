/* position independent executables, also from objects of another compiler */
/* before the headers, since those of glibc may disable __attribute__ */
extern int undefined_var __attribute__((weak));
void undefined_func(void) __attribute__((weak));

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char **environ;

static int var = 7;
static int *ptr = &var;
int global = 8;
int *global_ptr = &global;
int (*func_ptr)(const char *) = puts;
FILE *const *stream_ptr = &stdout; /* const in musl */
const char *const strings[] = { "one", "two" };

static int cmp(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

int main(void)
{
    int a[4] = { 3, 1, 4, 2 };
    unsigned char h[20];
    FILE *f = fopen("/proc/self/exe", "rb");

    if (!f || fread(h, 1, sizeof h, f) != sizeof h)
        return 1;
    fclose(f);
    /* data in a shared library */
    fprintf(stdout, "%s\n", h[16] == 3 ? "pie" : h[16] == 2 ? "no-pie" : "?");
    fprintf(*stream_ptr, "%d %d\n", *stream_ptr == stdout, environ != NULL);
    qsort(a, 4, sizeof a[0], cmp);
    printf("%d %d %d %d\n", a[0], a[1], a[2], a[3]);
    printf("%d %d %s %s\n", *ptr, *global_ptr, strings[0], strings[1]);
    func_ptr(func_ptr == puts ? "same function" : "different");
    printf("%d %d\n", &undefined_var == NULL, undefined_func == NULL);
    return 0;
}
