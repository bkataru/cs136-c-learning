# Unit 10 Answers & Explanations

All code solutions below match `solutions.c` verbatim (verified under `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`).

---

## Part A: Conceptual & Historical Answers

### Problem 1: McCarthy (1959) vs. Ritchie (1972)
McCarthy designed Lisp for symbolic list algorithms where shared immutable tails make manual reference tracking fragile, so automatic mark-and-sweep GC prevented dangling pointers and leaks cleanly. Ritchie designed C for the Unix kernel running on tiny PDP-11 minicomputers where every kilobyte and interrupt latency mattered, so C kept manual `malloc`/`free` and direct pointer mapping with zero runtime pause overhead. Manual freeing trades speed and predictable resource lifetimes for human risk (leaks, use-after-free, double free), whereas tracing GC prevents dangling pointers while adding runtime pause/memory overhead.

### Problem 2: Information Hiding Across Units 05 and 06
Parnas argued modules should hide design decisions likely to change (such as array vs. linked representation) behind stable interfaces; Liskov defined ADTs strictly by public operations and invariants. In Unit 05, `stack.h` still exposed `int data[STACK_MAX_CAP]; int top;` so callers could allocate on the stack, relying on programmer discipline not to edit `s.top`. In Unit 06, `dynvec.h` hides `struct dynvec;` completely as an incomplete type, so the C compiler itself forbids clients from touching internal fields, letting you swap `DynVec`'s implementation cleanly without recompiling clients.

### Problem 3: Type Erasure in `void *` vs. Modern Type Systems
`void *` strips away every static type tag at compile time (`int *` and `double *` both implicitly convert to `const void *`), leaving `elem_size` and byte casts unverified by the C compiler. C++ templates instantiate type-checked specialized code per type `T`; Java generics check type parameters statically at compile time; ML guarantees element and comparator types match via Hindley-Milner static type inference and module signatures/functors, while Haskell layers typeclasses (`Ord a`) on top of Hindley-Milner inference, all before the program ever runs.

### Problem 4: Turing & von Neumann to C Pointers
Turing's 1936 machine models computation as a read/write head moving cell-by-cell across contiguous tape addresses, directly mirroring C pointer stepping (`++p`, `--p`, `*p`) along an array buffer. Von Neumann's stored-program model stores both instructions and data in the same addressable RAM, which is exactly why a C function sits at a real memory address that you can store inside a function pointer `int (*fn)(int)` and invoke indirectly (`fn(x)`).

---

## Part B: Generic C99 Solutions

### Problem 5: `generic_find`

```c
// generic_find(base, len, elem_size, key, cmp) performs polymorphic linear
// search over an array of arbitrary elements. Returns matching element pointer
// or NULL if not found.
// requires: len >= 0, elem_size >= 1, key != NULL, cmp != NULL
const void *generic_find(const void *base, int len, size_t elem_size,
                         const void *key,
                         int (*cmp)(const void *, const void *)) {
  assert(len >= 0 && elem_size >= 1 && key != NULL && cmp != NULL);
  assert(len == 0 || base != NULL);
  const char *bytes = (const char *)base;
  for (int i = 0; i < len; ++i) {
    const void *elem = bytes + (size_t)i * elem_size;
    if (cmp(elem, key) == 0) {
      return elem;
    }
  }
  return NULL;
}
```

Look closely at the `const char *` comparator trap from `solutions.c`: when `langs` is `const char *langs[]`, each element of `langs` *is itself a pointer* (`const char *`). So `generic_find` hands `cmp_str_ptr` the **address of that element** (`&langs[i]`), whose true type is `const char *const *`! Casting `*(const char *const *)a` unwraps one layer to obtain the actual `const char *` string pointer for `strcmp`! (Forgetting that extra `*` dereference is the #1 `qsort` bug on arrays of strings in C.)

### Problem 6: `cmp_record_desc_then_name`

```c
// cmp_record_desc_then_name(a, b) orders Records by highest score first,
// breaking ties alphabetically by name (for qsort).
int cmp_record_desc_then_name(const void *a, const void *b) {
  const Record *ra = (const Record *)a;
  const Record *rb = (const Record *)b;
  if (ra->score > rb->score) { return -1; }
  if (ra->score < rb->score) { return 1; }
  return strcmp(ra->name, rb->name);
}
```

Notice `-1` when `ra->score > rb->score` puts higher scores earlier (descending), and falling through to `strcmp(ra->name, rb->name)` when scores tie orders names ascending (`"Aaron"` before `"Maya"` at score `95`).

### Problem 7: `apply_twice_int`

```c
// apply_twice_int(x, fn) mutates *x <- fn(fn(*x)).
// requires: x != NULL, fn != NULL
void apply_twice_int(int *x, int (*fn)(int)) {
  assert(x != NULL && fn != NULL);
  *x = fn(fn(*x));
}
```

### Problem 8: `generic_binary_search`

```c
// generic_binary_search(base, len, elem_size, key, cmp) searches a sorted
// generic array in O(log len) comparisons, returning index or -1.
// requires: len >= 0, elem_size >= 1, key != NULL, cmp != NULL
int generic_binary_search(const void *base, int len, size_t elem_size,
                          const void *key,
                          int (*cmp)(const void *, const void *)) {
  assert(len >= 0 && elem_size >= 1 && key != NULL && cmp != NULL);
  assert(len == 0 || base != NULL);
  const char *bytes = (const char *)base;
  int lo = 0;
  int hi = len - 1;
  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    const void *mid_ptr = bytes + (size_t)mid * elem_size;
    int c = cmp(mid_ptr, key);
    if (c == 0) {
      return mid;
    } else if (c < 0) {
      lo = mid + 1;
    } else {
      hi = mid - 1;
    }
  }
  return -1;
}
```

Combine Unit 04's overflow-safe midpoint `lo + (hi - lo) / 2`, Unit 03's byte stride `(size_t)mid * elem_size`, and this unit's `cmp` function pointer, and one 20-line binary search handles every sorted C array type cleanly.
