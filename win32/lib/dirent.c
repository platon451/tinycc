/* opendir() and friends */
#include <dirent.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

void rewinddir(DIR *d)
{
    if (d->dd_handle != -1)
        _findclose(d->dd_handle);
    d->dd_handle = _findfirst(d->dd_name, &d->dd_dta);
    d->dd_stat = d->dd_handle == -1 ? -1 : 0;
}

DIR *opendir(const char *name)
{
    size_t n = name ? strlen(name) : 0;
    DIR *d;
    if (!n) {
        errno = ENOENT;
        return NULL;
    }
    d = malloc(sizeof *d + n + 2);
    if (!d)
        return NULL;
    strcpy(d->dd_name, name);
    strcpy(d->dd_name + n, strchr("/\\:", name[n - 1]) ? "*" : "\\*");
    d->dd_handle = -1;
    rewinddir(d);
    if (d->dd_handle == -1)
        free(d), d = NULL;
    return d;
}

struct dirent *readdir(DIR *d)
{
    int e = errno;
    if (d->dd_stat < 0)
        return NULL;
    if (d->dd_stat && _findnext(d->dd_handle, &d->dd_dta)) {
        d->dd_stat = -1;
        errno = e; /* the end is not an error */
        return NULL;
    }
    d->dd_stat++;
    d->dd_dir.d_name = d->dd_dta.name;
    d->dd_dir.d_namlen = strlen(d->dd_dta.name);
    return &d->dd_dir;
}

int closedir(DIR *d)
{
    int ret;
    if (!d) {
        errno = EBADF;
        return -1;
    }
    ret = _findclose(d->dd_handle) == 0 ? 0 : -1;
    free(d);
    return ret;
}
