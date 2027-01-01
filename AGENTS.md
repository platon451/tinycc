# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

TinyCC (tcc) is a small, fast, one-pass C compiler with built-in preprocessor, assembler and linker. It can also run C directly (`tcc -run`) and be embedded as a library (`libtcc`). The main branch is `mob`.

## Commands

```sh
./configure                 # required first; writes config.mak / config.h (--help for options, --debug for -g)
make                        # tcc, libtcc.a, and libtcc1.a (runtime lib, compiled by the new tcc itself)
make test                   # everything (CI uses `make test -k`)
make help                   # further targets
```

Commits that change only documentation get `[skip ci]` in their message, so that no GitHub workflow runs. GitHub checks the last commit of a push, so don't push such a commit on top of unpushed code changes.

Windows uses `win32/build-tcc.bat` (`-t arm64` selects arm64; it is the default on an arm64 host) and `tests/test-win32.bat` (see `win32/tcc-win32.txt`). Out-of-tree builds work: run `/path/to/tinycc/configure` from another directory.

Tests:

```sh
make tests2.all             # all of tests/tests2 (main regression suite)
make tests2.37              # one test, by number
make tests2.37-             # just show its output, no comparison
make tests2.37+             # run it and regenerate its .expect file
make testspp.all            # preprocessor tests in tests/pp
make testspp.17             # one of them; a diff is printed but make still exits 0
make -C tests test3         # one target from TESTS in tests/Makefile (hello-run, libtest, abitest, btest, ...)
make sani-tests2.37         # any test target with ASan/UBSan; in-tree builds only
make tcov-tests2.37         # same with coverage, writes tcc_c.tcov (tests2.37 fails this way on arm64 macOS)
```

Run the uninstalled compiler from the build directory with explicit paths:

```sh
./tcc -B. -I./include -run file.c
```

Cross compilers: `make cross-x86_64-win32` and `make cross-arm64-win32` build `x86_64-win32-tcc` and `arm64-win32-tcc` and their libtcc1.a; `make cross` builds all of them. After changing shared code, `make -C tests cross-test` is a quick check that every target still compiles.

`win32/include/winapi` is generated from mingw-w64 by `win32/update-headers.py`: put changes into its `PATCHES`, not into the headers.

### Adding a test

Add `NN_name.c` and `NN_name.expect` to `tests/tests2/`; the Makefile picks them up by wildcard. Tests run with `-run` by default. Per-test flags, `NORUN`, custom commands (`T1`) and platform `SKIP`s are set in `tests/tests2/Makefile`. Tests using `-dt` (e.g. `60_errors_and_warnings.c`) hold many snippets in one file, each under `#elif defined test_xxx` and run separately; add compile-error cases there. By default `.expect` files are generated with the host C compiler, or with tcc itself for `-dt`/`-b` tests, so review those by hand.

## Architecture

The "Developer's guide" chapter of `tcc-doc.texi` documents the lexer, type encoding, symbol stacks, sections, value stack and backend interface. Read it before working on `tccgen.c` or a `*-gen.c`.

**There is no AST or IR.** `tccgen.c` pulls tokens from `tccpp.c` with `next()`, and parses, type-checks and emits machine code into the current section in a single pass. Expressions live only on the value stack (`vstack`/`vtop` of `SValue`), whose entries say where a value currently is (constant, register, stack slot, CPU flags, pending jump). `gv(rc)` materializes `vtop` in a register. Inline function bodies are saved as token strings and re-parsed when needed.

`nocode_wanted` in `tccgen.c` suppresses output while parsing continues (unevaluated operands, dead code, outside functions). Any new code generation path must respect it.

Supported targets: x86_64 (Linux, Windows) and arm64 (macOS, Windows). Other targets of upstream TinyCC were removed.

**Backends** are per CPU:
- `*-gen.c`: instruction selection and calling convention (`load`, `store`, `gfunc_call`, `gfunc_prolog`, `gen_opi`, ...)
- `*-link.c`: relocations and PLT/GOT
- `*-asm.c`: the CPU part of the assembler; `tccasm.c` is the generic part. `i386-asm.c` is the x86_64 one.

`tcc.h` includes the `-gen.c`/`-link.c` files (and some `-asm.c`) with `TARGET_DEFS_ONLY` defined to get target constants, so each has a definitions section at the top and code below it. The target is fixed at compile time by `TCC_TARGET_*` macros: each cross compiler is a separate binary.

**ELF is the internal object format on every platform.** `tccelf.c` manages sections, symbols and relocations, loads objects, archives and shared libraries, and writes ELF output. For executables and DLLs, `tccpe.c` (Windows) and `tccmacho.c` (macOS) convert those structures to the native format; `.o` files are ELF even there. `tccrun.c` instead relocates into memory for `-run` and `tcc_relocate()`, and handles backtraces. `tccdbg.c` emits stabs/DWARF.

**Runtime support**: `lib/` builds `libtcc1.a` (compiler helpers, atomics, alloca) plus separate objects for the bounds checker (`bcheck.c`, `-b`) and backtraces (`bt-*.c`, `-bt`). `include/tccdefs.h` holds the predefined macros and builtin declarations; it is converted to `tccdefs_.h` and compiled into tcc, and its line indentation is significant (see the comment at its top).

### Build model and state

- `libtcc.c` `#include`s all other `.c` files when `ONE_SOURCE` is 1, its default. The native `make` compiles separate objects; cross compilers use one source. Code must build both ways, so avoid clashing `static` names across files and use `ST_FUNC`/`ST_DATA` (declared in `tcc.h`) for symbols shared between files. Public API is `LIBTCCAPI` in `libtcc.h`; `PUB_FUNC` is for functions used by `tcc.c` only.
- Compiler state is in `TCCState`. Files that `#define USING_GLOBALS` (parser, preprocessor, code generators, assemblers) use the global `tcc_state`; others need a local `s1` in scope, since macros such as `text_section` and `tcc_error_noabort` expand to use it.
- `tcc_error()` does not return: it `longjmp`s back to `tcc_compile()`. It is only usable in `USING_GLOBALS` files; elsewhere (linker, output formats, driver) `tcc.h` deliberately breaks it, so use `tcc_error_noabort()` and return an error.
- Keywords, builtin names and helper function names are tokens declared in `tcctok.h` (and `*-tok.h` for assemblers).

## Coding conventions

**Keep all code as simple and short as possible.** Choose the smallest implementation that works, reuse existing functions, and leave out rarely needed features, options and diagnostics. This applies to all code: compiler, headers, runtime library, tests and scripts.

From `CodingStyle`:

- Match the surrounding code; some files indent by 2 spaces, most by 4. Do not reformat code you aren't changing.
- Use spaces, and remove tabs and trailing whitespace from lines you modify.
- Write C90 apart from the extensions already in use, which `CodingStyle` lists (`long long`, `inline`, `//` comments, unnamed struct/union fields, ...). tcc must also be able to compile itself.
- If relocation generation changed, also compile with tcc and link with gcc/clang; if the linker changed, compile with gcc/clang and link with tcc.
