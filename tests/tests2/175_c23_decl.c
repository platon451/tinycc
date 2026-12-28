/* C23: auto, constexpr, nullptr, attributes */
#include <stdio.h>
#include <stddef.h>

#define T(x) _Generic((x), bool: "bool", char: "char", int: "int", \
    unsigned: "unsigned", long long: "long long", float: "float", \
    double: "double", char *: "char *", const char *: "const char *", \
    int *: "int *", const int *: "const int *", nullptr_t: "nullptr_t", \
    void *: "void *", int (*)(int): "function", struct s: "struct s", \
    default: "other")

struct s { int a, b; unsigned bf : 3; };

/* attributes */
[[nodiscard]] int f(int);
[[deprecated("old"), gnu::unused]] static int g(void) { return 1; }
[[noreturn]] void stop(void);
struct [[gnu::packed]] pk { char c; int i; };
struct al { char c; [[gnu::aligned(16)]] char d; char e [[gnu::aligned(8)]]; };
enum [[maybe_unused]] e { E1 [[deprecated]] = 5, E2 };
typedef int td [[maybe_unused]];
[[maybe_unused]] static int arr[2] [[vendor::thing(1, (2))]] = { 1, 2 };
[[]] int f([[maybe_unused]] int x [[]]) { return x + 1; }
[[using_nothing]];

#if __has_c_attribute(nodiscard) < 202003 || !__has_c_attribute(noreturn)
# error __has_c_attribute
#endif
#if __has_c_attribute(foo) || __has_c_attribute(gnu::foo)
# error __has_c_attribute
#endif
#ifndef __has_c_attribute
# error __has_c_attribute
#endif

/* file scope */
auto gd = 1.5;
static auto gi = 7, gj = 8;
const auto gs = "abc";
constexpr int N = 4;
constexpr double PI = 3.25;
constexpr float HF = 0.5f;
constexpr unsigned char UC = 255;
constexpr int *NP = nullptr;
constexpr struct s CS = { 1, 2, 3 };
constexpr int CA[] = { 1, 2, 3 };
constexpr auto CL = 1LL << 40;
constexpr int SUM = N * 2 + (int)PI + sizeof(CA) / sizeof(CA[0]);
constexpr int CBR = { 6 }, CBE = {};
constexpr bool BT = true;
int garr[N * 2];
static int ginit = N + SUM;
static double dinit = PI * 2;
static const int *gptr = &N;
enum { FROM_CONST = N + 1 };
struct bits { unsigned b : N; };
static_assert(N == 4 && SUM == 14 && PI > 3 && sizeof(garr) == 8 * sizeof(int));

static const char *null(nullptr_t p) { return p == nullptr ? "null" : "?"; }
static int isnull(const char *p) { return p == nullptr; }

static int sw(int x)
{
    switch (x) {
    case N:
        x = 1;
        [[fallthrough]];
    case N + 1:
        return x + 10;
    [[likely]] default:
        return 0;
    }
}

int main(void)
{
    int a[3] = { 1, 2, 3 };
    const int ci = 3;
    volatile int vi = 9;
    struct s s1 = { 1, 2, 3 };
    int calls = 0;

    auto x = 1.5;
    auto p = a;
    auto pc = &ci;
    auto c = ci;
    auto v = vi;
    auto b = +s1.bf;
    auto st = s1;
    auto fp = f;
    auto str = "xyz";
    auto t = true;
    auto n = nullptr;
    auto cl = (struct s){ 7, 8, 1 };
    auto once = ++calls;
    static auto sl = 3u;
    auto cond = calls ? 1 : 2.0;
    printf("%s %s %s %s %s\n", T(x), T(p), T(pc), T(&c), T(&v));
    printf("%s %s %s %s\n", T(st), T(fp), T(str), T(t));
    printf("%s %s %s %s\n", T(n), T(sl), T(cond), T(gd));
    printf("%g %d %d %d %d %d\n", x, p[2], *pc, c, v, (int)b);
    printf("%d %d %s %d %d %u %g\n", st.b, fp(1), str, cl.a, once, sl, cond);
    printf("%d %g %d %d %s\n", calls, gd, gi, gj, gs);
    for (auto i = 0; i < 2; i++)
        printf("i%d ", i);
    auto int old = 5;
    printf("%d %d\n", old, (int)sizeof(old));

    /* constexpr */
    constexpr int M = N + 1;
    constexpr char ch = 'x';
    constexpr long double LD = 2.5L;
    int local[M] = { M };
    static int stat = M * 2;
    const int *q = &M;
    printf("%d %d %d %d\n", M, (int)sizeof(local), stat, *q);
    printf("%d %g %g %d %d %d\n", SUM, PI, HF, UC, NP == nullptr, BT);
    printf("%d %d %lld %c %g\n", CS.b, CA[2], CL, ch, (double)LD);
    printf("%d %g %d %d\n", ginit, dinit, *gptr, FROM_CONST);
    printf("%s %s %s\n", T(M), T(PI), T(&N));
    printf("%d %d %d %d\n", sw(4), sw(5), sw(6), *&(N));
    if (0) {
        constexpr int D = 3;
        int d[D];
        printf("%d\n", (int)sizeof d);
    }
    for (constexpr int K = 2; calls < K; calls++)
        printf("loop %d\n", K);

    /* empty initializers */
    int zi = {}, *zp = {};
    double zd = {};
    static long long zs = {};
    printf("%d %d %g %lld\n", zi, zp == 0, zd, zs);

    /* nullptr */
    char *np = nullptr;
    int (*nf)(int) = nullptr;
    nullptr_t nn = nullptr;
    np = nn;
    printf("%d %d %d\n", np == nullptr, nf == nullptr, !nullptr);
    printf("%s %d %d\n", null(nullptr), isnull(nullptr), isnull("a"));
    printf("%s %s %d\n", T(nullptr), T(1 ? nullptr : str), (void *)nullptr
           ? 1 : 2);
    printf("%d %d\n", nullptr ? 1 : 2, (int)(sizeof(nullptr) == sizeof(void *)));
    bool nb = nullptr;
    printf("%d %d\n", nb, nullptr == nn && !nn);

    /* attributes */
    printf("%d %d %d %d\n", (int)sizeof(struct pk), (int)offsetof(struct al, d),
           (int)offsetof(struct al, e), E2);
    [[maybe_unused]] int unused;
    [[maybe_unused]] td u2 = 3;
    [[gnu::aligned(16)]] char ac;
    printf("%d %d %d\n", arr[1], u2, (int)((size_t)&ac % 16));
    {
        constexpr int L1 = { 9 }, L2 = {};
        int a[L1 + L2 + 1];
        static_assert(CBR == 6 && CBE == 0 && L1 == 9 && L2 == 0);
        printf("constexpr braces %d %d %d %d %zu\n", CBR, CBE, L1, L2,
               sizeof(a) / sizeof(a[0]));
    }
    if (calls) [[likely]]
        printf("likely %d\n", g());
    [[maybe_unused]] lab:
    return 0;
}

void stop(void) { for (;;); }
