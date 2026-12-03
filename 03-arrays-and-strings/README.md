# Unit 03: Arrays, Pointer Arithmetic, and C Strings

**Time budget:** ~5 h (two ~2 h concept lessons + drills) · **Standard:** C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic`) · **Prerequisites:** Unit 02 (stack frames, `&`, `*`, `const`, `NULL`).

## What This Unit Is About

In C, an array is a contiguous block of equal-sized boxes sitting side by side in memory, and a string is nothing more than a `char` array ending in the null byte `'\0'`. Once you grasp that `a[i]` is syntactic sugar for `*(a + i)`, pointer arithmetic, `sizeof` decay, string literals, and 2D row-major indexing all reduce to one mental picture.

## Files in This Unit

| File | What it is | Verify |
|---|---|---|
| `01-arrays-and-pointer-math.md` | Lesson 1: contiguous layout, array decay, `sizeof` trap, pointer math, half-open ranges, 2D row-major grids | Read alongside `.c` |
| `01-arrays-and-pointer-math.c` | Verified Lesson 1 code (`array_sum`, `array_sum_ptr`, `reverse_array`, `sum_matrix_diagonal`) | Compile and run |
| `02-c-strings.md` | Lesson 2: `'\0'` vs `'0'`, literals vs `char[]`, `my_strlen`, `my_strcmp`, bounded copy/cat, `<ctype.h>` | Read alongside `.c` |
| `02-c-strings.c` | Verified Lesson 2 code | Compile and run |
| `assignments.md` | 12 problems: 3 pointer-math/string traces + 9 coding problems (no solutions) | Trace on paper first |
| `answers.md` | Full walkthroughs, memory diagrams, 3-reversal proof, and verified code | Check after attempting |
| `solutions.c` | All 9 coding solutions with `assert(...)` suites | Compile and run |

## Suggested Route (~5 h)

1. **`01-arrays-and-pointer-math.md`** (~2 h). Draw the contiguous byte addresses of `arr[5]` and check `(&arr[4]) - (&arr[1]) == 3`.
2. **`02-c-strings.md`** (~1.5 h). Retype `my_strlen`, `my_strcmp`, and `my_strcpy_bounded` by hand until null termination is automatic.
3. **`assignments.md`** (~1.5 h). Work Problems 1-3 on paper, then code Problems 4-12.

## Verification

From the repository root, `make test` builds every unit's programs with sanitizers, runs them, and checks the 80-column style rule. To build and run just this unit's three programs on a POSIX shell:

```sh
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 01-arrays-and-pointer-math.c -o /tmp/u3_01 && /tmp/u3_01
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 02-c-strings.c -o /tmp/u3_02 && /tmp/u3_02
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined solutions.c -o /tmp/u3_sol && /tmp/u3_sol
```

## Key Terms Checklist

Contiguous array · zero-padding `{10, 20, 30}` · array-to-pointer decay · `sizeof` decay trap · pointer arithmetic (`p + i`, `q - p`) · `ptrdiff_t` · half-open range `[begin, end)` · row-major 2D array · null terminator `'\0'` · read-only string literal vs `char[]` · `strcmp` sign contract · `(unsigned char)` cast in `<ctype.h>`

**Next:** Unit 04 (`04-efficiency-and-sorting/`) uses contiguous $O(1)$ array indexing for Big-O analysis, binary search, and sorting.
