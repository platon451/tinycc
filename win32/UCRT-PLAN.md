# Switch tcc on Windows from msvcrt.dll to ucrtbase.dll

## Context

tcc programs on Windows link to `msvcrt.dll`, an old C library that Microsoft no longer develops. It lacks C99
math, `strtof`, `strtoll`, `<uchar.h>` and more, prints NaN as `1.#QNAN`, and its arm64 version has missing or
broken data exports. tcc carries workarounds for all of this. `ucrtbase.dll` (UCRT) is part of every Windows 10
and 11, on x86_64 and arm64.

Outcome: branch `ucrt` uses only `ucrtbase.dll`, all msvcrt support and its workarounds are gone, and tcc gets
smaller. `mob` keeps msvcrt.

This file is the working document: note findings and finished steps here.

## Rules for whoever does the work

1. Work only on branch `ucrt` (exists, same commit as `mob`). Leave the uncommitted change in
   `.github/workflows/release.yml` and the untracked `build_with_tcc.txt` alone: they belong to the user.
2. Do the steps in order, one commit per step. Steps 2 to 5 only work together: expect red tests until step 5 is done.
3. No `#ifdef` to choose between msvcrt and UCRT, no fallback, no `GetProcAddress` probing, no support for
   systems before Windows 10.
4. Shortest code that works. Delete rather than adapt. Reuse the existing headers; do not import mingw-w64 ones.
5. Follow `AGENTS.md`: C90 style, match surrounding code, no reformatting.
6. Names, option values and structures in this plan were checked on 2027-01-02 against `ucrtbase.dll` and the SDK
   headers (10.0.26100) of the GitHub runners. What a program does at run time is still to be tested.

## Design decisions

| Topic | Decision |
|---|---|
| DLL | Import `ucrtbase.dll` directly, not the `api-ms-win-crt-*` sets: one `.def`, one import descriptor |
| `printf`, `scanf` families | UCRT only exports `__stdio_common_v*`. Common functions become real functions in `libtcc1.a`, rare ones `static inline` in the headers |
| Startup | `_configure_*_argv` + `_initialize_*_environment` instead of `__getmainargs` |
| CRT data (`environ`, `_fmode`, ...) | Accessor functions (`__p__environ()`), same on both CPUs |
| `swprintf` | Standard 4-part form `(buf, count, fmt, ...)`. The old form without count remains as `_swprintf` |
| `%s` in `wprintf` | Stays a wide string, as in MSVC by default |
| `__MSVCRT__` macro | Stays: mingw-w64 defines it for UCRT as well, and programs use it to mean "Windows CRT". Add `_UCRT` |
| `_p`, `_l` printf variants | Declarations are removed; nobody needs them in tcc |

- Note: `tcctest.c` used `%Lx` for `long long`; the UCRT aborts on it (msvcrt ignored the `L`).
- Note: found on real Windows only: `tcc_delete()` unloaded `ucrtbase.dll`, which then freed the `__argv` set by
  `crt1.c` (heap corruption after `-run` when the host does not use the UCRT itself). `tccrun.c` keeps it loaded.
- Note: the printf functions which write to a buffer return -1 on failure, as the UCRT headers do.
- Note: Wine has no `mbrtoc32`, so test 244 only runs completely on Windows.

---

## Step 0: start (done)

```sh
git switch ucrt            # if git refuses because of the user's changes, stop and ask
cp <this file> win32/UCRT-PLAN.md
```

Commit with `[skip ci]`.

## Step 1: `win32/lib/ucrtbase.def` (done)

It holds the 1391 names that `tcc -impdef ucrtbase.dll` found on both x86_64 (Windows Server 2025) and arm64
(Windows 11), without C++ names, `_o_*`, exception handling internals and debug heap names. All names that this
plan uses are in it, except those listed here. Findings:

- Not exported at all: `atexit`, `_onexit`, `time` and the like (only `_time64`), `feraiseexcept`, `feupdateenv`,
  `snwprintf`, `hypotf`, `_HUGE`, `_osplatform`, `_get_winmajor` and the like
- Exported on x86_64 only, so not in the file: `_fpclassf`, `_isnanf`, `_nextafterf`, `_scalbf`, `setjmp`,
  `__intrinsic_setjmp`. On arm64 only: `fabsf`. `__intrinsic_setjmpex` is on both
- The reference gcc of the runners is a UCRT build on both CPUs

Background: `pe_load_def()` in `tccpe.c` ignores `name = other` aliases, so none are possible in the `.def`. The
import lookup retries a missing name with a leading `_`; that is how `strdup` finds `_strdup`, and it stays.

## Step 2: compiler (done)

- `git rm win32/lib/msvcrt.def`. Until here it is still in use.
- `tccpe.c`, `pe_add_runtime()`: in `libs[]` change `"msvcrt"` to `"ucrtbase"`.
- `libtcc.c` (`-lm` case, near line 1295): change the comment to name `ucrtbase.dll`.
- `tcctok.h` near line 303 and `tccgen.c` near line 1666: the bounds checker recognises `setjmp` by name. Add
  `DEF(TOK___intrinsic_setjmpex, "__intrinsic_setjmpex")` and test for it under `TCC_TARGET_PE`, in place of the two
  plain names there. The non-PE names stay for the other targets.

## Step 3: startup code in `win32/lib` (done)

`crtexe.c`:
- Delete `_MCW_PC`, `_PC_*`, `_controlfp` (x87 precision is meaningless on x86_64 and arm64), `_startupinfo`,
  `__tgetmainargs`, `__set_app_type`, `_UNKNOWN_APP`.
- Declare the new functions and add one helper:

```c
#ifdef _UNICODE
#define _configure_targv _configure_wide_argv
#define _initialize_tenvironment _initialize_wide_environment
#else
#define _configure_targv _configure_narrow_argv
#define _initialize_tenvironment _initialize_narrow_environment
#endif
int _configure_targv(int mode); /* 1: as is, 2: expand wildcards */
int _initialize_tenvironment(void);
void _set_app_type(int);        /* 1: console, 2: gui */
int _seh_filter_exe(unsigned long, EXCEPTION_POINTERS *);

static void init_args(int glob)
{
    _configure_targv(1 + !!glob);
    _initialize_tenvironment();
}
```

- `catch_sig()`: call `_seh_filter_exe` instead of `_XcptFilter`.
- `run_args()`: call `init_args(0)`, keep the rest. `__argc`, `__targv` are now macros for `(*__p___argc())` etc.
  and remain assignable.

`crt1.c`:
- `init_stdio()`: delete the `_set_output_format` call (two-digit exponents are standard now). Keep `_CRT_fmode`,
  setting it with `_set_fmode(_CRT_fmode)`.
- `_tstart()`: `SetUnhandledExceptionFilter`, `_set_app_type(_CONSOLE_APP)`, `init_args(_dowildcard)`, then as before.
- `_runtmain()`: delete `_controlfp`.

`wincrt1.c`: same replacements in `_twinstart()` with `_set_app_type(_GUI_APP)`; delete `_controlfp` in
`go_winmain()`. Keep `skip_cmdline_exe()`, which `-run` needs.

`crt1w.c`, `wincrt1w.c`, `crtinit.c`, `dllcrt1.c`, `dllmain.c`, `chkstk.S`: no change.

`winex.c`: delete the whole `__aarch64__` part (`_environ`, `__argc`, `_getpid` workarounds). `__faststorefence`
remains, under `#ifdef __x86_64__`.

`mingwex.c`: delete `_ftelli64` and `lldiv`, which UCRT has. Keep `in6addr_*`, `gai_strerrorA`, `ftruncate`,
`usleep`, `ffs`. Correct the two comments that name msvcrt.

New `win32/lib/atexit.c`, a file of its own because `lib/runmain.c` defines `atexit` for `-run`:

```c
/* ucrtbase.dll has atexit() only under this name */
int _crt_atexit(void (*)(void));
int atexit(void (*f)(void)) { return _crt_atexit(f); }
```

`_onexit`/`onexit` are not exported either: remove their declarations from `stdlib.h`.

- Note: `_sleep` is in `ucrtbase.def`; `mingwex.c` no longer needs `<stdio.h>`.

## Step 4: `printf` and `scanf` (done)

Five new files in `win32/lib`. tcc has no section garbage collection and links whole archive members, so this
split keeps "hello world" small:

| File | Functions |
|---|---|
| `printf.c` | `printf`, `vprintf`, `fprintf`, `vfprintf` |
| `sprintf.c` | `sprintf`, `vsprintf`, `snprintf`, `vsnprintf`, `_snprintf`, `_vsnprintf`, `_scprintf`, `_vscprintf` |
| `scanf.c` | `scanf`, `vscanf`, `fscanf`, `vfscanf`, `sscanf`, `vsscanf` |
| `wprintf.c` | the wide versions of the first two rows, `_swprintf`, `_vswprintf` |
| `wscanf.c` | the wide versions of `scanf.c` |

Prototypes, to be put into `stdio.h`:

```c
int __stdio_common_vfprintf(unsigned long long opt, FILE *, const char *fmt, _locale_t, va_list);
int __stdio_common_vsprintf(unsigned long long opt, char *, size_t, const char *fmt, _locale_t, va_list);
int __stdio_common_vfscanf(unsigned long long opt, FILE *, const char *fmt, _locale_t, va_list);
int __stdio_common_vsscanf(unsigned long long opt, const char *, size_t, const char *fmt, _locale_t, va_list);
```

Option values:

| Functions | `opt` | count |
|---|---|---|
| `printf`, `fprintf` | 0 | |
| `snprintf`, `vsnprintf` | 2 (C99 result and termination) | n |
| `_scprintf`, `_vscprintf` | 2 | buffer `NULL`, 0 |
| `_snprintf`, `_vsnprintf` | 1 (old: may not terminate) | n |
| `sprintf`, `vsprintf` | 1 | `(size_t)-1` |
| wide `printf` functions | the above plus 4 (`%s` is wide) | `swprintf`: n |
| `scanf`, `fscanf`, `sscanf` | 0 | `sscanf`: `(size_t)-1` |
| wide `scanf` functions | 2 (`%s` is wide) | `(size_t)-1` |
| `*_s` scanf | the above plus 1 | |

Every variadic function calls its `v` version:

```c
int vfprintf(FILE *f, const char *fmt, va_list ap)
{
    return __stdio_common_vfprintf(0, f, fmt, NULL, ap);
}
int printf(const char *fmt, ...)
{
    int r;
    va_list ap;
    va_start(ap, fmt);
    r = vfprintf(stdout, fmt, ap);
    va_end(ap);
    return r;
}
```

`static inline` in the headers, same pattern, only for what is declared there today:
- `sec_api/stdio_s.h`, `sec_api/wchar_s.h`: `*printf_s`, `*scanf_s`, `_snprintf_s`, `_vsnprintf_s` and wide versions
- `conio.h`, `sec_api/conio_s.h`: `_cprintf`, `_cscanf` and their `_s`, `v` and wide versions

Remove the `_p`, `_l`, `_c` and `_snscanf` printf/scanf declarations, and their `_t*` macros in `tchar.h` and
`sec_api/tchar_s.h`. In the Unicode half of `tchar.h` (lines 141, 159) map `_stprintf` to `_swprintf` and
`_vstprintf` to `_vswprintf`, so that calls without a count continue to work.

Add `atexit`, `printf`, `sprintf`, `scanf`, `wprintf`, `wscanf` to `WIN_O` in `lib/Makefile` **and** to both the
compile lines and the `-ar` line of `:make_lib` in `win32/build-tcc.bat`. The object names must not clash with others.

- Note: `swprintf`/`vswprintf` use option 4 only, so truncation returns -1. `_scwprintf`, `_vscwprintf`, `_snwprintf`, `_vsnwprintf` are real functions too.
- Note: New `sec_api/wstdio_s.h` holds the wide `*_s` inlines; `scanf_s`, `fscanf_s`, `sscanf_s` are now declared.

## Step 5: headers in `win32/include` (done)

**`_mingw.h`**: add `#define _UCRT 1` and `#define __MSVCRT_VERSION__ 0xE00`. Delete `#undef _MSVCRT_`.

**All headers**: `_MSVCRT_` is never defined. Delete each `#ifdef _MSVCRT_` branch in `stdlib.h`, `ctype.h`,
`wctype.h`, `wchar.h`, `math.h`. Delete every `_imp___*` variable. At the end,
`grep -rn '_MSVCRT_\|_imp__' win32/include` finds nothing outside `winapi`.

**`stdio.h`**
- `FILE`: `struct _iobuf { void *_Placeholder; };`
- `FILE *__acrt_iob_func(unsigned);` with `#define stdin (__acrt_iob_func(0))`, and 1, 2 for the others
- Delete `__iob_func`, `_filbuf`, `_flsbuf`, `_IOB_ENTRIES`, `_IOREAD` ... `_IORW` (not `_IOFBF`, `_IOLBF`,
  `_IONBF`), `_set_output_format`, `_get_output_format`, `_TWO_DIGIT_EXPONENT`, `__mingw_snprintf`,
  `__mingw_vsnprintf`, the `vsnprintf`/`vsnwprintf` inlines with the push/pop macros around them
- `_fgetc_nolock`, `_fputc_nolock`, `_getc_nolock`, `_putc_nolock`: real functions, not macros
- `L_tmpnam` becomes 260: UCRT returns full paths, the old value overflows the buffer. `TMP_MAX` becomes `0x7fffffff`
- `swprintf(wchar_t *, size_t, const wchar_t *, ...)` and `vswprintf` likewise. Make the same change in `wchar.h`.
  `snwprintf`, `vsnwprintf`: `#define` to `swprintf`, `vswprintf`. Drop the `_CRT_NON_CONFORMING_SWPRINTFS` block

**`stdlib.h`**
- `#define __argc (*__p___argc())`, same for `__argv`, `__wargv`, `_environ`, `_wenviron`, `_pgmptr`, `_wpgmptr`,
  `_fmode`, each with its prototype, for both CPUs. Delete the `__aarch64__` block
- `MB_CUR_MAX` is `___mb_cur_max_func()`, a real function returning `int`
- `#define _sys_errlist (__sys_errlist())`, `#define _sys_nerr (*__sys_nerr())`
- Delete `_osplatform`, `_osver`, `_winver`, `_winmajor`, `_winminor` and their `_get_*` functions
- Real functions instead of inlines and macros: `strtof`, `strtold`, `strtoll`, `strtoull`, `atoll`, `llabs`, `lldiv`, `_Exit`
- Add `quick_exit`; `at_quick_exit` as an inline calling `_crt_at_quick_exit`

**`ctype.h`, `wctype.h`, `wchar.h`**
- `const unsigned short *__pctype_func(void);` and `__pwctype_func` are real functions; `_pctype`, `_pwctype` are
  macros calling them. Delete `_wctype` (the table) and the "CRT stuff" internals (`__newclmap`, `__ptlocinfo`, ...)
- `mbstate_t` changes from `int` to 8 bytes, or UCRT writes past it:
  `typedef struct { unsigned long _Wchar; unsigned short _Byte, _State; } mbstate_t;`
- Turn inlines into plain prototypes where `ucrtbase.def` has the name

**`time.h`**: `#define _timezone (*__timezone())`, same for `_daylight`, `_dstbias`; `#define _tzname (__tzname())`.
The names without underscore map to these. Beware: `struct timezone` and local variables called `timezone` exist,
so define `timezone` without parameters only if `tests2` stays green, else leave it out. The `time()` etc. inlines
stay: UCRT exports only `_time64` etc.

**`locale.h`**: `struct lconv` gets the eight `wchar_t *_W_*` members at its end.

**`setjmp.h`**: on both CPUs `int __intrinsic_setjmpex(jmp_buf, void *);`. The `setjmp` macro keeps today's frame
argument: `__builtin_frame_address(0)`, and `+ 224` on arm64. Delete the ia64 and i386 parts. `jmp_buf` is the same.

**`math.h`, `tcc/tcc_libm.h`**
- `HUGE_VAL` is `(1.0/0.0)`; `_HUGE` the same; `_matherr` and `struct exception` go
- Keep tcc's own `__fpclassify*`, `__signbit*` and `FP_*` values: they are inline and need no DLL
- Delete every function body in `tcc_libm.h` whose name is in `ucrtbase.def` (`round`, `erf`, `tgamma`, `fma`,
  `cbrt`, ..., also their `f` and `l` forms). This is about 900 lines and the largest saving of the change
- What remains are one-line inlines for names UCRT does not export, mostly C89 functions with `l`
  (`sinl`, `fabsl`, `sqrtl`, ...), since `long double` is `double`, and a few `f` ones (`fabsf`, `frexpf`, `ldexpf`, `hypotf` as `_hypotf`)
- `_fpclassf`, `_isnanf`, `_nextafterf`, `_logbf`: remove the declarations of those that are not in `ucrtbase.def`

**`fenv.h`**: the values differ, take them from UCRT:
- `fenv_t` is `struct { unsigned long _Fe_ctl, _Fe_stat; }`, `fexcept_t` is `unsigned long`
- `FE_INEXACT` 1, `FE_UNDERFLOW` 2, `FE_OVERFLOW` 4, `FE_DIVBYZERO` 8, `FE_INVALID` 16, `FE_ALL_EXCEPT` 31
- `FE_TONEAREST` 0, `FE_DOWNWARD` 0x100, `FE_UPWARD` 0x200, `FE_TOWARDZERO` 0x300. `math.h` repeats these: delete them there
- Delete `FE_PC64_ENV`, `FE_PC53_ENV`, `__MXCSR_*`. `FE_DFL_ENV` must point to a real object
- `feraiseexcept` and `feupdateenv` are not exported: write short inlines with `fegetenv`/`fesetenv`, or drop them

**`io.h`, `sys/stat.h`**: delete the inline `_findfirst64i32`, `_findnext64i32`, `_fstat64i32`, `_stat64i32`,
`_wstat64i32`; UCRT exports them. Keep the macros `_stat` etc. as they are.

**`crtdbg.h`**: only the comment changes. **`excpt.h`**: `_XcptFilter` becomes `_seh_filter_exe`.

**`include/uchar.h`** (shared with macOS): in the `_WIN32` part replace the four inlines by prototypes of the real
functions. Do not touch the macOS and Linux parts.

To find what was missed, list every function the headers declare, subtract `ucrtbase.def` and the symbols of
`libtcc1.a`, and delete the remaining declarations (unless the leading-underscore lookup finds them).

- Note: `FE_DFL_ENV`, `feraiseexcept`, `feupdateenv` are inlines. `timezone` is not defined (`struct timezone`).
- Note: `strcmpi`, `_strcmpi` are macros for `_stricmp`; `wstat` is an inline.
- Note: Left declared without a symbol, as on `mob`: `excpt.h` SEH functions, `dirent.h` `w*`/seek/tell, `getlogin`, `lseek64`, `fopen64`, `gettimeofday`, `localtime_r`, security cookie.
- Note: Checked on macOS: `make test`, `cross-test`, links for both CPUs. Not yet run on Windows.

## Step 6: tests (done)

- `git rm tests/msvcrt_start.c`. In `tests/test-win32.bat` delete `CRTLIB`, `LGCC`, `REF_LINK`, `MACH` and the lines
  using them, including `-impdef msvcrt.dll`. The reference program is then linked normally by gcc or clang.
- The reference compiler must itself use UCRT. The gcc of the runners does.
- `tests/tcctest.c` line 31: recheck the `long double` comment and its condition.
- `194_win32_build.c`, `165_math_c99.c`, `184_win32_setjmp.c`: adapt comments and names.
- New test `NNN_win32_ucrt.c` with the next free number, in the same `SKIP` list as `166_win32_time` in
  `tests/tests2/Makefile`. Cover: `%zu`, `%lld`, `%e`, `inf`; `snprintf` truncation result; `swprintf` with count;
  `wprintf` with `%s`; `sscanf`; `atexit` order; `environ` and `__argc`; `tmpnam` into `L_tmpnam` bytes; `mbrtowc`
  with a guard after `mbstate_t`; `fesetround` with `rint`; `_timezone`; `strtof`, `strtoll`.
- Existing `.expect` files should not change. If one does, find out why before editing it.

## Step 7: documentation

- `WINDOWS-ISSUES.md` lines 102 to 104, `w64_issues.md` line 47: remove the "keeps using msvcrt" decision.
- `win32/tcc-win32.txt`: programs need Windows 10 or later and `ucrtbase.dll`; `swprintf` now takes a count.
- Delete `win32/UCRT-PLAN.md` once everything is done.

---

## Verification

On the Mac after every step:

```sh
make && make test -k                  # macOS must not change
make cross-x86_64-win32 cross-arm64-win32
make -C tests cross-test
./x86_64-win32-tcc -Bwin32 -Iinclude -L. hello.c -o hello.exe    # also arm64; must link without undefined symbols
```

Programs to cross-compile: hello world, each of the `win32/examples`, and the new test. arm64 results run in Wine
with the podman image `localhost/bb-arm-ccache` (`podman machine start` first; pipe the output). Wine has its own
`ucrtbase`, so it is a quick check and no proof.

Proof is a green `windows.yml` run on both CPUs. It also covers tcc compiling itself, `-run`, `-b`, `-bt` and DLLs.

Finished when:
1. `git grep -il msvcrt` lists only `_mingw.h` (the `__MSVCRT__` macros) and history in documentation.
2. A built `.exe` and `tcc.exe` import `ucrtbase.dll` and not `msvcrt.dll`.
3. CI is green on x86_64 and arm64.
4. `hello.exe` has grown by no more than about 1 KB, and the total source is smaller (`git diff --stat mob`).

## Risks, most likely first

| Risk | What to do |
|---|---|
| A `.def` name missing on one CPU makes every program using it fail to start | The intersection in step 1 |
| `__intrinsic_setjmpex` stores the frame differently than expected, `longjmp` crashes | Test 184 and the `-b` tests 115, 116. Compare with the SDK's `setjmp.h` |
| Programs without headers call `time()` or `localtime()`, which UCRT lacks | Accept; they must include `<time.h>` |
| Sources using `swprintf` without a count | Intended break, documented; they use `_swprintf` |
| tcc built by gcc or cl has another CRT than the `-run` program | As today: `FILE *` must not be passed between them |
