# TODO: Windows ARM64 (`arm64-win32`)

**Status (2027-01-01):** T1 and T3-T7 are done and committed on the branch `win-arm64`, and T2 except for
`configure`, and the tests of T8. **Open: `configure`, the rest of T8, and T9.** The text of the finished tasks stays as
documentation of the design.

Results so far: `make test` passes on macOS. On ARM64 Wine all suites pass: `tests2` (except 174, where Wine lacks API
functions), `pp`, `abitest` (calls between tcc and clang code), `test3`, `test1b`, `btest`, `tccb`, `dlltest`, `libtest`,
`libtest_mt`, `memtest`, `vla_test`. **Nothing was tried on real Windows yet.**

## Rules for everybody working on this

- Read `AGENTS.md` first. Smallest implementation that works; no new features or diagnostics.
- Do the tasks in order, one commit each. After each: `make && make test` on the Mac must still pass,
  and `make cross-x86_64-win32` must still build.
- The old port is the reference: `git show '5a5a8adb^:FILE'` shows a file with it,
  `git show 5a5a8adb -- FILE` what was removed. The parts in `win32/include` were removed by `a4c42508`:
  use `git show 'a4c42508^:FILE'` there. Take over only what a task names. Never restore
  i386, arm, c67, WinCE or arm64 Linux/BSD code.
- Use `#ifdef TCC_TARGET_PE` inside `arm64-*.c`, `#ifdef TCC_TARGET_ARM64` inside `tccpe.c`,
  `__aarch64__` in `lib/` and `win32/`.
- `unsigned long` is 32 bits on Windows: use `uint64_t`/`addr_t` and `ull` for addresses and masks.
- Line numbers are those of `08d3bd3f`; search for the quoted code if they moved.

## What is different from macOS

| Topic | macOS (exists) | Windows |
|---|---|---|
| variadic functions | named args as usual, the rest on the stack | no FP registers and no HFAs for **all** args, also named ones; x0-x7, then stack |
| `va_list` | struct with one pointer | `char *`, same size and code |
| global symbols | through the GOT | directly, ADRP + ADD; imports through IAT thunks |
| stack | no probes | frames of 4096 bytes and more must call `__chkstk` |
| x18 | reserved | reserved (TEB). The code generator never allocates it |
| unwind info | none | `.pdata`, needed by `longjmp` and exceptions |
| `long double`, `char` | 8 bytes, signed | the same |
| object format | ELF | ELF; `tccpe.c` writes the executable |

Same on both, nothing to do: normal calls, struct return through x8, HFAs in non-variadic calls,
code generation for expressions, switch tables, assembler, DWARF, bounds checking hooks.

## T1. Fix two existing arm64 bugs first (useful on macOS too)

1. `lib/atomic.S`, `__atomic_compare_exchange_{1,2,4,8}` in the `__aarch64__` part: w3 is taken for the
   memory order, but tcc passes the `weak` argument there. A strong compare-exchange (weak = 0) therefore
   uses `ldxr/stxr` without any ordering. Always use the ordered variant: in all four functions replace
   `.int 0x35000143` by `.int 0x1400000a` (`b .+40`) and the matching `cbnz w3, .Lxxx` by `b .Lxxx`.
   Do not touch `test_and_set`. The `Interlocked*` functions in `win32/include/intrin.h` rely on this.
2. `include/float.h`: the `__aarch64__` block describes a 16 byte `long double`, but it has 8 bytes on
   both arm64 systems. Delete the block; the `#else` block (same as double) is right.
   Check: `LDBL_MANT_DIG` is 53 (was 113).

## T2. Allow the target

- `tcc.h:169`: the error becomes `#if defined TCC_TARGET_ARM64 && !defined TCC_TARGET_MACHO && !defined TCC_TARGET_PE`,
  text "arm64 is supported on macOS and Windows only". Fix the comment at line 150 too.
- `tcc.h:90`, after the `_AMD64_` lines, inside `#ifdef _MSC_VER`:
  ```c
  #  if defined _M_ARM64 && !defined __aarch64__
  #   define __aarch64__ 1
  #  endif
  ```
- `tccelf.c:180`: `#if defined TCC_TARGET_X86_64 && defined TCC_TARGET_PE` becomes `#ifdef TCC_TARGET_PE`.
  Without this `uw_sym` is not reset per file and unwind data is wrong with several source files.
  (The old port missed it.)
- `configure:311`: also accept `targetos` = `WIN32`. In `case "$MSYSTEM"` add
  `CLANGARM64) cpu_sys=arm64 ;;`.
- `Makefile`: add
  `DEF-arm64-win32 = -DTCC_TARGET_ARM64 -DTCC_TARGET_PE`, `arm64-win32` in `TCC_X`, and split
  `arm64-osx_FILES` into `arm64_FILES` plus `tccmacho.c` / `tccpe.c`, as is done for x86_64.
- `lib/Makefile`: `OBJ-arm64-win32 = $(ARM64_O) chkstk.o $(WIN_O)`.
- `tests/Makefile`: `arm64-win32` in `CROSS-TGTS`.

Done when `make arm64-win32-tcc` gets as far as errors in `tccpe.c`/`arm64-gen.c` only.

## T3. `arm64-gen.c`

**Symbols**, `arm64_sym()`: put `#ifndef TCC_TARGET_PE` / `#endif` around the GOT branch
(`} else if (!(sym->type.t & VT_STATIC)) { ...`, ending before `} else {`). `arm64_check_offset()` needs no
change (the old port had one; static symbols on macOS take the same path).

**TLS**, same function: keep the two ADDs, replace only the `mrs` line:
```c
#ifdef TCC_TARGET_PE
        int r2 = get_reg(RC_R(16));
        arm64_sym(30, external_global_sym(TOK___tls_index, &int_type), 0);
        o(0xb94003de); // ldr w30,[x30]
        o(0xf9402e40 | r2); // ldr x(r2),[x18,#88]
        o(0x8b1e0c1e | r2 << 5); // add x30,x(r2),x30,lsl #3
        o(0xf94003c0 | r); // ldr x(r),[x30]
#else
        o(0xd53bd040 | r); /* mrs xr, tpidr_el0 */
#endif
```

**Argument passing**, `arm64_pcs_aux()`: `variadic` is the number of named arguments, **-1 if not variadic**
(in the old port it was 0, so its conditions are wrong now). Replace `if (i == variadic) {...}` by
```c
#ifdef TCC_TARGET_PE
        if (variadic >= 0) { // neither HFAs nor floating point registers
            hfa = 0;
            if (is_float(bt))
                bt = VT_INT, size = align = 8;
        }
#else
        ... existing lines ...
#endif
```
The old port did this only for the unnamed arguments; that is not the ABI (see LLVM `CC_AArch64_Win64_VarArg`).

**`gfunc_call()`**, second pass: `(variadic || old_style) && i > var_nb_arg && is_float(...)` becomes just
`is_float(vtop->type.t)`: a float whose place is a general register always needs the `fmov`. Then remove
`old_style`. Do not restore the old `old_style ? -1 :` argument: unprototyped calls are treated as
non-variadic, as on macOS (test 133).

**`gfunc_prolog()`**, before `arm64_func_start_offset = ind`:
```c
#ifdef TCC_TARGET_PE
    if (variadic)
        last_int = 4; // save x0-x7, next to the arguments on the stack
#endif
```
and after the loop with `gfunc_set_param()`:
```c
#ifdef TCC_TARGET_PE
    /* without arguments on the stack, the first unnamed one is in x0-x7 */
    if (!arm64_func_va_list_stack)
        arm64_func_va_list_stack = arm64_func_va_list_gr_offs;
#endif
```
`arm64_func_va_list_gr_offs` is computed already: minus the size of the unused part of the x0-x7 save area
(which ends at x29+224). So `gen_va_start()` needs **no change**: it adds 224. Do not restore
`arm64_pe_param_off()` or the extra dummy parameter. `arm64_func_va_list_vr_offs` is unused: remove it.

**`gen_va_arg()`**: use the existing code with `hfa = 0`:
```c
#ifdef TCC_TARGET_PE
    hfa = 0;
#else
    if (!is_float(t->t))
        hfa = arm64_hfa(t, &fsize);
#endif
```
and in the `!hfa` branch after the first `ldr`: a 16 byte struct is never split between x7 and the stack,
```c
#ifdef TCC_TARGET_PE
        if (n == 16) {
            o(0x910363be); // add x30,x29,#216
            o(0xeb1e001f | r1 << 5); // cmp x(r1),x30
            o(0x54000041); // b.ne .+8
            o(0x910383a0 | r1); // add x(r1),x29,#224
        }
#endif
```
(0x910383a0 already contains x29 as source. The old port had `0xeb1e003f` for the `cmp`: wrong for even registers.)

**Stack probes**: `arm64_sub_sp()`, after `if (!diff) return;`:
```c
#ifdef TCC_TARGET_PE
    if (diff >= 4096) {
        save_reg(TREG_R(15));
        arm64_movimm(15, diff >> 4);
        gen_static_call(TOK___chkstk);
        o(0xcb2f73ff); // sub sp,sp,x15,lsl #4
        return;
    }
#endif
```
Move `gen_static_call()` above its first use if needed and compile it with
`#if defined CONFIG_TCC_BCHECK || defined TCC_TARGET_PE`. The prolog has 6 slots, this needs at most 4.

`gen_vla_alloc()` (the old port had no probes here, so large VLAs crashed): load the size with
`gv(RC_R(15))` instead of `gv(RC_INT)`, and replace the `sub sp` line on PE by
```c
    o(0xd344fdef); // lsr x15,x15,#4
    gen_static_call(TOK___chkstk);
    o(0xcb2f73ff); // sub sp,sp,x15,lsl #4
```
`alloca` probes already (`_WIN32` part of `lib/alloca.S`).

**`gfunc_epilog()`**, at the end, under `TCC_TARGET_PE`: `pe_add_unwind_data(arm64_func_start_offset, ind, -loc);`

**`arm64-asm.c`**, `arm64_int_reg_is_allocatable()`: on PE the limit is `TREG_X17` instead of `TREG_X30`.

## T4. `arm64-link.c`

- `R_AARCH64_RELATIVE`: on PE `add32le(ptr, val - s1->pe_imagebase);` before the `return`.
- `R_AARCH64_TLSLE_ADD_TPREL_*`: remove the `+ 16` and its comment (it was for glibc, TLS is not
  supported on macOS). No `#ifdef`.
- Undefined weak symbols have address 0, which is out of range with an image base of 0x140000000.
  In `R_AARCH64_ADR_PREL_PG_HI21`, at the start:
  ```c
  if (val < 4096) { /* undefined weak symbol */
      write32le(ptr, 0xd2800000 | (read32le(ptr) & 0x1f)); // mov x(r),#0
      return;
  }
  ```
  In `R_AARCH64_CALL26`/`JUMP26`: `if (!val) { write32le(ptr, ARM64_NOP); return; }`.
  Try without `#ifdef` first; add one if a macOS test fails.

## T5. `tccpe.c`, `tccrun.c`

**Target definitions** (`tccpe.c:32`): only these differ, the rest is common:
```c
#ifdef TCC_TARGET_ARM64
# define REL_TYPE_DIRECT R_AARCH64_ABS64
# define R_XXX_RELATIVE R_AARCH64_RELATIVE
# define IMAGE_FILE_MACHINE 0xAA64
#else
  ... existing x86_64 values of these, R_XXX_THUNKFIX and R_XXX_FUNCCALL ...
#endif
```
**Import thunk** in `pe_check_symbols()`; shorter than the old one and without base relocation:
```c
#ifdef TCC_TARGET_ARM64
                    p = section_ptr_add(text_section, 12);
                    write32le(p, 0x90000010); // adrp x16,IAT[x]
                    write32le(p + 4, 0xf9400210); // ldr x16,[x16,#:lo12:IAT[x]]
                    write32le(p + 8, 0xd61f0200); // br x16
                    put_elf_reloc(symtab_section, text_section, offset,
                        R_AARCH64_ADR_PREL_PG_HI21, is->iat_index);
                    put_elf_reloc(symtab_section, text_section, offset + 4,
                        R_AARCH64_LDST64_ABS_LO12_NC, is->iat_index);
#else
```
**Unwind data**: all functions have the frame `stp x29,x30,[sp,#-224]!; mov x29,sp`. That fits the
"packed unwind data" format, so no `.xdata` is needed. Put the two existing x86_64 functions into `#else`:
```c
#ifdef TCC_TARGET_ARM64
ST_FUNC void pe_add_unwind_data(unsigned start, unsigned end, unsigned stack)
{
    TCCState *s1 = tcc_state;
    unsigned n, o;
    unsigned char *p;

    if (NULL == s1->uw_pdata) {
        s1->uw_pdata = find_section(s1, ".pdata");
        s1->uw_pdata->sh_addralign = 4;
    }
    if (0 == s1->uw_sym)
        s1->uw_sym = put_elf_sym(symtab_section, 0, 0, 0, 0, text_section->sh_num, ".uw_base");
    /* packed unwind data, at most 0x7ff instructions per entry */
    for (; start < end; start += n * 4) {
        n = umin((end - start) / 4, 0x7ff);
        o = s1->uw_pdata->data_offset;
        p = section_ptr_add(s1->uw_pdata, 8);
        write32le(p, start);
        /* Flag = 2, FunctionLength, CR = 3 (x29,lr chained), FrameSize = 224 / 16 */
        write32le(p + 4, 2 | n << 2 | 3 << 21 | 14 << 23);
        put_elf_reloc(symtab_section, s1->uw_pdata, o, R_XXX_RELATIVE, s1->uw_sym);
    }
}
#else
```
Flag 2 means "no prolog and epilog", so unwinding from inside the first two or last three instructions is
wrong; nothing can fault there except a full stack. Fields: `IMAGE_ARM64_RUNTIME_FUNCTION_ENTRY` in `winnt.h`.
If `longjmp` or test 184 fails because of this, use the tested `.xdata` version from
`git show 5a5a8adb^:tccpe.c`.

**`tccrun.c`**:
- `protect_pages()`, in the `TCC_TARGET_ARM64` block: on `_WIN32` call
  `FlushInstructionCache(GetCurrentProcess(), ptr, length);` instead of `__clear_cache`.
- `rt_getcontext()`: first case `#if defined _WIN64 && defined __aarch64__` with `uc->Pc`, `uc->Fp`, `uc->Sp`.

Done when `make arm64-win32-tcc` links without warnings.

## T6. Runtime library

- `win32/lib/chkstk.S`: new `#ifdef __aarch64__` part, x86_64 code in `#else`. The old version destroyed x0,
  which may hold an argument; this one changes only x16 and x17 (tcc's assembler has no `cmp`):
  ```asm
  /* x15: size / 16. Touches the new stack pages, the caller changes sp */
  .globl __chkstk
  __chkstk:
      mov     x16, sp
      lsl     x17, x15, 4
      sub     x17, x16, x17
  L0: sub     x16, x16, 4096
      subs    xzr, x16, x17
      bls     L1
      ldr     xzr, [x16]
      b       L0
  L1: ldr     xzr, [x17]
      ret
  ```
- `lib/bt-dll.c`: restore the `#if __aarch64__` `REDIR` block as it was (`goto *ptr` would destroy x30).
- `win32/lib/winex.c`: `__faststorefence` for x86_64 only; restore the block that defines `_environ`, `_wenviron`,
  `__argc`, `__argv`, `__wargv` for `__aarch64__`, and the matching block in `win32/include/stdlib.h`
  (after `_wenviron`, from `a4c42508^`). The arm64 `msvcrt.dll` has no `_environ` and crashes if `__argv` is written.
- `win32/lib/crt1.c`: `#if defined UNICODE || defined __aarch64__` in `_runtmain()`. In `crt1.c` and `wincrt1.c`
  precision control does not exist on arm64: `#ifdef __x86_64__` around the prototype of `_controlfp`,
  `#else` `#define _controlfp(a, b)`.
- `win32/include/tcc/tcc_libm.h`: replace the x87 code **for both CPUs** (about 55 lines less):
  ```c
  __CRT_INLINE double __cdecl rint(double x) {
    double t = copysign(0x1p52, x);
    return fabs(x) < 0x1p52 ? copysign(x + t - t, x) : x;
  }
  __CRT_INLINE double __cdecl trunc(double x) {
    return fabs(x) < 0x1p52 ? copysign((double)(long long)x, x) : x;
  }
  ```
  `rintf`, `lrint`, `lrintf`, `llrint`, `llrintf` return `rint(x)`, `truncf` returns `trunc(x)`.
  Check that `fabs`/`copysign` are declared before. Test 165 covers this.

## T7. Headers

- `include/tccdefs.h:182`: in the `__aarch64__` branch `typedef char *__builtin_va_list;` if `_WIN32`, else the struct.
- `win32/include/_mingw.h:73`: for `__aarch64__` define `_M_ARM64 1` and `_ARM64_ 1` instead of the four x86_64 macros.
- `win32/include/setjmp.h`: restore the `_ARM64_` `_JUMP_BUFFER` (`_JBLEN` 24) and the `_setjmpex` definition
  from `a4c42508^`.
  The `+ 224` there is the frame size of `gfunc_prolog()`.
- `win32/include/malloc.h:111`: `_ALLOCA_S_MARKER_SIZE` 16 if `defined(_WIN64)`, instead of `__x86_64`.
- `win32/include/intrin.h`: everything from `_mm_mfence` to the end (except `_ReadWriteBarrier`) needs x86:
  `#ifdef __x86_64__`, and `#else`
  `#define __prefetch(p)` and `#define __faststorefence() __asm__ __volatile__("dmb ish" : : : "memory")`.
- `win32/include/winapi/`: generated, **do not edit**. In `win32/update-headers.py`:
  - `UNIFDEF`: remove `-D__x86_64__ -D__x86_64` and `-U__aarch64__ -U_ARM64_`, so that both variants stay in.
  - `PATCHES` for `winnt.h`: `dmb ishst\n\tyield` (backslash sequences in the file) becomes `dmb ishst`
    (tcc does not know `yield`); delete the line `register struct _TEB *__mingw_current_teb __asm__("x18");` and replace
    `return __mingw_current_teb;` by
    `struct _TEB *t; __asm__("mov %0,x18" : "=r" (t)); return t;`
  - `PATCHES` for `winbase.h`: `#elif defined (__x86_64__) && !defined (RC_INVOKED)` becomes
    `#elif !defined (RC_INVOKED)`, so that arm64 uses the x86_64 part. This saves 118 lines, and the arm64 part
    has prototypes that clash with the macros in `intrin.h`.
  - Run it as described at its top (mingw-w64 tag v14.0.0, needs `unifdef`, which macOS has).
  - Review `git diff --stat win32`: expected are 5 headers with 195 new lines (168 in `winnt.h`) and no
    changes in `*.def`.

Done when this works on the Mac, and the Wine tests (see "How to test") pass except 174 and 182:
```sh
make cross-arm64-win32
./arm64-win32-tcc -Bwin32 -Iinclude examples/ex1.c -o /tmp/ex1.exe && file /tmp/ex1.exe   # PE32+ ... Aarch64
./arm64-win32-tcc -Bwin32 -Iinclude -DTCC_TARGET_ARM64 -DTCC_TARGET_PE -I. tcc.c -o /tmp/tcc.exe
```

## T8. Windows build, tests and CI

- `win32/build-tcc.bat`: before the default target `if _%T%_%PROCESSOR_ARCHITECTURE%_==__ARM64_ set T=arm64`,
  then `if %T%==arm64 set D=-DTCC_TARGET_PE -DTCC_TARGET_ARM64`; add arm64 to the usage text. `:make_lib` stays as
  it is: `long double` is double, so the functions of `lib-arm64.c` are not needed. If symbols are missing,
  add `lib-arm64.c` there.
- `tests/test-win32.bat`: after `ARCH` is set, `set ARCH=%ARCH:aarch=arm%`.
- `.github/workflows/windows.yml` and `build.yml`: restore the arm64 job, see `git show a8c239f0`: runner
  `windows-11-arm`, `vcvarsall.bat arm64`, `build-tcc.bat -c cl -t arm64`, `test-win32.bat -c clang all -k`.
  `release.yml`: the same for the package.
- Done: the tests for this target. No further ones are needed, but all must pass on Windows:

| Test | Checks |
|---|---|
| `abitest`: `stdarg_named_test` | variadic calls with named `double`, struct and HFA arguments, tcc to clang and back |
| `191_large_stack` | `__chkstk` for locals, VLA, `alloca`, struct arguments; `longjmp` over 20 frames (`.pdata`) |
| `182_win32_headers` | `Interlocked*`, `NtCurrentTeb`, sizes of Windows structs |
| `192_win64_intrin` | the x86_64 only part that was in 182; skipped on arm64 |
| `164_declspec_thread` | TLS |
| `112`, `113`, `btest` | backtraces and bounds checking, also in DLLs |

Push the branch; `windows.yml` runs for all branches except `mob`. Fix failures in this order: `hello-exe`,
`hello-run`, `tests2`, `abitest` (compares with clang), `dlltest`, `btest`, `test3`.

| Symptom | Look at |
|---|---|
| exe does not start (0xc000007b) | `IMAGE_FILE_MACHINE`, an import missing in the arm64 `msvcrt.dll` |
| crash at the first library call | import thunk, IAT alignment |
| wrong `printf("%f")` | `arm64_pcs_aux()`, `fmov` in `gfunc_call()` |
| wrong `va_arg` | `arm64_func_va_list_stack`, x0-x7 not saved |
| crash with large locals | `__chkstk`, x15 |
| `longjmp` crashes | `.pdata`, `uw_sym` in `tccelf.c`, `+ 224` in `setjmp.h` |
| only `-run` fails | `FlushInstructionCache`, `RtlAddFunctionTable` |

## T9. Documentation

`README`, `AGENTS.md` ("Supported targets"), the platform table and PE section in `tcc-doc.texi`, `win32/tcc-win32.txt`,
`WINDOWS-ISSUES.md`. Delete this file when everything is done.

## Left out on purpose

- arm64EC, arm64X, PAC/BTI, structured exception handling syntax, ucrt.
- Variadic calls **between compilers** with a 9-16 byte struct when only x7 is free: the ABI splits it between
  x7 and the stack, tcc puts it on the stack. Likewise `va_arg` of such a struct in a function that got the
  `va_list` from its caller. Both are rare.
- `__rdtsc`, `_umul128`, `_mul128`, and port I/O (`_inp`, `_outp` in `conio.h`) on arm64. The header itself
  compiles, as tcc only parses inline functions that are used.

## How to test

- Mac, after every task: `make && make test`, `make cross`, `make -C tests cross-test`.
- Relocations changed: also link a tcc-made `.o` on macOS with clang, as `AGENTS.md` asks.
- All suites on ARM64 Wine. This needs podman and the image `localhost/bb-arm-ccache` of this Mac (Debian
  arm64, llvm-mingw, Wine without BTI; see `AGENTS.md` in `busybox451`). It works on a copy, and builds `tcc.exe` with
  clang and the libraries with the commands from `build-tcc.bat`:
```sh
cat >wine-in.sh <<'X'
export WINEDEBUG=-all XDG_RUNTIME_DIR=/tmp; wineboot -i >/dev/null 2>&1; wineserver -w
cp -R /p /q; cd /q; rm -f tccdefs_.h; cp include/*.h tcclib.h win32/include
printf '#define TCC_VERSION "test"\n#define CC_NAME CC_clang\n#define GCC_MAJOR 15\n' >config.h
CC="aarch64-w64-mingw32-clang -w -O1 -DTCC_TARGET_ARM64 -DTCC_TARGET_PE"
$CC -DLIBTCC_AS_DLL -shared libtcc.c -o win32/libtcc.dll; $CC tcc.c -o win32/tcc.exe
cd win32; tr -d '\r' <build-tcc.bat | sed -n '/^:make_lib/,/^exit/s/^.*%1tcc -/-/p' | sed 's/%1//g' |
    while read l; do wine tcc.exe $l </dev/null; done
cp libtcc.dll ../tests; cd ../tests
printf '%s\n' ARCH=arm64 TARGETOS=WIN32 CONFIG_WIN32=yes CONFIG_dll=yes EXESUF=.exe DLLSUF=.dll LIBSUF=.lib \
    CC=aarch64-w64-mingw32-clang CC_NAME=clang 'TOPSRC=$(TOP)' >../config.mak
# run the .exe files with wine; ignore how the C library of clang prints inf and exponents
sed -i 's,\./\$\*\.exe,wine &,g' tests2/Makefile
sed -i -E 's,(^|[[:space:]]|\()\./(hello|libtcc_tes|tcctest|tcc2|tccb2|memtest|vla_test|\$<),\1wine ./\2,g
    s,@diff -u (test.ref) (test.out.),sed -i "s/e-0\\([0-9][0-9]\\)/e-\\1/;s/1\\.#INF00/inf/g" \2; diff -u \1 \2,' Makefile
make -k "$@" TCC="wine /q/win32/tcc.exe -B/q/win32 -I/q" TCC_LOCAL="wine /q/win32/tcc.exe" LIBTCC=win32/libtcc.dll 2>&1
X
t() { log=wine-$1.log; shift; podman run --rm -v "$PWD":/p:ro localhost/bb-arm-ccache sh /p/wine-in.sh "$@" >$log; }
t a abitest hello-exe hello-run vla_test-run libtest dlltest btest &
t b tests2-dir pp-dir &
t c test3 test1b memtest tccb libtest_mt &
wait; grep '\*\*\*' wine-?.log
```
  Takes about a minute. The only expected failure is `174_win32_api.test` (functions missing in Wine), which also makes
  `tests2-dir` fail. Delete `wine-in.sh` and `wine-?.log` afterwards.
- Wine is not Windows: it does not prove that the image headers, the unwind data or the missing functions in
  `msvcrt.dll` are right. Do not report the port as working before the `windows-11-arm` job (T8) passes.
