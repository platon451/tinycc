/* joining of narrow and wide strings */
#include <stdio.h>
#include <wchar.h>

#define N(a) (int)(sizeof (a) / sizeof *(a))

wchar_t g1[] = L"a" "bc";
const wchar_t g2[] = "xé" L"y" "z";
wchar_t *ptrs[] = { L"one", "t" L"wo" "3" };
int expr[] = { "ab" "cd"[2], L"ab" "cd"[3] };

static void show(const wchar_t *p, int n)
{
    printf("%d:", n);
    while (n--)
        printf(" %x", *p++);
    printf("\n");
}

int main(void)
{
    wchar_t l[8] = L"" "local";
    show(g1, N(g1));
    show(g2, N(g2));
    show(ptrs[1], 5);
    show(l, N(l));
    show("ab" "c" L"d", N("ab" "c" L"d"));
    show(L"q" "€", N(L"q" "€"));
    printf("%c %c %s\n", expr[0], expr[1], "nar" "row");
    return 0;
}
