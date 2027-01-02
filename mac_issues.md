# `win-arm64` Branch Review (`ab8057ce..71a81de3`)

Notes from reviewing `win-arm64` against `ab8057ce` (23 commits). `71a81de3` is an ancestor of `mob`, so the state on `mob` is noted for each item.

## Medium

### 1. Windows ARM64 variadic 9–16 byte struct ABI & `va_arg` frame-pointer bug (`arm64-gen.c:835-846, 919-924, 1386-1391`)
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
This compares `ap` against the current function's `x29 + 216` (the `x7` save slot in the variadic prolog) to skip `x7` and jump to `x29 + 224` when reading a 9–16 byte struct.
- **Pure TCC failure:** If a variadic function passes its `va_list` to a helper function (`void vhelper(va_list ap)`), `x29` in `vhelper` is the helper's frame pointer, not the variadic caller's. When a 9–16 byte struct was the 8th register-sized argument (so TCC placed it on the stack at `caller_x29 + 224` while `ap` points to `caller_x29 + 216`), the check does not trigger and `va_arg` reads 8 bytes of garbage from `x7` plus the first half of the struct.
- **MSVC interop failure:** Under the Microsoft ARM64 ABI, variadic calls lay out all arguments (named and unnamed) on an imaginary contiguous stack whose first 64 bytes go into `x0`–`x7`. A 9–16 byte struct starting at `x7` is split across `x7` and `[sp]`, and `va_arg` reads it contiguously without skipping `x7`. `arm64_pcs_aux` places it whole on the stack instead, so such calls between TCC and MSVC are ABI-incompatible.
- **Clang** is not a reference here: its `va_arg` expects the split, but its callers pass the struct whole on the stack (seen with Apple clang 21; LLVM issue #231215, fix in PR #234836).

Fix: split the struct in `arm64_pcs_aux()` and `gfunc_call()`, and remove the special case from `gen_va_arg()`.
*(Fixed on `mob` in `5bc11077`, test `203_va_arg_struct`.)*

### 2. Infinite loop in `pe_add_unwind_data()` if `end - start` is not a multiple of 4 (`tccpe.c:1923-1931`)
```c
for (; start < end; start += n * 4) {
    n = umin((end - start) / 4, 0x7ff);
```
If `end - start` has 1–3 trailing bytes (e.g., from inline assembly emitting unaligned bytes at the end of a function), `(end - start) / 4` becomes `0`, causing `start += 0` to loop infinitely while allocating `.pdata` entries until OOM.
*(Already fixed on `mob` in `03735b81`.)*

### 3. Missing bounds and overflow checks in `pe_load_res()` (`tccpe.c:1739-1767`)
- `sh[i].SizeOfRawData` and `sh[i].PointerToRawData` are not validated against the file size before calling `section_add()` / `read_mem()`, so a malformed `.res` COFF file can trigger an allocation of up to 4 GB per section. *(File-size validation was added on `mob` in `cb1738ca`.)*
- Line 1765: `rel.offset + 4 > sh->SizeOfRawData` wraps around 32-bit `DWORD` when `rel.offset >= 0xFFFFFFFC`, bypassing the check and causing an out-of-bounds write in `add32le(rsrc_section->data + rel.offset, ...)`. Check `rel.offset > sh->SizeOfRawData || sh->SizeOfRawData - rel.offset < 4` instead. *(Fixed on `mob` in `a4a4db04`.)*

## Low

### 4. `getopt_long_only()` / `getopt_long()` match every option on empty name (`win32/lib/getopt.c:34-42`)
When an argument is `--=foo` (or `-=foo` under the newly added `getopt_long_only()`), `n = strcspn(a, "=")` is `0`, so `!strncmp(a, lo[i].name, 0)` matches every entry in `lo` (reporting "ambiguous option", or silently selecting `lo[0]` if there is only one long option).
*(Already fixed on `mob` in `ef64abfb`.)*

### 5. `R_AARCH64_ADR_PREL_PG_HI21` uses `val < 4096` to detect undefined weak symbols (`arm64-link.c:250-253`)
- For an undefined weak symbol with an addend `>= 4096` (e.g., `&weak_arr[2000]`), `val >= 4096` bypasses the check and fails with `R_AARCH64_ADR_PREL_PG_HI21 relocation failed` (since `val` is > 4 GB from `addr` on Win64).
- For a PE image with `imagebase == 0` and a section alignment below 4096 (e.g., `-Wl,-subsystem=efiapp -Wl,-section-alignment=200`), a defined symbol at `< 4096` has its PC-relative `adrp` rewritten to an absolute `mov x(r), #0`, breaking relocation if loaded at a non-zero base. With the default alignment sections start at `0x1000`, so this does not happen.

Checking for a symbol value of 0 (`val == rel->r_addend`) avoids both cases. The `mov` must then also load the page bits of the addend (`val & 0xf000`), since the following `add` only has the low 12 bits. Addends `>= 65536` still give the error.
*(Fixed on `mob` in `e6dd187c`, test `169_win32_image`.)*

### 6. Inconsistent `_tenviron` initialization in `_runtmain()` (`win32/lib/crt1.c:95-98`)
Changing `#if defined UNICODE` to `#if defined UNICODE || defined __aarch64__` initializes `_tenviron` for `arm64-win32` `-run` but leaves non-UNICODE `x86_64-win32` `-run` without this call, so `_tenviron` may be `NULL`. Not checked on Windows: `tcc.exe` in the same process may already have set it in `msvcrt.dll`.
*(Already fixed on `mob` in `ef64abfb`.)*
