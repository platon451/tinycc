/* C23: repeated and compatible tag definitions, empty initializer for VLA */
#include <stdio.h>

struct s { int a; struct s *next; unsigned b : 3, : 2, c : 4; };
struct s { int a; struct s *next; unsigned b : 3, : 2, c : 4; };
union u { int i; float f; struct { char x, y; }; };
union u { int i; float f; struct { char x, y; }; };
enum e { A, B = 5, C };
enum e { A, B = 5, C };
enum e { B = A + 5, C, A = 0 };
typedef enum e outer_e;
enum fx : unsigned char { FA = 200 };
enum fx : unsigned char { FA = 200 };
typedef struct t { double d[2]; int (*f)(struct t *, int); } t;
typedef struct t { double d[2]; int (*f)(struct t *, int); } t;

#define PAIR(T) struct pair_##T { T first, second; }
PAIR(int) make(int a, int b) { return (PAIR(int)){ a, b }; }
static int add(PAIR(int) p) { return p.first + p.second; }
static int sum(struct s *p) { return p ? p->a + p->c + sum(p->next) : 0; }
static int get(enum e e) { return e; }
static int getp(enum e *p) { return *p; }

static int vla(int n)
{
    int a[n] = {}, i, s = 0;
    struct s b[n][2] = {};
    for (i = 0; i < n; i++) {
        s += a[i] + b[i][1].a + (b[i][0].next != 0);
        a[i] = b[i][1].a = 1000;
        b[i][0].next = b[i];
    }
    return s + (int)(sizeof a / sizeof *a);
}

typedef struct { int x; } anon1;
typedef struct { int x; } anon2;

int main(void)
{
    anon2 a2 = { 0 };
    PAIR(int) p = make(3, 4), *q = &p;
    printf("%d %d\n", add(p), add(*q));
    {
        /* compatible with the types of the outer scope */
        struct s { int a; struct s *next; unsigned b : 3, : 2, c : 4; };
        enum e { A, B = 5, C };
        struct s y = { 10, 0, 1, 2 }, x = { 20, &y, 1, 3 };
        struct s *px = &x;
        enum e e = C;
        printf("%d %d\n", sum(px), get(e));
        printf("%d\n", _Generic(px, int: 1, default: 2));
        enum e *ep = &e;
        printf("%d %d\n", getp(ep), __builtin_types_compatible_p(outer_e *, typeof(ep)));
    }
    {
        /* enum with different content is not compatible */
        enum e { A = 0, B = 5, C = 7 };
        printf("%d\n", __builtin_types_compatible_p(outer_e *, enum e *));
    }
    {
        /* not compatible */
        struct s { int a; } z = { 1 };
        struct s o;
        o = z;
        printf("%d %d\n", o.a, (int)sizeof(struct s) == (int)sizeof(int));
    }
    printf("%d %d %d %d\n", A, B, C, FA);
    printf("%d\n", _Generic(a2, anon1: 1, anon2: 2));
    for (int i = 1; i < 40; i += 13)
        printf("vla %d\n", vla(i));
    return 0;
}
