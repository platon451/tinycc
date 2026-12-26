#include <stdio.h>
#include "threads.h"

/* __declspec(thread) must give each thread its own copy */

__declspec(thread) int t_init = 1, t_second = 2;
int __declspec(thread) t_after_type = 3;
static __declspec(thread) int t_static = 4;
extern __declspec(thread) int t_extern;
__declspec(thread) int t_zero;
int shared = 100;

/* still usable as an ordinary identifier */
static int thread = 7;

static int count(void)
{
    static __declspec(thread) int n = 10;
    return ++n;
}

static void show(const char *who)
{
    printf("%s: %d %d %d %d %d %d\n", who,
        t_init, t_second, t_after_type, t_static, t_extern, t_zero);
}

static void *thread_func(void *arg)
{
    show("thread start");
    printf("own address: %d\n", (int *)arg != &t_init);
    t_init = t_second = t_after_type = t_static = t_extern = t_zero = 50;
    shared = 200;
    printf("count: %d\n", count());
    show("thread end");
    return NULL;
}

int main(void)
{
    pthread_t t;

    count();
    printf("count: %d\n", count());
    t_init = 11;
    show("main before");
    pthread_create(&t, NULL, thread_func, &t_init);
    pthread_join(t, NULL);
    show("main after");
    printf("count: %d\n", count());
    printf("shared: %d %d\n", shared, thread);
    return 0;
}

__declspec(thread) int t_extern = 5;
