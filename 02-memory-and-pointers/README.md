# Unit 02: The Memory Model and Pointers

**Time budget:** ~6 h (the make-or-break CS 136 unit) · **Standard:** C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic`) · **Prerequisites:** Unit 00 (aliasing, box model), Unit 01 (types, loops, `assert`).

## What This Unit Is About

If you already know some Python, Java, or basic C syntax, it is tempting to coast through Unit 01. **Do not coast here.** CS 136 exams test whether you can track memory addresses, stack frame lifetimes, pointer aliasing, `const` contracts, and undefined behavior *by hand on paper* before touching a compiler.

## Files in This Unit

| File | What it is | Verify |
|---|---|---|
| `01-stack-and-pointers.md` | Lesson 1: RAM addresses, stack frames, `&` and `*`, `bad_swap` vs `swap`, out-parameters, aliasing | Read alongside `.c` |
| `01-stack-and-pointers.c` | Verified Lesson 1 code (`sizeof`, `swap`, `divmod`, `minmax3`, `safe_div`, `add_into`) | Compile and run |
| `02-const-null-and-ub.md` | Lesson 2: `NULL`, optional out-params, three flavors of `const`, `**` pointer-to-pointer, dangling stack pointers | Read alongside `.c` |
| `02-const-null-and-ub.c` | Verified Lesson 2 code | Compile and run |
| `assignments.md` | 11 problems: 4 paper stack-frame / UB drills + 7 coding problems (no solutions) | Trace on paper first |
| `answers.md` | Full stack box-and-arrow walkthroughs + verified code | Check after attempting |
| `solutions.c` | All 7 coding solutions with `assert(...)` suites | Compile and run |

## Suggested Route (~6 h)

1. **`01-stack-and-pointers.md`** (~2.5 h). Draw stack boxes for `bad_swap`, `swap`, and `swap(&x, &x)` by hand.
2. **`02-const-null-and-ub.md`** (~2 h). Drill the right-to-left rule for `const` declarations until you read `const int * const p` instantly.
3. **`assignments.md`** (~1.5 h). Finish Problems 1-4 on paper before compiling Problems 5-11.

## Verification

```sh
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 01-stack-and-pointers.c -o /tmp/u2_01 && /tmp/u2_01
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 02-const-null-and-ub.c -o /tmp/u2_02 && /tmp/u2_02
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined solutions.c -o /tmp/u2_sol && /tmp/u2_sol
```

## Key Terms Checklist

Stack frame · address (`&`) · dereference (`*`) · `sizeof` · pass-by-value · out-parameter · status-return idiom · aliasing · `NULL` · `const int *p` vs `int * const p` · double pointer (`**`) · pointer equality vs value equality · dangling pointer · undefined behavior (UB)

**Next:** Unit 03 (`03-arrays-and-strings/`) expands contiguous stack memory to arrays, pointer arithmetic, and null-terminated strings.
