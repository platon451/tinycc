# Windows 64-bit Support: Review Status

Status of the code quality review of `tccpe.c`, the Win64 parts of the code
generators and `tccrun.c`, `lib/bt-*.c` and `win32/lib`. Nothing is left that
is planned to be changed; the last section lists known limitations.

## Fixed

- Buffer overflows in `tccpe.c` and `lib/bt-dll.c`.
- x86_64 TLS access with `r8`-`r15`, and to weak variables.
- `pe_build_reloc()`: unsorted relocations and undefined shift.
- Parsing of DLLs, resources and `.def` files; I/O errors and the checksum in
  `pe_write()`.
- `pe_check_symbols()`: with `__imp_foo` and the function `foo` in one program,
  `__imp_foo` was lost ("unresolved reference") if it came first.
- COFF symbols: absolute symbols get section number -1.
- x86_64 `__chkstk` only probes the stack, as with MSVC. It modifies only `r10` and
  `r11`, which the x64 ABI allows, and as a leaf function needs no unwind data.
  Objects with frames `>= 4096` from an older tcc must be recompiled.
- The exception handler for `-bt`/`-b` ignores software exceptions (C++,
  `OutputDebugString()`, thread names), and is removed when the last state with
  backtrace is freed.
- Backtraces after an exception use `RtlVirtualUnwind()`, so they get through
  system DLLs, which keep no frame pointers. Test `202_win32_backtrace`.
- CRT startup: environment, flushing, exit functions and the `WinMain` command line.
  The common parts of `crt1.c` and `wincrt1.c` are in `crtexe.c`.
- `getopt_long()` with `--=foo`, `closedir(NULL)`.
- Dead code: 32-bit PE, `#if 0` blocks, `VT_LDOUBLE` on Win64, `lib-arm64.c`.

## Not a bug, keep as is

- `.tbss` is part of the TLS template and `SizeOfZeroFill` is 0. Windows did not zero
  these bytes when this was tried (reverted in 1d6c781a). The template may run past
  the file data, since the loader zero-fills the section up to its `VirtualSize`.
- Thread-local variables with `-run` give an error message on all platforms.
- An untyped undefined symbol is taken as a function: symbols from assembler often
  have no type, so there is nothing to diagnose.
- Unwind data: dynamic `sub sp` needs no description, since `rbp`/`x29` is the frame
  register. Only faults within the first two instructions or the epilog are
  inaccurate, on arm64.
- Linear search of imports and insertion sort of sections: linking 10000 imports takes
  25 ms.
- `getopt_long_only()` is not reentrant; nor is `getopt()` by its interface.
- `__p__environ()` on arm64 stores the same value on each call.
- `<output>.def` is written whenever something is exported, as in upstream tcc.
- The arm64 stubs in `bt-dll.c` need one base relocation each, only with `-bt`/`-b`.
- `msvcrt.dll` instead of UCRT: see "Decided against" in `WINDOWS-ISSUES.md`.

## Known limitations

- The exception handler for `-bt`/`-b` is still called before `__try`/`__except`
  of other code, for example in DLLs. Hardware exceptions which such code would
  handle end the program.
- Backtraces without an exception (`tcc_backtrace()`, bounds checker) follow the frame
  pointers, so they can stop at a system DLL.
- `SUBSYS_VER` is 6.2: Windows rejects our images from 6.3 on, probably because of the
  missing load config directory.
- Exports: no aliases, forwarding or export by ordinal only.
- COFF symbols are only written for global symbols, and PDB files need `cv2pdb.exe`.
