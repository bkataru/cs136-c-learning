# Unit 04: Efficiency, Big-O, Search, and Sorting

**Time budget:** ~6 h (two ~2 h concept lessons + algorithm drills) · **Standard:** C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic`) · **Prerequisites:** Unit 01 (loops, recursion), Unit 03 (contiguous arrays, C strings).

## What This Unit Is About

Up to now, any working solution felt good enough. In CS 136, an $O(n^2)$ solution on a 100,000-element input times out on Marmoset. Here you connect CS 135's structural cost model (why `(list-ref lst i)` and `(append a b)` scale linearly) with C's $O(1)$ array indexing, master Big-$O$ bounds on loops and recursive trees, trace overflow-safe binary search, and implement four sorting algorithms with real space/stability trade-offs.

## Files in This Unit

| File | What it is | Verify |
|---|---|---|
| `01-big-o-and-search.md` | Lesson 1: Big-O counting rules, Racket lists vs C arrays, hidden `strlen` $O(n^2)$ trap, binary search & `lower_bound` | Read alongside `.c` |
| `01-big-o-and-search.c` | Verified Lesson 1 code (`linear_search`, `binary_search`, `lower_bound`, `triangular_pairs_sum`, `log2_floor`) | Compile and run |
| `02-sorting-algorithms.md` | Lesson 2: selection sort, insertion sort, merge sort, median-of-3 quicksort, stability & space table | Read alongside `.c` |
| `02-sorting-algorithms.c` | Verified Lesson 2 code | Compile and run |
| `assignments.md` | 12 problems: 4 Big-O analysis drills + 8 coding problems (no solutions) | Analyze on paper first |
| `answers.md` | Full Big-O proofs, binary-search invariant walkthroughs, and verified code | Check after attempting |
| `solutions.c` | All 8 coding solutions with `assert(...)` suites | Compile and run |

## Suggested Route (~6 h)

1. **`01-big-o-and-search.md`** (~2.5 h). Hand-trace `binary_search` and `lower_bound` invariants on `[lo, hi]` vs `[lo, hi)` before typing them.
2. **`02-sorting-algorithms.md`** (~2 h). Trace `insertion_sort` on sorted vs reversed inputs, then trace `merge_sort_rec`'s $\log_2 n$ recursion tree.
3. **`assignments.md`** (~1.5 h). Solve Problems 1-4 on paper, then code Problems 5-12.

## Verification

From the repository root, `make test` builds every unit's programs with sanitizers, runs them, and checks the 80-column style rule. To build and run just this unit's three programs on a POSIX shell:

```sh
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 01-big-o-and-search.c -o /tmp/u4_01 && /tmp/u4_01
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 02-sorting-algorithms.c -o /tmp/u4_02 && /tmp/u4_02
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined solutions.c -o /tmp/u4_sol && /tmp/u4_sol
```

## Key Terms Checklist

Asymptotic Big-$O$ · worst-case vs best-case · hidden `strlen` $O(n^2)$ trap · binary search invariant · overflow-safe midpoint `lo + (hi - lo) / 2` · `lower_bound` / `upper_bound` · selection sort · insertion sort · merge sort · quicksort · median-of-three pivot · stability · in-place vs auxiliary space

**Next:** Unit 05 (`05-structs-and-modular-adts/`) packages data and invariants into structs, `.h`/`.c` interfaces, and opaque ADTs.
