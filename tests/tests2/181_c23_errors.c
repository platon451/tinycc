/* invalid C23 code */
#if defined test_auto_no_init
auto x;
#elif defined test_auto_pointer
auto *p = 0;
#elif defined test_auto_param
int f(auto x);
#elif defined test_constexpr_no_init
constexpr int n;
#elif defined test_constexpr_not_constant
int i;
constexpr int n = i;
#elif defined test_constexpr_assign
constexpr int n = 1;
void f(void) { n = 2; }
#elif defined test_nullptr_arithmetic
void *p = nullptr + 1;
#elif defined test_attribute_syntax
[[nodiscard] int x;
#elif defined test_struct_differs
struct s { int a; };
struct s { long a; };
#elif defined test_enum_differs
enum e { A };
enum e { A = 1 };
#elif defined test_vla_init
void f(int n) { int a[n] = { 1 }; }
#elif defined test_embed_not_found
char a[] = {
#embed "not_there"
};
#elif defined test_va_opt
#define M(...) __VA_OPT__ 1
int a = M(1);
#elif defined test_string_prefixes
int a = sizeof(u"a" U"b");
#elif defined test_u8_char
int a = u8'é';
#elif defined test_ucn
int \u00g9;
#elif defined test_bitint_width
_BitInt(65) a;
#elif defined test_constexpr_range
constexpr signed char c = 200;
#elif defined test_constexpr_bool_range
constexpr _Bool b = 2;
#elif defined test_constexpr_float_to_int
constexpr int i = 1.0;
#elif defined test_constexpr_pointer_nonnull
int g;
constexpr int *p = &g;
#elif defined test_struct_deep_differs
struct s { struct { struct { struct { struct { int a; } n4; } n3; } n2; } n1; };
struct s { struct { struct { struct { struct { float b; } n4; } n3; } n2; } n1; };
#endif
