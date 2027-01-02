# Windows 64-bit Support Code Quality Review

Scope: `tccpe.c` (2,192 lines), Win64 paths in `x86_64-gen.c` / `x86_64-link.c` / `arm64-gen.c` / `arm64-link.c`, `tccrun.c` (`_WIN32`/`_WIN64`), `lib/bt-exe.c`, `lib/bt-dll.c`, `lib/lib-arm64.c`, and `win32/lib/*.{c,S}` (14 files, ~630 lines).

## Overall Assessment

Windows 64-bit support (`x86_64-win32` and `arm64-win32`) is functional for typical C programs and `-run`, but **code quality is noticeably rougher than the core compiler**. Most issues fall into four buckets:
1. Unbounded stack buffers and missing I/O/bounds checks in `tccpe.c` and `lib/bt-dll.c`.
2. Subtle codegen/format bugs in TLS (`x86_64-gen.c`, `tccpe.c`), base relocations, and PE checksums.
3. Incomplete Win64 ABI/unwind/SEH/CRT conformance (especially when interoperating with MSVC/clang code or running GUI apps via `-run`).
4. Leftover 32-bit PE scaffolding, `#if 0` blocks, and dead `VT_LDOUBLE` code.

---

## 1. Critical & High-Severity Bugs

### 1.1 Stack buffer overflows
- **`tccpe.c:1377, 1388, 1417` (`pe_check_symbols`)**:
  `char buffer[200];` with unbounded `strcpy(buffer + 1, s)` and `sprintf(buffer, "IAT.%s", name)`. Any imported symbol longer than ~195 bytes overflows the stack. Use `snprintf()` or a dynamically sized buffer.
- **`tccpe.c:1294, 1323` (`pe_assign_addresses`)**:
  `struct section_info` has `char name[32];` (`tccpe.c:328`), populated by unbounded `strcpy(si->name, s->name);`. Any custom section name >= 32 bytes overwrites `si->sh_addr` and adjacent fields.
- **`lib/bt-dll.c:84-86` (`__bt_init_dll`)**:
  `char buf[100];` with `sprintf(buf, "Error: function '%s()' not found in executable. (Need -bt or -b for linking the exe.)", s);`.
  The fixed text alone is **83 bytes**; for `"__bound_delete_regions"` (22 bytes) the formatted message is **106 bytes** including NUL — guaranteed stack buffer overflow on error. Increase `buf` and use `snprintf()`.
- **`tccpe.c:548-551` (`pe_create_pdb`)**:
  `char buf[300];` with unbounded `strcpy(buf, exename)`. Also passes `exename` into `system("cv2pdb.exe \"%s\"")` without escaping embedded quotes or metacharacters.
- **`tccpe.c:1049-1050` (`pe_build_exports`)**:
  `char buf[260]; pstrcpy(buf, sizeof buf, pe->filename); strcpy(tcc_fileextension(buf), ".def");`. If `pe->filename` has no extension and length >= 256, `strcpy` writes past the end of `buf`.

### 1.2 x86_64 Win64 TLS encoding bugs (`x86_64-gen.c:308-316, 487-493`)
```c
r = get_reg(RC_INT);
gen_modrm_impl(0x8B, 0,  r, VT_SYM|VT_CONST, s2, 0);
o(0x03e0c148 | r << 16); /* shl 2,r */
o(0x4865), oad(0x250403 | r << 11, 11*PTR_SIZE); /* add gs:0x58,r */
gen_modrm_impl(0x8B, 1, r, r | VT_LVAL, 0, 0); /* mov (r),r */
orex(ll, r, op_reg_0, opcode), oad(0x80 | op_reg | r, 0);
greloca(cur_text_section, sym, ind - 4, R_X86_64_TPOFF32, c);
```
- **Broken for `r >= 8` (`r8`–`r15`)**:
  - `0x03e0c148 | r << 16` lacks `REX.B` and overflows `r` into the shift-count byte (`0x03`).
  - `0x4865` lacks `REX.R` for `r >= 8`, so it writes to `rax`–`rdi` instead of `r8`–`r15`.
  - `oad(0x80 | op_reg | r, 0)` doesn't mask `r & 7` (and doesn't emit a SIB byte if `r` were `RSP`).
- **Misleading comment**: `/* shl 2,r */` actually shifts by `3` (`0x03`, i.e., `* 8`), which is correct for 64-bit pointers.
- **Weak TLS ordering bug (`x86_64-gen.c:487-493`)**: `if (sv->sym->a.weak)` is checked *before* `VT_TLS`, emitting `movabs $sym, r` (`R_X86_64_64`) instead of TLS access.
- **Broken in `-run` mode**: `pe_build_tls()` is never called for `TCC_OUTPUT_MEMORY` (`tccpe.c:2174-2180`), so `__tls_index` is undefined when running `_Thread_local` code with `tcc -run` (affects both x86_64 and ARM64).

### 1.3 PE TLS directory bug for zero-initialized `.tbss` (`tccpe.c:1179-1185`)
```c
d->StartAddressOfRawData = s1->tls_start - data_section->sh_addr;
d->EndAddressOfRawData = s->sh_addr + s->data_offset - data_section->sh_addr;
...
d->SizeOfZeroFill = 0;
```
- `pe_assign_addresses()` (`1265-1266`) merges `sec_tbss` into `sec_tdata`, and line `1314` skips `SHT_NOBITS` sections from `si->sec` / `si->data_size`.
- Yet `pe_build_tls()` puts `.tbss` into `EndAddressOfRawData` and leaves `SizeOfZeroFill = 0`, so the raw TLS template range can run past the section's initialized file data instead of using `SizeOfZeroFill`.

### 1.4 `pe_build_reloc()` assumes sorted relocations and has UB (`tccpe.c:1100-1152`)
- Line `1117`: `offset = addr & 0xFFFFFFFF<<12;` — left-shifting a 32-bit `0xFFFFFFFF` by 12 overflows/is UB in C. Use `addr & ~(DWORD)0xFFF`.
- The block emitter only checks `if ((addr -= offset) < (1<<12))`, assuming relocations across merged sections are strictly ordered by ascending virtual address. Unsorted relocations (e.g., from interleaved object files, custom sections, or inline asm) emit duplicate/unsorted 4 KiB relocation blocks.

### 1.5 Unchecked DLL/resource parsing in `tccpe.c`
- **`read_mem()` (`1622-1626`)**: ignores `lseek()` errors and truncates file offsets to 32-bit `unsigned`.
- **`get_dllexports()` (`1656-1673`)**: advances past the optional header using `sizeof(IMAGE_OPTIONAL_HEADER64)` instead of `ih.SizeOfOptionalHeader`. Breaks on DLLs with non-standard optional header sizes.
- **`get_dllexports()` (`1689-1693`)**: `k = ied.NumberOfNames` is unchecked signed `int`; `k * sizeof *namep` can overflow on malformed DLLs. Also doesn't guard `addr == 0`.
- **`pe_load_res()` (`1746`)**: doesn't validate `sh[i].SizeOfRawData` before allocating/reading.

### 1.6 `pe_write()` ignores I/O errors and miscomputes PE checksums (`tccpe.c:442-467, 770-800`)
- Return values of `pe_fwrite()`, `fwrite()` (inside `pe_fpad()`), `fseek()`, and `fclose()` are ignored; a failed/disk-full write still returns `0`.
- `pe_fwrite()` folds 16-bit words (`*p++`) assuming every call starts at an even file offset. If any section has an odd `data_offset`, subsequent calls shift every word by 8 bits and produce a wrong `CheckSum`. (Also, line `798` writes `pe->sum` back via `pe_fwrite()`, needlessly updating `pe->sum` afterward.)

### 1.7 `pe_load_def()` parsing bugs & truncation (`tccpe.c:1800-1856`)
- `char dllname[80];` (`1812`) silently truncates DLL names longer than 79 chars (75 chars once `.dll` is appended).
- `get_token()` (`1800-1806`) splits only on whitespace/quotes, so:
  - `foo@12` without a space before `@` is not parsed as an ordinal.
  - `foo=bar` forwarders/aliases are kept as a literal symbol name `"foo=bar"`.
  - Trailing keywords like `DATA` or `PRIVATE` are ignored.

### 1.8 `pe_check_symbols()` edge cases (`tccpe.c:1406-1457`)
- `if (type == STT_FUNC || (type == STT_NOTYPE && 0 == _imp_))` treats any untyped external data symbol (e.g., from assembly) as a function and generates a jump thunk instead of diagnosing `missing __declspec(dllimport)`.
- `is->iat_index` is reused with two incompatible meanings (a fresh `IAT.%s` symbol index for `STT_FUNC` vs. a linked list head of user symbols for `STT_OBJECT`).

---

## 2. Win64 ABI, Unwinding, SEH & Runtime Issues

### 2.1 Incomplete PE unwind tables (`.pdata`)
- **x86_64 (`tccpe.c:1930-1988`)**: emits a single shared `UNWIND_INFO` with `SizeOfProlog = 4` (`push rbp; mov rbp, rsp`) and `UWOP_SET_FPREG` + `UWOP_PUSH_NONVOL rbp`. It does **not** cover the `sub rsp, imm32` (7 bytes) or the `__chkstk` call sequence (11 bytes) in `x86_64-gen.c:1046-1056`. Unwinding inside prologs or large frames (`>= 4096`) is inaccurate.
- **ARM64 (`tccpe.c:1906-1928`)**: emits packed unwind data (`Flag = 2, CR = 3, FrameSize = 14` for 224 bytes). This only describes the initial `stp x29, x30, [sp, #-224]! ; mov x29, sp` frame, not subsequent dynamic `sub sp, sp, #diff` / `alloca` adjustments, and `tccpe.c:1919` would loop infinitely if `end - start` were ever not a multiple of 4.
- **`tccrun.c:509-513` (`win64_add_function_table`)**: ignores the `BOOLEAN` return value of `RtlAddFunctionTable()`.

### 2.2 MSVC-incompatible x86_64 `__chkstk` (`win32/lib/chkstk.S:27-48`)
- TCC's x86_64 `__chkstk` sets up `rbp`, alters `rsp`, clobbers `rax`, and returns via `jmp *8(%rax)`.
- MSVC/clang/mingw `__chkstk` preserves `rax` and `rsp` and only probes pages. Any foreign object file linked against TCC's `libtcc1.a` that calls `__chkstk` will crash.

### 2.3 First-chance exception handler hijacking (`tccrun.c:1347-1348`)
- `AddVectoredExceptionHandler(1, cpu_exception_handler);` registers a **priority-1 first-chance** handler for the entire process when `-bt`/`-b` is active, intercepting exceptions before C++/SEH `__try/__except` handlers and never uninstalling it in `tcc_run_free()`.

### 2.4 Backtracer cannot cross non-FP frames (`tccrun.c:1358-1396`)
- `rt_get_caller_pc()` walks `rbp`/`x29` chains directly (`fp = ((addr_t *)fp)[0]`), which fails through Windows system DLL or MSVC/clang frames compiled without frame pointers, even though `RtlVirtualUnwind()` is available on Win64.

### 2.5 CRT startup bugs & inconsistencies (`win32/lib/crt1.c`, `wincrt1.c`)
- **`wincrt1.c:48-54` (`go_winmain`)**: finds `szCmd` using `_tcsstr(GetCommandLine(), arg1)`. If `argv[1]` appears as a substring of the executable path (`argv[0]`), `lpCmdLine` points into the middle of the exe path!
- **`wincrt1.c:76-88` (`_runtwinmain`)**:
  - For non-UNICODE `tcc -run`, `__tgetmainargs()` is never called, so `_tenviron` is `NULL` when passed to `run_ctors()`.
  - Does not call `fflush(stdout); fflush(stderr);` or `__run_on_exit(ret);` (unlike `crt1.c:113-116`).
- **`crt1.c:92-118` (`_runtmain`)**: for non-UNICODE x86_64 `tcc -run`, `__tgetmainargs()` is skipped, leaving `_tenviron` `NULL` in `run_ctors()`.
- **`win32/lib/crtinit.c:16, 23`**: uses `int i` for array indexing (minor; `size_t` or pointer iteration is cleaner).
- **`win32/lib/wincrt1.c:52`**: leaks `_tcsdup(__T(""))` (minor, once per process).

### 2.6 `getopt.c` & `dirent.c` edge cases
- **`win32/lib/getopt.c:34-42`**: for `--=foo`, `n = strcspn(a, "=")` is `0`, so `strncmp(a, lo[i].name, 0)` matches **every** long option (reporting "ambiguous" or silently picking option 0 if only one exists).
- **`win32/lib/getopt.c:9, 128-136`**: `only` is a non-reentrant global toggled inside `getopt_long_only()`.
- **`win32/lib/dirent.c:51-56`**: ignores `_findclose()` return value and doesn't guard `d == NULL`.

### 2.7 Legacy `msvcrt.dll` vs. UCRT
- `tccpe.c:2059` hardcodes `msvcrt` as the default C runtime. On ARM64 Windows, `msvcrt.dll` lacks symbols like `_environ`, `_getpid`, `_sleep`, requiring shims in `win32/lib/winex.c` and `win32/lib/mingwex.c` (and `winex.c:9-20` returns a pointer to a function-local `static char **p` refreshed on every call, which is not thread-safe).

---

## 3. Code-Size Reduction & Cleanup Opportunities

### 3.1 Leftover 32-bit PE scaffolding in `tccpe.c`
- `ADDR3264` (`55`), `PE_MAGIC`, `PE_IMAGE_REL` macros exist only for 64-bit now.
- `IMAGE_OPTIONAL_HEADER32` alias (`146`) and `ih.Machine == 0x014C || ih.Machine == 0x01C0` branch in `get_dllexports()` (`1657-1664`).
- `0x00E0 + (PTR_SIZE-4)*4` (`602`) should just be `sizeof(IMAGE_OPTIONAL_HEADER64)`.
- `#define PE_STDSYM(n,s) n` (`1992`) and `strchr(start_symbol, '@')` (`2031`) are unused 32-bit stdcall `@N` remnants.

### 3.2 Dead `#if 0` / `#if 1` blocks in `tccpe.c`
- `#if 0`: lines `312-324` (`pe_sec_flags`), `506-514` (`.file` coffsym), `1016-1019` (debug print), `1329-1353` (section dump), `1780-1787` (`trimback`).
- Always-on `#if 1`: lines `516-540`, `1047-1059`.

### 3.3 Dead `VT_LDOUBLE` code on Win64
- Both `x86_64-win32` and `arm64-win32` define `TCC_USING_DOUBLE_FOR_LDOUBLE 1` (`tcc.h:212-214`), rewriting every `long double` to `VT_DOUBLE | VT_LONG` (`tccgen.c:4957-4960, 5746-5748`).
- `x86_64-gen.c:855-859` (Win64 `gfunc_call` `VT_LDOUBLE` path) is dead code.
- `lib/lib-arm64.c` (678 lines, linked into `arm64-win32-libtcc1.a` via `lib/Makefile:36,57`) is completely dead 128-bit soft-float code.

### 3.4 Duplication & minor cleanups
- **`win32/lib/crt1.c` vs `win32/lib/wincrt1.c`**: duplicate `_controlfp`, `catch_sig`, `_startupinfo`, and `__tgetmainargs` declarations/glue.
- **`tccpe.c:707-720`**: `IMAGE_DIRECTORY_ENTRY_IMPORT`, `IAT`, `EXPORT`, and `TLS` are set inside the `for (i = 0; i < pe->sec_count; ++i)` loop on every iteration instead of once outside the loop.
- **`tccpe.c:1428-1435`**: hardcodes ARM64 thunk hex opcodes (`0x90000010`, `0xf9400210`, `0xd61f0200`) instead of `ARM64_*` macros.
- **`tccpe.c:725`**: `snprintf((char*)psh->Name, 8, "/%d", ...)` truncates at 7 digits + NUL even though COFF section names don't require NUL termination when 8 bytes long.
- **`tccpe.c:1437-1441`**: x86_64 import thunk allocates 8 bytes for a 6-byte `jmp [rip+disp32]`, leaving 2 trailing `0x00` bytes (unreachable, though `int3`/`nop` padding would be cleaner for disassemblers).
- **`lib/bt-dll.c:58-66`**: ARM64 redirect stubs emit hardcoded opcodes and an absolute `.quad` per symbol (causing extra base relocations in every DLL with `-bt`/`-b`); `adrp`/`ldr`/`br` avoids the `.quad` and relocations.

---

## 4. Performance, Behavior & Architectural Limitations

- **O(n²) linking in `tccpe.c`**:
  - `pe_add_import()` (`828, 838`) linearly scans both `pe->imp_info` and `p->symbols` via `dynarray_assoc()` for every imported symbol.
  - `pe_assign_addresses()` (`1250-1255`) uses insertion sort on `sec_order`.
  - Both degrade noticeably when linking large Win32 programs with thousands of imports/sections.
- **Sidecar `.def` file always created (`tccpe.c:1047-1059`)**:
  Whenever an EXE or DLL has any exported symbol (including `-rdynamic`), TCC tries to create `<output>.def` next to the output file and emits an error if the directory is read-only.
- **Hardcoded `SUBSYS_VER 0x0602` (`tccpe.c:51-53`)**:
  Comment notes Windows rejects images with subsystem version >= 6.3, likely due to missing `IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG` (CFG / security cookie / modern loader metadata).
- **Minimal export directory (`tccpe.c:988-1084`)**:
  No support for duplicate/alias exports, export forwarding, or ordinal-only exports.
- **COFF debug symbols (`tccpe.c:492-542`)**:
  `pe_add_coffsym()` only emits `STB_GLOBAL` symbols, truncates `n_value` to 32 bits, doesn't map `SHN_ABS` to `-1`, and PDB generation relies on shelling out to external `cv2pdb.exe`.
- **Header footprint**:
  The `win32/include/winapi/` tree generated by `win32/update-headers.py` still dominates the repo's header line count (~2× upstream `origin/mob` even after recent trimming).

---

## 5. Recommended Priority Order

1. **Fix stack buffer overflows**: `lib/bt-dll.c:85`, `tccpe.c:1294,1323,1377,1388,1417,1049-1050,548-551`.
2. **Fix x86_64 Win64 TLS encoding & weak/TLS ordering**: `x86_64-gen.c:308-316, 487-493`.
3. **Fix `pe_build_tls()` `.tbss` / `SizeOfZeroFill` handling** and `tcc -run` TLS support.
4. **Fix `pe_build_reloc()` UB and unsorted-reloc assumption**: `tccpe.c:1100-1152`.
5. **Fix `get_dllexports()` (`SizeOfOptionalHeader`, overflow check) and `pe_write()` I/O error checks & checksum alignment**.
6. **Fix `wincrt1.c` / `crt1.c` `_runt*main` (`_tenviron`, `fflush`, `__run_on_exit`) and `arg1` substring bug**.
7. **Remove dead code**: `lib/lib-arm64.c`, `x86_64-gen.c:855-859`, `#if 0` blocks, and 32-bit PE leftovers in `tccpe.c`.
8. **Improve Win64 interop**: MSVC-compatible `__chkstk`, accurate `.pdata`/unwind info, non-intrusive exception handling, and `RtlVirtualUnwind`-based backtraces.
