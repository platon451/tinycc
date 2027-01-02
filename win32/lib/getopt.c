/* getopt(), getopt_long() and getopt_long_only(), working like the GNU versions */
#include <stdio.h>
#include <string.h>
#include <getopt.h>

char *optarg;
int optind = 1, opterr = 1, optopt;
static char *p; /* rest of '-abc' */
static int only; /* allow '-option' */

static int error(char **argv, const char *msg, const char *name, int len)
{
    if (opterr)
        fprintf(stderr, "%s: %s -- %.*s\n", argv[0], msg, len, name);
    return '?';
}

static int parse(char **argv, const char *opts, const struct option *lo, int *index)
{
    char *a = argv[optind], *arg;
    const char *s;
    int colon = *opts == ':', c, n, i, m, found, has_arg;

    if (!p) {
        if (!a || *a != '-' || !a[1])
            return -1;
        if (!strcmp(a, "--"))
            return ++optind, -1;
        p = a + 1;
    }
    if (lo && p == a + 1
        && (*p == '-' || (only && (p[1] || !strchr(opts, *p))))) {
        a += 1 + (*p == '-');
        n = strcspn(a, "=");
        for (i = found = m = 0; lo[i].name; i++)
            if (n && !strncmp(a, lo[i].name, n)) {
                m = i, ++found;
                if (!lo[i].name[n]) {
                    found = 1;
                    break;
                }
            }
        if (!found && a == p && strchr(opts, *p))
            goto short_option;
        p = NULL;
        ++optind;
        optopt = 0;
        if (found != 1)
            return error(argv, found ? "ambiguous option" : "unknown option", a, n);
        c = lo[m].val;
        has_arg = lo[m].has_arg;
        arg = a[n] ? a + n + 1 : NULL;
        if (arg && !has_arg) {
            optopt = c;
            return error(argv, "option takes no argument", a, n);
        }
        if (index)
            *index = m;
        if (lo[m].flag)
            *lo[m].flag = c, c = 0;
    } else {
    short_option:
        lo = NULL;
        a = p, n = 1;
        c = *p++;
        if (!*p)
            p = NULL, ++optind;
        s = c == ':' ? NULL : strchr(opts, c);
        if (!s) {
            optopt = c;
            return error(argv, "unknown option", a, n);
        }
        has_arg = s[1] != ':' ? 0 : s[2] != ':' ? 1 : 2;
        arg = NULL;
        if (has_arg && p)
            arg = p, p = NULL, ++optind;
    }
    if (has_arg == 1 && !arg) {
        arg = argv[optind];
        if (!arg) {
            optopt = lo ? lo[m].val : c;
            return colon ? ':' : error(argv, "option requires an argument", a, n);
        }
        ++optind;
    }
    optarg = arg;
    return c;
}

int getopt_long(int argc, char *const *av, const char *opts,
                const struct option *lo, int *index)
{
    char **argv = (char **)av, *a;
    int mode = *opts, first, opt, i, j, r;

    if (mode == '+' || mode == '-')
        ++opts;
    if (!optind)
        optind = 1, p = NULL;
    optarg = NULL;
    first = opt = optind;
    a = argv[optind];
    if (mode == '-' && a && (*a != '-' || !a[1]))
        return optarg = a, ++optind, 1;
    if (mode != '+')
        while (argv[opt] && (argv[opt][0] != '-' || !argv[opt][1]))
            ++opt;
    if (!argv[opt])
        return -1;
    optind = opt;
    r = parse(argv, opts, lo, index);
    /* move the option before the other arguments */
    for (i = opt; i < optind; i++) {
        a = argv[i];
        for (j = i; j > first + i - opt; j--)
            argv[j] = argv[j - 1];
        argv[j] = a;
    }
    optind -= opt - first;
    return r;
}

int getopt(int argc, char *const *argv, const char *opts)
{
    return getopt_long(argc, argv, opts, NULL, NULL);
}

int getopt_long_only(int argc, char *const *argv, const char *opts,
                     const struct option *lo, int *index)
{
    int r;
    only = 1;
    r = getopt_long(argc, argv, opts, lo, index);
    only = 0;
    return r;
}
