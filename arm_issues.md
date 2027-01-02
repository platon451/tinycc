# ARM64 macOS Code Review

Scope: `lib/lib-arm64.c`, `arm64-gen.c`, `arm64-link.c`, `tccmacho.c`, and macOS hooks in `tccrun.c`.

## 1. Biggest code-size reductions (~800+ lines)

### 1.1 Remove dead 128-bit `long double` soft-float code (~700+ lines)
- `tcc.h:172-176` restricts ARM64 to `TCC_TARGET_MACHO` and `TCC_TARGET_PE`, and `tcc.h:212-214` sets `TCC_USING_DOUBLE_FOR_LDOUBLE 1` for both.
- `tccgen.c:4957-4960` and `tccgen.c:5746-5748` rewrite every `long double` type and literal to `VT_DOUBLE | VT_LONG`, so `VT_LDOUBLE` is unreachable on ARM64 in this fork.
- `lib/lib-arm64.c` (all **678 lines**) consists solely of `__*tf2` / `__*tf3` / `__float*tf` / `__fix*tf` helpers, none of which can ever be called (and its `u128_t` union embedding `long double` doesn't even match the 8-byte ABI on macOS/Windows).
- `arm64-gen.c`: `VT_LDOUBLE` branches at lines `284`, `608`, `914`, `1865-1872`, `1881-1909`, `1970`, `1999`, `2028-2043` (and unused `TOK___*tf*` entries in `tcctok.h:269-291` if no other target uses them) can also be removed.

### 1.2 Remove dead constants, fields, and `#if` branches in `tccmacho.c` (~40–50 lines)
- Unused x86 / 32-bit / endian-swapped Mach-O macros (x86_64 macOS is dropped):
  `CPU_SUBTYPE_LIB64` (`42`), `CPU_SUBTYPE_X86_ALL` (`43`), `CPU_TYPE_X86` (`48`), `CPU_TYPE_X86_64` (`49`), `MH_MAGIC` (`87`), `MH_CIGAM` (`88`), `MH_CIGAM_64` (`90`).
- Obsolete dyld bind-opcode macros replaced by chained fixups:
  `BIND_OPCODE_*` (`330-335`), `BIND_SYMBOL_FLAGS_WEAK_IMPORT` (`337`), `BIND_TYPE_POINTER` (`339`), `BIND_SPECIAL_DYLIB_FLAT_LOOKUP` (`340`; also duplicates the enum at line `190`), `EXPORT_SYMBOL_FLAGS_KIND_ABSOLUTE` (`343`).
- Unused enum/field/calls:
  `sk_uw_info` (`361`, `961`), `mo->sk_to_sect[].machosect` (`408`; written at `1434` and never read), dead `get_segment()` call (`1573`), and the `#else` branch of `#if 1` (`1645-1653`).

### 1.3 Reuse existing helpers & deduplicate logic (~60–80 lines)
- `uleb128_size` / `write_uleb128` (`tccmacho.c:487-507`) duplicate `dwarf_uleb128_size` / `dwarf_uleb128` in `tccdbg.c:721,748`. Expose those as `ST_FUNC` and reuse them.
- `macho_tbd_soname` (`tccmacho.c:1867-1881`) and `macho_load_tbd` (`tccmacho.c:1884-1922`) duplicate the `install-name:` parsing logic.
- `bind_rebase_import` (`tccmacho.c:1683-1720`): `bind` and `rebase` branches repeat the same `page_start[j]` / `last` / `last_o` / `next = (cur_o - last_o) / 4` chaining logic (and `next`/`bind` sit in identical bit positions in both structs). Factor the chain linking out once before the `if`.
- `add_section` (`tccmacho.c:453-467`): pass the segment index instead of `&_seg`, removing the caller fixup `mo->lc[mo->seg2lc[mo->segment[sk]]] = (struct load_command*)seg;` (`1433`).
- `arm64-gen.c:480-507` (macOS TLS): `arm64_sym()` duplicates `addend` handling instead of sharing the immediate-`add` path at lines `529-539`.

## 2. Real bugs & fragility

### 2.1 [CRITICAL] Unswapped `fh.nfat_arch` (`tccmacho.c:1946-1948`)
```c
if (fh.magic == FAT_MAGIC || fh.magic == FAT_CIGAM) {
    struct fat_arch *fa = load_data(fd, sizeof(fh),
                                    fh.nfat_arch * sizeof(*fa));
    swap = fh.magic == FAT_CIGAM;
```
`swap` is assigned *after* `fh.nfat_arch` is used. On little-endian ARM64 macOS, universal Mach-O binaries are big-endian (`FAT_CIGAM`), so `fh.nfat_arch` is byte-swapped (e.g. `2` → `0x02000000`), causing a huge bogus allocation in `load_data()`. Move the `swap` assignment above `load_data()` and use `SWAP(fh.nfat_arch)`.

### 2.2 Hardcoded `4096` header space (`tccmacho.c:1382, 1408, 1410`)
If load commands (`sizeof(mach_header_64) + sizeofcmds`) exceed 4096 bytes (many `-l` dylibs or `-rpath` entries), `macho_write()` writes past byte 4096 and corrupts the start of `__text`. Compute `sizeofcmds` first and round up to a page boundary.

### 2.3 Potential NULL dereference (`tccmacho.c:1458-1459`)
```c
if (al > 4096)
  tcc_warning("alignment > 4096"), sec->align = 12, al = 4096;
```
Guard `sec->align = 12` with `if (sec)` (as done on lines `1455`, `1462`, `1478`, `1481`).

### 2.4 Unquoted filename passed to `system()` (`tccmacho.c:1815-1816`)
```c
snprintf(command, sizeof(command), "codesign -f -s - %s", filename);
```
Breaks on paths containing spaces or shell metacharacters.

### 2.5 Unchecked `dlopen()` (`tccmacho.c:1843-1845`)
`dlsym(xcs, "xcselect_host_sdk_path")` is called without checking if `xcs` is `NULL` (and `xcs` is never `dlclose()`d).

### 2.6 Wrong relocation name (`tccmacho.c:541, 549`)
`tcc_macho_add_destructor()` emits `R_AARCH64_LDST8_ABS_LO12_NC` on `add x0, x0, #off` / `add x2, x2, #off`. It only works because `arm64-link.c:260-261` shares the case with `R_AARCH64_ADD_ABS_LO12_NC`. Use `R_AARCH64_ADD_ABS_LO12_NC` (and `ARM64_*` macros instead of raw hex opcodes here and at `719-727`).

### 2.7 Unnecessary `__mh_execute_header` in dylibs (`tccmacho.c:516-521`)
`tcc_macho_add_destructor()` adds `__mh_execute_header` unconditionally *before* checking whether `.fini_array` is empty (and even when building a dylib). Check `.fini_array` first and return early.

## 3. Other improvements worth considering

- **Apple ARM64 stack-packing ABI mismatch (`arm64-gen.c:919-921, 969-970, 1151`)**: `arm64_pcs_aux()` uses Linux AAPCS64 rules (every scalar on the stack takes an 8-byte slot). On Darwin ARM64, *named* (non-variadic) stack arguments smaller than 8 bytes (`char`, `short`, `int`, `float`) are packed to their natural alignment and size; only variadic arguments are padded to 8 bytes. This can misalign calls to/from clang-compiled functions with >8 integer or >8 float arguments containing narrow types.
- **O(n²) `tcc_realloc(..., n + 1)` in `tccmacho.c`**: in `add_lc`, `add_segment`, `bind_rebase_add`, `create_tlv`, `check_relocs`, `create_trie`, `create_seq`, `export_trie`. Growing geometrically (or reusing `dynarray_add`) speeds up linking large programs.
- **Unaligned/endian-dependent cast (`tccmacho.c:1711`)**: `bind_rebase_import()` uses `*(uint64_t *)(s->data + r_offset)` instead of `read64le()`.
- **Redundant save/restore (`arm64-gen.c:484-499`, macOS TLS)**: when `r == 0`, it saves `x0`, copies the returned `x0` into `x30`, restores old `x0`, then overwrites `x0` with `x30` again. Also, if `r == 30 && addend != 0`, line `501` clobbers `x16` right after line `493` restored it (harmless since `x16` is reserved, but inconsistent with saving/restoring `x16`/`x17`).
- **Error handling (`tccmacho.c:31`)**: `tccmacho.c` overrides `_tcc_error` so errors abort via `exit(1)` instead of returning cleanly through `tcc_error_noabort()` (as `libtcc` expects).
