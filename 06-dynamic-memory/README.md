# Unit 06: Dynamic Memory (`malloc`, `free`, `realloc`, and Opaque Heap ADTs)

**Time budget:** ~6 h (two ~2 h lessons + heap drills) · **Standard:** C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic`) · **Prerequisites:** Unit 02 (pointers, dangling traps), Unit 05 (structs, `.h`/`.c` modules).

## What This Unit Is About

Stack variables die when their function returns, and stack arrays have fixed sizes locked before runtime. The **heap** removes both restrictions: memory requested via `malloc`, `calloc`, and `realloc` stays alive across function returns and grows dynamically, until **you** explicitly call `free`. This unit also finishes Unit 05's promise: `malloc` finally lets us hide `struct dynvec` fields completely inside `.c` so clients cannot even see the internal layout!

## Files in This Unit

| File | What it is | Verify |
|---|---|---|
| `01-heap-malloc-and-free.md` | Lesson 1: Stack vs Heap, `malloc`/`calloc`/`free`, `sizeof(*p)`, ownership rules, ASan/Valgrind error types | Read alongside `.c` |
| `01-heap-malloc-and-free.c` | Verified Lesson 1 code (`make_squares_heap`, `strdup_c99`, `filter_positive_alloc`) | Compile and run |
| `02-dynamic-arrays-and-realloc.md` | Lesson 2: true opaque ADTs (`dynvec.h`/`dynvec.c`), amortized $O(1)$ doubling proof, safe `realloc`, 2D heap grids | Read alongside `.h`/`.c` |
| `dynvec.h` & `dynvec.c` & `02-dynvec-demo.c` | Verified opaque `DynVec` ADT + demo | Link and run together |
| `assignments.md` | 10 problems: 3 leak/UAF/realloc bug hunts + 7 heap/2D coding problems (no solutions) | Trace on paper first |
| `answers.md` | Full heap diagrams, rollback explanations, and verified code | Check after attempting |
| `solutions.c` | All 7 coding solutions with full cleanup and `assert(...)` suites | Compile and run |

## Suggested Route (~6 h)

1. **`01-heap-malloc-and-free.md`** (~2 h). Draw the stack frame holding the pointer alongside the heap box holding the bytes for `make_squares_heap`.
2. **`02-dynamic-arrays-and-realloc.md`** (~2 h). Work through the amortized doubling count (`1+2+4+...+n`) and check why assigning `realloc` straight back to `v->data` leaks on failure.
3. **`assignments.md`** (~2 h). Diagnose Problems 1-3 on paper, then write Problems 4-10 cleanly under `-fsanitize=address,undefined`.

## Verification

```sh
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 01-heap-malloc-and-free.c -o /tmp/u6_01 && /tmp/u6_01
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined dynvec.c 02-dynvec-demo.c -o /tmp/u6_02 && /tmp/u6_02
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined solutions.c -o /tmp/u6_sol && /tmp/u6_sol
```

Note on leak checking: `-fsanitize=address,undefined` checks use-after-free, double-free, and out-of-bounds accesses everywhere; on UW Linux (or macOS), LeakSanitizer / `valgrind --leak-check=full` also flags unfreed blocks automatically.

## Key Terms Checklist

Heap vs. stack lifetime · `malloc` · `calloc` · `realloc` · `free` · `sizeof(*p)` idiom · `NULL` return check · ownership contract (`caller must free`) · memory leak · use-after-free (UAF) · double free · opaque incomplete type (`struct dynvec;`) · amortized $O(1)$ doubling · partial-allocation rollback

**Next:** Unit 07 (`07-linked-structures/`) puts `malloc` and `free` inside linked nodes (`struct lnode`, queues, binary search trees).
