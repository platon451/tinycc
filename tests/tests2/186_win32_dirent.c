#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <direct.h>
#include <dirent.h>
#include <unistd.h>

static void list(DIR *d)
{
    struct dirent *e;
    int n = 0, found = 0;
    while ((e = readdir(d)))
        n++, found += !strcmp(e->d_name, "f") && e->d_namlen == 1;
    printf("%d %d\n", n, found);
}

int main()
{
    DIR *d;
    _mkdir("dirent.tmp");
    fclose(fopen("dirent.tmp/f", "w"));
    d = opendir("dirent.tmp");
    errno = 0;
    list(d);
    printf("%d %d\n", readdir(d) == NULL, errno);
    rewinddir(d);
    list(d);
    closedir(d);
    d = opendir("dirent.tmp/");
    list(d);
    closedir(d);
    printf("%d %d\n", opendir("dirent.tmp/x") == NULL, errno == ENOENT);
    printf("%d\n", getpid() > 0);
    printf("%lld %lld\n", lldiv(-7LL << 40, 2LL << 40).quot, lldiv(-7, 2).rem);
    remove("dirent.tmp/f");
    _rmdir("dirent.tmp");
    return 0;
}
