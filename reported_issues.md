# Issues reported on tinycc-devel, 2019 to 2026

Collected from all 3,925 mails (967 threads) in the [tinycc-devel archive](https://lists.nongnu.org/archive/html/tinycc-devel/) from January 2019 to 1 January 2027, and compared with this fork (`mob` at 476c492d).

| Status | Issues | Meaning |
|---|---|---|
| open | 81 | still present here |
| unclear | 63 | could not be decided, mostly because the environment or input is missing |
| wontfix | 46 | intended, rejected by the maintainers or not a tcc bug |
| fixed | 361 | works now, or the fix is in the source |
| target-removed | 121 | only affects targets this fork has dropped |

How far to trust this:

- All high-severity open bugs were reproduced, except where the entry says otherwise. Tests ran on arm64 macOS and in an x86_64 Linux container (Debian 13; Alpine 3.21 for musl). Windows behaviour was not run for this list.
- Many "fixed" entries were decided by reading the source, the git history or the mails; the last column says which.
- The mails were read by AI agents, so an issue may be missing or summarised imprecisely. The linked mail is authoritative.
- Reports of the same open issue are merged. Entries under "fixed" may repeat.
- Savannah bugs for Windows are in `WINDOWS-ISSUES.md`.

## Open bugs

### High: wrong code, crashes (14)

#### sizeof of a struct with a VLA member gives 8 instead of 16

all · types · [2022-02/005](https://lists.nongnu.org/archive/html/tinycc-devel/2022-02/msg00005.html)

GCC allows a VLA array member in a struct, and sizeof(struct { char b[k]; }) with const k = 16 should be 16. tcc returns 8, which is too small for the object. Checked by running it: prints 8, clang prints 16.

```
#include <stdio.h>
int main(void){ const int k = 16; printf("%zu\n", sizeof(struct { char b[k]; })); return 0; }
```

#### tcc -run crashes with gcc objects that use library data such as stderr

Linux · linker · [2022-12/010](https://lists.nongnu.org/archive/html/tinycc-devel/2022-12/msg00010.html)

With -run or TCC_OUTPUT_MEMORY, gcc-built objects referencing undefined data (e.g. stderr) via R_X86_64_PC32 get a PLT slot, so the program crashes. Checked by running it: an object built with gcc -fPIE crashes, -fno-pic gives a relocation error, -fPIC works.

```
/* gcc -fPIE -c e.c; tcc e.o -run main.c */
#include <stdio.h>
void e(void) { fprintf(stderr, "ok\n"); }
```

#### Linux: glibc headers disable __attribute__, so packed and cleanup are ignored

Linux · headers · [2025-10/006](https://lists.nongnu.org/archive/html/tinycc-devel/2025-10/msg00006.html)

With glibc headers, __attribute__((cleanup(f))) is dropped from the compiled code and -E output, and __attribute__((packed)) has no effect (sizeof is 4, not 3, in a reported case). glibc's sys/cdefs.h defines __attribute__ as empty when __GNUC__ is not defined, and tcc defines __GNUC__ only in its macOS branch of include/tccdefs.h. Herman's workaround is #undef __attribute__ after the includes. Same root cause as 2025-11-20 (packed). Checked by running it: `sizeof(struct epoll_event)` is 16 instead of 12 with glibc 2.41, so epoll code uses the wrong layout; packed structs and cleanup are ignored too.

```
#include <stdio.h>
struct __attribute__((__packed__)) S { char a; short b; };
/* gcc: sizeof 3; tcc with glibc on Linux: 4 */
```

#### x86_64 Linux: structs mixing integer and double members are passed in the wrong registers

Linux · codegen · [2026-04/014](https://lists.nongnu.org/archive/html/tinycc-devel/2026-04/msg00014.html)

A struct whose eightbytes are INTEGER then SSE is classified as one integer class, so its double is passed in %rsi instead of %xmm0; calls to gcc/clang code break. Checked by running it: calls between tcc and gcc objects give wrong values in both directions, also with the double first.

```
struct S {long x; double y;}; double f(struct S b){return b.y;} double g(void){struct S b={1,2.0}; return f(b);}
```

#### arm64 macOS: stack arguments smaller than 8 bytes are not packed as Apple requires

macOS · codegen · [2026-05/023](https://lists.nongnu.org/archive/html/tinycc-devel/2026-05/msg00023.html), [2026-10/005](https://lists.nongnu.org/archive/html/tinycc-devel/2026-10/msg00005.html)

Named stack arguments past x0-x7/v0-v7 get 8-byte slots instead of Apple's natural size, so a clang caller and a tcc callee disagree on int8/16/32 and float arguments. Checked by running it: a clang function with 12 arguments gets `9 0 0 10` instead of `9 10 11 12` from a tcc caller; floats fail too. Breaks calls into system libraries with such arguments.

#### -bt: OutputDebugString's DBG_PRINTEXCEPTION_C treated as a fatal fault

Windows · runtime · [2026-07/049](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00049.html)

Under -bt the vectored exception handler sends unknown codes such as DBG_PRINTEXCEPTION_C (0x40010006) to its default branch, which exits, so programs calling OutputDebugString (directly or via Boehm GC) die. tccrun.c:1315-1340 has no case for DBG_PRINTEXCEPTION_C and ends in rt_exit(255); the reporter's patch 2/2 is not in the tree.

#### tccasm: asm(".section 1a") crashes in get_tok_str with a number token

all · asm · [2026-11/002](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00002.html)

Directives such as .section, .type, .pushsection, .reloc call get_tok_str(tok, NULL); a number or char token dereferences a NULL cvalue and crashes. Checked by running it: the compiler crashes.

```
int f(void) { asm(".section 1a"); return 0; }
```

#### tccasm: .size on an enum constant writes to the symbol table at the enum value

all · asm · [2026-11/002](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00002.html)

.size a, 1 where a is an enum constant writes st_size into symtab[5] (the enum value used as symbol index), a heap overflow under ASan. Checked by running it: the x86_64 compiler crashes with a large enum value; the arm64 one reports an error.

```
enum { a = 100000000 };
asm(".size a, 1");
```

#### Parser crash when the input ends right after '.' or '->' in a member access

all · parser · [2026-11/003](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00003.html)

EOF after 'v.' makes find_field() check an EOF token with !(v & SYM_FIELD), which is false for -1, and dereferences a NULL field. Checked by running it: the compiler crashes on arm64 macOS and as x86_64 cross compiler.

```
struct s { int x; } v; int f(void) { return v.
```

#### Statement expression in a file-scope function prototype crashes

all · parser · [2026-11/003](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00003.html)

int f(int a[({ 1; })]); at file scope calls new_scope() with a NULL cur_scope and crashes. Checked by running it: the compiler crashes on arm64 macOS and as x86_64 cross compiler.

```
int f(int a[({ 1; })]);
```

#### cleanup(1) attribute with a number crashes in global_identifier_push

all · parser · [2026-11/003](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00003.html)

__attribute__((cleanup(1))) indexes the identifier table with the number token. Checked by running it: the compiler crashes on arm64 macOS and as x86_64 cross compiler.

```
int x __attribute__((cleanup(1)));
```

#### -funsigned-char: '\201' is -127 instead of 129

all · parser · [2026-12/004](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00004.html)

With -funsigned-char a character constant above 127 gets a negative value; this broke ash variable expansion in a Linux userspace. Checked by running it: prints -127.

```
#include <stdio.h>
int main(void){ printf("%d\n", '\201'); return 0; }
```

#### x86_64: struct passed by value can lose its first word

Linux · codegen · [2026-12/076](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00076.html)

In gv() the second word of a two-register value is loaded after get_reg(), which may spill the first word, and vtop->r is then set to the stale register, so the struct argument carries the second word twice. Checked by running it: prints `1:10 20:20` instead of `1:10 2:20` on x86_64 Linux. The mail contains a fix for gv().

```
typedef struct { long long tag, val; } V;
typedef struct { long long n; V at[2]; } F;
int printf(const char *, ...);
void one(void) { }
void see(V a, V b) { printf("%lld:%lld %lld:%lld\n", a.tag, a.val, b.tag, b.val); }
void f(F *s) { ({ one(); for (int i = 0; i < 1; i++) see(s->at[0], s->at[1]); }); }
int main(void) { F s = { 2, { { 1, 10 }, { 2, 20 } } }; f(&s); return 0; }
```

#### Static struct initializer override keeps an omitted member's old value

all · codegen · [2026-12/077](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00077.html)

Re-initializing a whole element of a static array of structs keeps the old value of an omitted member (b stays 10 instead of 0); init_putz() assumes globals are already zero. Checked by running it: prints 10 for the static variable; a local variable is right.

```
struct S{unsigned a,b;}; static struct S x[1]={[0]={.a=1u,.b=10u},[0]={.a=2u}};
```

### Medium (14)

#### Static linking with glibc fails

Linux · linker · [2020-05/038](https://lists.nongnu.org/archive/html/tinycc-devel/2020-05/msg00038.html), [2022-05/016](https://lists.nongnu.org/archive/html/tinycc-devel/2022-05/msg00016.html)

Static linking against glibc fails because glibc's thread-local variables need TLS relocations that tcc did not handle. Checked by running it: unresolved `_Unwind_GetCFA`, `_Unwind_ForcedUnwind` and `__ehdr_start`; adding -lgcc_eh does not help. Static linking with musl works.

```
tcc -static hello.c
```

#### x86_64 inline asm rejects the 'J' shift-count constraint (Tor)

Linux · asm · [2021-03/015](https://lists.nongnu.org/archive/html/tinycc-devel/2021-03/msg00015.html)

The GCC constraint 'J' (constant 0-63) used by curve25519 code is rejected with 'unknown constraint'. Reproduced with ./x86_64-tcc -c: error 'unknown constraint J'.

```
int f(void) { long x = 1; asm("shl %1, %0" : "=r"(x) : "J"(5), "0"(x)); return (int)x; }
```

#### macOS: linker option -undefined is rejected

macOS · linker · [2022-01/005](https://lists.nongnu.org/archive/html/tinycc-devel/2022-01/msg00005.html)

libtool and configure checks on macOS pass -undefined, -single_module and -force_load, which tcc rejects as unsupported, so the build stops. Checked by running it: `-Wl,-undefined,dynamic_lookup` is rejected; -single_module is accepted; -force_load was not checked.

```
tcc -Wl,-undefined,dynamic_lookup -shared x.c -o x.dylib
```

#### __int128 / unsigned __int128 not supported

all · types · [2023-02/003](https://lists.nongnu.org/archive/html/tinycc-devel/2023-02/msg00003.html), [2026-01/047](https://lists.nongnu.org/archive/html/tinycc-devel/2026-01/msg00047.html)

Code using the __int128 type, which newer GCC/Clang headers use, fails to compile. Reproduced: a file containing `__int128 x = 1;` gives an error.

```
int main(void){ __int128 x = 1; return (int)x; }
```

#### Bounds checker string functions read the string before checking it

Linux · bcheck · [2024-02/023](https://lists.nongnu.org/archive/html/tinycc-devel/2024-02/msg00023.html)

__bound_strlen and similar functions access the string first and call __bound_check only afterwards, so an out-of-range string is read before the error is reported. lib/bcheck.c:1789-1797: __bound_strlen runs 'while (*p++);' before __bound_check(s, p - s, "strlen").

#### Inline asm clobber list rejects '%eax' and '%st'

all · asm · [2024-10/013](https://lists.nongnu.org/archive/html/tinycc-devel/2024-10/msg00013.html)

Clobbers written with a leading % (as in old GCC code) and the x87 stack clobber '%st' are rejected with 'invalid clobber register'. x86_64-tcc -c reports "invalid clobber register '%st'" and "invalid clobber register '%eax'".

```
int main(void){ double d=1; __asm__("fldl %0" :: "m"(d) : "%st"); return 0; }
```

#### Cross-building tcc with --cc=x86_64-tcc: c2str.exe cannot run on the build host

all · build · [2025-04/000](https://lists.nongnu.org/archive/html/tinycc-devel/2025-04/msg00000.html), [2024-03/027](https://lists.nongnu.org/archive/html/tinycc-devel/2024-03/msg00027.html)

The Makefile builds c2str.exe with the configured compiler, so a cross compiler produces a binary that cannot run on the build host to generate tccdefs_.h. Makefile:231-232 builds c2str.exe with $(CC) and Makefile:228-229 runs it; the reporter's patch (2025-04/001) is not merged.

#### -nostdlib programs using va_arg fail to link: undefined __va_arg

Linux · runtime · [2025-11/000](https://lists.nongnu.org/archive/html/tinycc-devel/2025-11/msg00000.html), [2022-04/023](https://lists.nongnu.org/archive/html/tinycc-devel/2022-04/msg00023.html)

A program built with -nostdlib that uses va_arg fails with 'undefined symbol __va_arg' even with -ltcc1. Herman answered that it was fixed; the mail's fix (move lib/va_list.c into include/tccdefs.h) is not in the tree, and __va_arg is still only declared in tccdefs.h. Checked by running it: fails on x86_64 Linux.

```
#include <stdarg.h>
int f(int n, ...) { va_list a; va_start(a, n); int x = va_arg(a, int); va_end(a); return x; }
int main(void) { return f(1, 2); }
/* tcc -nostdlib this.c: unresolved reference to __va_arg */
```

#### stdio.h makes ptrdiff_t, wchar_t and offsetof visible; tcc's stddef.h ignores __need_ guards

Linux · headers · [2025-11/005](https://lists.nongnu.org/archive/html/tinycc-devel/2025-11/msg00005.html)

Keith Thompson saw ptrdiff_t, wchar_t and offsetof accepted after <stdio.h>, which gcc and clang reject. glibc's stdio.h includes stddef.h with __need_size_t and __need_NULL; tcc's include/stddef.h defines ptrdiff_t, wchar_t, intptr_t, uintptr_t and offsetof unconditionally. Earlier (2025-09-18, 2025-09-19) the same file broke musl builds through uintptr_t/intptr_t. A native ./tcc -c with '#define __need_size_t' and '#include <stddef.h>' accepts ptrdiff_t and wchar_t (exit 0); include/stddef.h has no __need_ guards.

```
#define __need_size_t
#include <stddef.h>
ptrdiff_t p; /* gcc: error, tcc: accepted */
```

#### arm64 assembler rejects valid extended-register add (add x0, x1, w2, uxtw)

macOS · asm · [2026-04/001](https://lists.nongnu.org/archive/html/tinycc-devel/2026-04/msg00001.html)

The valid form 'add x0, x1, w2, uxtw' fails with 'mismatched register widths'; this is one reason musl's memcpy.S does not assemble. Reproduced with ./tcc -c on arm64 macOS.

```
add x0, x1, w2, uxtw
```

#### Windows -g.pdb: cv2pdb run through system() with a fixed 300-byte buffer

Windows · debug · [2026-05/019](https://lists.nongnu.org/archive/html/tinycc-devel/2026-05/msg00019.html)

The PDB step builds its command in a 300-byte buffer and runs it through system(); long or unusual output paths break. The _spawnvp fix was removed again. Commit 37b72477 (_spawnvp) was reverted by 7f7845cd; tccpe.c:549 still uses snprintf into char buf[300] and system().

#### __sync_add_and_fetch and similar op-then-fetch builtins are missing

all · runtime · [2026-08/001](https://lists.nongnu.org/archive/html/tinycc-devel/2026-08/msg00001.html)

Using GCC __sync builtins on arm64 macOS fails at link time with 'unresolved reference to ___sync_add_and_fetch'; the helpers are missing from the Mach-O runtime. Checked by running it: unresolved on macOS and Linux. __sync_fetch_and_add and the compare-and-swap builtins work.

```
int main(void){ int x = 1; __sync_add_and_fetch(&x, 2); return x; }
```

#### typeof(*p++) on a pointer to VLA does not increment the pointer

all · parser · [2026-11/009](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00009.html)

C23 requires *p++ to be evaluated inside typeof; for a pointer to a VLA tcc gets the bound but does not increment p. Checked by running it: the pointer is not incremented; clang does it.

```
int f(int n){ int rows[2][n]; int (*p)[n] = rows; typeof(*p++) row; return p == rows + 1; }
```

#### Repeated uninitialized __thread definition rejected as redefinition

all · types · [2026-12/067](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00067.html)

Valid file-scope tentative definitions of a thread-local variable ('__thread int q; __thread int q;', or tentative then initialized) give 'redefinition of q', while plain int and static accept them. Checked by running it: rejected by the macOS and Linux compilers, accepted by clang.

```
__thread int q;
__thread int q;
```

### Low (24)

#### Assembler: .skip with forward-referenced count not supported

all · asm · [2019-01/066](https://lists.nongnu.org/archive/html/tinycc-devel/2019-01/msg00066.html)

A .skip whose size is a difference involving a forward label (2f-1f) is rejected in the assembler; the thread reports it crashed the earlier build. Reproduced: x86_64-tcc -c rejects the snippet with 'invalid operation with label' (exit 1, no crash).

```
.skip 2f-1f,0x90
1:
2:
```

#### Incomplete array of VLA type accepted without diagnostic

all · parser · [2019-03/051](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00051.html)

int X=1; int main(void){ int t[][X]; } is accepted silently, while GCC rejects it (array size missing). Reproduced: x86_64-tcc -c exits 0 with no message; gcc reports 'definition of variable with array type needs an explicit size'.

```
int X=1;
int main(void){ int t[][X]; }
```

#### -fms-extensions documented as off, but on by default

all · docs · [2019-05/011](https://lists.nongnu.org/archive/html/tinycc-devel/2019-05/msg00011.html)

The manual describes -fms-extensions without a default, but the code turns it on by default. libtcc.c:873 sets ms_extensions = 1; tcc-doc.texi:276 does not state the default.

#### SDL2 header includes immintrin.h, which tcc does not provide

Linux · headers · [2020-02/013](https://lists.nongnu.org/archive/html/tinycc-devel/2020-02/msg00013.html)

Including SDL_cpuinfo.h fails with 'include file immintrin.h not found' because tcc's include directory has no immintrin.h. Checked with x86_64-tcc: the reported include fails. Workaround from 2020-02/044 is the SDL_DISABLE_IMMINTRIN_H macro.

```
#include <immintrin.h>
```

#### -Wl,-no_pie rejected on macOS

macOS · linker · [2020-06/013](https://lists.nongnu.org/archive/html/tinycc-devel/2020-06/msg00013.html)

A configure step linking with the ld64 option -Wl,-no_pie fails because tcc does not accept that linker option. Ran ./tcc -o h h.c -Wl,-no_pie on this tree: 'tcc: error: unsupported linker option -no_pie'.

```
tcc -o h h.c -Wl,-no_pie
```

#### __TINYC__ value format (MMmmpp) is undocumented

all · docs · [2020-07/070](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00070.html)

The manual only says __TINYC__ indicates TCC; the value is major*10000+minor*100+patch, which is not documented. tcc-doc.texi:1026 has no description of the value; ./tcc -dM -E gives '#define __TINYC__ 928' on this tree.

#### -b -run: children of fork() share tcc's code memory

Linux · runtime · [2020-09/038](https://lists.nongnu.org/archive/html/tinycc-devel/2020-09/msg00038.html)

With -run, the code mapping uses MAP_SHARED, so fork() children share the generated code with the parent, which breaks bcheck tests. Seen in the source: tccrun.c:120-131 maps the code with MAP_SHARED, but only when configured with --with-selinux.

#### _Static_assert accepts a non-constant expression such as (!!x)*0ll

all · parser · [2021-05/027](https://lists.nongnu.org/archive/html/tinycc-devel/2021-05/msg00027.html)

Petr Skocik's CEXPR_EH macro turns any expression into a constant, so static asserts that must fail are accepted. Reproduced with ./tcc -c: the file is accepted with no error; grischka (2021-05/016, 2021-06) says tcc folds X*0 to 0, so the constant test is wrong for tcc.

```
#define CEXPR_EH(X) _Generic((1? (void *) ((!!(X))*0ll) : (int *) 0), int*: 1, void*: 0)
void f(int x) { _Static_assert(!CEXPR_EH(x), ""); }
```

#### void expression and incomplete struct accepted as function arguments

all · parser · [2021-06/007](https://lists.nongnu.org/archive/html/tinycc-devel/2021-06/msg00007.html)

'f(0, v())' with v() returning void, and passing a struct of incomplete type, are accepted silently. Reproduced with ./tcc -c: no error for f(0, v()) where v returns void; Elijah Stone's patch (2021-06/007) adding the checks is not in the tree.

```
void v(); void f(int, ...);
int main() { f(0, v()); return 0; }
```

#### x87 inline asm constraints 't' and 'u' unsupported on x86_64

all · asm · [2022-03/020](https://lists.nongnu.org/archive/html/tinycc-devel/2022-03/msg00020.html)

Inline asm using the x87 stack operand constraints 't' (top) and 'u' (second) is rejected, so code using them does not compile. x86_64-tcc reports 'unknown constraint t' for an x87 operand.

```
void f(long double x){ __asm__ volatile("fld %%st(0)" :: "t"(x)); }
```

#### Forward jecxz to a local label fails: 'invalid displacement'

all · asm · [2022-04/033](https://lists.nongnu.org/archive/html/tinycc-devel/2022-04/msg00033.html)

jecxz has only a rel8 form and no inverse, so tcc's single pass cannot rewrite it when the target label is forward; gas resolves this by multiple passes. Matz: low priority. x86_64-tcc -c on the snippet reports 'invalid displacement' at the jecxz line.

```
printf 'jecxz 1f\nnop\n1: ret\n' > t.s && ./x86_64-tcc -c t.s
```

#### Assembler rejects the .extern directive

all · asm · [2023-08/008](https://lists.nongnu.org/archive/html/tinycc-devel/2023-08/msg00008.html), [2024-04/025](https://lists.nongnu.org/archive/html/tinycc-devel/2024-04/msg00025.html)

x86 assembly files using .extern (accepted by GNU as) fail with 'unknown opcode'. Reproduced with x86_64-tcc -c on a .s file that contains `.extern foo`: error 'unknown opcode '.extern''.

```
.text
.extern foo
.globl bar
bar:
    call foo
    ret
```

#### libtcc: fixed-size path buffers (MAX_PATH, 1000, 1024) on Windows

Windows · libtcc · [2024-03/012](https://lists.nongnu.org/archive/html/tinycc-devel/2024-03/msg00012.html)

Long paths overflow fixed buffers in libtcc.c (config_tccdir_w32, tcc_add_systemdir, tcc_add_library_internal). libtcc.c:93-106 still uses MAX_PATH and char buf[1000]; libtcc.c:1206 uses char buf[1024].

#### No option for a statically linked tcc (-static regressed the -run path)

Linux · build · [2024-08/008](https://lists.nongnu.org/archive/html/tinycc-devel/2024-08/msg00008.html)

A fully static tcc binary cannot use -run because tcc_run depends on dlopen; the --enable-static-tcc patch was not merged. grep finds no STATIC_TCC or static-tcc in configure or Makefile; tccrun.c does not set static_link.

#### Spurious 'discards qualifiers' warning when passing _Atomic pointer to free()

all · types · [2024-10/014](https://lists.nongnu.org/archive/html/tinycc-devel/2024-10/msg00014.html)

Passing a pointer to an _Atomic object to a function taking void* gives a false 'assignment discards qualifiers' warning. Native tcc -c still emits the warning for the snippet below.

```
void free(void*); void *malloc(unsigned long); int main(void){ _Atomic(long)*x = malloc(8); free(x); return 0; }
```

#### Assignment to a comma expression accepted as lvalue

all · parser · [2024-11/006](https://lists.nongnu.org/archive/html/tinycc-devel/2024-11/msg00006.html)

'(1, arr[0]) = 30' is accepted, but the comma result is an rvalue, so GCC and Clang reject it. Native tcc -c compiles the snippet with rc=0 where an lvalue error is required.

```
int main(void){ int arr[]={0}; (1, arr[0]) = 30; return arr[0]; }
```

#### Cross compiling from arm64 macOS: long double constants lose precision

Linux · codegen · [2025-05/043](https://lists.nongnu.org/archive/html/tinycc-devel/2025-05/msg00043.html)

0xf.000000000000001p0L is stored as 0xF000000000000000, dropping the final 1 bit; GCC and Clang keep it. Checked by running it: the native x86_64 Linux compiler is right; only a cross compiler on a host with 64-bit long double loses the last bit.

```
long double xx=0xf.000000000000001p0L;
```

#### Shebang example hard-codes /usr/local/bin/tcc

all · docs · [2025-09/001](https://lists.nongnu.org/archive/html/tinycc-devel/2025-09/msg00001.html)

README and tcc-doc.texi show '#!/usr/local/bin/tcc -run', which does not work when tcc is installed elsewhere (as with distribution packages). Vincent Lefevre asked for a portable form; noneofyourbusiness suggested '//usr/bin/env tcc -run "$0" "$@" ; exit $?'-style lines. README:23 and README:53 and tcc-doc.texi:138-141 still contain the hard-coded path.

#### Preprocessor leaks memory when a token error occurs on the heap path of token strings

all · preprocessor · [2025-10/011](https://lists.nongnu.org/archive/html/tinycc-devel/2025-10/msg00011.html)

Lioric Z3 found that an error raised while macro arguments are substituted (tok_str_realloc above the TAL limit) longjmps out with the heap block still allocated. Herman pushed a fix (c96f0cad, 'Free all preprocessor memmory in case of error'). c96f0cad was reverted by 5ec0e6f8 ('some reverts & fixes', grischka); tccpp.c:118-120 keeps #define USE_TAL with the comment 'may cause memory leaks after errors'.

#### configure --extra-cflags replaces the default CFLAGS (-Wall -O2)

all · build · [2025-11/023](https://lists.nongnu.org/archive/html/tinycc-devel/2025-11/msg00023.html)

Passing --extra-cflags=... drops the default '-Wall -O2' instead of adding to it, so the build loses optimisation and warnings. configure:60 sets CFLAGS="-Wall -O2" only when empty; configure:131 assigns the --extra-cflags value to CFLAGS, overwriting it.

```
./configure --extra-cflags=-g && grep '^CFLAGS' config.mak   # no -Wall -O2
```

#### tcc_debug_start: buf used after getcwd() without checking the result

all · debug · [2026-03/006](https://lists.nongnu.org/archive/html/tinycc-devel/2026-03/msg00006.html)

getcwd() return value is ignored and buf[512] is then used for debug directory names, so a failing getcwd leaves garbage in the DWARF data. tccdbg.c:1003 declares char buf[512]; tccdbg.c:1033 calls getcwd(buf, sizeof buf) without checking the result.

#### tcc -run runs a destructor (cleanup5) before the others; compiled binary differs

all · run · [2026-04/025](https://lists.nongnu.org/archive/html/tinycc-devel/2026-04/msg00025.html)

Under -run, the __attribute((destructor)) cleanup5 runs right after startup5, before cleanup4..cleanup1, while a compiled program runs it last, as gcc and clang do. Reproduced with ./tcc -Dtest_128_return -run tests/tests2/128_run_atexit.c; the .expect file encodes the -run order. The compiled side could not be checked here (macOS link fails on _on_exit); lib/runmain.c is the place to look.

```
./tcc -Dtest_128_return -run tests/tests2/128_run_atexit.c
```

#### Uninitialized ret_align warning in unary()

all · build · [2026-12/074](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00074.html)

Building the ONE_SOURCE cross compilers warns 'may be used uninitialized' for ret_align in unary(). tccgen.c:6304 still declares 'int nb_args, ret_nregs, ret_align, ...' without initializer.

#### Mach-O writer: strncpy truncation warnings in tccmacho.c

macOS · build · [2026-12/075](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00075.html)

Cross build of the Mach-O writer warns about strncpy truncation for fixed 16-byte names. tccmacho.c:442, 463-464 still use strncpy(..., 16).

## Missing features (29)

| Feature | Platform | Mail | Notes |
|---|---|---|---|
| GNU as .macro / .endm not supported in the assembler | all | [2019-01/094](https://lists.nongnu.org/archive/html/tinycc-devel/2019-01/msg00094.html) | Reproduced: x86_64-tcc -c rejects .macro with 'unknown opcode .macro' (exit 1). |
| libtcc has no getters for error_func and error_opaque | all | [2019-10/001](https://lists.nongnu.org/archive/html/tinycc-devel/2019-10/msg00001.html) | libtcc.h:31 has only tcc_set_error_func; no tcc_get_error_func or tcc_get_error_opaque. |
| Request: __attribute__((vector_size)) vector extension | all | [2020-01/000](https://lists.nongnu.org/archive/html/tinycc-devel/2020-01/msg00000.html) | Checked: 'typedef int v4si __attribute__((vector_size(16)));' gives an error on the native build; no vector type exists in tccgen.c. |
| No manifest tool (mt.exe equivalent) on Windows | Windows | [2020-01/066](https://lists.nongnu.org/archive/html/tinycc-devel/2020-01/msg00066.html) | libtcc.c and tcc.c have no -mt or manifest option (grep finds none). |
| 'tcc -v --help' does not show the -hh help pages | all | [2020-05/002](https://lists.nongnu.org/archive/html/tinycc-devel/2020-05/msg00002.html) | Ran ./tcc -v --help on this tree: prints 'tcc: error: cannot parse --help here'. |
| Static initializer cannot use differences of label addresses (&&a-&&b) | all | [2020-05/026](https://lists.nongnu.org/archive/html/tinycc-devel/2020-05/msg00026.html) | Ran the snippet with ./tcc -run on this tree: error 'initializer element is not constant'. |
| Request: source pragma to add pkg-config libraries and cflags | all | [2020-12/020](https://lists.nongnu.org/archive/html/tinycc-devel/2020-12/msg00020.html) | No pkg-config handling in tccpp.c, tcc.c or libtcc.c; only #pragma lib exists (tccpp.c:2031). |
| --with-selinux configure option has a misleading name (mmap for tcc -run) | Linux | [2020-12/024](https://lists.nongnu.org/archive/html/tinycc-devel/2020-12/msg00024.html) | configure still only offers --with-selinux (configure:161, :212) and no alias was added. |
| Feature request: enforced runtime immutability for const objects (research proposal) | all | [2021-01/128](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00128.html) | No mprotect or immutability attribute in tccgen.c/libtcc.c; not implemented. |
| C23 parameter without name in definition: void f(int) {} rejected | all | [2021-06/005](https://lists.nongnu.org/archive/html/tinycc-devel/2021-06/msg00005.html) | Reproduced with ./tcc -c; C23 work is on the separate C23 branch, not mob. |
| No preprocessor macro to detect a mob build (__TINYC_MOB__ request) | all | [2021-08/008](https://lists.nongnu.org/archive/html/tinycc-devel/2021-08/msg00008.html) | grep finds no __TINYC_MOB__ in tcc.c, tccpp.c, libtcc.c or include/tccdefs.h. |
| __has_attribute, __has_builtin, __has_feature are stubs | all | [2021-08/015](https://lists.nongnu.org/archive/html/tinycc-devel/2021-08/msg00015.html) | include/tccdefs.h:124 defines __has_attribute(x) as 0; #if __has_attribute(noreturn) evaluates to 0 in a test. |
| -Xlinker -export-dynamic (from Python embedding) rejected | Linux | [2021-10/000](https://lists.nongnu.org/archive/html/tinycc-devel/2021-10/msg00000.html) | ./tcc -Xlinker -export-dynamic gives "invalid option -- '-Xlinker'". |
| _Alias transparent function alias (N2901) not supported | all | [2022-03/016](https://lists.nongnu.org/archive/html/tinycc-devel/2022-03/msg00016.html) | No _Alias token in tcctok.h and no handling in tccgen.c on mob. |
| -G not accepted as alias for -shared (POSIX) | all | [2022-03/018](https://lists.nongnu.org/archive/html/tinycc-devel/2022-03/msg00018.html) | tcc -G rejected with 'invalid option -- '-G''; no "G" entry in tcc_options in libtcc.c. |
| complex.h unusable: _Complex not supported (LAPACKE, cmathcalls.h, endoh1) | all | [2022-04/017](https://lists.nongnu.org/archive/html/tinycc-devel/2022-04/msg00017.html), [2019-01/054](https://lists.nongnu.org/archive/html/tinycc-devel/2019-01/msg00054.html), [2021-04/059](https://lists.nongnu.org/archive/html/tinycc-devel/2021-04/msg00059.html), [2023-01/024](https://lists.nongnu.org/archive/html/tinycc-devel/2023-01/msg00024.html), [2023-09/027](https://lists.nongnu.org/archive/html/tinycc-devel/2023-09/msg00027.html), [2024-11/000](https://lists.nongnu.org/archive/html/tinycc-devel/2024-11/msg00000.html), [2026-02/022](https://lists.nongnu.org/archive/html/tinycc-devel/2026-02/msg00022.html), [2026-08/012](https://lists.nongnu.org/archive/html/tinycc-devel/2026-08/msg00012.html), [2026-12/058](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00058.html) | tcc reports '_Complex is not yet supported' for the complex.h declarations on arm64 macOS; the manual still lists complex numbers as missing. |
| Struct copies always call memmove; no way to open-code or disable it | all | [2022-04/039](https://lists.nongnu.org/archive/html/tinycc-devel/2022-04/msg00039.html) | x86_64-gen.c defines TCC_TARGET_NATIVE_STRUCT_COPY and copies small structs inline (tccgen.c:3532), but arm64 and other paths still call memmove; no option exists. |
| -rdynamic symbols not bound for tcc -run (dladdr cannot find them) | all | [2022-08/012](https://lists.nongnu.org/archive/html/tinycc-devel/2022-08/msg00012.html) | bind_exe_dynsyms/bind_libs_dynsyms are called only on the output-file path (tccelf.c:3092-3098), not for in-memory -run. |
| __auto_type (GNU) not supported | all | [2022-08/030](https://lists.nongnu.org/archive/html/tinycc-devel/2022-08/msg00030.html) | '__auto_type' undeclared on mob (tcc -run on arm64 macOS). |
| Thin archives (!<thin>) are not accepted as input | all | [2023-10/020](https://lists.nongnu.org/archive/html/tinycc-devel/2023-10/msg00020.html) | grep finds no '!<thin>' handling in tccelf.c or tcctools.c; maintainers discussed it (2023-10/024 to 2023-10/028) without a decision. |
| __ORDER_PDP_ENDIAN__ not predefined | all | [2024-12/015](https://lists.nongnu.org/archive/html/tinycc-devel/2024-12/msg00015.html) | tcc -E -dM lists the other ORDER macros but not __ORDER_PDP_ENDIAN__; the maintainer questioned the need in the thread. |
| --allow-multiple-definition linker option unsupported | Linux | [2024-12/022](https://lists.nongnu.org/archive/html/tinycc-devel/2024-12/msg00022.html) | Native tcc -Wl,--allow-multiple-definition reports "unsupported linker option" (rc=1). |
| -Wp,-MMD,-MF,file not split into separate arguments | all | [2025-03/000](https://lists.nongnu.org/archive/html/tinycc-devel/2025-03/msg00000.html) | Native tcc -Wp,-MMD,-MF,x.d -c x.c fails with 'could not open'; the split patch from the thread is not in the source. |
| Feature: output relocated ELF of JIT code to memory for gdb JIT debugging | all | [2025-12/037](https://lists.nongnu.org/archive/html/tinycc-devel/2025-12/msg00037.html) | libtcc.h has no API for writing an object or relocated ELF image (grep for elf_output or output_obj finds nothing). |
| -MT option missing: no way to set the dependency-rule target | all | [2026-03/001](https://lists.nongnu.org/archive/html/tinycc-devel/2026-03/msg00001.html) | ./tcc -MD -MT foo.o -MF x.d -c x.c: 'invalid option -- -MT'; no TCC_OPTION_MT in libtcc.c. |
| arm64 assembler lacks the NEON dup instruction (musl memset.S) | macOS | [2026-04/001](https://lists.nongnu.org/archive/html/tinycc-devel/2026-04/msg00001.html) | Reproduced with ./tcc -c on arm64 macOS: 'ARM64 instruction dup not implemented'. |
| no static warning for constant out-of-bounds array index | all | [2026-07/038](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00038.html) | Reproduced: ./tcc -Wall -c compiles the snippet with no warning. |
| iso646.h is missing from the non-Windows include directory | Linux | [2026-10/000](https://lists.nongnu.org/archive/html/tinycc-devel/2026-10/msg00000.html) | Checked by running it: not found on x86_64 Linux. |
| No stdint.h in tcc's own include directory | all | [2026-11/095](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00095.html) | ls include/ shows no stdint.h (only float.h, limits.h, stdarg.h, stddef.h, ...). |

## Unclear (63)

| Issue | Platform | Mail | What is missing |
|---|---|---|---|
| Function pointers declared a certain way miscompiled (SQLite on win32) | Windows | [2019-01/000](https://lists.nongnu.org/archive/html/tinycc-devel/2019-01/msg00000.html) | Thread reports a trunk fix in 2019, but the SQLite case and the exact testcase were not available here, so it was not re-tested. |
| save_reg allocates a new stack temporary for every indirect call | all | [2019-01/041](https://lists.nongnu.org/archive/html/tinycc-devel/2019-01/msg00041.html) | Proposed optimization was reverted by its author (2019-01/049); current code not checked. |
| Linking with Fedora 29 crt*.o segfaults | Linux | [2019-03/000](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00000.html) | Thread says fixed; the Fedora crt files were not available to verify. Linking with the crt files of Debian 13 works. |
| -shared build of libtcc2.so segfaults in alloc_sec_names (SELinux build) | Linux | [2019-03/017](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00017.html) | tccelf.c:2407 still reads s1->sections[s->sh_info]->sh_flags without a NULL check; the Fedora/SELinux case could not be rebuilt here. |
| windres COFF .res object rejected: unrecognized file type | Windows | [2019-03/027](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00027.html) | tccpe.c:1727 pe_load_res handles COFF resources, but windres is not installed here, so it could not be tested. |
| Out-of-bounds read in end_macro() found by fuzzing | all | [2019-03/038](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00038.html) | Matz: fixed in mob (2019-03/042); tccpp.c:1168 end_macro now guards the alloc cases, but the exact fuzz input was not available to confirm. |
| Segfault building the dlltest on Fedora 30 (crti.o section .rela.gnu.build.attributes) | Linux | [2019-06/013](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00013.html) | Reporter says current mob (2019-06/019) fixes it, but this is Linux-only and I could not run a Linux link here; no matching code checked. Linking with the crt files of Debian 13 works. |
| type_size failure for incomplete enum leaves align uninitialised (classify_x86_64_arg) | all | [2019-06/047](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00047.html) | Repro compiles with rc=0 and no error; I did not check whether the uninitialised read changes generated code. |
| 'error: field expected' with designated initializers in a macro (not reproduced) | all | [2019-07/013](https://lists.nongnu.org/archive/html/tinycc-devel/2019-07/msg00013.html) | Reporter could not reduce it; a small version of the macro compiles, so the cause is unknown. |
| libtcc with -rdynamic resolves undefined symbols from the host process | Linux | [2019-10/000](https://lists.nongnu.org/archive/html/tinycc-devel/2019-10/msg00000.html) | tccelf.c:1304 uses dlsym(RTLD_DEFAULT, ...) by design for tcc -run; not clear whether maintainers consider it a bug; not run here. |
| Fedora 31: test2b with -b reports 'dereferencing invalid pointer' at run time | Linux | [2019-12/091](https://lists.nongnu.org/archive/html/tinycc-devel/2019-12/msg00091.html) | Only x86_64 Linux reproduces it; this arm64 macOS host cannot run that path, so no verdict. |
| bounds-check backtrace output wrong on Windows (112_backtrace) | Windows | [2020-01/041](https://lists.nongnu.org/archive/html/tinycc-devel/2020-01/msg00041.html) | Needs a Windows run; not reproducible on this arm64 macOS host. |
| Cannot install tinycc on macOS: ../tcc.h: include file stdlib.h not found | macOS | [2020-04/006](https://lists.nongnu.org/archive/html/tinycc-devel/2020-04/msg00006.html) | No details in the mail and no reproduction; the macOS build works on this arm64 host. |
| -g -b on x86_64 Linux: bcheck reports invalid pointer in Lua | Linux | [2020-05/007](https://lists.nongnu.org/archive/html/tinycc-devel/2020-05/msg00007.html) | Not decidable here: Lua is not available and x86_64 Linux binaries cannot run on this macOS host. Maintainer asked to retry on current mob (2020-05/009). |
| configure --cc=tcc on macOS: '__GNUC_MINOR__' undeclared | macOS | [2020-06/012](https://lists.nongnu.org/archive/html/tinycc-devel/2020-06/msg00012.html) | tcc defines __GNUC__ 4 but not __GNUC_MINOR__; configure.ac's conftest now guards the use (configure:243), but I did not run configure here (no changes allowed). |
| 114_bound_signal segfaults intermittently (RPi, macOS) | all | [2020-10/003](https://lists.nongnu.org/archive/html/tinycc-devel/2020-10/msg00003.html) | Could not reproduce here; the cause is described by Herman (2020-10/004) but no fix is in the tree that I could verify. |
| Program hangs on a backslash-newline chain (comment stripper) | all | [2020-12/025](https://lists.nongnu.org/archive/html/tinycc-devel/2020-12/msg00025.html) | Could not rebuild the program: the source is cut in the archive text. Christian Jullien and Vincent Lefevre could not reproduce it on their builds (2020-12/029, 2020-12/026). |
| -L. does not find libtcc1.a for an uninstalled tcc | all | [2020-12/027](https://lists.nongnu.org/archive/html/tinycc-devel/2020-12/msg00027.html) | From the build dir, ./tcc -Iinclude -L. -run tests/tests2/00_assignment.c works, but libtcc1.a is also found there by default, so the -L. case alone was not isolated. |
| Several same-named SHT_NOTE sections in crt1.o corrupt the heap | Linux | [2020-12/055](https://lists.nongnu.org/archive/html/tinycc-devel/2020-12/msg00055.html) | Not reproduced: the needed glibc crt1.o is not available on this macOS host. tccelf.c:3413 still merges SHT_NOTE sections and commit 128e7893 'tccelf: unify SHT_NOTE sections' changed this code, so the case needs a Linux run. Linking with the crt files of Debian 13 works. |
| CentOS 7 x86_64: one test core-dumps when tcc is bootstrapped with clang 3.4 | Linux | [2021-01/076](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00076.html) | No clang 3.4 and no CentOS here, so not reproduced; no follow-up in the thread. |
| Bounds-checker test 114_bound_signal segfaults on Alpine/musl | Linux | [2021-01/175](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00175.html) | Not reproducible here: the test is NORUN with -b (tests/tests2/Makefile:179-180) and the musl/Alpine environment is not available; the fork-based test could not be run on this macOS host. |
| Uninitialised padding bytes of long double constants break reproducibility | all | [2021-02/006](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00006.html) | Matz (2021-02/022) found .data zeroed and asked for a concrete example; the proposed change was reverted; not reproduced here. |
| libtcc: tcc_set_options() exits the host process on bad options | all | [2021-06/000](https://lists.nongnu.org/archive/html/tinycc-devel/2021-06/msg00000.html) | grischka (2021-06/001) agrees tcc_set_options() can call exit() and could not reproduce the compile-error return claim; not checked here. |
| arm64 macOS: unhandled reloc type 9 and R_AARCH64 JUMP26/CALL26 relocation failures | macOS | [2021-07/004](https://lists.nongnu.org/archive/html/tinycc-devel/2021-07/msg00004.html) | Hello world links and runs on this arm64 Mac; the failing larger input (cspy.c) was not available, so the outcome is undecided. |
| Test 114_bound_signal fails when tcc is built by tcc on M1 | macOS | [2021-08/004](https://lists.nongnu.org/archive/html/tinycc-devel/2021-08/msg00004.html) | Bootstrap and test were not rerun; cannot decide from the mail. |
| Cygwin build: --prefix not used for tcc's built-in paths | Windows | [2021-08/019](https://lists.nongnu.org/archive/html/tinycc-devel/2021-08/msg00019.html) | Configure was not rerun, since that would change config.mak in the repo; cannot decide from reading alone. |
| macOS SDK lookup assumes an SDKs/MacOSX.sdk name (Monterey) | macOS | [2021-10/017](https://lists.nongnu.org/archive/html/tinycc-devel/2021-10/msg00017.html) | Here SDKs/MacOSX.sdk exists as a symlink, so the bug was not reproduced; tccmacho.c still hardcodes the name. |
| Static libtcc on Windows: tccrun.o empty, tcc_relocate missing | Windows | [2021-11/006](https://lists.nongnu.org/archive/html/tinycc-devel/2021-11/msg00006.html) | Library was not built; not decided from reading the code. |
| static const initialized from a const local variable rejected | all | [2022-04/025](https://lists.nongnu.org/archive/html/tinycc-devel/2022-04/msg00025.html) | Still rejected on mob (tcc -c, arm64 macOS). Reply on the list: const objects are not constant expressions; maintainers did not decide on supporting the GNU extension. |
| nolibc.h fails on x86_64: 'asm constraint 7 (r) could not be satisfied' | Linux | [2022-05/015](https://lists.nongnu.org/archive/html/tinycc-devel/2022-05/msg00015.html) | Not reproduced: the header is not in this repository and no Linux x86_64 test was run here. |
| CONFIG_TCC_CROSSPREFIX change breaks system header and crt lookup on Linux | Linux | [2022-07/040](https://lists.nongnu.org/archive/html/tinycc-devel/2022-07/msg00040.html) | Not reproducible on this macOS host: the Makefile sets CONFIG_TCC_CROSSPREFIX, but the Linux search path was not tested. |
| Athena/Motif programs abort: Unresolved inheritance operation (_XtInherit@plt) | Linux | [2022-09/002](https://lists.nongnu.org/archive/html/tinycc-devel/2022-09/msg00002.html) | Needs X11 libraries on Linux; not reproduced here. Suspected PLT/symbol-address handling for shared library data symbols. |
| cosmopolitan.a link fails: 'Invalid relocation entry .rela.text' | Linux | [2022-10/023](https://lists.nongnu.org/archive/html/tinycc-devel/2022-10/msg00023.html) | Needs the cosmopolitan libc archive; not reproduced. |
| configure --sysroot: config.h cannot find stdio.h for a musl tree | all | [2022-12/009](https://lists.nongnu.org/archive/html/tinycc-devel/2022-12/msg00009.html) | No reply in the thread and not reproduced; cannot tell whether tcc or the setup is at fault. |
| Very large input fails with 'internal error: relocation failed' | Linux | [2022-12/028](https://lists.nongnu.org/archive/html/tinycc-devel/2022-12/msg00028.html) | Not reproduced (needs the generated input); the check exists at x86_64-link.c:232, so a real 32-bit range limit is the likely cause. |
| Mach-O output with very large bss does not run | macOS | [2022-12/033](https://lists.nongnu.org/archive/html/tinycc-devel/2022-12/msg00033.html) | Reported and analysed in the thread; needs a 4 GB test program, not run here. |
| #line 0 makes gdb leave main | all | [2023-02/028](https://lists.nongnu.org/archive/html/tinycc-devel/2023-02/msg00028.html) | Not reproduced; needs gdb session. |
| yarpgen v1 seed 1988: division by zero at run time | all | [2023-03/022](https://lists.nongnu.org/archive/html/tinycc-devel/2023-03/msg00022.html) | Not reproduced; the generated program may contain undefined behaviour of its own, so tcc is not shown to be wrong. |
| Request: accept '--' to end options | all | [2023-04/016](https://lists.nongnu.org/archive/html/tinycc-devel/2023-04/msg00016.html) | Maintainers disagree on whether it is worth supporting; no decision recorded in the thread. |
| Host function result truncated to 32 bits via tcc_add_symbol (64-bit) | all | [2023-06/008](https://lists.nongnu.org/archive/html/tinycc-devel/2023-06/msg00008.html) | A normal executable returning the same pointer keeps all 64 bits; the tcc_add_symbol path was not reproduced. |
| tcc -E drops an empty macro placeholder in a macro argument expansion | all | [2023-12/004](https://lists.nongnu.org/archive/html/tinycc-devel/2023-12/msg00004.html) | The gist could not be fetched (no network), and the cited 'expanded to empty string' code in tccpp.c has changed, so the report could not be reproduced. |
| longjmp from tcc -run code crashes with Control Flow Guard on Windows | Windows | [2024-01/018](https://lists.nongnu.org/archive/html/tinycc-devel/2024-01/msg00018.html) | Needs Windows with CFG enabled; this arm64 macOS host cannot run it, so not judged. |
| lib/stdatomic.c: atomic_load/atomic_store may lack ordering fences | all | [2024-02/000](https://lists.nongnu.org/archive/html/tinycc-devel/2024-02/msg00000.html) | lib/stdatomic.c still uses the same helper template; whether ordering is guaranteed was not tested (needs a multithreaded test). |
| -bt with libtcc: rt_wait_sem, rt_post_sem, _rt_error defined twice | Linux | [2024-02/027](https://lists.nongnu.org/archive/html/tinycc-devel/2024-02/msg00027.html) | Not reproduced: needs a Linux -bt build with libtcc. rt_wait_sem is static in tccrun.c and lib/bt-exe.c only calls it, so the duplicate source was not located. |
| Bounds check records local char arrays but not local char* string literals | Linux | [2024-02/030](https://lists.nongnu.org/archive/html/tinycc-devel/2024-02/msg00030.html) | tccgen.c:1658 add_local_bounds registers only array-typed locals; whether pointer targets should be covered is a design question, not judged. |
| tcc_set_realloc allocator bypassed for run-time memory | all | [2024-02/035](https://lists.nongnu.org/archive/html/tinycc-devel/2024-02/msg00035.html) | memalign was removed and tccrun.c:143 now uses tcc_malloc, but the mmap path at tccrun.c:121-130 still bypasses the allocator; not tested. |
| libtcc: exit() on error and global state not restored after an error | all | [2024-03/012](https://lists.nongnu.org/archive/html/tinycc-devel/2024-03/msg00012.html) | Not reproduced: the full failing snippet is cut off in the archive text; the exit() calls are still present in the code. |
| Out-of-tree winapi-full-for-0.9.27: windows.h includes dde.h, which fails | Windows | [2024-06/009](https://lists.nongnu.org/archive/html/tinycc-devel/2024-06/msg00009.html) | The zip is not in the repo; win32/include has no dde.h and no reference to it, so the failure could not be reproduced. |
| nolibc _start_c: argc is always 0 in tcc-built programs | Linux | [2024-08/002](https://lists.nongnu.org/archive/html/tinycc-devel/2024-08/msg00002.html) | Not reproduced: nolibc sources are not in the repo and were not fetched. |
| 'undefined symbol __va_arg' after a mob update (reporter's build) | all | [2024-10/015](https://lists.nongnu.org/archive/html/tinycc-devel/2024-10/msg00015.html) | Could not tell from the thread whether tcc itself was at fault; no reproduction attempted. |
| Linked programs need -znodelete for the openssl test suite to pass | Linux | [2025-08/070](https://lists.nongnu.org/archive/html/tinycc-devel/2025-08/msg00070.html) | libtcc.c:1450 accepts -znodelete and tccelf.c:3151 sets DF_1_NODELETE; the default behaviour was not tested here, so the cause is not confirmed. |
| gdb: 'invalid dwarf2 offset 0xffffffff' for hello world built with -g | all | [2025-08/071](https://lists.nongnu.org/archive/html/tinycc-devel/2025-08/msg00071.html) | Not reproduced: no gdb was run here. Later debug commits (stabs forward declarations, 2025-08-22 by grischka) may or may not cover this case. |
| Debug info: forward-declared and anonymous structs emitted many times or as <undefined> | all | [2025-08/079](https://lists.nongnu.org/archive/html/tinycc-devel/2025-08/msg00079.html) | Partly addressed by the stabs forward-declaration commit (2025-08-22, 2025-08/081); the output-size and <undefined> cases were not checked here. |
| Conditional expression used as lvalue with member assignment: unclear which objects may change | all | [2025-08/089](https://lists.nongnu.org/archive/html/tinycc-devel/2025-08/msg00089.html) | With a == 5 the test writes only obj1 (obj2 stays 0), which is correct C; the mail's expectation could not be pinned down, so the status is not decided. |
| cppcheck reports many warnings and errors across the tree | all | [2025-10/005](https://lists.nongnu.org/archive/html/tinycc-devel/2025-10/msg00005.html) | Not checked line by line; the removed-target files are listed in the mail, the tccpp.c:3671 finding was not verified. |
| 'hdrop' error in sokol_app.h at line 9023 ',' expected | Windows | [2025-12/020](https://lists.nongnu.org/archive/html/tinycc-devel/2025-12/msg00020.html) | Not reproduced: the sokol source and its Windows include setup were not available; Herman asked for the tcc version. |
| binutils 2.46 ld built by tcc crashes when linking shared libraries | Linux | [2026-03/000](https://lists.nongnu.org/archive/html/tinycc-devel/2026-03/msg00000.html) | The faulty C construct is not identified and the binutils source is not in the repo, so it could not be reproduced here. |
| OpenSSL: C99 array declarator/initializer reportedly rejected | all | [2026-05/006](https://lists.nongnu.org/archive/html/tinycc-devel/2026-05/msg00006.html) | Static array parameters, [*] and designated array initializers all compile without error; the OpenSSL snippet was not available. |
| Windows ARM64: unresolved InterlockedCompareExchange/InterlockedExchange in tcc -run | Windows | [2026-05/022](https://lists.nongnu.org/archive/html/tinycc-devel/2026-05/msg00022.html) | Commits 904e95cb and 3b1fe97a are in history; tcc.h:1836-1837 uses the plain API, but the arm64 fallback helpers were not found in winnt.h and Windows arm64 cannot be built here. |
| mob HEAD no longer bootstrappable by mes-cc or pnut-cc (C99 features) | all | [2026-07/021](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00021.html) | Bootstrap compilers are not available here; the claim is from the mail and was not verified. |
| linker: user definitions of _end and end versus linker boundary symbols | Linux | [2026-07/055](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00055.html) | Not decided: checking needs a Linux link with a real libc, which is not available here; the test cited in the thread is test 149. |
| Statement expression with cleanups on RHS of assignment (save_regs of lvalues) | all | [2026-11/074](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00074.html) | Not reproduced; the only description is in the patch series discussion. |
| x86_64: inlined function returning long double gives garbage (series) | all | [2026-12/004](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00004.html) | Not reproduced; the fix is in the unmerged series only, so the current behaviour is unknown. |

## Won't fix (46)

| Issue | Platform | Mail | Reason |
|---|---|---|---|
| tcc -c writes ELF objects, so clang cannot link them on macOS | macOS | [2019-04/035](https://lists.nongnu.org/archive/html/tinycc-devel/2019-04/msg00035.html) | AGENTS.md: ELF is the internal object format on every platform and .o files stay ELF. Maintainer Matz: Mach-O output is not supported. |
| Ambiguous anonymous struct members and duplicate members compile silently | all | [2019-05/000](https://lists.nongnu.org/archive/html/tinycc-devel/2019-05/msg00000.html) | Maintainer Matz (2019-05/003): diagnosing them would add quadratic checks; tcc does not diagnose non-conforming code by design. |
| Request: switch to disable __chkstk stack-probe calls | Windows | [2019-05/029](https://lists.nongnu.org/archive/html/tinycc-devel/2019-05/msg00029.html) | Daniel Glöckner (2019-05/030): __chkstk is required for frames above 4 KB on Windows; omitting it can crash. |
| -fsanitize=undefined reports misaligned accesses | all | [2019-06/031](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00031.html) | Matz (2019-06/074, 2019-06/086): misaligned access is fine on supported hosts and size is preferred; maintainers decided not to change it. |
| Inline asm 'int {$}3' from MinGW headers rejected: string constant expected | Windows | [2019-06/116](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00116.html) | Matz (2019-06/117): the diagnostic is correct for that asm; the problem is the header's asm, not tcc's parser. |
| Request: warn about unused local or global variables | all | [2019-07/016](https://lists.nongnu.org/archive/html/tinycc-devel/2019-07/msg00016.html) | Pascal (2019-07/017): tcc deliberately has no quality warnings, and the maintainers did not add one. |
| Request: add getopt.h to the win32 include directory | Windows | [2019-07/020](https://lists.nongnu.org/archive/html/tinycc-devel/2019-07/msg00020.html) | Matz (2019-07/021) and Christian (2019-07/023) rejected it as outside tcc's scope; no getopt.h in win32/include. |
| Request: make libtcc reentrant so several TCCState instances can compile concurrently | all | [2019-12/002](https://lists.nongnu.org/archive/html/tinycc-devel/2019-12/msg00002.html) | Maintainers declined the full transition (2019-12/018, 2019-12/033, 2019-12/081); the global state remains by design. |
| Stack overflow (ASan) on deeply nested input to tccpp/tccgen | all | [2019-12/094](https://lists.nongnu.org/archive/html/tinycc-devel/2019-12/msg00094.html) | Maintainers answered that recursion depth is unbounded by design and the issue is not a security problem (2019-12/098, 2019-12/099); use ulimit -s. |
| Writing through a char* initialised from a string literal is not diagnosed | all | [2019-12/095](https://lists.nongnu.org/archive/html/tinycc-devel/2019-12/msg00095.html) | Behaviour is undefined by C99; maintainers' reply in 2019-12/097 is that tcc may allow it. A warning is only a nice-to-have. |
| tcc -c writes ELF object files on Windows, not COFF | Windows | [2020-01/069](https://lists.nongnu.org/archive/html/tinycc-devel/2020-01/msg00069.html) | AGENTS.md: ELF is the internal object format on every platform and .o files stay ELF by design. |
| ARRAYSIZE macro with &(a)+1 gives a wrong size (undefined behaviour) | all | [2020-02/030](https://lists.nongnu.org/archive/html/tinycc-devel/2020-02/msg00030.html) | The code dereferences one-past-the-end pointer, which is undefined (C99 6.5.6p8), so tcc is not at fault (2020-02/031). |
| error: unknown type size for struct sockaddr | Linux | [2020-03/011](https://lists.nongnu.org/archive/html/tinycc-devel/2020-03/msg00011.html) | Maintainer diagnosis 2020-03/014: incomplete glibc kernel headers on the reporter's system, not a tcc bug. |
| macOS: tcc .o files are ELF, so clang and ar cannot use them | macOS | [2020-06/016](https://lists.nongnu.org/archive/html/tinycc-devel/2020-06/msg00016.html) | Maintainer called the restriction acceptable (2020-06/017, 2020-06/019); AGENTS.md says ELF is the internal object format on every platform. |
| -O 2 with a space: the '2' is taken as an input file | all | [2020-07/000](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00000.html) | gcc and clang reject the split form too (2020-07/001, 2020-07/003); tcc's -O takes the level attached, and this tree reports 'cannot specify output file with -c many files'. |
| macOS: --disable-static self-host fails (-dynamiclib, -current_version) | macOS | [2020-07/051](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00051.html) | Maintainer: tcc does not implement the ld command-line interface or dylib output (2020-07/053). |
| tcclib.h declares dlfcn functions on Windows, no dlfcn.h | Windows | [2020-07/063](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00063.html) | Maintainer (2020-07/067): tcclib.h is a convenience header and is not meant to match the platform; use the standard headers. |
| float/long double to unsigned 64-bit conversion differs from gcc | all | [2020-09/008](https://lists.nongnu.org/archive/html/tinycc-devel/2020-09/msg00008.html) | Vincent Lefevre (2020-09/012) says this value is undefined behaviour under C17 6.3.1.4; the proposed tests were reverted (2020-09/035). |
| No -mcmodel=large option (x86_64 large code model) | Linux | [2020-11/002](https://lists.nongnu.org/archive/html/tinycc-devel/2020-11/msg00002.html) | Maintainer Michael Matz said only the small model is supported (2020-11/003); the current tcc accepts -mcmodel=large silently and ignores it. |
| Assertion abort in load() for a huge float constant passed to a call | Linux | [2021-02/009](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00009.html) | Matz (2021-02/024): the assert is intended for nonsense input and an abort is acceptable; maintainers did not treat it as a bug. |
| Zero-length last struct member 'int data[]' crashes with -run | all | [2021-02/058](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00058.html) | Matz (2021-02/062): the reporter's program used malloc/strcpy without declarations; with <stdlib.h>/<string.h> it runs correctly (verified: prints '2 100 200'). |
| __COUNTER__ is not documented | all | [2021-05/012](https://lists.nongnu.org/archive/html/tinycc-devel/2021-05/msg00012.html) | Christian Jullien (2021-05/013): it is a gcc/clang-compatible extension and the maintainers do not want to document every extension. |
| Shared library built by tcc or ar: undefined runtime helper __mzerosf | all | [2021-06/041](https://lists.nongnu.org/archive/html/tinycc-devel/2021-06/msg00041.html) | Maintainer replies 2021-06/043 and 2021-06/055 (Elijah Stone, Michael Matz): by design, not a tcc bug. |
| -arch option silently ignored by tcc | macOS | [2021-08/006](https://lists.nongnu.org/archive/html/tinycc-devel/2021-08/msg00006.html) | Maintainer decision (grischka 2021-08/006): accepted as a design choice; not a tcc bug. |
| Linking MSVC .lib or mingw .a import libraries (SDLmain) fails | Windows | [2021-11/008](https://lists.nongnu.org/archive/html/tinycc-devel/2021-11/msg00008.html) | Maintainer grischka (2021-11/009): those formats are not compatible with tcc; see tcc-win32.txt Limitations. |
| __attribute__((cleanup)) appears to do nothing with glibc headers | all | [2022-02/001](https://lists.nongnu.org/archive/html/tinycc-devel/2022-02/msg00001.html) | Michael Matz (2022-02/003): glibc defines __attribute__ to empty for non-GCC compilers; write __attribute((cleanup(f))) instead. |
| __attribute__((constructor)) dropped by glibc headers | Linux | [2022-10/000](https://lists.nongnu.org/archive/html/tinycc-devel/2022-10/msg00000.html) | Michael Matz: glibc's sys/cdefs.h defines __attribute__ away when __GNUC__ is undefined; tcc defines __GNUC__ only on Apple (include/tccdefs.h:90). Workarounds: __attribute(...) or #undef __attribute__ after the headers. |
| tcc_add_symbol before tcc_set_output_type no longer works | all | [2022-10/012](https://lists.nongnu.org/archive/html/tinycc-devel/2022-10/msg00012.html) | grischka: output type must be set first (the documented order: create state, set options, set output type); a later report confirmed the misuse. |
| Objects from clang/gcc on arm64 macOS rejected: unrecognized file type | macOS | [2023-02/029](https://lists.nongnu.org/archive/html/tinycc-devel/2023-02/msg00029.html) | Maintainer: tcc objects are ELF by design; Mach-O is only for outputs (same question again in 2023-05). |
| Memory not freed for -h, -print-search-dirs and other options | all | [2023-05/000](https://lists.nongnu.org/archive/html/tinycc-devel/2023-05/msg00000.html) | Maintainer: memory is freed at process exit by design; libtcc users should free their own state. |
| -nostdlib: zero-initialised locals need memset, memmove and libgcc helpers | all | [2023-09/001](https://lists.nongnu.org/archive/html/tinycc-devel/2023-09/msg00001.html) | Maintainer reply (2023-09/024) says the user must provide memcpy/memmove/memset as with GCC; still true: x86_64-tcc emits a call to memset (R_X86_64_PLT32 memset), and the proposed PUT_ZERO patch (2023-09/013) is not in tccgen.c. |
| tcc -run - reads the source from stdin, so the program cannot read stdin | all | [2023-11/007](https://lists.nongnu.org/archive/html/tinycc-devel/2023-11/msg00007.html) | Reply in 2023-11/008 shows stdin is read until EOF by tcc, not closed; this is expected behaviour. |
| tcc_add_library in one TCCState makes the library visible to later states | Linux | [2024-08/000](https://lists.nongnu.org/archive/html/tinycc-devel/2024-08/msg00000.html) | Maintainer reply (2024-08/007): the library is dlopen-ed process-wide and stays loaded, following dlopen/dlsym semantics. |
| .code16 and ljmpl (16-bit real-mode asm) are not supported | all | [2024-11/055](https://lists.nongnu.org/archive/html/tinycc-devel/2024-11/msg00055.html) | Support was removed on purpose in commit 55bd08c5, as grischka notes in the thread. |
| tests/libtcc_test.c does not link on macOS with libtcc.a | macOS | [2025-03/003](https://lists.nongnu.org/archive/html/tinycc-devel/2025-03/msg00003.html) | Maintainer Herman said it is expected: tcc .o files are ELF even on macOS, and libtcc.a holds Mach-O objects. |
| -r writes an ELF file named a.out instead of an a.out object | all | [2025-05/039](https://lists.nongnu.org/archive/html/tinycc-devel/2025-05/msg00039.html) | ELF is tcc's object format on every platform (see AGENTS.md); the default output name is a design choice. |
| const pointer initializer rejected: 'initializer element is not constant' | all | [2025-07/000](https://lists.nongnu.org/archive/html/tinycc-devel/2025-07/msg00000.html) | C requires a constant expression here; tcc follows the standard and GCC's acceptance is an extension. |
| -nostdlib -run: argc/argv passed in registers, so main crashes | Linux | [2025-11/001](https://lists.nongnu.org/archive/html/tinycc-devel/2025-11/msg00001.html) | Commit 5ec0e6f8 'remove support for -nostdlib -run' (grischka): tcc -run now always requires main; tccrun.c has no nostdlib branch. |
| make test with --extra-cflags=-std=c99 fails: usleep implicitly declared | Linux | [2025-11/019](https://lists.nongnu.org/archive/html/tinycc-devel/2025-11/msg00019.html) | Not a tcc code-generation problem; the error comes from glibc's unistd.h under -std=c99 as explained in 2025-11-23 2025-11/021. |
| Struct and array alignment differs from gcc on x86_64 (and double/long long in structs on i386) | all | [2026-01/011](https://lists.nongnu.org/archive/html/tinycc-devel/2026-01/msg00011.html) | Maintainers' decision in 2026-01-10 2026-01/015 and 2026-01-12 2026-01/019; no change in the tree. |
| pstrcpy() dereferences its source without a NULL check | all | [2026-03/006](https://lists.nongnu.org/archive/html/tinycc-devel/2026-03/msg00006.html) | Maintainer reply (2026-03/007): callers must pass a valid pointer; sanitizers cover this, so no check is added. |
| mob does not build with strict ANSI compilers (gcc 2.95, // comments) | all | [2026-07/012](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00012.html) | CodingStyle allows // comments as an extension already in use; a policy decision, not a bug. |
| zero-length array inner dimension accepted without diagnostic (char t[5][0]) | all | [2026-07/037](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00037.html) | Maintainer reply (2026-07/044): zero-length arrays are an intentional GNU extension; rejecting them would break compatibility, and no pedantic mode exists. |
| tcc -c does not emit Mach-O objects on arm64 macOS (146_tls_extern skipped) | macOS | [2026-08/043](https://lists.nongnu.org/archive/html/tinycc-devel/2026-08/msg00043.html) | By design: tcc uses ELF object files on every platform. |
| libtcc/-run: _Thread_local variables cannot be used via tcc_add_symbol or tcc -run | all | [2026-09/000](https://lists.nongnu.org/archive/html/tinycc-devel/2026-09/msg00000.html) | Maintainer grischka: TLS objects have no fixed address to hand to libtcc, and -run does not support TLS. The current tree reports 'thread-local storage not supported with -run' (tcc -run t.c). The libtcc 'defined twice' path was not rerun. |
| restrict on a non-pointer type is accepted without diagnostic | all | [2026-12/032](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00032.html) | Compiler accepts it silently (tcc -c prints nothing); maintainer grischka declined to restore diagnostics, calling restrict not useful for tcc (2026-12/038). |

## Fixed (361)

| Issue | Platform | Mail | How it was decided |
|---|---|---|---|
| winnls.h declarations missing, SQLite fails to build on win32 | Windows | [2019-01/002](https://lists.nongnu.org/archive/html/tinycc-devel/2019-01/msg00002.html) | win32/include/winnls.h exists in the tree and is not commented out of the Windows headers. |
| gcc __attribute__((cleanup)) not supported | all | [2019-01/007](https://lists.nongnu.org/archive/html/tinycc-devel/2019-01/msg00007.html) | tccgen.c has cleanup_func handling (line ~3874) and tests/tests2/101_cleanup.c exists. |
| Objects built by tcc 0.9.27 segfault when statically linked (x86_64) | Linux | [2019-01/018](https://lists.nongnu.org/archive/html/tinycc-devel/2019-01/msg00018.html) | x86_64-gen.c:648 emits R_X86_64_PLT32 for calls, as Michael Matz required in 2019-01/052; the thread reports uClibc and musl static links working after the fix. |
| -std=c11 not honoured: __STDC_VERSION__ always 199901 | all | [2019-01/028](https://lists.nongnu.org/archive/html/tinycc-devel/2019-01/msg00028.html) | libtcc.c:870 sets cversion; with tcc -std=c11 -dM -E __STDC_VERSION__ is 201112L, default 199901L (tested). |
| read() short reads not handled when loading object files | all | [2019-01/058](https://lists.nongnu.org/archive/html/tinycc-devel/2019-01/msg00058.html) | tccelf.c:3285 full_read() loops until the count is reached and is used for object, archive and section loading (lines 3303, 3316, 3476, 3663, 3898). |
| C99 for-loop declarations in tccgen.c break a gcc 4.8 bootstrap | all | [2019-01/077](https://lists.nongnu.org/archive/html/tinycc-devel/2019-01/msg00077.html) | Fixed per 2019-01/078; tccgen.c has no C99 for-loop declarations left in code (the only "for (int" match is a comment at line 9013). |
| _Bool return value: caller tests the whole register, callee sets only AL | all | [2019-02/000](https://lists.nongnu.org/archive/html/tinycc-devel/2019-02/msg00000.html) | x86_64-gen.c:629 and 462 treat VT_BOOL like VT_BYTE for extensions; 2019-02/009 states the fix is in mob. |
| Compound literal with empty or doubled commas crashes the compiler | all | [2019-02/006](https://lists.nongnu.org/archive/html/tinycc-devel/2019-02/msg00006.html) | Reproduced on both inputs with x86_64-tcc -c: 'expression expected before ,' and exit 1, no crash. |
| Enum constant redefined as variable crashes the compiler | all | [2019-02/008](https://lists.nongnu.org/archive/html/tinycc-devel/2019-02/msg00008.html) | Reproduced: tcc reports 'redefinition of L' and exits 1 with no crash. |
| No PIE executables (needed by Android 5+) | Linux | [2019-03/008](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00008.html) | Commit 3f002ca0 'tccelf: support -pie and -no-pie' and tests/tests2/170_pie exist; not run here (no Linux link step available). |
| Label address &&b used with invalid operand: assertion in x86_64 load() | all | [2019-03/015](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00015.html) | Reproduced: x86_64-tcc reports 'operation on void value' and exits 1, no assertion. |
| Local extern declaration shadowing a local variable crashes | all | [2019-03/019](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00019.html) | Reproduced: int main(void){char a[500000]; for(int i;;){extern i; i++;}} compiles with x86_64-tcc, exit 0. |
| Uninitialized variable n in post_type() reached on malformed function declarators | all | [2019-03/024](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00024.html) | Matz: fixed in mob (2019-03/031). Valid prototype int f(const char *()); accepted, and malformed input is rejected with an error, no crash. |
| make -j test races: clean runs in parallel with the tests | all | [2019-03/040](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00040.html) | Makefile:434 'test:' now only recurses into tests; the clean dependency was removed. |
| _Alignas with a type argument and stdalign.h were missing | all | [2019-03/047](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00047.html) | include/stdalign.h exists and _Alignas(double) compiles (tested with x86_64-tcc -c, exit 0). |
| _Alignas accepted after a pointer '*' in a declarator | all | [2019-03/048](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00048.html) | Reproduced: x86_64-tcc -c rejects the declaration with 'identifier expected' (exit 1). |
| Nested union definition recurses until the stack overflows | all | [2019-03/050](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00050.html) | Reproduced: x86_64-tcc reports 'struct/union/enum already defined' and exits 1, no crash. |
| VLA of incomplete array type crashes with vstack leak | all | [2019-03/051](https://lists.nongnu.org/archive/html/tinycc-devel/2019-03/msg00051.html) | Reproduced: the 3-dimensional case gives 'need explicit inner array size in VLAs' and exit 1, no crash. |
| Windows socket headers and ws2_32.def missing from win32 tree | Windows | [2019-04/002](https://lists.nongnu.org/archive/html/tinycc-devel/2019-04/msg00002.html) | win32/include/winsock2.h, qos.h, ws2ipdef.h and win32/lib/ws2_32.def are present. |
| SIGSEGV not delivered to signal handler on x86_64 Windows | Windows | [2019-04/003](https://lists.nongnu.org/archive/html/tinycc-devel/2019-04/msg00003.html) | win32/lib/crt1.c:62-72 and wincrt1.c install catch_sig via SetUnhandledExceptionFilter; 2019-04/022 reports the signal.c case working after this change. |
| Compound literal with anonymous struct member gives wrong values | all | [2019-04/011](https://lists.nongnu.org/archive/html/tinycc-devel/2019-04/msg00011.html) | Reproduced with ./tcc -run: p2.y=5 p2.x=5, and the positional initializer is now correct for both fields; 2019-04/019 says fixed in mob. |
| _Static_assert not supported | all | [2019-04/031](https://lists.nongnu.org/archive/html/tinycc-devel/2019-04/msg00031.html) | tccgen.c:8971 do_Static_assert exists; a test was added in tests2/60_errors_and_warnings.c per 2019-04/033. |
| break and continue skip __attribute__((cleanup)) cleanups | all | [2019-04/034](https://lists.nongnu.org/archive/html/tinycc-devel/2019-04/msg00034.html) | Fix pushed in 2019-04/007 (2019-05-03); a test with break and continue inside a cleanup scope compiles and runs with ./tcc -run (exit 7 as expected). |
| Fedora 30 segfault when compiling hello.c | Linux | [2019-05/001](https://lists.nongnu.org/archive/html/tinycc-devel/2019-05/msg00001.html) | Matz (2019-05/004) says commit fef838db fixed it; that commit is in the history (git log). |
| __asm("name") no longer sets the DLL export name | Windows | [2019-05/021](https://lists.nongnu.org/archive/html/tinycc-devel/2019-05/msg00021.html) | Reproduced: a dllexport function with __asm("TestFunc") is exported as TestFunc by x86_64-win32-tcc -shared. |
| Two TCCState instances in one process interfere | all | [2019-05/040](https://lists.nongnu.org/archive/html/tinycc-devel/2019-05/msg00040.html) | Compilation is now locked; libtest_mt (many threads compiling at once) passes on arm64 macOS and x86_64 Linux. |
| Out-of-bounds read/write in gsym_addr() found by fuzzing | all | [2019-05/044](https://lists.nongnu.org/archive/html/tinycc-devel/2019-05/msg00044.html) | Reproduced with a normal name: int x(){ for(;"";) asm(".section"); } compiles with x86_64-tcc, exit 0, no ASan report. |
| Non-static inline functions emitted as external symbols (no C99 inline semantics) | all | [2019-06/000](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00000.html) | x86_64-tcc -c on 'inline int g(void)' gives g a local (l) symbol, and tccgen.c:465 treats VT_INLINE like static; Matz's follow-up is in mob (2019-06/025). |
| win32 winnt.h inline asm ('xchgl %eax', 'int 0x2c') rejected by tcc | Windows | [2019-06/002](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00002.html) | grep finds no 'xchgl' or 'int $0x2c' left under win32/include. |
| Heap-use-after-free in build_got_entries (tccelf.c) under ASan | all | [2019-06/008](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00008.html) | put_got_entry (tccelf.c:1494) no longer takes a sym pointer; the stale use described in 2019-06/011 is gone. |
| Zero-size VLA in x86_64 gfunc_call for calls without arguments | all | [2019-06/009](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00009.html) | x86_64-gen.c:1256 now uses tcc_malloc((nb_args + 1) * sizeof(char)) instead of a VLA. |
| atexit() program fails: undefined symbol __dso_handle with glibc | Linux | [2019-06/016](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00016.html) | lib/dsohandle.c defines __dso_handle (Matz's fix, 2019-06/018). |
| Test 104 fails on Windows: mkstemps undefined | Windows | [2019-06/024](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00024.html) | No tests2/104 source calls mkstemps any more (grep empty); the test now runs a generated shell script (avih's rewrite). |
| Test 104 output depends on the locale's sort order | all | [2019-06/034](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00034.html) | tests/Makefile sets LC_ALL (grep), which is the fix proposed in 2019-06/038. |
| Arrays of incomplete or void element types accepted | all | [2019-06/084](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00084.html) | tccgen.c:5182 now reports 'declaration of an array of incomplete type elements' (Pascal's patch, pushed June 2019). |
| libtest fails on mingw: .pushsection/.popsection in inline asm tests | Windows | [2019-06/098](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00098.html) | tests/tcctest.c:3525-3566 guards the asm block (#ifndef __clang__ ... #endif //!_WIN32), Matz's fix 942b73b. |
| Array of arrays with unknown outer size 'int t[][3];' rejected | all | [2019-06/106](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00106.html) | Native ./tcc compiles 'int t[][3];' with rc=0 (grischka's VT_EXTERN patch, 2019-06/106). |
| ?: with a bit-field operand gives the wrong signedness (test 93_integer_promotion) | all | [2019-06/111](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00111.html) | Repro gives the same result types as clang on the host (signed/unsigned matching), and grischka's nocode_wanted change and test inversion were pushed (a4997bf). |
| dllimport/dllexport on a typedef is a hard error (breaks mingw-w64 winuser.h) | Windows | [2019-06/118](https://lists.nongnu.org/archive/html/tinycc-devel/2019-06/msg00118.html) | tccgen.c:8999 now issues the warning "'dll%sport' attribute ignored for typedef" instead of an error. |
| Local 'extern char *x;' in two functions gives 'incompatible types for redefinition' | all | [2019-07/007](https://lists.nongnu.org/archive/html/tinycc-devel/2019-07/msg00007.html) | Repro with two functions each declaring 'extern char *x;' compiles with rc=0 and no diagnostic. |
| GNU-style designated initializer '{ field: val }' crashes at runtime | all | [2019-07/010](https://lists.nongnu.org/archive/html/tinycc-devel/2019-07/msg00010.html) | 'struct S s = { a: 3, b: 4 };' run with ./tcc -run prints '3 4' (Matz fixed in mob, 2019-07/012). |
| Windows x86_64: first double argument replaced by the second (f(u*1.0,7.0,8.0)) | Windows | [2019-08/001](https://lists.nongnu.org/archive/html/tinycc-devel/2019-08/msg00001.html) | Fixed by commit 8f6fcb70 (grischka, 2018, win64 gfunc_call xmm fix, per avih 2019-08/003); disassembly of the repro with x86_64-win32-tcc passes rcx=u*1.0, rdx=7.0, r8=8.0 correctly. |
| _Generic with double and long double: 'type match twice' error | all | [2019-08/012](https://lists.nongnu.org/archive/html/tinycc-devel/2019-08/msg00012.html) | ./tcc -run on the repro prints 'd' with no error. |
| fabsl after math.h: 'unknown constraint t' on Windows (also fabsf, 2019-10-15 msg00002) | Windows | [2019-08/012](https://lists.nongnu.org/archive/html/tinycc-devel/2019-08/msg00012.html) | x86_64-win32-tcc -c of fabsl and fabsf test programs returns rc=0; win32/include/math.h declares them without inline asm. |
| Thread-local storage (__thread) not supported: TLS variables placed in .bss | all | [2019-09/009](https://lists.nongnu.org/archive/html/tinycc-devel/2019-09/msg00009.html) | x86_64-tcc -c on '__thread int x = 5;' produces a .tdata section with symbol x; tccgen.c:516 and tccelf.c handle VT_TLS/STT_TLS. |
| Segfault compiling register asm variables with -nostdlib | Linux | [2019-09/028](https://lists.nongnu.org/archive/html/tinycc-devel/2019-09/msg00028.html) | x86_64-tcc -nostdlib -c on the reported program compiles with rc=0. |
| R_X86_64_PC32 overflow when a tcc-built .so is mixed with other objects (glibc 2.30 stat) | Linux | [2019-10/003](https://lists.nongnu.org/archive/html/tinycc-devel/2019-10/msg00003.html), [2020-12/123](https://lists.nongnu.org/archive/html/tinycc-devel/2020-12/msg00123.html) | Ran it on x86_64 Linux (glibc 2.41): a tcc-built .so that uses stat() links with tcc and gcc programs and works. |
| Symbol versioning missing: old pthread symbol version selected | Linux | [2019-10/004](https://lists.nongnu.org/archive/html/tinycc-devel/2019-10/msg00004.html) | tests/tests2/106_versym.c and .expect were added with the fix (Herman ten Brugge); versioning is in tccelf.c. |
| Core dump on x86_64: float-to-unsigned long long conversion clobbers RDX | all | [2019-10/007](https://lists.nongnu.org/archive/html/tinycc-devel/2019-10/msg00007.html) | grep finds no REG_LRET in tccgen.c or x86_64-gen.c; objdump of x86_64-tcc output for the repro has no rdx store. Pursuer's PTR_SIZE fix was pushed. |
| constructor/destructor attributes not supported | all | [2019-10/031](https://lists.nongnu.org/archive/html/tinycc-devel/2019-10/msg00031.html) | tcc.h:463-464 defines func_ctor/func_dtor attribute bits, and tests/tests2/108_constructor.c exists. |
| SysV SSE argument passing overwrites xmm1 before it is copied | Linux | [2019-10/033](https://lists.nongnu.org/archive/html/tinycc-devel/2019-10/msg00033.html) | x86_64-gen.c:1396-1402 now copies xmm1 before xmm0; tests/tests2/109_float_struct_calling.c added. |
| bcheck only instruments arrays, not structs or address-taken locals | all | [2019-10/042](https://lists.nongnu.org/archive/html/tinycc-devel/2019-10/msg00042.html) | Ran Herman's f.c test (2019-11/006) with native build: 'tcc -b -run f.c' prints '15 2', the correct result; bounds tracking now covers all locals (tccgen.c decl_initializer_alloc). Tested on arm64 macOS only. |
| x86_64 VT_LLOCAL reload in comparison uses wrong register class and lacks LVAL | Linux | [2019-10/042](https://lists.nongnu.org/archive/html/tinycc-devel/2019-10/msg00042.html) | x86_64-gen.c:1975-1987 now loads into get_reg(RC_INT) and sets 'vtop->r = r = r \| VT_LVAL'; the f.c case gives the right answer on native macOS. |
| arm64: gen_cvt_ftof asserts on float with storage class VT_EXTERN (type 4104) | all | [2019-11/000](https://lists.nongnu.org/archive/html/tinycc-devel/2019-11/msg00000.html) | arm64-gen.c:2027 masks the type with VT_BTYPE before the assertion; the fix from 2019-11/003 is in the source. |
| -b shared objects: __bound_* calls overflow R_X86_64_PC32 relocation | Linux | [2019-11/006](https://lists.nongnu.org/archive/html/tinycc-devel/2019-11/msg00006.html) | Ran it on x86_64 Linux (glibc 2.41): a shared library and program built with -b link and run. |
| Compiler warning: 'vna' may be used uninitialized in tcc_output_file | all | [2019-11/007](https://lists.nongnu.org/archive/html/tinycc-devel/2019-11/msg00007.html) | tccelf.c:849 initialises 'ElfW(Vernaux) *vna = 0;'. |
| Some command-line options are overwritten after tcc.h change (set_flag writes int to byte fields) | all | [2019-12/014](https://lists.nongnu.org/archive/html/tinycc-devel/2019-12/msg00014.html) | libtcc.c:1726 set_flag() uses 'unsigned char *f' for flag storage, matching the field size. |
| btest core dump: tcc_add_bcheck uses global tcc_state after compilation | all | [2019-12/052](https://lists.nongnu.org/archive/html/tinycc-devel/2019-12/msg00052.html) | Native run 'tcc -b -run bc.c' works on arm64 macOS (bounds error printed, no crash); tccelf.c adds the bcheck support before the state is freed. |
| bcheck statistics printed with %llu for unsigned long counters | all | [2019-12/067](https://lists.nongnu.org/archive/html/tinycc-devel/2019-12/msg00067.html) | lib/bcheck.c:372 declares the counters as unsigned long long, matching the %llu format. |
| gdb: extra N_EINCL stab at start of stabs table after reentrancy change | all | [2019-12/068](https://lists.nongnu.org/archive/html/tinycc-devel/2019-12/msg00068.html) | Herman's static 'first' workaround is not in the source (grep finds no such hack); N_EINCL is emitted only in tccdbg.c:1350 with the include-index logic. |
| aarch64 warnings in backtrace code: pointer/integer assignments and non-portable sizeof check | all | [2019-12/080](https://lists.nongnu.org/archive/html/tinycc-devel/2019-12/msg00080.html) | tccrun.c rt_getcontext (around line 1210) now has per-platform branches that assign rc->fp from the uc fields directly, with no pointer/int casts. |
| String literal concatenation not performed inside _Static_assert | all | [2020-01/017](https://lists.nongnu.org/archive/html/tinycc-devel/2020-01/msg00017.html) | Native run of the reported snippet (plus the message literal) compiles and prints 'foobar'. |
| static_assert missing from Windows assert.h | Windows | [2020-01/018](https://lists.nongnu.org/archive/html/tinycc-devel/2020-01/msg00018.html) | win32/include/assert.h now contains a static_assert macro (added in 2020-01/019). |
| Assertion in x86_64-gen.c load() when compiling a larger project | all | [2020-01/020](https://lists.nongnu.org/archive/html/tinycc-devel/2020-01/msg00020.html) | Reporter confirmed the current mob works (2020-01/027); the reporter's old 2017 build was the cause. |
| _Static_assert(!0 \|\| 1/0, ...) rejected: division by zero in unevaluated operand | all | [2020-01/022](https://lists.nongnu.org/archive/html/tinycc-devel/2020-01/msg00022.html) | Native build compiles '_Static_assert(!0 \|\| 1/0, "")' and 'static int i = 2 \|\| 1/0;' and prints i=1. |
| tcc -g -b on Windows: error bcheck.o not found | Windows | [2020-01/023](https://lists.nongnu.org/archive/html/tinycc-devel/2020-01/msg00023.html) | win32/build-tcc.bat:203 builds lib/bcheck.o and tccelf.c:2010 adds it for -b. |
| Predefined _ISOC99_SOURCE and _ISOC11_SOURCE macros wrongly set unconditionally | Linux | [2020-01/029](https://lists.nongnu.org/archive/html/tinycc-devel/2020-01/msg00029.html) | libtcc.c defines no _ISOC99_SOURCE or _ISOC11_SOURCE (grep finds none), as Michael Matz asked in 2020-01/037. |
| bounds-check: alloca/VLA blocks not released after removing the old alloca list code | all | [2020-01/041](https://lists.nongnu.org/archive/html/tinycc-devel/2020-01/msg00041.html) | Native 'tcc -b -run al.c' with alloca and a local array prints 'alloca ok' without a bounds error. |
| Segfault linking an executable against a shared library with symbol versions | Linux | [2020-01/045](https://lists.nongnu.org/archive/html/tinycc-devel/2020-01/msg00045.html) | tccelf.c:2788-2793 now writes DT_VERNEED and DT_VERSYM only when those sections exist; fix per 2020-01/049 and 2020-01/052. Not rerun (ELF only). |
| Rework of expr_landor breaks bit-operation and comparison code (crash, wrong results) | all | [2020-01/054](https://lists.nongnu.org/archive/html/tinycc-devel/2020-01/msg00054.html) | Native run of the reporter's comparison test (2020-01/056) prints 'ok' for all 6 tables, and 'c = a && 0 ? 2 : 3' gives 3 as expected. |
| Request: -MP option for dependency generation | all | [2020-02/001](https://lists.nongnu.org/archive/html/tinycc-devel/2020-02/msg00001.html) | libtcc.c:1662 and the option handler implement TCC_OPTION_MP. |
| Designated initializers do not override earlier values | all | [2020-02/016](https://lists.nongnu.org/archive/html/tinycc-devel/2020-02/msg00016.html) | Native run of the reporter's cases prints map[0]=11 xy.x=11 map3[0]=11 xy3.x=11, all correct. |
| _Generic with const double and long double reports 'type match twice' | Windows | [2020-02/033](https://lists.nongnu.org/archive/html/tinycc-devel/2020-02/msg00033.html) | Native run of the reporter's case prints the double branch without error; tccgen.c keeps VT_LDOUBLE distinct. Windows build not run here. |
| arm64_type_size asserts when va_arg fetches a struct pointer | macOS | [2020-03/004](https://lists.nongnu.org/archive/html/tinycc-devel/2020-03/msg00004.html) | arm64-gen.c:281 handles VT_STRUCT; native 'tcc -c' of the reporter's print.c succeeds. |
| mob does not build on macOS 10.12: incompatible va_list redefinition | macOS | [2020-04/007](https://lists.nongnu.org/archive/html/tinycc-devel/2020-04/msg00007.html) | tcc.h:24-32 includes stdarg.h before stdlib.h as suggested in 2020-04/008; macOS 10.12 itself is no longer a supported target. |
| __label__ in a nested block inside a statement expression rejects goto to outer label | all | [2020-04/010](https://lists.nongnu.org/archive/html/tinycc-devel/2020-04/msg00010.html) | Native build compiles the reporter's snippet and prints 'label ok'. |
| syslog.h 'invalid type': tcc stdarg.h lacked va_list (musl) | Linux | [2020-04/012](https://lists.nongnu.org/archive/html/tinycc-devel/2020-04/msg00012.html) | include/stdarg.h:3 now typedefs va_list to __builtin_va_list, and tcc predefines the __builtin_va_* names (overhaul in mob 2f943902, per 2020-04/019). |
| macOS: executables cannot be linked (crt1.o/libc not found) | macOS | [2020-04/013](https://lists.nongnu.org/archive/html/tinycc-devel/2020-04/msg00013.html) | tccmacho.c writes Mach-O executables; I built a hello-world with ./tcc -o and it ran as a Mach-O arm64 executable. |
| tcc -ar has no 'x' (extract) command | all | [2020-04/023](https://lists.nongnu.org/archive/html/tinycc-devel/2020-04/msg00023.html) | tccelf.c:4085 handles the 'x' operation in the tcc archive tool. |
| tcc rejects --version (only -v is accepted) | all | [2020-05/000](https://lists.nongnu.org/archive/html/tinycc-devel/2020-05/msg00000.html) | Ran ./tcc --version on this tree: prints 'tcc version ...'. |
| Typo '_LINRARY_' in winbase.h | Windows | [2020-05/008](https://lists.nongnu.org/archive/html/tinycc-devel/2020-05/msg00008.html) | grep finds no _LINRARY_ in win32/include (the winapi headers now live there). |
| '{ abc[0], 0 }' fails when abc is a string macro | all | [2020-05/039](https://lists.nongnu.org/archive/html/tinycc-devel/2020-05/msg00039.html) | Ran the reported program with ./tcc -run on this tree: prints 'a'. |
| Stringify of a backslash through an indirect macro reports a false error | all | [2020-05/040](https://lists.nongnu.org/archive/html/tinycc-devel/2020-05/msg00040.html) | Ran the reported program on this tree: prints a single backslash, as gcc does. |
| Bogus 'incompatible' error for an enum with a negative member vs int | all | [2020-06/002](https://lists.nongnu.org/archive/html/tinycc-devel/2020-06/msg00002.html) | Ran the redeclaration snippet with ./tcc -run on this tree: compiles and prints -1 (fixed per 2020-06/005). |
| __builtin_constant_p evaluates the side effects of its argument | all | [2020-06/007](https://lists.nongnu.org/archive/html/tinycc-devel/2020-06/msg00007.html) | Ran the FOO((c++, 7)) example on this tree: prints '1 7', as gcc does. |
| macOS: __builtin_nanf, __builtin_huge_val, __builtin_bzero undefined | macOS | [2020-06/013](https://lists.nongnu.org/archive/html/tinycc-devel/2020-06/msg00013.html) | Ran a snippet using __builtin_huge_val, __builtin_nanf and __builtin_bzero with ./tcc -run: prints '4 inf 1'. |
| Space between -l and the library name is rejected | all | [2020-07/000](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00000.html) | Ran ./tcc -o r7 r7.c -l c on this tree with no error; maintainer 2020-07/003 also reports it works. |
| winsock: ws2tcpip.h missing from the winapi headers | Windows | [2020-07/004](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00004.html) | win32/include/winapi/ws2tcpip.h exists (added per 2020-07/009). |
| Assembler accepts a label without colon (GMP configure regression) | all | [2020-07/007](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00007.html) | Ran ./x86_64-tcc -c on a file with 'somelabel': now 'unknown opcode' error (preprocessing path fixed in 40671f76 per 2020-07/017). |
| macOS: libtcc.dylib not found after cleanup and after install | macOS | [2020-07/019](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00019.html) | Makefile:62 adds -Wl,-rpath for @executable_path/$(TOP) and $(libdir); per 2020-07/046-48 it works with --prefix and a custom --libdir (not rerun here). |
| aarch64: double to long double conversion wrong for subnormal values | all | [2020-07/069](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00069.html) | Ran the reported program with ./tcc -run on this tree: 'x = 0x1.1p-1023', the same as gcc's output in the report. |
| Function pointer to an external function differs from the function (x86_64) | Linux | [2020-07/076](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00076.html) | Ran it on x86_64 Linux (glibc 2.41): both pointers are equal, with -run and in an executable. |
| x86_64-gen.c:452 assertion: load of a bitfield of type long (radare2) | all | [2020-08/006](https://lists.nongnu.org/archive/html/tinycc-devel/2020-08/msg00006.html) | tccgen.c:1776 adjust_bf clears VT_LONG together with VT_BTYPE (fix per 2020-08/007). |
| switch ranges on unsigned long above 2^63 use signed comparisons | all | [2020-08/010](https://lists.nongnu.org/archive/html/tinycc-devel/2020-08/msg00010.html) | Ran the reported nbdg program on this tree with 1234567890123456789: prints '19' (fix b107f7bdd per the mail). |
| Compound literal leaves bitfields after the first non-zero | all | [2020-09/003](https://lists.nongnu.org/archive/html/tinycc-devel/2020-09/msg00003.html) | Ran the reported program on this tree: prints '0 0' and the asserts pass (fix per 2020-09/041). |
| macOS: undefined symbols ___va_arg and _alloca in test3 | macOS | [2020-09/005](https://lists.nongnu.org/archive/html/tinycc-devel/2020-09/msg00005.html) | make test passes on arm64 macOS. |
| tests/tcctest.c: clang rejects inline asm 'xchgb %b0,%h0' | Linux | [2020-09/042](https://lists.nongnu.org/archive/html/tinycc-devel/2020-09/msg00042.html) | tests/tcctest.c:67 has a __clang__ branch for swab32 (patch pushed per 2020-09/044). |
| bcheck: memset at the wrong address for a bitfield struct | all | [2020-09/045](https://lists.nongnu.org/archive/html/tinycc-devel/2020-09/msg00045.html) | Ran the reported struct with ./tcc -b -run on this tree: no bounds error, exit 0. |
| alias attribute broke on targets with a leading underscore (120_alias) | all | [2020-09/049](https://lists.nongnu.org/archive/html/tinycc-devel/2020-09/msg00049.html) | Fixed per 2020-09/001; Windows x86/x64 confirmed by 2020-09/002; tests2/120_alias.c exists (not rerun here). |
| Crash: NULL deref in new_scope for a braced group in a constant expression | all | [2020-10/008](https://lists.nongnu.org/archive/html/tinycc-devel/2020-10/msg00008.html) | Ran the exact input with ./tcc -c on this tree: clean error 'statement expression outside of function', no crash. |
| PE: uninitialized globals not exported from DLL | Windows | [2020-10/010](https://lists.nongnu.org/archive/html/tinycc-devel/2020-10/msg00010.html) | The sh_addr condition is gone from the export filter in tccpe.c:1008-1012; grischka removed it (2020-11/000). |
| Crash on adjacent string and int constant tokens (b(){"\n"2) | Windows | [2020-10/011](https://lists.nongnu.org/archive/html/tinycc-devel/2020-10/msg00011.html) | grischka fixed the static tokc clash (2020-11/001); the current native tcc prints the normal 'missing terminating "' error for the snippet and does not crash. |
| Test 114_bound_signal crashes or hangs (fork with stdio, pthread_create) | Linux | [2020-11/004](https://lists.nongnu.org/archive/html/tinycc-devel/2020-11/msg00004.html) | Herman ten Brugge's fixes are in the history: 54b4aa3c (disable signals in bcheck.c pthread_create) and 08d80157 (Fix fork problem 114_bound_signal). Not re-run here. |
| Missing C99 math functions on Windows (tgamma, lgamma, cbrt, log2, exp2) | Windows | [2020-11/020](https://lists.nongnu.org/archive/html/tinycc-devel/2020-11/msg00020.html) | win32/include/tcc/tcc_libm.h defines cbrt and tgamma/lgamma (grep); win32/include/math.h declares tgamma. |
| tcc -ar cannot extract archive members (needed by sudo build) | all | [2020-11/021](https://lists.nongnu.org/archive/html/tinycc-devel/2020-11/msg00021.html) | Ran tcc -ar rcs on two objects, then tcc -ar x: both members were extracted. |
| -Wl,--version-script rejected by tcc (sudo configure) | Linux | [2020-11/026](https://lists.nongnu.org/archive/html/tinycc-devel/2020-11/msg00026.html) | The current native tcc accepts -Wl,--version-script=/dev/null and links hello.c with exit status 0. |
| _Generic treats function pointers with different return types as compatible | all | [2020-11/027](https://lists.nongnu.org/archive/html/tinycc-devel/2020-11/msg00027.html) | The reporter's snippet now compiles and prints 2 1 0 0 3, so void(void) selects its own association. |
| Windows x64 mob tests 90, 109, 119 fail after recent changes | Windows | [2020-11/029](https://lists.nongnu.org/archive/html/tinycc-devel/2020-11/msg00029.html) | Passes in the Windows CI of this fork. |
| Duplicate struct member names are accepted silently | all | [2020-11/045](https://lists.nongnu.org/archive/html/tinycc-devel/2020-11/msg00045.html) | tccgen.c:4092 now raises "duplicate member"; the reporter's struct with repeated member a is rejected with that error. |
| libtcc crashes (exit -11) when several threads compile at once | all | [2020-12/014](https://lists.nongnu.org/archive/html/tinycc-devel/2020-12/msg00014.html) | libtest_mt (many threads compiling at once) passes on arm64 macOS and x86_64 Linux. |
| __attribute__ from GNU headers breaks struct sizes (jmp_buf, 388 vs 392 bytes) | all | [2020-12/034](https://lists.nongnu.org/archive/html/tinycc-devel/2020-12/msg00034.html) | tcc.h:29-33 has the '#undef __attribute__' right after the stdlib.h and stdio.h includes, as Herman's patch (2020-12/038) moved it. |
| win32 include set lacks handleapi.h (Nim on Windows) | Windows | [2020-12/047](https://lists.nongnu.org/archive/html/tinycc-devel/2020-12/msg00047.html) | win32/include/winapi/handleapi.h exists in the tree (generated from mingw-w64 per the AGENTS.md rules). |
| clang warnings in the c2str helper (pointer sign, format argument) | all | [2020-12/049](https://lists.nongnu.org/archive/html/tinycc-devel/2020-12/msg00049.html) | Commit c13c4343 'Fix warnings detected by clang when compiling c2str'; c2str.c is no longer at tests/misc/c2str.c. |
| -b: 'unhandled size when dereferencing bounded pointer' on a conditional string | all | [2020-12/123](https://lists.nongnu.org/archive/html/tinycc-devel/2020-12/msg00123.html) | Current ./tcc -b -run on a snippet with the same expression (struct pointer f) compiles and runs without error, printing x. |
| include/stddef.h redefines [u]intN_t, clashing with system stdint.h on BSD | all | [2021-01/001](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00001.html) | include/stddef.h no longer defines [u]intN_t; it still has ssize_t, intptr_t and uintptr_t (lines 5-8), which the reporter did not raise. |
| Unary minus does not flip the sign bit of NaN on x86_64 | all | [2021-01/033](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00033.html) | Unary minus now uses gen_opif(TOK_NEG) (tccgen.c:~6086); on arm64 macOS tcc's output matches host cc for strtod("-nan") and negation. |
| make install strips binaries even without --strip-binaries | all | [2021-01/089](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00089.html) | Makefile:335-336: STRIP_yes is the only strip flag and it applies only when CONFIG_strip=yes; no default -s in LDFLAGS; configure no longer sets strip. |
| Build break: undeclared roinf_use in tccelf.c elf_output_file (cross-test, gcc bootstrap) | all | [2021-01/091](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00091.html) | grep finds no roinf_use or strtonum in the current sources; the build is not affected. |
| cross-test fails on macOS: LLONG_MAX undeclared and implicit strtonum in libtcc.c | all | [2021-01/092](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00092.html) | grep finds no strtonum or LLONG_MAX in libtcc.c/tcc.c/tccpp.c; cross-test compiles on this tree (not re-run). |
| Universal character names not supported in identifiers (C99) and in strings | all | [2021-01/124](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00124.html) | Reproduced: "\u010dau_sv\u011bte" and int \u010dau compile and print identical to cc -std=c99 output on arm64 macOS. |
| Test 97_utf8_string_literal lacks trailing newline, fails on OpenBSD | all | [2021-01/125](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00125.html) | tests/tests2/97_utf8_string_literal.c ends with printf("\n") (restored in 2021-01/126). |
| Declarations in if/while bodies leak into the enclosing scope | all | [2021-01/154](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00154.html) | Reproduced with a test: if/while blocks with struct tags and typedefs now compile and print the same output as cc -std=c11 (block() in tccgen.c now uses new_scope/prev_scope around if and while bodies). |
| configure lost its executable bit after a commit | all | [2021-01/176](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00176.html) | ls -l configure shows -rwxr-xr-x (755) in the current tree. |
| Returning a 2-byte struct copies 4 bytes and clobbers neighbouring locals | Linux | [2021-01/185](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00185.html) | Reproduced with the reported program: the x86_64 tcc build prints 1:0 then 1:0, matching gcc/clang; the 0.9.27 release still had it, the mob fix is in the current tree. |
| stdatomic.h: atomic builtins and _Atomic not supported (feature patch series) | all | [2021-01/188](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00188.html) | include/stdatomic.h exists and a test using atomic_fetch_add, atomic_store, atomic_load, atomic_compare_exchange_strong and atomic_exchange gives the same output as cc -std=c11 on arm64 macOS. |
| x86_64: stack pointer corrupted by VLA save/restore around if/switch (crash in vfprintf) | Linux | [2021-02/001](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00001.html) | Fixed by commit fbef90a7 'Fix a VLA problem' (in history); a VLA-in-switch/if reproducer prints 9 2, same as cc. |
| Stack exhaustion on a crafted input file (pop_stack.c) | all | [2021-02/004](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00004.html) | Maintainer Michael Matz replied 'Fixed in mob' (2021-02-13, 2021-02/029); PoC file is not in the archive text, so not re-run. |
| Segfault on asm operand with 0\|\|call() expression (poc_crash.c) | all | [2021-02/005](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00005.html) | Re-ran the PoC with ./tcc -c: now a clean error 'asm constraint 0 could not be satisfied', no crash. |
| Global-buffer-overflow read of arg_regs on bool-of-void operand | all | [2021-02/010](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00010.html) | Matz (2021-02/023) says fixed in mob; current build gives a clean diagnostic 'cannot convert void to _Bool' for the PoC. |
| Heap-buffer-overflow with asm output operands of a local int | all | [2021-02/012](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00012.html) | Matz (2021-02/025) says fixed in mob; PoC now gives a clean error 'asm constraint 0 could not be satisfied', no overflow. |
| Declared array cannot be completed by a later initializer without size | all | [2021-02/034](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00034.html) | Repro compiled and ran with ./tcc -run (exit 0, array[0]==1, array[1]==0). |
| Missing C11 atomic operations (stdatomic.h) | all | [2021-02/037](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00037.html) | stdatomic test (atomic_fetch_add, atomic_store, atomic_load) runs with ./tcc -run on arm64 macOS (exit 0); x86_64 Windows build compiles atomic calls into helpers that lib/atomic.S provides. |
| 60_errors_and_warnings test fails on Windows after recent changes | Windows | [2021-02/044](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00044.html) | Passes in the Windows CI of this fork. |
| Core dump on nested struct initialised from a flexible-array struct | all | [2021-02/049](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00049.html) | Matz (2021-02/050) says fixed; current build gives a clean error 'flexible array has zero size in this context' instead of crashing (rejection matches Matz's stated intent). |
| Segfault on 'extern int a; int a[] = {};' | all | [2021-02/055](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00055.html) | Repro now prints a clean error 'incompatible types for redefinition of a', no crash. |
| Stack exhaustion on nested anonymous struct inside a function declarator | all | [2021-02/056](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00056.html) | Repro compiled without error and without recursion (./tcc -c exit 0). |
| macOS Big Sur: libc.dylib is not a file any more, linking fails | macOS | [2021-02/057](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00057.html) | libtcc.c:1119 reads .tbd symbol files and libtcc.c:1252 searches lib%s.tbd; hello-world links and runs with ./tcc (rc 0). |
| Apple Silicon: no writable+executable pages, so -run cannot run code | macOS | [2021-03/024](https://lists.nongnu.org/archive/html/tinycc-devel/2021-03/msg00024.html) | Program compiled and run with ./tcc -run on arm64 macOS prints the expected output (r21 test), so the runtime maps code correctly. |
| Catalina: tcc cannot find system include directories (brew 0.9.27) | macOS | [2021-03/037](https://lists.nongnu.org/archive/html/tinycc-devel/2021-03/msg00037.html) | Current build prints the CommandLineTools MacOSX.sdk include directory in ./tcc -vv and compiles stdio.h; the old 0.9.27 package is outside this fork. |
| macOS broken after 'tccelf: use plt-reloc' change (abitest, -b segfaults) | macOS | [2021-03/039](https://lists.nongnu.org/archive/html/tinycc-devel/2021-03/msg00039.html) | Trivial main and the mm() example both run with ./tcc -b -run (rc 0) on arm64 macOS. |
| Segfault compiling a static function with -nostdlib | all | [2021-03/058](https://lists.nongnu.org/archive/html/tinycc-devel/2021-03/msg00058.html) | Repro with ./tcc -nostdlib now produces only the expected error 'tcc: error: _main not defined' (no crash). |
| Crash with -b on a small program passing a char pointer to a function | all | [2021-04/003](https://lists.nongnu.org/archive/html/tinycc-devel/2021-04/msg00003.html) | Reproduced on arm64 macOS: ./tcc -b -run exits 0 with no crash. |
| Varargs function returning a struct reads the wrong va_arg | Linux | [2021-04/028](https://lists.nongnu.org/archive/html/tinycc-devel/2021-04/msg00028.html) | Repro on arm64 macOS prints 'a: 1, b: 2, va_arg: 3' (correct); Herman ten Brugge said the x86_64 fix was in (2021-04/032); x86_64 not run here. |
| #line overflow: __LINE__ wraps to a negative int | all | [2021-04/039](https://lists.nongnu.org/archive/html/tinycc-devel/2021-04/msg00039.html) | Same test now prints 2147483647, which matches clang -E for the same input (no wrap to negative). |
| u8 string literal prefix (u8"...") not supported | all | [2021-04/059](https://lists.nongnu.org/archive/html/tinycc-devel/2021-04/msg00059.html), [2021-10/004](https://lists.nongnu.org/archive/html/tinycc-devel/2021-10/msg00004.html), [2024-01/012](https://lists.nongnu.org/archive/html/tinycc-devel/2024-01/msg00012.html) | Works with -std=c11; the default is C99, where these prefixes do not exist. |
| Struct of three floats passed by value gives wrong members after a float argument | Linux | [2021-04/080](https://lists.nongnu.org/archive/html/tinycc-devel/2021-04/msg00080.html) | Repro on arm64 macOS prints '4.10, 1.10, 2.20, 3.30' (correct); Jullien reports the x86_64 mob build also correct (2021-04/083); x86_64 not run here. |
| Empty __VA_ARGS__ passed to a function-like macro: 'too many args' | all | [2021-05/009](https://lists.nongnu.org/archive/html/tinycc-devel/2021-05/msg00009.html) | Repro prints 123 with ./tcc -run; Herman ten Brugge pushed the fix (2021-05/014). |
| Internal compiler error 'initializer overflow' for an array of structs | all | [2021-05/018](https://lists.nongnu.org/archive/html/tinycc-devel/2021-05/msg00018.html) | Repro compiles and runs with ./tcc -run (exit 0; arr2[1].x == 2). |
| Plan 9 anonymous struct members (unnamed struct field of named type) missing | all | [2021-05/020](https://lists.nongnu.org/archive/html/tinycc-devel/2021-05/msg00020.html) | Repro prints '5 7' with ./tcc -run, so the anonymous member is accessible; the rest of the patch is not checked. |
| asm goto not supported (needed by the Linux kernel) | all | [2021-05/031](https://lists.nongnu.org/archive/html/tinycc-devel/2021-05/msg00031.html) | Ran it on x86_64 Linux: `asm goto("jmp %l0"::::l)` jumps to the label, with -run and in a linked program. |
| arm64 segfault compiling a call with 9 args where the last is (A && B) | Linux | [2021-06/003](https://lists.nongnu.org/archive/html/tinycc-devel/2021-06/msg00003.html) | Repro with ./tcc -run on arm64 macOS prints '10 20 30 40 50 60 70 80 1' (correct); Herman ten Brugge pushed the vstack CMP fix (2021-06/036). |
| __faststorefence intrinsic missing on win64 (needed by SQLite) | Windows | [2021-06/021](https://lists.nongnu.org/archive/html/tinycc-devel/2021-06/msg00021.html) | win32/include/intrin.h defines __faststorefence (x86: _mm_mfence; arm64: dmb ish); x86_64-win32-tcc -c of a call compiles with rc 0. |
| libtcc.dll link fails: undefined RtlAddFunctionTable / RtlDeleteFunctionTable | Windows | [2021-06/028](https://lists.nongnu.org/archive/html/tinycc-devel/2021-06/msg00028.html) | Program using windows.h with RtlAddFunctionTable links into a DLL with ./x86_64-win32-tcc -shared (rc 0) in the current tree. |
| Big Sur: 'library c not found' when linking, system libs only in dyld cache | macOS | [2021-06/038](https://lists.nongnu.org/archive/html/tinycc-devel/2021-06/msg00038.html) | libtcc.c:1119-1123 and 1252 handle .tbd; hello world links and runs with tcc -run and -o on this arm64 Mac. |
| tcc rejects .h files with 'unrecognized file type' | all | [2021-06/047](https://lists.nongnu.org/archive/html/tinycc-devel/2021-06/msg00047.html) | Tested: ./tcc -c on a .h file compiles silently; patch announced in 2021-06/050. |
| Request: -M, -MM and -MMD dependency options | all | [2021-06/054](https://lists.nongnu.org/archive/html/tinycc-devel/2021-06/msg00054.html) | -MM and -MMD are parsed (libtcc.c:1569, 1660, 2095) and -MM -c writes a dependency line; the gcc-style -MD system-header change was not checked. |
| Predefined pointer and int32 types missing for newlib stdint.h | all | [2021-07/025](https://lists.nongnu.org/archive/html/tinycc-devel/2021-07/msg00025.html) | include/tccdefs.h:110-111 define __INTPTR_TYPE__ and __INT32_TYPE__ outside the target blocks (__UINTPTR_TYPE__ not checked). |
| Request: -Werror=X to turn individual warnings into errors | all | [2021-07/030](https://lists.nongnu.org/archive/html/tinycc-devel/2021-07/msg00030.html) | Tested: -Werror=implicit-function-declaration makes the warning an error (libtcc.c:606, 630, 1732). |
| lib/bt-exe.c fails to compile on arm64 macOS: ',' expected | macOS | [2021-07/034](https://lists.nongnu.org/archive/html/tinycc-devel/2021-07/msg00034.html) | Tested: ./tcc -c lib/bt-exe.c with this build compiles silently. |
| Personal macOS M1 test run broken: long double mismatch, test 60 hangs | macOS | [2021-07/035](https://lists.nongnu.org/archive/html/tinycc-devel/2021-07/msg00035.html) | Grischka's fix (2021-07/002) sets TCC_USING_DOUBLE_FOR_LDOUBLE for macho arm64; the define is present at tcc.h:213. Full test run not repeated here. |
| #pragma pack(push) with no argument rejected | all | [2021-08/020](https://lists.nongnu.org/archive/html/tinycc-devel/2021-08/msg00020.html) | Tested: pack(push) + pack(1) + pack(pop) compiles and sizeof gives 5, the correct value. |
| Parameter VLA bound refers to an earlier parameter (glibc regexec) | all | [2021-09/000](https://lists.nongnu.org/archive/html/tinycc-devel/2021-09/msg00000.html) | Tested: the regexec prototype from the report compiles silently with tcc -run. |
| Address of a VLA (&a) points to a temporary, not the array | all | [2021-09/002](https://lists.nongnu.org/archive/html/tinycc-devel/2021-09/msg00002.html) | Tested: &a and the address of a match. |
| Windows .def import files are outdated: newer kernel32 APIs missing | Windows | [2021-09/008](https://lists.nongnu.org/archive/html/tinycc-devel/2021-09/msg00008.html) | win32/lib/kernel32.def has GetTickCount64 (line 639) and SetThreadDescription (line 1110); commit 812dc125 added newer API functions. |
| Pointer to multi-dimensional VLA int (*)[h][w]: wrong element values | all | [2021-12/000](https://lists.nongnu.org/archive/html/tinycc-devel/2021-12/msg00000.html) | Tested: the program prints 1..60 in order and arr+1-arr is 1. |
| Spurious 'function might return no value' with return inside a statement expression | all | [2022-01/000](https://lists.nongnu.org/archive/html/tinycc-devel/2022-01/msg00000.html) | Tested with tcc -run on the reported program: no warning printed. |
| __LITTLE_ENDIAN__ not predefined (libbtc endian #error on Apple M1) | all | [2022-01/003](https://lists.nongnu.org/archive/html/tinycc-devel/2022-01/msg00003.html) | include/tccdefs.h:92 defines __LITTLE_ENDIAN__ 1. |
| Internal compiler error 'initializer overflow' for struct array with compound-literal elements | all | [2022-02/024](https://lists.nongnu.org/archive/html/tinycc-devel/2022-02/msg00024.html) | Tested: the reported program compiles and prints '1 0' and '2 0' with tcc -run. |
| fdopen() result not checked before fwrite in ELF/Mach-O output | all | [2022-02/060](https://lists.nongnu.org/archive/html/tinycc-devel/2022-02/msg00060.html) | tccelf.c:2997 and tccmacho.c:1767 now test fdopen() == NULL and return an error. |
| Variable-length static array parameter rejected: argv[static argc+1] | all | [2022-02/064](https://lists.nongnu.org/archive/html/tinycc-devel/2022-02/msg00064.html) | Compiled without error with tcc -c on arm64 macOS (file from this part's repro); Herman/grischka changed array-size parameter handling in 2022-03. |
| Assertion failure x86_64-gen.c:441 load() on struct-return inside compound literal | all | [2022-03/002](https://lists.nongnu.org/archive/html/tinycc-devel/2022-03/msg00002.html) | Repro compiles without assertion on current mob (arm64 macOS); the resulting program's own abort() is expected from its logic (value 0). Reporter's check: fixed on mob. |
| Initializer overflow ICE for &(Barb[]){x,y} passed to memcpy | all | [2022-03/006](https://lists.nongnu.org/archive/html/tinycc-devel/2022-03/msg00006.html) | grischka explained the 1st-pass size bug and fixed it (2022-03-16 2022-03/011); repro compiles and runs correctly on current code. |
| Segfault in multi-dimensional VLA code after commit 0c6adcb | all | [2022-03/012](https://lists.nongnu.org/archive/html/tinycc-devel/2022-03/msg00012.html) | Fixed by commit 291eccc ('Vla fix for 64 bits targets'), found with git log on mob; reporter confirmed (2022-03/014). |
| Tests 108_constructor and 114_bound_signal fail on macOS | macOS | [2022-03/013](https://lists.nongnu.org/archive/html/tinycc-devel/2022-03/msg00013.html) | tests2/108_constructor.c and 114_bound_signal.c produce the expected output when run with ./tcc -B. -Iinclude -run on arm64 macOS (x86_64 macOS is removed). |
| Multi-dimensional array parameter arr[2][2][2] miscompiled after array-size commit | all | [2022-03/015](https://lists.nongnu.org/archive/html/tinycc-devel/2022-03/msg00015.html) | Repro (caller passes a 2x2x2 array, callee writes [1][1][1]) prints 3 as expected on current code; Herman reported a fix (2022-03/017). |
| -dumpmachine option missing | all | [2022-03/021](https://lists.nongnu.org/archive/html/tinycc-devel/2022-03/msg00021.html) | ./tcc -dumpmachine prints aarch64-apple-darwin on arm64 macOS (libtcc.c:1755 dumpmachine_str). Format differs from gcc's naming in general. |
| tcc -ar cannot create an empty archive | all | [2022-04/000](https://lists.nongnu.org/archive/html/tinycc-devel/2022-04/msg00000.html) | ./tcc -ar rc libempty.a now exits 0 and writes an 8-byte '!<arch>' archive. |
| ldmxcsr and stmxcsr instructions missing in the assembler | all | [2022-04/007](https://lists.nongnu.org/archive/html/tinycc-devel/2022-04/msg00007.html) | x86_64-tcc assembles both; objdump shows ldmxcsr encoded as 0f ae 10 in the test object. |
| _Atomic operations generate no atomic code (silent data race) | all | [2022-04/013](https://lists.nongnu.org/archive/html/tinycc-devel/2022-04/msg00013.html) | arm64 object for acnt += 5 now calls ___atomic_compare_exchange_4 (R_AARCH64_CALL26 in objdump -r); x86_64 output contains a call instead of a plain add. |
| popcnt instruction not supported | all | [2022-04/014](https://lists.nongnu.org/archive/html/tinycc-devel/2022-04/msg00014.html) | x86_64-tcc assembles 'popcnt %eax,%eax' (objdump: popcntl %eax, %eax); __builtin_popcount itself was not checked. |
| tcc on Apple M1 produces x86_64 binaries | macOS | [2022-04/036](https://lists.nongnu.org/archive/html/tinycc-devel/2022-04/msg00036.html) | arm64 macOS is a supported target; native ./tcc -dumpmachine reports aarch64-apple-darwin and arm64 test programs run. |
| -gdwarf silently ignored on Windows | Windows | [2022-05/000](https://lists.nongnu.org/archive/html/tinycc-devel/2022-05/msg00000.html) | x86_64-win32-tcc -gdwarf and -g produce binaries with the same .debug sections (strings count equal) in the current tree. |
| -gdwarf fails on macOS: 'ELF section 7 not mapped into Mach-O' | macOS | [2022-05/001](https://lists.nongnu.org/archive/html/tinycc-devel/2022-05/msg00001.html) | tcc -gdwarf -o gdexe hello.c links on arm64 macOS and the binary runs. |
| #line directive with absolute path gets the source directory prepended | all | [2022-05/002](https://lists.nongnu.org/archive/html/tinycc-devel/2022-05/msg00002.html) | tccpp.c:2051 only prefixes the directory when !IS_ABSPATH(filename); fixed in mob. |
| Macro without arguments hides a following #endif: 'missing #endif' | all | [2022-06/014](https://lists.nongnu.org/archive/html/tinycc-devel/2022-06/msg00014.html) | tcc -E on the snippet now prints the EAT line and no error (tested on arm64 macOS). |
| Nested function-like macro expansion overflows the stack (A(1)(1)... ~20000 times) | all | [2022-06/014](https://lists.nongnu.org/archive/html/tinycc-devel/2022-06/msg00014.html) | A(1) followed by 20000 (1) groups now preprocesses without error (output about 40 KB) on arm64 macOS. |
| Unterminated string literal accepted (multi-line "1 newline 2" in #define) | all | [2022-07/012](https://lists.nongnu.org/archive/html/tinycc-devel/2022-07/msg00012.html) | #define FOO "1<newline>2" now gives 'missing terminating " character' (tested on arm64 macOS); strings in skipped blocks no longer cause errors. |
| Inline assembly not implemented for arm64 | macOS | [2022-07/021](https://lists.nongnu.org/archive/html/tinycc-devel/2022-07/msg00021.html) | Basic asm with register operands compiles on arm64 macOS (add w0, w0, #1 from the asm template in objdump). |
| -run segfault on clock_gettime with musl (struct timespec) | Linux | [2022-07/034](https://lists.nongnu.org/archive/html/tinycc-devel/2022-07/msg00034.html) | Ran clock_gettime() on Alpine 3.21 x86_64 with -run, dynamic and static: works. |
| _Alignas(0) and _Alignas(1) rejected (used by autoconf) | all | [2022-07/041](https://lists.nongnu.org/archive/html/tinycc-devel/2022-07/msg00041.html) | char _Alignas (0) c0; char _Alignas (1) c1; compiles with tcc -c on arm64 macOS. |
| _Static_assert inside a struct body rejected | all | [2022-07/042](https://lists.nongnu.org/archive/html/tinycc-devel/2022-07/msg00042.html) | struct with _Static_assert between members compiles with tcc -c on arm64 macOS. |
| sizeof("string literal") returns garbage on arm64 macOS | macOS | [2022-08/002](https://lists.nongnu.org/archive/html/tinycc-devel/2022-08/msg00002.html) | printf of sizeof("this is a string") prints 17 with tcc -run and compiled output on arm64 macOS. |
| __has_include always evaluates to true | all | [2022-08/005](https://lists.nongnu.org/archive/html/tinycc-devel/2022-08/msg00005.html) | __has_include(<no_such_header_xyz.h>) is 0 and __has_include(<stdio.h>) is 1 with tcc -run on arm64 macOS. |
| Wide string escape \u reads unlimited hex digits (L"Mogu\u0107e") | all | [2022-08/008](https://lists.nongnu.org/archive/html/tinycc-devel/2022-08/msg00008.html) | sizeof(L"Mogu\u0107e")/sizeof(wchar_t) is 7 (6 characters plus NUL) on arm64 macOS; Herman fixed L"" strings on mob (2022-08-13). |
| Mach-O linker emits x86_64 PLT stubs on arm64 | macOS | [2022-08/009](https://lists.nongnu.org/archive/html/tinycc-devel/2022-08/msg00009.html) | tccmacho.c:715 emits a 12-byte arm64 stub for imports; native arm64 binaries calling libc run. |
| Segfault in put_stabs (null stab_section) after commit ebaa5c8 (PIE with -g) | Linux | [2022-08/015](https://lists.nongnu.org/archive/html/tinycc-devel/2022-08/msg00015.html) | Fixed on mob by Herman (2022-08/036, tccdbg.c check); reporter confirmed it no longer reproduces (2022-08/038). |
| configure: 'uname -o' fails on macOS | macOS | [2022-08/025](https://lists.nongnu.org/archive/html/tinycc-devel/2022-08/msg00025.html) | configure:272 runs 'uname -o' only inside the Linux) case, so macOS never executes it. |
| VLA in function prototype: 'n' undeclared | all | [2022-08/029](https://lists.nongnu.org/archive/html/tinycc-devel/2022-08/msg00029.html) | Prototype with a VLA parameter compiles with tcc -c on arm64 macOS; Herman fixed it on mob (2022-08/037). |
| _Generic selects int* for a void* conditional expression | all | [2022-08/040](https://lists.nongnu.org/archive/html/tinycc-devel/2022-08/msg00040.html) | Prints void* on arm64 macOS; Michael Matz reported the fix on mob (2022-08/043). |
| -gdwarf produced stabs when DWARF is not the default | all | [2022-09/000](https://lists.nongnu.org/archive/html/tinycc-devel/2022-09/msg00000.html) | Fix pushed by Detlef (2022-09-01); -gdwarf links and runs on arm64 macOS in this tree. |
| autoconf AC_C_VARARRAYS check fails: 'constant expression expected' | all | [2022-09/006](https://lists.nongnu.org/archive/html/tinycc-devel/2022-09/msg00006.html) | The probe's function declarations and definitions compile with tcc -c on arm64 macOS; Michael Matz reported the fix on mob (2022-09-19). |
| _Static_assert without message (C23) rejected | all | [2022-09/013](https://lists.nongnu.org/archive/html/tinycc-devel/2022-09/msg00013.html) | _Static_assert(1); compiles with tcc -c on arm64 macOS. |
| Win64 tests fail: relocation failed (104_inline) and tcctest asm crash | Windows | [2022-10/019](https://lists.nongnu.org/archive/html/tinycc-devel/2022-10/msg00019.html) | Passes in the Windows CI of this fork. |
| tcc-busybox sh prints 'applet not found' after tccpp change 20a1ebf | Windows | [2022-10/020](https://lists.nongnu.org/archive/html/tinycc-devel/2022-10/msg00020.html) | Fixed on mob by grischka (2022-10/021, 2022-10-10); reporter confirmed busybox works (2022-10/022). Repro: unsigned max=800; max /= (unsigned)8; returns 100 on arm64 macOS. |
| make test fails: tests/tcctest.c:563 "';' expected (got typedef_and_label)" | all | [2022-10/045](https://lists.nongnu.org/archive/html/tinycc-devel/2022-10/msg00045.html) | tests/tcctest.c:563 compiles with ./tcc -B. -Iinclude -I. -c on arm64 macOS. |
| Windows: strtoll/strtoull missing from C runtime headers | Windows | [2022-11/010](https://lists.nongnu.org/archive/html/tinycc-devel/2022-11/msg00010.html) | Commit 40f01478 maps them to _strtoi64/_strtoui64 (tcc.h:71, win32/include/stdlib.h:561). |
| tests/tcctest.c: int-conversion error with clang 15 | all | [2022-11/019](https://lists.nongnu.org/archive/html/tinycc-devel/2022-11/msg00019.html) | tests/Makefile:94 compiles the reference with -w; clang 21 with -w accepts tests/tcctest.c with no error output (clang 15 not tested). |
| clock() start value garbage in -DDEBUG program (Linux) | Linux | [2022-11/023](https://lists.nongnu.org/archive/html/tinycc-devel/2022-11/msg00023.html) | Ran it on x86_64 Linux (glibc 2.41): clock() is sane with -run; the static case cannot be linked (see static linking). |
| Test suite fails under make -j: tests share a.exe | Linux | [2022-12/012](https://lists.nongnu.org/archive/html/tinycc-devel/2022-12/msg00012.html) | tests/tests2/Makefile:289 names the executable $*.exe (parallel build fixed by commit 7ed9c95a). |
| tcc -c -g segfaults with -fcommon (stab debug format) | all | [2022-12/015](https://lists.nongnu.org/archive/html/tinycc-devel/2022-12/msg00015.html) | Commit 07969201 'Fix stab debug problem with common section'; tcc -c -fcommon -g on a two-line file now completes. |
| Binaries built on Apple silicon crash at once unless signed | macOS | [2022-12/017](https://lists.nongnu.org/archive/html/tinycc-devel/2022-12/msg00017.html) | configure enables codesign by default on macOS (commit 0655fd96); a hello-world built with ./tcc -o and run exits 0. |
| x86 assembler lacks lzcnt and tzcnt | all | [2022-12/020](https://lists.nongnu.org/archive/html/tinycc-devel/2022-12/msg00020.html) | Commit 9cfc8f60 'x86asm: Add lzcnt/tzcnt support'. |
| -Wl,-rpath=. not accepted by tcc (clang form -Wl,-rpath .) | macOS | [2022-12/021](https://lists.nongnu.org/archive/html/tinycc-devel/2022-12/msg00021.html) | On the macOS build, -Wl,-rpath=. and -Wl,-rpath,. are both accepted (commit 3fd6a05f 'Fix multiple rpath tccmacho'); the space-separated form was not tested further. |
| Static struct initialized with pointer-to-string cast gives wrong value | all | [2022-12/022](https://lists.nongnu.org/archive/html/tinycc-devel/2022-12/msg00022.html) | Reproduced with the reporter's program: current tcc prints bug.bug = 0x758d004008 (an address) on macOS arm64. |
| tcc -ar c writes wrong member header size | all | [2022-12/039](https://lists.nongnu.org/archive/html/tinycc-devel/2022-12/msg00039.html) | Commit 20a22cf3 'Fix tcc -ar c symbol header size'; tcc -ar c then ar t lists the member correctly. |
| -g with #line directives breaks gdb line lookup | all | [2023-01/001](https://lists.nongnu.org/archive/html/tinycc-devel/2023-01/msg00001.html) | Commits ee3fef2c 'Fix preprocessor line directive' and d0efbc5d (macOS DW_LNS_set_file offset); gdb was not rerun here. |
| C11 gaps: u8/u/U string literals and _Pragma missing | all | [2023-01/024](https://lists.nongnu.org/archive/html/tinycc-devel/2023-01/msg00024.html) | Commits 819b025a (u8/u/U literals) and fa7244af (_Pragma): u8"abc" and _Pragma work with -std=c11; the default mode is C99 so u8 is rejected there by design. |
| bcheck.c fails with glibc 2.34: __malloc_hook undeclared | Linux | [2023-02/013](https://lists.nongnu.org/archive/html/tinycc-devel/2023-02/msg00013.html) | lib/bcheck.c no longer references __malloc_hook (grep finds none). |
| Wrong code: && / \|\| with constant operands disables codegen | all | [2023-02/022](https://lists.nongnu.org/archive/html/tinycc-devel/2023-02/msg00022.html) | Commit c771cb52 'Fix code suppression during nocode_wanted' is in history; the reporter's program was not rerun. |
| Request: hide temporary variables from the debugger | all | [2023-02/027](https://lists.nongnu.org/archive/html/tinycc-devel/2023-02/msg00027.html) | Commit 2cb8bddd 'Add attribute nodebug support' (nodebug attribute in tcc). |
| Enumerators declared in if/while/switch conditions leak into the enclosing scope | all | [2023-03/002](https://lists.nongnu.org/archive/html/tinycc-devel/2023-03/msg00002.html) | Commit ccc16510 'Create scopes for switches/whiles/do-whiles'; the reporter's four cases now print no assertion failures. |
| Wrong array initialization with bitfield padding of size 32/64 | all | [2023-03/008](https://lists.nongnu.org/archive/html/tinycc-devel/2023-03/msg00008.html) | Commit 3f0a1719 'Fix init bitfield padding with size 32/64'; thread reports yarpgen seeds 1-200 passing afterwards. |
| make install before make installs no binaries | all | [2023-03/009](https://lists.nongnu.org/archive/html/tinycc-devel/2023-03/msg00009.html) | Commit 80909254 'Fix Makefile install target'. |
| Floating point exception from short-circuit expression (yarpgen v1) | all | [2023-03/015](https://lists.nongnu.org/archive/html/tinycc-devel/2023-03/msg00015.html) | Commit c771cb52 'Fix code suppression during nocode_wanted' is in history; the reduced program was not rerun. |
| __unaligned/_unaligned redefined on Windows | Windows | [2023-04/000](https://lists.nongnu.org/archive/html/tinycc-devel/2023-04/msg00000.html) | Commit 24c930a9 'Allow _unaligned and __unaligned on WIN32'; include/tccdefs.h has no such definitions now. |
| Macro with ## and __VA_ARGS__ inside #if: '}' expected (got DIV_0) | all | [2023-04/007](https://lists.nongnu.org/archive/html/tinycc-devel/2023-04/msg00007.html) | Reproduced with the reporter's macros (enum with VSFMAINDIV_1 etc.): compiles without error on current tcc. |
| libtcc: use-after-free in label_pop after a compile error | all | [2023-04/012](https://lists.nongnu.org/archive/html/tinycc-devel/2023-04/msg00012.html) | Commit 6a24b762 'Do not crach when compiling with libtcc.' |
| Request: __has_include() preprocessor operator | all | [2023-04/027](https://lists.nongnu.org/archive/html/tinycc-devel/2023-04/msg00027.html) | Already present: tcctok.h defines __has_include; a test with __has_include("/dev/null") compiles. |
| Static initializer with float comparison rejected | all | [2023-05/004](https://lists.nongnu.org/archive/html/tinycc-devel/2023-05/msg00004.html) | Commit a46372e9 'Add support for constant float compare'; repro prints 1 1. |
| #pragma once fails for different spellings of the same header | all | [2023-06/007](https://lists.nongnu.org/archive/html/tinycc-devel/2023-06/msg00007.html) | Commits 30fd24ab/022fb429 (pragma once normalized); with the reporter's layout, -E emits the header's content once. |
| Request: libtcc with application-supplied allocator | all | [2023-06/026](https://lists.nongnu.org/archive/html/tinycc-devel/2023-06/msg00026.html) | libtcc.h declares tcc_set_realloc(TCCReallocFunc *), which sets the allocator for all allocations. |
| -__inf__ and -__nan__ not accepted as constant initializers | all | [2023-07/021](https://lists.nongnu.org/archive/html/tinycc-devel/2023-07/msg00021.html) | Reproduced: double a = { -__inf__ }; and double b = { -__nan__ }; now compile without error. |
| Float argument garbled after struct-returning call (x86_64 Linux) | Linux | [2023-07/027](https://lists.nongnu.org/archive/html/tinycc-devel/2023-07/msg00027.html) | Commit fd6d2180 'Align stack when returning structs' and the follow-up sret fix are in history; the x86_64 Linux case was not rerun here. |
| Linking a .so recursively loads all its DT_NEEDED libraries (libterminfo not found) | Linux | [2023-09/032](https://lists.nongnu.org/archive/html/tinycc-devel/2023-09/msg00032.html) | The recursive DT_NEEDED loop in tccelf.c:~3989 is now inside #if 0 (commit pushed to mob per 2023-10/013; Michael Matz's analysis in 2023-09/039). |
| 'function might return no value' for a function ending in a noreturn call | all | [2023-09/033](https://lists.nongnu.org/archive/html/tinycc-devel/2023-09/msg00033.html) | Reproduced with native tcc: a function whose else-branch calls a noreturn function compiles without that warning. |
| Error message prints a raw token code instead of 'while' | all | [2023-10/000](https://lists.nongnu.org/archive/html/tinycc-devel/2023-10/msg00000.html) | Reproduced with native tcc: now prints "'while' expected (got ';')". |
| Alias of a static non-function object has a different address | all | [2023-10/004](https://lists.nongnu.org/archive/html/tinycc-devel/2023-10/msg00004.html) | Petr Skocik's assert(&st_x == &st_x_) test compiles and runs with native tcc without failing. |
| Undefined global symbols typed STT_FUNC confuse binutils ld (corrupt static PIE with va_arg) | Linux | [2023-10/012](https://lists.nongnu.org/archive/html/tinycc-devel/2023-10/msg00012.html) | tccelf.c:~211-217 sets undefined global symbols to STT_NOTYPE for object output (TLS kept), with an #ifndef TCC_TARGET_PE guard, which addresses the Windows breakage reported in 2023-10/014. The runtime crash itself could not be reproduced (no Linux binutils here). |
| Misleading error for an incomplete struct type used in a declaration | all | [2023-11/004](https://lists.nongnu.org/archive/html/tinycc-devel/2023-11/msg00004.html) | Commit fb164e0a ('Error out for incomplete type initialisation') exists in the history and the thread credits it; the original snippet was not in the archive part, so only the commit was checked. |
| _Generic does not see an array decayed through typeof of a comma expression | all | [2023-12/010](https://lists.nongnu.org/archive/html/tinycc-devel/2023-12/msg00010.html) | Reproduced with native tcc: the snippet compiles and f() returns the expected branch; the proposed patch (2024-01-02 2023-12/000) is not needed for this case. |
| pow() result differs from gcc (0.993013 vs 0.860892) on Windows | Windows | [2024-01/002](https://lists.nongnu.org/archive/html/tinycc-devel/2024-01/msg00002.html) | Native arm64 macOS build of the current tree prints 0.993013 for both values; other testers confirmed fixed after 0.9.27 (2024-01-06 2024-01/005). Windows not run here. |
| Declaration directly after a case label rejected ('identifier expected') | all | [2024-01/010](https://lists.nongnu.org/archive/html/tinycc-devel/2024-01/msg00010.html) | Fixed on mob (2024-01-16 2024-01/015, decl after label); reproduced: the snippet now compiles and runs. |
| Extra text after #endif is accepted silently | all | [2024-01/024](https://lists.nongnu.org/archive/html/tinycc-devel/2024-01/msg00024.html) | Reproduced: tcc prints 'warning: extra tokens after directive' for #endif bar. |
| x86_64 asm: REX prefix emitted before the 66 prefix in movq %xmm0,(%rsp,%r13,8) | all | [2024-01/037](https://lists.nongnu.org/archive/html/tinycc-devel/2024-01/msg00037.html) | Reproduced with x86_64-tcc -c and objdump: now emits 66 42 0f d6 04 ec, the same bytes GCC emits. |
| bcheck memalign argument order looks reversed | Linux | [2024-02/029](https://lists.nongnu.org/archive/html/tinycc-devel/2024-02/msg00029.html) | lib/bcheck.c:1506 defines __bound_memalign(size_t align, size_t size) and calls memalign(align, size): this matches POSIX. |
| win32 build does not build runmain.o | Windows | [2024-02/031](https://lists.nongnu.org/archive/html/tinycc-devel/2024-02/msg00031.html) | win32/build-tcc.bat:207 now compiles ../lib/runmain.c. |
| tccrun uses gettid(), which old glibc lacks | Linux | [2024-02/034](https://lists.nongnu.org/archive/html/tinycc-devel/2024-02/msg00034.html) | No gettid or memalign use remains in tccrun.c; the change was reverted (2024-02-25 2024-02/038). |
| Test 112 fails on 64-bit Windows after a runmain.c change | Windows | [2024-02/040](https://lists.nongnu.org/archive/html/tinycc-devel/2024-02/msg00040.html) | lib/runmain.c:62 now declares __rt_exit as __attribute__((noreturn)), the fix agreed in 2024-02-28 2024-02/042. |
| CONFIG_RUNMEM_RO=0 fails on Apple arm64 (mprotect failed, W^X) | macOS | [2024-02/042](https://lists.nongnu.org/archive/html/tinycc-devel/2024-02/msg00042.html) | tccrun.c:317-321 defaults CONFIG_RUNMEM_RO to 1 when __APPLE__ is defined. |
| asm: pc-relative symbol difference in an immediate uses the instruction start as base | all | [2024-03/002](https://lists.nongnu.org/archive/html/tinycc-devel/2024-03/msg00002.html) | Reproduced with x86_64-tcc -c (shared i386-asm.c): the reloc is R_X86_64_PC32 at immediate offset 1 with addend +1, which resolves to the correct address. |
| tcc 0.9.27 cannot build current mob: comma expression in va_start line of tccpp.c | all | [2024-03/017](https://lists.nongnu.org/archive/html/tinycc-devel/2024-03/msg00017.html) | tccpp.c:4281 now writes va_start(ap, msg); as a separate statement. |
| '\x' with no hex digits accepted in a character constant | all | [2024-03/020](https://lists.nongnu.org/archive/html/tinycc-devel/2024-03/msg00020.html) | Reproduced with native tcc: now reports 'more hex digits in universal-character-name expected'. |
| Tokens after #include <...> on the same line silently accepted | all | [2024-03/022](https://lists.nongnu.org/archive/html/tinycc-devel/2024-03/msg00022.html) | Reproduced with native tcc: now warns 'extra tokens after directive' (a warning, not the error the reporter asked for). |
| #pragma once uses the #line-adjusted filename instead of the real path | all | [2024-04/006](https://lists.nongnu.org/archive/html/tinycc-devel/2024-04/msg00006.html) | tccpp.c:1966 and 1499 use file->true_filename for the once-tracking. |
| Inline function returning a struct pointer, used in an index expression, segfaults | all | [2024-04/027](https://lists.nongnu.org/archive/html/tinycc-devel/2024-04/msg00027.html) | Reproduced with native tcc -run: returns 97. Herman ten Brugge pushed a fix to mob (2024-06/000). |
| #else after a comment on the same line is not recognised | all | [2024-05/010](https://lists.nongnu.org/archive/html/tinycc-devel/2024-05/msg00010.html) | Reproduced with native tcc: prints 'hello' as gcc does. |
| Functions and asm sections without SHF_EXECINSTR (section attribute / .section) | all | [2024-07/006](https://lists.nongnu.org/archive/html/tinycc-devel/2024-07/msg00006.html) | Reproduced with x86_64-tcc -c: a function in section .mysec gets a code-typed (TEXT) section. |
| __builtin_unreachable is not supported | all | [2024-07/007](https://lists.nongnu.org/archive/html/tinycc-devel/2024-07/msg00007.html) | Reproduced with native tcc: compiles; the builtin is defined (tcctok.h:194, tccgen.c:5970). |
| tcc assembler rejects the callq mnemonic (QBE output) | all | [2024-09/001](https://lists.nongnu.org/archive/html/tinycc-devel/2024-09/msg00001.html) | Reproduced with x86_64-tcc -c: 'callq foo' now assembles without error. |
| UB in constant folding of double to signed integer conversion | all | [2024-09/002](https://lists.nongnu.org/archive/html/tinycc-devel/2024-09/msg00002.html) | tccgen.c:3131 now casts via (int64_t) first, as in the fix the thread links; x86 output is unaffected, so not re-run. |
| configure overwrote CFLAGS from the environment | all | [2024-09/004](https://lists.nongnu.org/archive/html/tinycc-devel/2024-09/msg00004.html) | configure:60 now reads test -z "$CFLAGS" && CFLAGS="-Wall -O2". |
| x86_64 assembler rejects the callq mnemonic | all | [2024-09/006](https://lists.nongnu.org/archive/html/tinycc-devel/2024-09/msg00006.html) | x86_64-tcc -c on a file with 'callq foo' assembles without error. |
| x86_64 assembler lacks the endbr64 instruction | all | [2024-09/007](https://lists.nongnu.org/archive/html/tinycc-devel/2024-09/msg00007.html) | x86_64-tcc -c on a file containing 'endbr64' assembles without error. |
| tcc-linked executable segfaults on musl (zero-length PT_LOAD) | Linux | [2024-10/003](https://lists.nongnu.org/archive/html/tinycc-devel/2024-10/msg00003.html) | Ran it on Alpine 3.21 x86_64: dynamic and static programs work, also a trivial main(). |
| No .eh_frame / .debug_frame, so backtrace() unwinding fails | all | [2024-10/008](https://lists.nongnu.org/archive/html/tinycc-devel/2024-10/msg00008.html) | tccdbg.c:799 tcc_eh_frame_start creates .eh_frame; the thread reports Herman's commit adding .eh_frame and .eh_frame_hdr. |
| Linux 2.4 kernel fails to link: section order regression since 2022 | Linux | [2024-11/008](https://lists.nongnu.org/archive/html/tinycc-devel/2024-11/msg00008.html) | tccelf.c:2494 sorts SHF_EXECINSTR sections with k=0x30 so .text comes first, as proposed in the thread (commit dd2e5f8b per thread). |
| Inline asm 'r' constraint fails with register variables (syscall wrapper) | all | [2024-11/009](https://lists.nongnu.org/archive/html/tinycc-devel/2024-11/msg00009.html) | The syscall-style snippet from the thread compiles with x86_64-tcc -c (rc=0). |
| '$' rejected in identifiers and macro names | all | [2024-11/015](https://lists.nongnu.org/archive/html/tinycc-devel/2024-11/msg00015.html) | libtcc.c:869 turns dollars-in-identifiers on by default; 'int $y;' and '#define $m 1' compile (rc=0). |
| Option parser loops forever when -lz is missing | all | [2024-11/019](https://lists.nongnu.org/archive/html/tinycc-devel/2024-11/msg00019.html) | Thread says grischka's fix (commit dd2e5f8b) resolves the loop; the return-code logic in tcc.c was not separately re-run. |
| Preprocessor treats '#' comments in .S files as directives | all | [2024-11/020](https://lists.nongnu.org/archive/html/tinycc-devel/2024-11/msg00020.html) | x86_64-tcc -E -P on a setup.S-style file with '# ...' comment lines passes through unchanged. |
| -Wstring-plus-int warning from clang 18 on TCC_VERSION + 4 | all | [2024-11/026](https://lists.nongnu.org/archive/html/tinycc-devel/2024-11/msg00026.html) | tccpp.c:4084 now uses &TCC_VERSION[4], so the warning no longer arises. |
| float.h lacks LDBL_MAX_10_EXP on aarch64 and riscv | all | [2024-12/005](https://lists.nongnu.org/archive/html/tinycc-devel/2024-12/msg00005.html) | include/float.h:48 defines LDBL_MAX_10_EXP 4932; commit b776bfaa per thread. |
| tcc -run always exits with 1 when main returns non-zero | all | [2024-12/007](https://lists.nongnu.org/archive/html/tinycc-devel/2024-12/msg00007.html) | Repro: tcc -run with main returning 42 exits with status 42. |
| _Pragma not recognised as a keyword | all | [2024-12/009](https://lists.nongnu.org/archive/html/tinycc-devel/2024-12/msg00009.html) | Native tcc -c and -std=c99 accept _Pragma("") with rc=0; commit fa7244af per thread (C99: _Pragma). |
| '#line MACRO' reports 'wrong #line format' | all | [2024-12/017](https://lists.nongnu.org/archive/html/tinycc-devel/2024-12/msg00017.html) | Native tcc -E on the reported file prints a valid line directive; thread says commit 999ec460 fixed it. |
| Wrong code for struct argument plus ternary in a call (x86_64) | Linux | [2024-12/019](https://lists.nongnu.org/archive/html/tinycc-devel/2024-12/msg00019.html) | Thread says commit af1cfd9e (gfunc_call flag fix) resolves it; commit exists in history, but x86_64 output was not run here. |
| va_arg reads wrong slot after a function returning a >16-byte struct (x86_64) | all | [2025-02/003](https://lists.nongnu.org/archive/html/tinycc-devel/2025-02/msg00003.html) | Reporter confirmed on mob in 2025-02/005 and avih reproduced the correct output on Windows and Linux; not re-run here. |
| x86_64 float negation needs libtcc1 symbols __mzerosf/__mzerodf | all | [2025-02/012](https://lists.nongnu.org/archive/html/tinycc-devel/2025-02/msg00012.html) | x86_64-tcc -c on a function returning -in produces an object with no __mzerosf reference. |
| macOS Sequoia SDK math.h fails: '_Float16' half-precision functions | macOS | [2025-03/010](https://lists.nongnu.org/archive/html/tinycc-devel/2025-03/msg00010.html) | Native tcc -c on #include <math.h> with a call to __fabsf16 compiles (rc=0); include/tccdefs.h now defines _Float16 as short (commit a06c6086). |
| tcc -run loses the library path when loading DLLs on Windows | Windows | [2025-03/021](https://lists.nongnu.org/archive/html/tinycc-devel/2025-03/msg00021.html) | tccpe.c:863-868 pe_run_load_dll retries LoadLibraryA with the full path in each library path (commit 52a9a541). |
| Linker script read one byte per system call, slowing every link and -run | all | [2025-03/025](https://lists.nongnu.org/archive/html/tinycc-devel/2025-03/msg00025.html) | tccelf.c:4020-4027 ld_inp now reads from the in-memory buffer s1->ld_p loaded by tcc_load_text. |
| Cannot give a function a custom assembler symbol name (C++-mangled names) | all | [2025-04/006](https://lists.nongnu.org/archive/html/tinycc-devel/2025-04/msg00006.html) | Native tcc -c accepts 'int f(void) __asm__("?f@@YAHXZ")' and the object contains that symbol name. |
| __attribute__((cleanup)) runs before the return value is evaluated | all | [2025-05/013](https://lists.nongnu.org/archive/html/tinycc-devel/2025-05/msg00013.html) | Native tcc -run of both reported snippets prints '42 42', matching GCC (Herman's fix in mob). |
| Nested call with struct argument passes wrong value (bug(dot(a), dot(a))) | all | [2025-05/030](https://lists.nongnu.org/archive/html/tinycc-devel/2025-05/msg00030.html) | Native arm64 tcc -run prints x=10 and y=10 as expected (arm64-gen.c gfunc_call saves registers before the call, per grischka's patch). |
| Bare -MMD fails with 'could not open ' (regression) | all | [2025-05/037](https://lists.nongnu.org/archive/html/tinycc-devel/2025-05/msg00037.html) | Native tcc -MMD -c x.c completes with rc=0 (libtcc.c option parsing checks *optarg). |
| Linker script INPUT() with a bare library name not found | Linux | [2025-06/002](https://lists.nongnu.org/archive/html/tinycc-devel/2025-06/msg00002.html) | tccelf.c:4146-4156 ld_add_file looks relative names up via tcc_add_dll in the library paths; not run on Linux here. |
| Atomic builtins broken on Windows x86_64 (calling convention) | Windows | [2025-06/003](https://lists.nongnu.org/archive/html/tinycc-devel/2025-06/msg00003.html) | lib/atomic.S:246 has a separate x86_64 _WIN32 branch for the helpers. |
| Typedef of incomplete array type fixes the size at first use; later initializers rejected | all | [2025-07/001](https://lists.nongnu.org/archive/html/tinycc-devel/2025-07/msg00001.html) | Native ./tcc -run of the reported case (typedef char *keywords[]; with 3 and 10 initializers) prints 24 and 80 bytes, and typedef int key[] with {1} and {1,2} prints 4 and 8; both match gcc. |
| TAL allocator: pointers not aligned to sizeof(void*) under sanitizers | all | [2025-08/004](https://lists.nongnu.org/archive/html/tinycc-devel/2025-08/msg00004.html) | tccpp.c:158-166 aligns the TAL header with sizeof(size_t), the pointer size of the compiler itself. |
| C2Y declarations in if/switch conditions (n3356) not supported | all | [2025-08/007](https://lists.nongnu.org/archive/html/tinycc-devel/2025-08/msg00007.html) | Commit f52b480f 'c2y if declaration (std n3356)' is an ancestor of HEAD. |
| UTF-8 source with BOM gives misleading 'type defaults to int' error on Windows | Windows | [2025-08/061](https://lists.nongnu.org/archive/html/tinycc-devel/2025-08/msg00061.html) | A BOM-prefixed file compiles with ./x86_64-win32-tcc -c with exit status 0; tccpp.c:3311 skips the 0xEF BOM at file start. |
| tcc cannot be built with MSVC: __declspec(align(sizeof(void*))) | Windows | [2025-08/068](https://lists.nongnu.org/archive/html/tinycc-devel/2025-08/msg00068.html) | Commit 571868c4 is an ancestor of HEAD; tccpp.c:158-166 aligns the TAL header with sizeof(size_t) and no __declspec(align(sizeof ...)) remains in the sources (git grep). |
| Block-scope prototype of a function defined later breaks its calls | all | [2025-08/072](https://lists.nongnu.org/archive/html/tinycc-devel/2025-08/msg00072.html) | Native ./tcc -run of the reported program prints 'a' as expected. |
| Block-scope declaration makes struct return type incompatible with its definition | all | [2025-08/077](https://lists.nongnu.org/archive/html/tinycc-devel/2025-08/msg00077.html) | Native ./tcc -run of the reported program (struct defined before main) prints 10. |
| Function-pointer parameter whose name is reused inside its declaration: 'function pointer expected' | all | [2025-08/082](https://lists.nongnu.org/archive/html/tinycc-devel/2025-08/msg00082.html) | Native ./tcc -run of the reported program prints 'test'. |
| Block-scope extern array declaration breaks later array operations: 'invalid operand types' | all | [2025-08/082](https://lists.nongnu.org/archive/html/tinycc-devel/2025-08/msg00082.html) | Native ./tcc -run of the reported program prints 1 as expected. |
| -gdwarf on x86_64 Windows: locals show 'Cannot access memory' in gdb | Windows | [2025-08/095](https://lists.nongnu.org/archive/html/tinycc-devel/2025-08/msg00095.html) | tccdbg.c:1967 now calls dwarf_sleb128(dwarf_info_section, (long)s->value), the change from the thread; gdb was not run here. |
| Prototype inside main, definition at file scope: 'incompatible types for redefinition' | all | [2025-09/000](https://lists.nongnu.org/archive/html/tinycc-devel/2025-09/msg00000.html) | Native ./tcc -run of the reported program runs without error. |
| Second _Static_assert with stdio.h: 'redeclaration of __Static_assert_function' | all | [2025-09/000](https://lists.nongnu.org/archive/html/tinycc-devel/2025-09/msg00000.html) | Native ./tcc -run of the reported program (macOS SDK stdio.h) compiles without error; glibc headers were not tested. |
| Syntax error in one TCCState makes the next TCCState fail on correct code | all | [2025-10/015](https://lists.nongnu.org/archive/html/tinycc-devel/2025-10/msg00015.html) | Commit edcd2282 'Init global_expr variable' is an ancestor of HEAD. |
| FLT_EVAL_METHOD undeclared (float.h) | all | [2025-10/021](https://lists.nongnu.org/archive/html/tinycc-devel/2025-10/msg00021.html) | include/float.h:5 defines FLT_EVAL_METHOD 0; a native ./tcc -run of the reported program prints 0. |
| -nostdlib: __STDC_HOSTED__ not defined | all | [2025-11/000](https://lists.nongnu.org/archive/html/tinycc-devel/2025-11/msg00000.html) | tccpp.c:4117 defines __STDC_HOSTED__ as 0 when nostdlib is set; ./tcc -nostdlib -dM -E prints 0. |
| x86_64 inline asm: r8-r15 operands substituted with mm registers | all | [2025-11/028](https://lists.nongnu.org/archive/html/tinycc-devel/2025-11/msg00028.html) | i386-asm.c:1499-1501 formats reg >= 8 as %rN with b/w/d suffixes; x86_64-tcc -c of a 10-input asm statement encodes operands as %r11 etc. (addq %r11, %rax). |
| alloca-bt.S: R_AARCH64_CALL26 rejected because the check tested the host architecture | all | [2025-12/000](https://lists.nongnu.org/archive/html/tinycc-devel/2025-12/msg00000.html) | tccasm.c:959-961 now tests TCC_TARGET_ARM64 (target) for R_AARCH64_CALL26. |
| x86_64 asm: cvtss2si/cvtsd2si 64-bit forms encoded wrongly and give compiler warnings | all | [2025-12/008](https://lists.nongnu.org/archive/html/tinycc-devel/2025-12/msg00008.html) | x86_64-asm.h:503-506 now use OPC_48 with the same 0xf30f2d/0xf20f2d opcode for the REG64 forms. |
| K&R-style function definition: parameters mis-compiled, count read as 0 at run time | Linux | [2025-12/016](https://lists.nongnu.org/archive/html/tinycc-devel/2025-12/msg00016.html) | The K&R form of the reported function, run with ./tcc -run, prints count=1 size=1 as expected; Michael Ackermann confirmed the fix on 2025-12-17 HEAD (2025-12-20 2025-12/023). |
| libtcc: casts of constant pointer values mangled on AArch64 (offset applied twice) | all | [2025-12/019](https://lists.nongnu.org/archive/html/tinycc-devel/2025-12/msg00019.html) | arm64-gen.c:569-573 and 675-680: the register load uses the address from arm64_movimm(30, ...) with a zero offset; Eric confirmed with the patch on 2025-12-26 (2025-12/033). |
| AArch64: pointer difference uses unsigned division (udiv), so negative differences are wrong | all | [2025-12/027](https://lists.nongnu.org/archive/html/tinycc-devel/2025-12/msg00027.html) | arm64-gen.c:1816-1818 groups TOK_PDIV with '/' (sdiv); a native ./tcc -run of the reported program prints -1. |
| winapi kernel32.def lacks GetFileSizeEx | Windows | [2025-12/032](https://lists.nongnu.org/archive/html/tinycc-devel/2025-12/msg00032.html) | win32/lib/kernel32.def:460 lists GetFileSizeEx and win32/include/winapi/fileapi.h:58 declares it. |
| AArch64: symbol address with addend above 0xffffff computed wrongly | all | [2025-12/034](https://lists.nongnu.org/archive/html/tinycc-devel/2025-12/msg00034.html) | arm64-gen.c:532 now emits 'add xr, xr, xt'; a native ./tcc -run of the reported program prints diff=0x1000000 as expected. |
| AArch64 va_arg: 16-byte aligned argument on the stack not rounded | all | [2025-12/035](https://lists.nongnu.org/archive/html/tinycc-devel/2025-12/msg00035.html) | arm64-gen.c:1421-1424 rounds the stack pointer to 16 when align == 16; the reported program prints OK with a native ./tcc -run on arm64 macOS. |
| 'section type conflict: .note.GNU-stack' when linking with tcc -o on Debian | Linux | [2026-01/026](https://lists.nongnu.org/archive/html/tinycc-devel/2026-01/msg00026.html) | tccelf.c:3434-3436 exempts .note.GNU-stack from the section-type check; not reproduced here because no such crt1.o exists on this host. |
| arm64 link: TSTBR14 and CONDBR19 relocations unsupported | macOS | [2026-02/007](https://lists.nongnu.org/archive/html/tinycc-devel/2026-02/msg00007.html) | arm64-link.c:55-56 and :83 handle R_AARCH64_TSTBR14 and R_AARCH64_CONDBR19, as in the patch. |
| Windows ARM64 (arm64-win32) target support requested | Windows | [2026-03/004](https://lists.nongnu.org/archive/html/tinycc-devel/2026-03/msg00004.html) | arm64-win32-tcc builds in this repo; the target is in the tree (commits from 2026-05). |
| x86_64: xor zeroing of r8-r15 emitted without a REX prefix | all | [2026-04/015](https://lists.nongnu.org/archive/html/tinycc-devel/2026-04/msg00015.html) | Commit 690fb140 in history with regression-test commit d5ecb52a. |
| Alignment padding in .text filled with zero bytes (segfault on qbe loops) | Linux | [2026-04/021](https://lists.nongnu.org/archive/html/tinycc-devel/2026-04/msg00021.html) | tccasm.c:555-557 uses gen_fill_nops for executable sections; ./x86_64-tcc -c of '.p2align 4' in .text gives nop padding. |
| Windows: run memory from the CRT heap, then page protection changed | Windows | [2026-05/015](https://lists.nongnu.org/archive/html/tinycc-devel/2026-05/msg00015.html) | Commit 6728a64f in history; tccrun.c:139 uses VirtualAlloc and tccrun.c:204 VirtualFree. |
| Windows: compile-lock initialization not thread-safe | Windows | [2026-05/019](https://lists.nongnu.org/archive/html/tinycc-devel/2026-05/msg00019.html) | Commit 6a7c3df4 in history; tcc.h:1834-1840 uses an InterlockedCompareExchange state machine. |
| PE: no linker options for DllCharacteristics (dynamicbase, nxcompat, high-entropy-va) | Windows | [2026-05/019](https://lists.nongnu.org/archive/html/tinycc-devel/2026-05/msg00019.html) | libtcc.c:876 and :1459 parse the options; tccpe.c:247 defines IMAGE_DLLCHARACTERISTICS_HIGH_ENTROPY_VA. |
| libtcc1 lacks __mzerosf/__mzerodf needed for float negation | all | [2026-06/010](https://lists.nongnu.org/archive/html/tinycc-devel/2026-06/msg00010.html) | Commit 00617444 replaced the reference with a sign-bit flip; no mzero reference remains in the source. A stale libtcc1 explains the error for users who still see it. |
| False 'discards qualifiers' warning for address of a const array member | all | [2026-06/011](https://lists.nongnu.org/archive/html/tinycc-devel/2026-06/msg00011.html) | Commit a338258d in history; ./tcc -c on the reported program now prints no warning. |
| TLS load/store of short and other narrow types used a 32/64-bit access | all | [2026-07/000](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00000.html) | Commit 97a6d8c7 in history; ./x86_64-tcc -c of a __thread short emits movswl %fs:(%rax) and movw %ax,%fs:(%rcx). |
| arm64-link: declaration after statement (ISO C90 warning) | macOS | [2026-07/000](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00000.html) | arm64-link.c:359 declares tp_offset at the start of a braced case block, so the file is C90-clean. |
| DEF LIBRARY with quoted or extension-less name gives an unloadable .exe | Windows | [2026-07/047](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00047.html) | Commit 31020bf9 in history; tccpe.c:1796-1802 strips quotes and handles the name. |
| arm64 Windows: 64-bit symbol addend truncated to 32 bits | Windows | [2026-07/056](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00056.html) | Commit 2be0218b in history; arm64-gen.c:478 now takes addr_t. |
| arm64 macOS: _Thread_local used ELF TPIDR sequence, wrong memory access | macOS | [2026-08/001](https://lists.nongnu.org/archive/html/tinycc-devel/2026-08/msg00001.html) | Compiled a test with an initialized and an uninitialized _Thread_local int and ran it: prints '8 41' as expected; arm64-gen.c arm64_sym() now has a Mach-O TLV descriptor branch. |
| arm64 macOS: extern _Thread_local defined in another object uses broken codegen | macOS | [2026-08/001](https://lists.nongnu.org/archive/html/tinycc-devel/2026-08/msg00001.html) | Built two files (one defining _Thread_local int v = 5, one with extern _Thread_local int v and v += 2) with ./tcc -B. -Iinclude -o; the program prints 7 as expected. |
| ELF: extern TLS symbols from a shared library are not bound in the executable | Linux | [2026-08/010](https://lists.nongnu.org/archive/html/tinycc-devel/2026-08/msg00010.html) | Ran it on x86_64 Linux: an extern __thread variable from a gcc-built shared library reads correctly. |
| _Noreturn and _Static_assert were reported missing (GNU grep, gnulib) | all | [2026-08/024](https://lists.nongnu.org/archive/html/tinycc-devel/2026-08/msg00024.html) | tcctok.h:45 defines _Static_assert and tcctok.h:184 defines _Noreturn; tccpp.c:1690 maps noreturn keywords. |
| arm64 macOS: initialized and uninitialized TLS globals alias the same address | macOS | [2026-08/029](https://lists.nongnu.org/archive/html/tinycc-devel/2026-08/msg00029.html) | Same test as the first TLS item: both variables keep distinct values (8 and 41) at run time on the current tree. |
| __builtin_types_compatible_p ignores qualifiers on array elements | all | [2026-09/003](https://lists.nongnu.org/archive/html/tinycc-devel/2026-09/msg00003.html) | tccgen.c:2533-2560 compare_types() recurses into array element types with the unqualified flag; __builtin_types_compatible_p calls compare_types(...,1) (tccgen.c:5929). |
| Conditional operator loses qualifiers of array element types, depending on operand order | all | [2026-09/004](https://lists.nongnu.org/archive/html/tinycc-devel/2026-09/msg00004.html) | tccgen.c:3345 type_qualifiers() walks through array layers and tccgen.c:2710 ORs the qualifiers of both operands. |
| Parameter const qualifier dropped: assignment to const parameter not diagnosed | all | [2026-09/010](https://lists.nongnu.org/archive/html/tinycc-devel/2026-09/msg00010.html) | Repro (void foo(int const c){c=0;}) now prints 'assignment of read-only location' as a warning (GCC gives an error); the conversion code no longer strips qualifiers. |
| Out-of-tree build fails: 'file bcheck.c not found' | all | [2026-09/015](https://lists.nongnu.org/archive/html/tinycc-devel/2026-09/msg00015.html) | git log: revert 79ba9908 ('2 reverts & 1 small fix', after 0fb54300) removed the bcheck_run rule; lib/Makefile:50-79 only builds bcheck.o with $(TOP)/bcheck.o. |
| Implicit and explicit conversion of pointers and function pointers to double accepted | all | [2026-09/016](https://lists.nongnu.org/archive/html/tinycc-devel/2026-09/msg00016.html) | Repros now fail: 'cannot convert char [4] to double' and 'cannot convert int () to double' (tcc -c on each case). |
| __atomic_store_n non-atomic write and double evaluation; signal fence recursion | all | [2026-10/008](https://lists.nongnu.org/archive/html/tinycc-devel/2026-10/msg00008.html) | Commit e23dabed ('stdatomic: fix store argument evaluation and signal fence macros') is in this history and is the fix the mail describes. |
| Chained designator: following initializers placed in the wrong element | all | [2026-11/000](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00000.html) | Ran the repro: output '2: 0 5 6 7' matches GCC (decl_designator now handles one designator and hands the rest to decl_initializer). |
| static init int i = "abc"[0] stores four bytes instead of one | all | [2026-11/003](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00003.html) | Ran int i = "abc"[0]; main returns i: exit 97 (0x61), correct. |
| Heap overflow with a wide string followed by narrow literals (Savannah #67900) | all | [2026-11/004](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00004.html) | Ran the mail's two examples with an ASan build on arm64 macOS: no error, and the array is 61 62 63 64 0. |
| wchar_t array from wide literal followed by narrow literal has wrong contents | all | [2026-11/004](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00004.html) | Ran the repro: prints '61 62 63 64 0', correct. |
| Const qualifier on a VLA typedef element is not applied: row[0] = 1 accepted | all | [2026-11/009](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00009.html) | Ran the repro: 'assignment of read-only location' is reported (warning, not error). |
| Test 153_large_struct_args fails on x86_64 Linux: struct arguments through ellipsis | Linux | [2026-11/030](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00030.html) | Commit 84fdcd9a ('tccgen: Pass unqualified aggregate values through an ellipsis') is in history; ./tcc -B. -Iinclude -run tests/tests2/153_large_struct_args.c matches its .expect file. |
| VLA: address of a VLA via & computed wrongly | all | [2026-11/038](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00038.html) | Ran the mail's program with ./tcc -run: prints PASS; fixed by 847a8700 and 215c3583 (tccgen.c). |
| sizeof *p is wrong for a pointer-to-VLA parameter | all | [2026-11/039](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00039.html) | Ran the mail's program with ./tcc -run: prints 1 (sizes equal); fixed by 14e6e309 and 215c3583. |
| bcheck (-b) corrupts struct returned by value (composite_array_bounds) | all | [2026-11/045](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00045.html) | Ran struct-return programs with ./tcc -b -run: correct output; composite_array_bounds() now writes via an output parameter (tccgen.c:2622 call site), the mail's workaround. |
| Initialized definition after tentative one in a named section crashes | all | [2026-11/082](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00082.html) | Compiled and ran a named-section tentative+initialized repro with ./tcc -run (prints 5); tccgen.c has the SHT_NOBITS->SHT_PROGBITS branch for has_init. |
| test 148_linker_symbols fails: etext/edata/end checks | Linux | [2026-11/083](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00083.html) | Maintainer says fixed by mob commit 49ed9522 ('i386: fix linux kernel build'), which is in this repo's history; not re-run here. |
| tcc -shared output lacks PT_GNU_STACK: dlopen fails on glibc >= 2.41 | Linux | [2026-11/084](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00084.html) | Commit 772dc70d 'Add PT_GNU_STACK segment if supported' is in history; tccelf.c:2740 fills PT_GNU_STACK. |
| x86_64: __thread in shared library miscompiled (local-exec only) | Linux | [2026-12/019](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00019.html) | Commits edff7743 and ef8bb772 are in history; x86_64-gen.c:316-323 emits R_X86_64_GOTTPOFF for non-static TLS. |
| DWARF/.eh_frame relocations lose addend on RELA targets | Linux | [2026-12/020](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00020.html) | Commit af6106cb 'tccdbg: fix RELA addends for .eh_frame and DWARF' is in history; dwarf_reloca() at tccdbg.c:556. |
| ?: with pointers to incompatible types modifies the operand's pointed-to type | all | [2026-12/021](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00021.html) | Commit 04a35765 'tccgen: don't modify shared pointed-to type in ?: qualifiers' is in history; tccgen.c:2716 copies the type into a local CType. |
| x86_64: TLS operand of a floating-point op corrupts instruction stream | Linux | [2026-12/022](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00022.html) | x86_64-gen.c:2058-2061 loads TLS operands into a register first (comment states the reason); ef8bb772 in history. |
| Multi-CU .eh_frame terminators and .debug_aranges wrong | Linux | [2026-12/023](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00023.html) | Commit 9baff3ce 'tccdbg: fix multi-CU .eh_frame and .debug_aranges' is in history. |
| tccrun: DWARF line table parser advances wrong (data4, define_file) | all | [2026-12/024](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00024.html) | Commit fb94e3a3 'tccrun: fix DWARF line table parsing' is in history; tccrun.c:809 uses += 4 and tccrun.c:1017 uses cp. |
| Valid struct initialization from a struct with const member rejected | all | [2026-12/031](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00031.html) | Ran the mail's program with ./tcc -run: prints 42, no diagnostic; fixed by 09f3b967 'avoid incorrect assignment diagnostics for structs' (in history). |
| VLA fix 847a8700 lacked tccgen changes (follow-up) | all | [2026-12/045](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00045.html) | Commit 215c3583 'evaluate VLA bounds in pointer parameter declarators (really)' and 46b96d33 are in history; VLA repro prints PASS. |
| Redefinition error for struct with const member declared via typedef and tag | all | [2026-12/059](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00059.html) | Ran the mail's test.c with tcc: compiles with no error; the valid file-scope redefinition is accepted. |
| Thread-local address accepted in a static initializer (invalid relocation) | Linux | [2026-12/061](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00061.html) | Compiled tls_init repro with x86_64-tcc -c: 'initializer element is not constant' error (tccgen.c init_putv check). |
| x86_64: long double stack argument popped twice | all | [2026-12/063](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00063.html) | x86_64-gen.c:1350 sets vtop->r = VT_CONST after fstpt ('fstpt already popped st(0)'). |
| TLS: section attribute loses SHF_TLS; _Thread_local typedef/auto accepted | Linux | [2026-12/067](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00067.html) | Commit 4e9bb8ff 'tccgen: fix TLS section attributes and declarations' is in history; typedef and auto cases now give errors (checked with x86_64-tcc -c). |
| ELF output lacks DF_STATIC_TLS for static TLS modules | Linux | [2026-12/069](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00069.html) | Commit f2486b0e 'tccelf: set DF_STATIC_TLS for static TLS modules' is in history; tccelf.c:3116-3155. |

## Removed targets (121)

| Issue | Mail |
|---|---|
| armhf: second tcc_compile_string call segfaults | [2019-02/016](https://lists.nongnu.org/archive/html/tinycc-devel/2019-02/msg00016.html) |
| ARM codegen: comparison result stored without saving value (long long compare) | [2019-07/000](https://lists.nongnu.org/archive/html/tinycc-devel/2019-07/msg00000.html) |
| uClibc ARM router: byteswap header parse error '__bswap_64' | [2019-08/011](https://lists.nongnu.org/archive/html/tinycc-devel/2019-08/msg00011.html) |
| arm64 Linux: section header alignment crash on CentOS | [2019-09/013](https://lists.nongnu.org/archive/html/tinycc-devel/2019-09/msg00013.html) |
| i386 musl: inline asm 'incorrect prefix' in __syscall3 | [2019-09/027](https://lists.nongnu.org/archive/html/tinycc-devel/2019-09/msg00027.html) |
| ARM 32-bit test3 prints wrong value for long long printf format | [2019-12/037](https://lists.nongnu.org/archive/html/tinycc-devel/2019-12/msg00037.html) |
| 111_conversion with -b fails on i386 (vstack type/register inconsistency) | [2019-12/038](https://lists.nongnu.org/archive/html/tinycc-devel/2019-12/msg00038.html) |
| mob broken for ARM: VFP #error and library 'c' not found in threaded test | [2019-12/051](https://lists.nongnu.org/archive/html/tinycc-devel/2019-12/msg00051.html) |
| riscv64 missing from the version output | [2020-04/025](https://lists.nongnu.org/archive/html/tinycc-devel/2020-04/msg00025.html) |
| riscv64 test 70_floating_point_literals and armhf failures in QEMU CI | [2020-04/028](https://lists.nongnu.org/archive/html/tinycc-devel/2020-04/msg00028.html) |
| arm32 (Android): float/double return values wrong through libtcc | [2020-05/011](https://lists.nongnu.org/archive/html/tinycc-devel/2020-05/msg00011.html) |
| riscv64: 'tccrun: could not map memory' in test suite | [2020-05/031](https://lists.nongnu.org/archive/html/tinycc-devel/2020-05/msg00031.html) |
| riscv64 bugs: sret core dump, static last_hi race, bcheck core dump | [2020-07/008](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00008.html) |
| arm32 build fails: TOK_alloca undeclared in tccgen.c | [2020-07/014](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00014.html) |
| aarch64: float.h LDBL_* values wrong for long double | [2020-07/066](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00066.html) |
| riscv64 compare on a long narrowed to int (gmp t-get_d) | [2020-07/075](https://lists.nongnu.org/archive/html/tinycc-devel/2020-07/msg00075.html) |
| arm shared library build: section/phdr mismatch breaks install-strip | [2020-08/000](https://lists.nongnu.org/archive/html/tinycc-devel/2020-08/msg00000.html) |
| FreeBSD: linking does not work | [2020-08/015](https://lists.nongnu.org/archive/html/tinycc-devel/2020-08/msg00015.html) |
| arm32 (RPi): undefined __aeabi_* runtime helpers | [2020-09/005](https://lists.nongnu.org/archive/html/tinycc-devel/2020-09/msg00005.html) |
| ARM build: vpushsym implicit declaration, link error (libtcc.so) | [2020-11/029](https://lists.nongnu.org/archive/html/tinycc-devel/2020-11/msg00029.html) |
| BSD build failures (DragonFly, FreeBSD, OpenBSD, NetBSD) | [2020-11/030](https://lists.nongnu.org/archive/html/tinycc-devel/2020-11/msg00030.html) |
| 32-bit Windows 2000 build fails: _strtoui64 missing from msvcrt | [2020-12/000](https://lists.nongnu.org/archive/html/tinycc-devel/2020-12/msg00000.html) |
| OpenBSD: crtbegin.o rejected with invalid relocation entry | [2020-12/012](https://lists.nongnu.org/archive/html/tinycc-devel/2020-12/msg00012.html) |
| arm-asm breaks the arm64 Linux build (arm-asm.c compiled for aarch64) | [2021-01/023](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00023.html) |
| arm-asm: wrong immediate value in error message for unencodable immediate | [2021-01/025](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00025.html) |
| ARM inline assembler: branches to labels, ldrex/strex, implicit zero offset | [2021-01/048](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00048.html) |
| aarch64 Linux: unknown relocation type 285 for GOT when built with clang | [2021-01/054](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00054.html) |
| NetBSD/aarch64: unknown relocation type for GOT 299 | [2021-01/055](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00055.html) |
| ARM32 asm: missing ldrh, ldrsh, ldrsb, strh instructions | [2021-01/077](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00077.html) |
| ARM32 bootstrap bus error: double stored to misaligned data in init_putv | [2021-01/079](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00079.html) |
| OpenBSD/aarch64: link fails with undefined tcc_realloc, tcc_malloc, tcc_free | [2021-01/091](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00091.html) |
| Native build fails on all *BSD systems because of NATIVE_TARGET in Makefile | [2021-01/093](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00093.html) |
| macOS x86_64: tcc-built tcc supports only static linking (shared build fails) | [2021-01/104](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00104.html) |
| ARM32 inline asm: no coprocessor, VFP or cdp2 instructions (8-part patch series) | [2021-01/106](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00106.html) |
| ARM32 block data transfer (ldm/stm) rejected forms without '!' and encoded wrong modes | [2021-01/139](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00139.html) |
| Test 96_nodata_wanted bus error on OpenBSD/arm from alignment change | [2021-01/177](https://lists.nongnu.org/archive/html/tinycc-devel/2021-01/msg00177.html) |
| ARM VCVT instructions missing from the ARM inline assembler | [2021-02/020](https://lists.nongnu.org/archive/html/tinycc-devel/2021-02/msg00020.html) |
| i386 inline asm has no mfence, so gnulib memory_barrier fails | [2021-03/000](https://lists.nongnu.org/archive/html/tinycc-devel/2021-03/msg00000.html) |
| RISC-V inline assembler not implemented (Danny's series) | [2021-04/006](https://lists.nongnu.org/archive/html/tinycc-devel/2021-04/msg00006.html) |
| 124_atomic_counter test fails on arm and arm64 (undefined __atomic_*_8) | [2021-04/018](https://lists.nongnu.org/archive/html/tinycc-devel/2021-04/msg00018.html) |
| Cross compiling for ARM fails: c2str is run on the host | [2021-04/034](https://lists.nongnu.org/archive/html/tinycc-devel/2021-04/msg00034.html) |
| x86_64 macOS cross build: long double constants and tcc -run refused | [2021-07/012](https://lists.nongnu.org/archive/html/tinycc-devel/2021-07/msg00012.html) |
| 112_backtrace invalid memory access on riscv64 | [2021-08/005](https://lists.nongnu.org/archive/html/tinycc-devel/2021-08/msg00005.html) |
| FreeBSD: bcheck thread id, SIZEOF_SIZE_T and runetype TLS errors | [2022-01/030](https://lists.nongnu.org/archive/html/tinycc-devel/2022-01/msg00030.html) |
| armhf binary uses /lib/ld-musl-arm.so.1 instead of the armhf interpreter | [2022-02/033](https://lists.nongnu.org/archive/html/tinycc-devel/2022-02/msg00033.html) |
| riscv32 code generation not supported | [2022-02/054](https://lists.nongnu.org/archive/html/tinycc-devel/2022-02/msg00054.html) |
| tcctest segfault on macOS x86_64 build (mod) | [2022-07/031](https://lists.nongnu.org/archive/html/tinycc-devel/2022-07/msg00031.html) |
| i386 Linux stack not 16-byte aligned for calls into C library | [2022-07/047](https://lists.nongnu.org/archive/html/tinycc-devel/2022-07/msg00047.html) |
| OpenBSD PIE links crtbeginS.o (wrong crt objects) | [2022-08/044](https://lists.nongnu.org/archive/html/tinycc-devel/2022-08/msg00044.html) |
| arm32 cross build fails: 'field not found: arm_pc' | [2022-10/004](https://lists.nongnu.org/archive/html/tinycc-devel/2022-10/msg00004.html) |
| No option for ARMv4 or Thumb-1 code generation | [2022-10/018](https://lists.nongnu.org/archive/html/tinycc-devel/2022-10/msg00018.html) |
| CI: macOS x86_64 test failures after Mach-O debug support | [2022-12/003](https://lists.nongnu.org/archive/html/tinycc-devel/2022-12/msg00003.html) |
| Request: a.out executable output for Minix-2 i386 | [2023-01/007](https://lists.nongnu.org/archive/html/tinycc-devel/2023-01/msg00007.html) |
| musl build on riscv64/arm64 fails: __uint128_t in signal.h | [2023-02/002](https://lists.nongnu.org/archive/html/tinycc-devel/2023-02/msg00002.html) |
| make test fails on aarch64 Android (test3 pa_symbol, test 112 backtrace) | [2023-03/000](https://lists.nongnu.org/archive/html/tinycc-devel/2023-03/msg00000.html) |
| Test suite fails on macOS 10.13 x86_64 (__builtin_clrsb, debug support) | [2023-03/030](https://lists.nongnu.org/archive/html/tinycc-devel/2023-03/msg00030.html) |
| riscv64: large struct argument assertion failure | [2023-04/011](https://lists.nongnu.org/archive/html/tinycc-devel/2023-04/msg00011.html) |
| make test: hello killed on macOS Monterey x86_64 | [2023-04/029](https://lists.nongnu.org/archive/html/tinycc-devel/2023-04/msg00029.html) |
| ARM (32-bit) Windows PE output rejected by Windows | [2023-05/014](https://lists.nongnu.org/archive/html/tinycc-devel/2023-05/msg00014.html) |
| bcheck.c on arm32: __ctype_b_loc undeclared | [2023-06/017](https://lists.nongnu.org/archive/html/tinycc-devel/2023-06/msg00017.html) |
| riscv64: SIGSEGV from invalid load in gfunc_return | [2023-07/001](https://lists.nongnu.org/archive/html/tinycc-devel/2023-07/msg00001.html) |
| Solaris/Illumos amd64 binaries fail: R_AMD64_COPY relocation error | [2023-07/015](https://lists.nongnu.org/archive/html/tinycc-devel/2023-07/msg00015.html) |
| musl aarch64 headers: wchar_t conflicts with tccdefs.h | [2023-07/023](https://lists.nongnu.org/archive/html/tinycc-devel/2023-07/msg00023.html) |
| FreeBSD 14 headers: .symver unknown, three FreeBSD test failures | [2023-11/001](https://lists.nongnu.org/archive/html/tinycc-devel/2023-11/msg00001.html) |
| libtcc on arm64 Linux: 'Unknown relocation type for got: 285' | [2023-12/001](https://lists.nongnu.org/archive/html/tinycc-devel/2023-12/msg00001.html) |
| Stdcall names cannot be undecorated via asm label in a DLL export | [2023-12/007](https://lists.nongnu.org/archive/html/tinycc-devel/2023-12/msg00007.html) |
| Termux/Bionic headers: tcc rejects the _Null_unspecified nullability qualifier | [2024-01/040](https://lists.nongnu.org/archive/html/tinycc-devel/2024-01/msg00040.html) |
| Code built with tcc 0.9.28rc imports _aligned_free, missing on Windows 2000/NT4/98 | [2024-02/036](https://lists.nongnu.org/archive/html/tinycc-devel/2024-02/msg00036.html) |
| tcc built by tcc fails on Windows 2000 (missing _strtoui64) | [2024-03/003](https://lists.nongnu.org/archive/html/tinycc-devel/2024-03/msg00003.html) |
| riscv64 asm: .option rvc/norvc tokens declared but not handled in tccasm.c | [2024-03/025](https://lists.nongnu.org/archive/html/tinycc-devel/2024-03/msg00025.html) |
| -m32 build on Windows: main receives a garbage argc (thiscall/fastcall) | [2024-06/001](https://lists.nongnu.org/archive/html/tinycc-devel/2024-06/msg00001.html) |
| RISC-V asm operand syntax (jalr, loads/stores) differs from the RISC-V manual | [2024-08/010](https://lists.nongnu.org/archive/html/tinycc-devel/2024-08/msg00010.html) |
| Undefined symbol 'end' for ST_NOTYPE symbols (riscv64 port) | [2024-09/003](https://lists.nongnu.org/archive/html/tinycc-devel/2024-09/msg00003.html) |
| arm/arm64 linking misses memmove in an archive (find_elf_sym) | [2024-10/016](https://lists.nongnu.org/archive/html/tinycc-devel/2024-10/msg00016.html) |
| release_0_9_27 fails to build on FreeBSD 15 (long size check) | [2024-11/025](https://lists.nongnu.org/archive/html/tinycc-devel/2024-11/msg00025.html) |
| -m32 Windows build: _iob and CRT symbols not found (stdio.h lacks dllimport) | [2024-11/046](https://lists.nongnu.org/archive/html/tinycc-devel/2024-11/msg00046.html) |
| Inline asm operand '%0' in spinlock.h: 'bad expression syntax [%]' | [2024-11/053](https://lists.nongnu.org/archive/html/tinycc-devel/2024-11/msg00053.html) |
| 32-bit Windows tcc build passes -static to libtcc.dll link | [2024-11/065](https://lists.nongnu.org/archive/html/tinycc-devel/2024-11/msg00065.html) |
| --with-libgcc does not stop tcc using libtcc1.a (riscv32) | [2025-03/019](https://lists.nongnu.org/archive/html/tinycc-devel/2025-03/msg00019.html) |
| atexit() call segfaults on 32-bit ARM | [2025-04/003](https://lists.nongnu.org/archive/html/tinycc-devel/2025-04/msg00003.html) |
| i386 tcc built on an aarch32 host emits broken binaries | [2025-05/000](https://lists.nongnu.org/archive/html/tinycc-devel/2025-05/msg00000.html) |
| arm-tcc: inline asm and ARM register aliases (a1, a2, fp, lr) not accepted | [2025-05/003](https://lists.nongnu.org/archive/html/tinycc-devel/2025-05/msg00003.html) |
| __atomic_fetch_add returns wrong result when libatomic.a is linked (aarch64 Linux) | [2025-05/010](https://lists.nongnu.org/archive/html/tinycc-devel/2025-05/msg00010.html) |
| Intel macOS build: make test fails at codesign_allocate; ex1.c cannot be linked | [2025-10/000](https://lists.nongnu.org/archive/html/tinycc-devel/2025-10/msg00000.html) |
| RISC-V: alloca implementation and epilogue simplification | [2025-11/016](https://lists.nongnu.org/archive/html/tinycc-devel/2025-11/msg00016.html) |
| Pointer-difference signedness with PTR_SIZE 4 (ptr + -1 in static initializers) | [2025-12/013](https://lists.nongnu.org/archive/html/tinycc-devel/2025-12/msg00013.html) |
| FreeBSD: bcheck.c fails with 'unsupported long size' | [2026-01/000](https://lists.nongnu.org/archive/html/tinycc-devel/2026-01/msg00000.html) |
| i386 linux-tcc kernel panics depending on single-pass or separate link | [2026-01/007](https://lists.nongnu.org/archive/html/tinycc-devel/2026-01/msg00007.html) |
| riscv64 cross build: __uint128_t unknown to the riscv64 target | [2026-01/037](https://lists.nongnu.org/archive/html/tinycc-devel/2026-01/msg00037.html) |
| riscv64 linker: PCREL_LO matched against the wrong HI relocation | [2026-02/028](https://lists.nongnu.org/archive/html/tinycc-devel/2026-02/msg00028.html) |
| riscv64 asm: unknown constraint reported with %d instead of %c | [2026-03/002](https://lists.nongnu.org/archive/html/tinycc-devel/2026-03/msg00002.html) |
| wchar_t redefined on FreeBSD/arm64 by tcc's stddef.h | [2026-03/013](https://lists.nongnu.org/archive/html/tinycc-devel/2026-03/msg00013.html) |
| bounds checker and backtrace runtime fail to build on musl (wchar_t clash) | [2026-06/015](https://lists.nongnu.org/archive/html/tinycc-devel/2026-06/msg00015.html) |
| i386 TLS store path never taken (unreachable condition) | [2026-07/000](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00000.html) |
| TLS test 144 runs on BSD where TLS is unsupported | [2026-07/000](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00000.html) |
| FreeBSD: plain etext/edata/end linker symbols undefined | [2026-07/050](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00050.html) |
| tests2 150_linker_boundaries fails on RISC-V (duplicate symbols under -fno-common) | [2026-07/057](https://lists.nongnu.org/archive/html/tinycc-devel/2026-07/msg00057.html) |
| GNU_RELRO on OpenBSD/FreeBSD puts .bss in a read-only LOAD segment | [2026-08/007](https://lists.nongnu.org/archive/html/tinycc-devel/2026-08/msg00007.html) |
| arm VFP: folds x+0.0, 0.0-x lose the sign of zero | [2026-11/001](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00001.html) |
| arm VFP: unaligned float/double access faults on packed structs | [2026-11/001](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00001.html) |
| i386 kernel: SAVE_ALL macro in entry.S fails ('register expected') | [2026-11/006](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00006.html) |
| i386 kernel build: i386-tcc crashes compiling acpi.c (init_putv/write32le) | [2026-11/006](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00006.html) |
| Build warnings with TDM-GCC 4.5.2 for Windows 95/NT builds (tccasm.c, tccpp.c) | [2026-11/008](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00008.html) |
| i386 kernel image: section order broken by sort_sections change (.text not first) | [2026-11/019](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00019.html) |
| Warnings building tcc with old TDM-GCC (%llu/%lld in tccasm.c, tccpp.c) | [2026-11/040](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00040.html) |
| i386 python build: linked binary reports 'File too large' at launch | [2026-11/045](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00045.html) |
| linux-tcc kernel link fails: section type conflict .data.init | [2026-11/093](https://lists.nongnu.org/archive/html/tinycc-devel/2026-11/msg00093.html) |
| Legacy i386 asm: jecxz forward displacement rejected (musl sigsetjmp) | [2026-12/004](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00004.html) |
| i386 x87 asm: 'st(1)' clobber cancels pop of '=t' output | [2026-12/004](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00004.html) |
| Bootstrap chain blocked at tcc-0.9.26/0.9.27 intermediate | [2026-12/009](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00009.html) |
| static link needs libc again after libtcc1 (memmove undefined) | [2026-12/011](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00011.html) |
| riscv64 asm: fscsr/fsrm/fsflags one-operand forms rejected | [2026-12/012](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00012.html) |
| riscv64 asm: 'call sym' jalr does not link return address | [2026-12/013](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00013.html) |
| riscv64 asm: sraw/sraiw assembled as srlw/srliw | [2026-12/014](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00014.html) |
| arm64 Linux: wchar_t is int, but AAPCS64 makes it unsigned int | [2026-12/016](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00016.html) |
| riscv64 asm: immediate as R-type source operand rejected | [2026-12/017](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00017.html) |
| arm64 Linux: __u128 undefined in UAPI sigcontext.h | [2026-12/030](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00030.html) |
| riscv64: SIGBUS from unaligned loads/stores in tests2 | [2026-12/060](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00060.html) |
| riscv64/arm64 link: off-by-one range checks for JAL, CALL, PCREL_HI20, GOT_HI20 | [2026-12/065](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00065.html) |
| arm64/riscv64: TLS relocation range checks missing or 21-bit | [2026-12/068](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00068.html) |
| riscv64: 95_bitfields test fails (64-bit constant loading) | [2026-12/071](https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00071.html) |
