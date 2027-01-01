#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <direct.h>
#include <dirent.h>
#include <strings.h>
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
    FILE *f;
    char **argv, s[] = "a,b", *p;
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
    printf("%d %d %e\n", getpid() > 0, ffs(8), 1.0);
    printf("%lld %lld\n", lldiv(-7LL << 40, 2LL << 40).quot, lldiv(-7, 2).rem);
    f = fopen("dirent.tmp/f", "r+");
    printf("%d %d", usleep(1), ftruncate(fileno(f), 5));
    fseeko(f, 0, SEEK_END);
    printf(" %d\n", (int)ftello(f));
    fclose(f);
    printf("%s", strtok_r(s, ",", &p));
    printf(" %s\n", strtok_r(NULL, ",", &p));
    putenv("TCC_ENV=1");
    for (argv = environ; *argv && strcmp(*argv, "TCC_ENV=1"); ++argv);
    printf("%d\n", *argv != NULL);
    remove("dirent.tmp/f");
    _rmdir("dirent.tmp");
    return 0;
}
