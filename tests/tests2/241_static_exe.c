/* static linking, with threads, TLS and IFUNC symbols (strlen in glibc) */
#include <stdio.h>
#include <string.h>
#include <pthread.h>

static __thread int t = 3;
size_t (*len)(const char *) = strlen;

static void *f(void *arg)
{
    printf("thread %d %s\n", ++t, (char *)arg);
    return NULL;
}

int main(void)
{
    pthread_t p;
    char buf[20];

    strcpy(buf, "hello");
    printf("%s %d %d %g\n", buf, (int)strlen(buf), (int)len(buf), 1.5);
    pthread_create(&p, NULL, f, "x");
    pthread_join(p, NULL);
    printf("main %d\n", t);
    return 0;
}
