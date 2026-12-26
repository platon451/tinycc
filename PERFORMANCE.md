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

## Execution time of compiled programs

Realistic kernels, time in ms. `-run` executes the same machine code, differences
to the executable are placement and noise.

| Kernel | tcc exe | tcc -run | clang -O0 | clang -O2 | tcc / O0 | tcc / O2 |
|---|---|---|---|---|---|---|
| matrix multiply | 10.0 | 8.3 | 7.1 | 3.1 | 1.41 | 3.2 |
| crc32 | 6.1 | 5.5 | 5.3 | 5.9 | 1.16 | 1.0 |
| quicksort | 3.8 | 3.9 | 4.1 | 2.9 | 0.92 | 1.3 |
| libc qsort with callback | 4.5 | 4.6 | 4.2 | 3.5 | 1.08 | 1.3 |
| mandelbrot | 2.6 | 2.5 | 2.8 | 1.0 | 0.90 | 2.6 |
| sieve | 3.1 | 3.1 | 2.3 | 1.6 | 1.34 | 1.9 |
| linked list | 0.7 | 0.7 | 0.8 | 0.7 | 0.92 | 1.0 |
| bytecode interpreter (`switch`) | 3.7 | 3.9 | 1.9 | 1.1 | 1.99 | 3.5 |
| geometric mean | | | | | 1.17 | 1.8 |

What would help was tested with hand written arm64 versions of the loop tcc
generates for `for (i = 0; i < n; i++) s += a[i];` (20 runs, changes are cumulative
except for the last line):

| Version | median ms | range |
|---|---|---|
| current code | 31.2 | 29.5 - 31.9 |
| `cmp; b.cond` | 23.6 | 22.5 - 24.1 |
| and test at the end of the loop | 59.1 | 19.4 - 59.5 |
| and indexed addressing | 19.2 | 18.9 - 19.6 |
| current instructions, but locals in registers | 11.4 | 11.0 - 11.8 |

- Keeping locals in memory is the main cost. Avoiding it gains more than all the
  other changes together.
- Moving the test to the end of the loop is not a safe win: fewer instructions, but
  often twice as slow. The cause was not investigated.

In order of value for execution time:

1. **Jump tables for dense `switch`**: done after these measurements. See 2 below.
2. **Direct compare and branch on arm64**: done after these measurements. See 5 below.
3. **Honour the `register` keyword**, all platforms. It is ignored now. A one pass
   compiler does not know in advance whether the address of a variable is taken, but
   for `register` variables C forbids that. They could live in callee saved
   registers, so that the programmer decides for hot loops: up to 2.7x in the loop
   above. Large: affects prolog/epilog, `setjmp`, inline asm, and unwind data on
   Windows.
4. **Better addressing modes and memory operands**, per target: indexed loads
   on arm64, `add mem,reg` and `cmp mem,reg` on x86. About 20% on arm64.

## `tcc -run`

| Command | ms |
|---|---|
| start of the process only (`tcc -v`) | 1.45 |
| empty program, `-c` / `-run` | 1.69 / 1.76 |
| hello world with `stdio.h`, `-c` / `-run` | 3.20 / 3.21 |
| hello world, `-b -run` | 3.60 |
| hello world, starting the compiled exe | 1.47 |
| `tcc.c`, `-c` / `-run ... -v` | 19.1 / 19.4 |

- Linking and relocating in memory is only 1 to 2% of the profile. There is nothing
  to gain in `tccrun.c` here.
- Startup is dominated by reading system headers: for hello world 47% of the profile
  is the scanner and 31% is `open()`. So item 4 below is what matters, for
  every start.
- Scripts can avoid most of it by including `tcclib.h` instead of the system headers:
  hello world then takes 1.8 instead of 3.2 ms.
- A cache of compiled scripts could at best save the difference between 3.2 and
  1.5 ms for small programs, but 17 ms for one like `tcc.c`. Not recommended by
  default, as it needs dependency tracking for all headers.
- Linux and Windows load libc symbols or DLL exports differently; not measured.

## All findings, by effort and value for compile and run time

1. **DWARF strings were quadratic: done** (`dwarf_string()` in `tccdbg.c`). The hash
   table grows now, stores the hashes, and the search for common suffixes is gone (it
   rarely found any; the object of `tcc.c` grows by 0.1%). Total compile time with
   40000 functions with distinct names 352 -> 56 ms, 80000 functions 1.7 -> 0.14 s;
   no change for `tcc.c`. DWARF is the default for `-g` on macOS, but Linux and
   Windows use stabs unless `-gdwarf` or `configure --dwarf=x` is used. Stabs is not
   affected. Still superlinear: many struct types, because of the linear search in
   `tcc_debug_find()` (20000 structs 0.1 s).
2. **Jump tables for dense `switch`: done** for x86_64 and arm64 (`gcase_table()` in
   `tccgen.c`, `gen_switch_table()` in the backends). Used from 12 cases on. The
   bytecode interpreter went from 4.5 to 2.7 ms on arm64. Compared with
   the compares used before, for unpredictable values: 12 cases 1.15x, 32 cases 1.5x,
   128 cases 2.1x faster. With fewer cases, or values in a pattern that the CPU can
   learn, compares are faster (up to 2x), because an indirect jump is predicted
   worse. Not timed on x86_64.
3. **Bound checking with several arrays (`lib/bcheck.c`), all platforms with -b.**
   Only the last region is checked quickly, any other one restructures the splay
   tree. Same loop: one array 92 ms, two arrays 180 ms, without -b 8 ms. Fix: a
   small cache of recent regions, dropped when the tree changes. Medium; the
   cache has to stay correct with threads and freed regions.
4. **Repeated failing `open()` for includes (`parse_include()` in `tccpp.c`).**
   1611 of 1912 opens fail for `tcc.c`. Remembering missing paths left 412, with
   identical output, but gained only 3% here. File opening is usually slower on
   Windows, so measure there before deciding. Small.
5. **Compare and branch on arm64: done** (`arm64_gen_opil()`, `gjmp_cond()`).
   Was `cmp; cset; cbnz; b`, is now `cmp; b.cond; nop`, or `cmp; b.!cond; b` if the
   target is more than 1 MB away. `gsym_addr()` selects that, since the distance is not
   known before. Constants up to 12 bits (optionally shifted by 12) are compared
   directly. tcc compiling itself takes 8% less time and its code is 6% smaller, matrix
   multiplication -17%, sieve and `qsort` callback -8%. Two tight loops are slower,
   at any alignment: linked list +13%, bytecode interpreter +7%. Always using
   `b.!cond; b` avoids that, but gives only 3% for tcc and nothing for the matrix.
6. **Loop layout (`block()` in `tccgen.c`), all platforms.** A `for` loop executes
   three jumps per iteration, because the increment is emitted before the body.
   Not recommended now: the hand written test above was often slower.
7. **Macro expansion (`tok_str_add2()`, `macro_subst*()` in `tccpp.c`).** More than
   half of the profile for macro heavy input, negligible for normal code.

## Per platform

- **x86_64:** already use flags directly for branches. Loads the right operand
  into a register before `cmp`/`add` instead of using a memory operand.
- **arm64:** every function reserves a 224 byte frame and has 5 `nop`s
  in the prolog of a small function.
- **Windows:** not timed. Item 4 is the first thing to measure.
- **macOS:** linking an executable costs about 12 ms on top of compiling a trivial
  file; part of that is starting the external `codesign`.

## Not worth it

The scanner (`next_nomacro()`, 31% when compiling `tcc.c`) is already tight. General
optimization such as register allocation needs an intermediate representation,
which conflicts with the one pass design.
