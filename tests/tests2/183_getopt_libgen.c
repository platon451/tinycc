#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <errno.h>
#include <getopt.h>
#include <libgen.h>
#include <unistd.h>
#include <sys/param.h>

static int flag;
static const struct option longopts[] = {
    { "all", no_argument, NULL, 'a' },
    { "file", required_argument, NULL, 'f' },
    { "level", optional_argument, NULL, 'l' },
    { "flag", no_argument, &flag, 5 },
    { "flat", no_argument, NULL, 'F' },
    { NULL }
};

static void test(const char *opts, int lng, const char *line)
{
    char buf[200], *argv[20], *p;
    int argc = 0, c;
    printf("%s [%s]:", line, opts);
    strcpy(buf, line);
    for (p = strtok(buf, " "); p; p = strtok(NULL, " "))
        argv[argc++] = p;
    argv[argc] = NULL;
#ifdef __APPLE__
    optind = 1;
#else
    optind = 0; /* start again */
#endif
    opterr = flag = 0;
    while ((c = lng ? (lng > 1 ? getopt_long_only : getopt_long)
                        (argc, argv, opts, longopts, NULL)
                    : getopt(argc, argv, opts)) != -1) {
        if (c > 1)
            printf(" %c", c);
        else
            printf(" %d", c);
        if (c == ':' || (c == '?' && optopt))
            printf("(%c)", optopt);
        else if (c != '?' && optarg)
            printf("=%s", optarg);
    }
    printf(" flag %d rest", flag);
    while (optind < argc)
        printf(" %s", argv[optind++]);
    printf("\n");
}

static void path(const char *s)
{
    char a[50], b[50];
    strcpy(a, s);
    strcpy(b, s);
    printf("'%s' '%s'", s, dirname(a));
    printf(" '%s'\n", basename(b));
}

int main(void)
{
    test("abf:", 0, "x -ab -f one -ftwo three four");
    test("ab", 0, "x -a -- -b c");
    test("ab", 0, "x -az -b - c");
    test(":af:", 0, "x -a -f");
    test("af:l::", 1, "x --all y --file=1 --file 2 -l -l3 --level --level=4 z");
    test("af:l::", 1, "x p -a q r -f 1 s -- -a");
    test("af:l::", 1, "x --fla --nope --al --flag --fi 7");
    test(":af:", 1, "x --file");
    test("+af:", 1, "x -a y -a");
    test("-af:", 1, "x -a y -a");
    test("af:l::", 2, "x -all --all -file=1 -file 2 -a -f 3 -l4 y -nope");

    path("/usr/lib");
    path("/usr/");
    path("usr");
    path("/");
    path("a/b//");
    path("");
#ifdef _WIN32
    char s[] = "C:\\dir\\f.c", t[] = "C:\\dir\\f.c", u[] = "C:\\f", v[] = "C:f";
    if (strcmp(basename(s), "f.c") || strcmp(dirname(t), "C:\\dir")
        || strcmp(dirname(u), "C:\\") || strcmp(basename(v), "f"))
        printf("wrong\n");
#endif
    printf("%d %d %d\n", strcasecmp("AbC", "aBc"), strncasecmp("ABx", "aby", 2),
           ELOOP != EOVERFLOW && EAFNOSUPPORT != ELOOP && MAXPATHLEN >= 260);
    return 0;
}
