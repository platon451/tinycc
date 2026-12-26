# Performance analysis

Measured 2026-12-26 at `63ed8344` on an arm64 Mac (10 cores), tcc built with
clang -O2. "Measured" items have numbers from that machine only. Other platforms
were judged from the source and from cross compiled code, not timed.

## Baseline

| Task | Time |
|---|---|
| `tcc -c tcc.c` | 19 ms (clang -O0: 185 ms) |
| `tcc -g -c tcc.c` | 21 ms |
| `tcc -b -c tcc.c` | 22 ms |
| 40000 small functions, 3.3 MB, `-c` | 37 ms |
| same with `-g` | 78 ms |

Run time of generated code in ms, less is better:

| Kernel | tcc | clang -O0 | clang -O2 | tcc -b |
|---|---|---|---|---|
| int array sum | 24 | 20 | 2 | 168 |
| double dot product | 32 | 28 | 18 | 1487 |
| fib (calls) | 16 | 17 | 1 | 17 |
| struct array | 20 | 17 | 2 | 379 |
| division by constants | 20 | 20 | 4 | 20 |
| 12 case switch | 52 | 21 | 8 | 51 |

## Recommended, best value first

1. **DWARF strings are quadratic (`dwarf_string()` in `tccdbg.c`), all platforms.**
   The hash table has a fixed number of buckets. 4x the functions cost 7x the extra
   `-g` time (5.6 -> 41 ms); the function takes 31% of the profile. Fix: grow the
   table and store the full hash to avoid the `memcmp`. Small, low risk.
2. **Jump tables for dense `switch` (`gcase()` in `tccgen.c`), all platforms.**
   Only compare chains and binary search are generated now, 2.5x slower than
   clang -O0 above. Needs an indirect jump in each `*-gen.c`, and relocations
   that work for PIC and PE. Medium.
3. **Bound checking with several arrays (`lib/bcheck.c`), all platforms with -b.**
   Only the last region is checked quickly, any other one restructures the splay
   tree. Same loop: one array 92 ms, two arrays 180 ms, without -b 8 ms. Fix: a
   small cache of recent regions, dropped when the tree changes. Medium; the
   cache has to stay correct with threads and freed regions.
4. **Repeated failing `open()` for includes (`parse_include()` in `tccpp.c`).**
   1611 of 1912 opens fail for `tcc.c`. Remembering missing paths left 412, with
   identical output, but gained only 3% here. File opening is usually slower on
   Windows, so measure there before deciding. Small.
5. **Compare and branch on arm64 (`arm64_gen_opil()`, `gjmp_cond()`).**
   Emits `cmp; cset; cbnz; b` where `cmp; b.cond` would do, as i386/x86_64 already
   do using `VT_CMP`. Medium, arm64 only.
6. **Loop layout (`block()` in `tccgen.c`), all platforms.** A `for` loop executes
   three jumps per iteration, because the increment is emitted before the body.
   Saving the increment as tokens and replaying it after the body would remove
   some. Medium.
7. **Macro expansion (`tok_str_add2()`, `macro_subst*()` in `tccpp.c`).** More than
   half of the profile for macro heavy input, negligible for normal code.

## Per platform

- **x86_64, i386:** already use flags directly for branches. Loads the right operand
  into a register before `cmp`/`add` instead of using a memory operand.
- **arm64:** see 5. Every function reserves a 224 byte frame and has 5 `nop`s
  in the prolog of a small function.
- **arm, riscv64:** only code size was compared (380 and 460 bytes for a sample that
  takes 322 on x86_64, 247 on i386 and 504 on arm64). Needs hardware or an
  emulator for timing.
- **Windows:** not timed. Item 4 is the first thing to measure.
- **macOS:** linking an executable costs about 12 ms on top of compiling a trivial
  file; part of that is starting the external `codesign`.

## Not worth it

The scanner (`next_nomacro()`, 31% when compiling `tcc.c`) is already tight. General
optimization such as register allocation needs an intermediate representation,
which conflicts with the one pass design.
