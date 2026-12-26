# Windows issues in tcc

State of 2026-12-26, based on mob `f2486b0e`. Only x86_64 is supported since then. "Confirmed" means reproduced with
the win32 cross compilers (compile and link only, not run on Windows).

## Fixed

- [x] `__declspec(thread)` was silently ignored, so variables were shared between
  threads. Fixed in `e31e3019`; test `164_declspec_thread`
  passes on x86_64, i386 and arm64 Windows CI.
- [x] `erf`, `erfc`, `remainder`, `remquo`, `fma`, `nearbyint` (with their `f` and
  `l` variants), `atan2l` and `copysignl` did not link. Test `165_math_c99`.
- [x] `GetSystemTimePreciseAsFileTime` was missing. Test `166_win32_time`. Programs
  using it need Windows 8 or later.
  [#67419](https://savannah.nongnu.org/bugs/?67419)

- Old defaults. Executables and DLLs require Windows 10 now (image header version 10.0,
  `_WIN32_WINNT` 0x0A00), have base addresses above 4 GB, and use ASLR, DEP
  (`dynamicbase`, `high-entropy-va`, `nxcompat`, `tsaware`). `-g` writes DWARF.
- The address of an undefined weak symbol was not NULL if the image was relocated, or
  its base address above 2 GB. Test: `169_win32_image`.

## Confirmed

Small:

- [ ] `#include <winnt.h>` without `windows.h` fails: `winnt.h:156: ';' expected
  (got 'WCHAR')`. Not checked whether other compilers accept this.
  [#65287](https://savannah.nongnu.org/bugs/?65287)
- [ ] ASLR/DEP flags are off by default.
  Workaround: `-Wl,-dynamicbase -Wl,-nxcompat`. Changing the default needs
  testing on Windows.

- [ ] `lldiv` is missing (noted in `tcc_libm.h`, not checked).

Medium:

- [ ] Missing headers: `commctrl.h`, `commdlg.h`, `shlobj.h`, `objbase.h`,
  `ole2.h`, `tlhelp32.h`, `psapi.h`, `mmsystem.h`, `wincrypt.h`, `winsvc.h`,
  `dbghelp.h`, `winhttp.h`, `wininet.h`.
- [ ] Only kernel32, user32, gdi32, msvcrt and ws2_32 have `.def` files.
  Workaround: `tcc -impdef some.dll`.
- [ ] PDB output needs the external tool `cv2pdb`.

Large:

- [ ] Support `ucrtbase.dll` (Windows 10 and later) as an alternative to `msvcrt.dll`.
  It has the C99 math functions, `lldiv` and a conforming `printf`. It is not a
  drop-in replacement: 303 of the 1317 names in `msvcrt.def` are missing, compared
  with the export list of mingw-w64:
  - the whole `printf`/`scanf` family, needs wrappers for `__stdio_common_v*`
  - `_iob`, use `__acrt_iob_func`
  - startup in `win32/lib/crt1.c`: `__getmainargs`, `__set_app_type`, `_XcptFilter`
  - `time`, `localtime`, `_stat`, ..., only as `_time64` etc.
  - `_setjmp`, `atexit`, `_environ`, `_fmode`

  `msvcrt` is hardcoded in `tccpe.c` and should stay the default, as older Windows
  versions do not have `ucrtbase.dll`. Suggested: an option that selects library,
  startup code and a header define together.

- [ ] COFF objects and libraries from MSVC/MinGW cannot be linked
  (documented in `win32/tcc-win32.txt`).
- [ ] No structured exception handling (`__try` / `__except`).

All platforms, but also affecting Windows:

- [ ] `_Complex` is not supported.
- [ ] No `threads.h` is provided.

## Reported on Savannah, not verified

Only the titles were read; some may already be fixed.

- [ ] [#61879](https://savannah.nongnu.org/bugs/?61879) Error when manipulating
  doubles in stack win64 (look at this first: possibly wrong results)
- [ ] [#66926](https://savannah.nongnu.org/bugs/?66926) `tcc -run` assumes the
  dynamic library is located in the current directory on Windows
- [ ] [#66372](https://savannah.nongnu.org/bugs/?66372) This app can't run on your PC
- [ ] [#64766](https://savannah.nongnu.org/bugs/?64766) fail to parse shell.c from
  sqlite source code on windows
- [ ] [#65443](https://savannah.nongnu.org/bugs/?65443) and
  [#63235](https://savannah.nongnu.org/bugs/?63235) busybox-w32 does not compile

## Not reproducible

- [#66596](https://savannah.nongnu.org/bugs/?66596) struct CONTEXT is missing Eax:
  compiles on i386 now.

## Not covered

- Savannah lists 98 bugs; only the titles of the newest 50 were seen.
- tinycc-devel: only thread subjects from July to December 2026 were skimmed.
