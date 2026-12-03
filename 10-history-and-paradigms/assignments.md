# Unit 10 Assignments: History, Paradigms, and Generic C

**Rules:**
- Answer **Part A (Problems 1-4)** in short written paragraphs (4-6 crisp sentences each).
- Implement **Part B (Problems 5-8)** in `solutions.c` under `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`, max 80 chars/line.

---

## Part A: Conceptual & Historical Questions

### Problem 1: McCarthy (1959) vs. Ritchie (1972)
Explain why Lisp introduced automatic garbage collection in 1959 yet Dennis Ritchie deliberately left garbage collection *out* of C in 1972. Give one concrete downside of manual `malloc`/`free` and one concrete downside of tracing GC.

### Problem 2: Parnas & Liskov in Your Own Repo
Look back at Unit 05 (`stack.h`/`stack.c`) and Unit 06 (`dynvec.h`/`dynvec.c`). Explain using Parnas's 1972 information-hiding rule and Liskov's 1974 ADT concept why `DynVec` (`typedef struct dynvec DynVec;`) achieves stronger abstraction than Unit 05's exposed `struct int_stack`.

### Problem 3: Five Languages, One Bug Class
Why can a typo like passing an `int *` comparator to `qsort` on a `double[]` array compile cleanly in C99 (`-Wall -Wextra -Werror`) and silently read garbage at runtime, whereas C++ templates, Java generics, ML, and Haskell catch it at compile time?

### Problem 4: From Turing's Tape to C Pointers
Connect Alan Turing's 1936 machine (tape cells, read/write head moving left/right) and John von Neumann's 1945 stored-program memory to two C features you used in CS 136: `char *p` pointer arithmetic (`++p`, `--p`, `*p`) and function pointers (`int (*fn)(int)`).

---

## Part B: Generic C99 Coding Problems

Implement and verify all four functions in `solutions.c`:

### Problem 5: `generic_find` *(medium)*
Write `const void *generic_find(const void *base, int len, size_t elem_size, const void *key, int (*cmp)(const void *, const void *))` performing polymorphic linear search over `base[0..len-1]`. Return a pointer to the first matching element (`cmp(elem, key) == 0`), or `NULL` if absent. Test it on an array of `const char *` strings! (Watch the double-indirection gotcha: each element in `const char *langs[]` has type `const char *`, so `qsort`/`generic_find` hands `cmp` a `const void *` pointing *to* a `const char *`, i.e. `*(const char *const *)a`!)

### Problem 6: Multi-Key `qsort` Comparator *(medium)*
Given `typedef struct { char name[20]; int score; } Record;`, write `int cmp_record_desc_then_name(const void *a, const void *b)` sorting `Record`s by **highest `score` first**, breaking ties alphabetically ascending by `name` via `strcmp`.

### Problem 7: `apply_twice_int` *(easy)*
Write `void apply_twice_int(int *x, int (*fn)(int))` replacing `*x` with `fn(fn(*x))`. (Compare with CS 135's higher-order `apply-twice`!)

### Problem 8: `generic_binary_search` *(challenge)*
Write `int generic_binary_search(const void *base, int len, size_t elem_size, const void *key, int (*cmp)(const void *, const void *))` implementing polymorphic binary search in $O(\log \text{len})$ comparisons, returning the matching element's index (`0..len-1`) or `-1` if absent. (Mirrors `<stdlib.h>`'s standard `bsearch`, except returning an integer index cleanly!)
