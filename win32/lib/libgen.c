/* basename() and dirname() */
#include <string.h>
#include <libgen.h>

#define SEP(c) ((c) == '/' || (c) == '\\')

/* skip the drive letter */
static char *root(char *p)
{
    return *p && p[1] == ':' ? p + 2 : p;
}

char *basename(char *path)
{
    char *p, *e;
    if (!path || !*(p = root(path)))
        return ".";
    e = p + strlen(p);
    while (e > p + 1 && SEP(e[-1]))
        *--e = 0;
    while (e > p && !SEP(e[-1]))
        --e;
    return *e ? e : p;
}

char *dirname(char *path)
{
    char *p, *e;
    if (!path || !*path)
        return ".";
    p = root(path);
    e = p + strlen(p);
    while (e > p && SEP(e[-1]))
        --e;
    while (e > p && !SEP(e[-1]))
        --e;
    while (e > p + 1 && SEP(e[-1]))
        --e;
    if (e == p) {
        if (SEP(*p))
            ++e;
        else if (p == path)
            return ".";
    }
    *e = 0;
    return path;
}
