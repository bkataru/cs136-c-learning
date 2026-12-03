# Unit 01: C Foundations (Racket to C99)

**Time budget:** ~4 h (two ~1.5 h concept walkthroughs + assignments) · **Standard:** C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic`) · **Prerequisites:** CS 135 (BSL/ISL/recursion) + Unit 00 (`set!`, `begin`, box model).

## What This Unit Is About

This is your first step into pure imperative C. Coming from Racket, your biggest traps are not syntax quirks like semicolons and curly braces; they are **static types changing what `/` means**, **C compiling top-down in one pass**, **statements versus expressions**, and **loops replacing tail recursion because C has no guaranteed tail-call optimization**.

## Files in This Unit

| File | What it is | Verify |
|---|---|---|
| `01-racket-to-c.md` | Lesson 1: anatomy of a C99 file, single-pass prototypes, integer division, `%` vs math mod, `&&`/`||`, `if/else`, pass-by-value | Read alongside `.c` |
| `01-racket-to-c.c` | Verified Lesson 1 code (`clang -std=c99 -Wall -Wextra -Werror -pedantic`) | Compile and run |
| `02-io-loops-and-recursion.md` | Lesson 2: `printf`/`scanf` contracts, `while` vs `for`, loops vs recursion, stack limits, `<assert.h>` | Read alongside `.c` |
| `02-io-loops-and-recursion.c` | Verified Lesson 2 code | Compile and run |
| `assignments.md` | 12 problems: 4 in-class "spot the bug without compiling" + 8 homework programs (no solutions) | Attempt on paper first |
| `answers.md` | Detailed bug explanations, traces, complexity notes, and verified solutions | Check after attempting |
| `solutions.c` | All 8 homework programs with full `assert(...)` test suites | Compile and run |

## Suggested Route (~4 h)

1. **`01-racket-to-c.md`** (~1.5 h). Retype `square`, `math_mod`, `is_prime`, and `sum_digits` by hand. Notice how casting `(double)a / b` behaves differently from `(double)(a / b)`.
2. **`02-io-loops-and-recursion.md`** (~1.5 h). Trace `fib_iter` vs naive recursive `fib` to see exponential vs linear work, then drill safe input parsing.
3. **`assignments.md`** (~1 h). Diagnose all 4 warm-up snippets on paper before compiling anything, then solve Problems 1-8 under strict `-Werror` and 80-column rules.

## Verification

```sh
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 01-racket-to-c.c -o /tmp/u1_01 && /tmp/u1_01
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 02-io-loops-and-recursion.c -o /tmp/u1_02 && /tmp/u1_02
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined solutions.c -o /tmp/u1_sol && /tmp/u1_sol
```

Or run `make test` from the repository root.

## Key Terms Checklist

Function prototype · single-pass compilation · `int` vs `double` vs `long long` · truncating integer division · signed integer overflow (UB) · short-circuiting (`&&`, `||`) · statement vs expression · ternary `?:` · pass-by-value · `scanf` return count · stack frame & stack overflow · tail-call optimization (TCO) · `<assert.h>` and `NDEBUG`

**Next:** Unit 02 (`02-memory-and-pointers/`) opens up the stack frame box-and-arrow model and teaches `&`, `*`, `const`, and `NULL`.
