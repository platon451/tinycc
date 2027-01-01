#ifndef _GETOPT_H
#define _GETOPT_H

#define no_argument 0
#define required_argument 1
#define optional_argument 2

struct option {
    const char *name;
    int has_arg, *flag, val;
};

extern char *optarg;
extern int optind, opterr, optopt;

int getopt(int argc, char *const *argv, const char *opts);
int getopt_long(int argc, char *const *argv, const char *opts,
                const struct option *longopts, int *index);
int getopt_long_only(int argc, char *const *argv, const char *opts,
                     const struct option *longopts, int *index);

#endif
