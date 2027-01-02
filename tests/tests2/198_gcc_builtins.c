/* gcc builtins that work without including a header */
int printf(const char *, ...);

#define CHECK(x) printf("%s: %s\n", #x, (x) ? "ok" : "FAILED")

struct S { float a, b; };

static int calls;
static int *count(int *p) { calls++; return p; }

static int trap_if(int x)
{
    if (x)
        __builtin_trap();
    return x ? __builtin_trap(), 1 : 2;
}

static void test_atomic_n(void)
{
    signed char c = -1;
    unsigned short s = 65535;
    int i = 1, e = 1, *p = &i, *q = 0;
    long long l = 0;
    _Bool b = 0;
    const int k = 7;
    _Atomic int a = 3;
    __typeof__(__atomic_load_n(&k, __ATOMIC_RELAXED)) copy;

    copy = __atomic_load_n(&k, __ATOMIC_RELAXED);
    CHECK(copy == 7);
    CHECK(__atomic_load_n(&c, __ATOMIC_ACQUIRE) == -1);
    CHECK(__atomic_load_n(&s, __ATOMIC_SEQ_CST) == 65535);
    __atomic_store_n(&b, 256, __ATOMIC_RELEASE);
    CHECK(b == 1);
    __atomic_store_n(&l, -5, __ATOMIC_SEQ_CST);
    CHECK(l == -5);
    __atomic_store_n(count(&i), 10, __ATOMIC_RELAXED);
    CHECK(calls == 1 && i == 10);
    CHECK(__atomic_exchange_n(&q, p, __ATOMIC_ACQ_REL) == 0 && q == p);
    CHECK(__atomic_load_n(__atomic_load_n(&q, 0), 0) == 10);
    CHECK(!__atomic_compare_exchange_n(&i, &e, 2, 0, 5, 5) && e == 10);
    CHECK(__atomic_compare_exchange_n(&i, &e, 2, 0, 5, 5) && i == 2);
    CHECK(__atomic_compare_exchange_n(&q, &p, 0, 0, 5, 0) && !q);
    CHECK(__atomic_exchange_n(&a, 4, __ATOMIC_SEQ_CST) == 3 && a == 4);
    CHECK(__atomic_fetch_nand(&i, 3, __ATOMIC_SEQ_CST) == 2 && i == -3);
    CHECK(sizeof __atomic_load_n(&c, calls++) == 1 && calls == 1);

    b = 0;
    CHECK(!__atomic_test_and_set(&b, __ATOMIC_ACQUIRE) && b);
    CHECK(__atomic_test_and_set(&b, __ATOMIC_ACQUIRE));
    __atomic_clear(&b, __ATOMIC_RELEASE);
    CHECK(!b);
    __atomic_thread_fence(__ATOMIC_SEQ_CST);
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
}

static void test_atomic_generic(void)
{
    double d = 1.5, d2 = 2.5, d3;
    _Alignas(8) struct S s = { 1, 2 };
    struct S s2 = { 3, 4 }, s3;
    int i = 5, j = 6, r[3], *p = r;
    volatile int k = 1;

    __atomic_exchange(&d, &d2, &d3, __ATOMIC_SEQ_CST);
    CHECK(d == 2.5 && d3 == 1.5);
    CHECK(__atomic_compare_exchange(&d, &d2, &d3, 0, 5, 5) && d == 1.5);
    __atomic_store(&s, &s2, __ATOMIC_SEQ_CST);
    __atomic_load(&s, &s3, __ATOMIC_SEQ_CST);
    CHECK(s3.a == 3 && s3.b == 4);
    __atomic_load(&i, r, __ATOMIC_SEQ_CST);
    __atomic_load(&i, p + k, __ATOMIC_SEQ_CST);
    __atomic_exchange(&i, &j, &p[k + 1], __ATOMIC_SEQ_CST);
    CHECK(r[0] == 5 && r[1] == 5 && r[2] == 5 && i == 6);
}

static void test_atomic_struct(void)
{
    struct A { char c; _Atomic struct S s; } a[2];
    struct S s = { 1, 2 }, s2;
    _Atomic struct { char c[4]; } c4;
    int i, n = 0;

    CHECK(_Alignof(struct S) == 4 && sizeof(struct A) == 16);
    CHECK(_Alignof(__typeof__(c4)) == 4);
    for (i = 0; i < 2; i++) {
        __atomic_store((struct S *)&a[i].s, &s, __ATOMIC_SEQ_CST);
        __atomic_load((struct S *)&a[i].s, &s2, __ATOMIC_SEQ_CST);
        n += s2.a == 1 && s2.b == 2;
    }
    CHECK(n == 2);
}

static void test_mem(void)
{
    char a[8], b[8];
    int n = 0, *null = 0;

    CHECK(__builtin_memset(a, 'x', 8) == a && a[7] == 'x');
    CHECK(__builtin_memcpy(b, a, 8) == b && !__builtin_memcmp(a, b, 8));
    b[0] = 'y';
    CHECK(__builtin_memmove(b + 1, b, 7) == b + 1 && b[1] == 'y');
    CHECK(__builtin_memcmp(a, b, 8) < 0);

    __builtin_prefetch(null);
    __builtin_prefetch(&null[100], 1);
    __builtin_prefetch((n++, a), 0, 3);
    CHECK(n == 1);
    CHECK(trap_if(0) == 2);
}

int main(void)
{
    test_atomic_n();
    test_atomic_generic();
    test_atomic_struct();
    test_mem();
    return 0;
}
