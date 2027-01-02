# Windows issues in tcc

State of 2026-12-26, based on mob `f2486b0e`. Since then x86_64 and arm64 (`arm64-win32`) are supported;
arm64 passes the tests in CI on Windows 11. "Confirmed" means reproduced with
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

- Old defaults. Executables and DLLs require Windows 10 now (OS version 10.0 in the
  image header, `_WIN32_WINNT` 0x0A00; the subsystem version is 6.2, because Windows
  rejects our images with 0xC000007B from 6.3 on), have base addresses above 4 GB, and use ASLR, DEP
  (`dynamicbase`, `high-entropy-va`, `nxcompat`, `tsaware`). `-g` writes DWARF.
- The address of an undefined weak symbol was not NULL if the image was relocated, or
  its base address above 2 GB. Test: `169_win32_image`.
- `opendir`, `readdir`, `closedir` and `rewinddir` did not link, nor did
  `_ftelli64`. Test `186_win32_dirent`. `unistd.h` declares `getpid` now.
- A program which does `#define __attribute__(x)` silently lost `__declspec`,
  e.g. `dllimport`. Test `184_win32_setjmp`.
- SQLite 3.50.4 with its shell compiles and links.
  [#64766](https://savannah.nongnu.org/bugs/?64766)
- `-Wl,--start-group` was not supported. Test `187_link_group`.
- `ntdef.h` (small, our own), `ntsecapi.h`, `security.h`, `winioctl.h` and
  `secur32.def` were missing.
- `tcc -run` did not search the `-L` directories for a DLL named in a `.def`
  file. Test `188_run_dll`. Probably
  [#66926](https://savannah.nongnu.org/bugs/?66926), whose text was not readable.
- `lldiv` did not link. Test `186_win32_dirent`.

- `wincrypt.h`, `winsvc.h`, `mmsystem.h`, `winhttp.h`, `dbghelp.h` and the import
  lists for `crypt32`, `dbghelp`, `winhttp` and `winmm` were missing.

- `unsigned int _CRT_fmode = _O_BINARY;` was ignored, so busybox wrote CR LF.
  Test `189_crt_fmode`.
- Run on Windows, both built with tcc: SQLite 3.50.4 gives the same output as
  built with cl, and the busybox-w32 testsuite the same result as with gcc.

## Confirmed

Medium:

- [ ] `wininet.h` is missing; it does not go together with `winhttp.h` when the
  headers are generated.
- [ ] Not every system DLL has a `.def` file.
  Workaround: `tcc -impdef some.dll`.
- [ ] PDB output needs the external tool `cv2pdb`.
- [ ] `int _fmode = _O_BINARY;` (mingw-w64 style) is ignored;
  `unsigned int _CRT_fmode` works.
- [ ] `advapi32` and `shell32` are not linked by default as MinGW does, so
  programs have to name them.

Large:

- [ ] COFF objects and libraries from MSVC/MinGW cannot be linked
  (documented in `win32/tcc-win32.txt`).
- [ ] No structured exception handling (`__try` / `__except`).
- [ ] arm64: no arm64EC or arm64X.
- [ ] arm64: `__rdtsc`, `_umul128`, `_mul128`, `_inp` and `_outp` are x86 only.

All platforms, but also affecting Windows:

- [ ] `_Complex` is not supported.
- [ ] No `threads.h` is provided.

## Reported on Savannah, not verified

Only the titles were read; some may already be fixed.

- [ ] [#65443](https://savannah.nongnu.org/bugs/?65443) and
  [#63235](https://savannah.nongnu.org/bugs/?63235) busybox-w32 does not compile.
  The `minimal` build of a fork builds with tcc with
  `CONFIG_EXTRA_LDLIBS="advapi32 shell32 userenv user32 secur32"`,
  `SKIP_STRIP=y`, resources disabled, and `shellapi.h`, `winioctl.h` and
  `bcrypt.h` included by hand, because our `windows.h` is always lean.

## Not reproducible

- [#61879](https://savannah.nongnu.org/bugs/?61879) Error when manipulating doubles
  in stack win64: only the title could be read. Doubles as stack arguments, variadic
  arguments and structs work (test `185_double_stack`).
- [#66596](https://savannah.nongnu.org/bugs/?66596) struct CONTEXT is missing Eax:
  compiles on i386 now.

## Decided against

- `ole2.h` and the other COM and OLE headers: with them the Windows headers grow
  from 3 to 5 MB. `shlobj.h` and `objbase.h` are short versions with the folder
  functions and `CoTaskMemFree` etc., as libuv and libevent need.
- `#include <winnt.h>` without `windows.h` fails: not a tcc bug. In mingw-w64 too,
  `winnt.h` uses `CONST`, which only `minwindef.h` defines.
  [#65287](https://savannah.nongnu.org/bugs/?65287)
- [#66372](https://savannah.nongnu.org/bugs/?66372) This app can't run on your PC:
  ignored, the text of the report was not readable.
- `ucrtbase.dll` instead of `msvcrt.dll`: tcc keeps using `msvcrt`. 303 of the 1317
  names in `msvcrt.def` are missing in `ucrtbase`, among them the whole `printf` and
  `scanf` family, `_iob`, `__getmainargs`, `time` and `_setjmp`.

## Not covered

- Savannah lists 98 bugs; only the titles of the newest 50 were seen.
- tinycc-devel: only thread subjects from July to December 2026 were skimmed.
