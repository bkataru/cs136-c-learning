# 06-02: Opaque Heap ADTs, `realloc`, and Amortized Doubling

**Files:** `dynvec.h`, `dynvec.c`, `02-dynvec-demo.c` (compile: `clang -std=c99 -Wall -Wextra -Werror -pedantic dynvec.c 02-dynvec-demo.c`)

## Learning Goals

By the end of this lesson you can:

1. Hide a `struct`'s fields completely from clients using an **incomplete type (`typedef struct dynvec DynVec;`)** and heap `create`/`destroy` functions.
2. Explain why `dynvec_destroy` must `free(v->data)` **before** `free(v)`.
3. Grow heap arrays safely using the `tmp = realloc(p, ...)` pattern without leaking on failure.
4. Prove why **doubling capacity** gives $O(1)$ amortized push time, whereas growing by `+1` slot per push gives $O(n^2)$ total time.

---

## 1. True Information Hiding: The Incomplete Type (`struct dynvec;`)

Remember in Unit 05, `stack.h` had to reveal `int data[STACK_MAX_CAP]; int top;` inside the header so `02-adt-demo.c` could allocate `struct int_stack s;` on its stack. That meant a sneaky client *could* write `s.top = 999;` and corrupt the stack!

Now that we have `malloc`, look at `dynvec.h`:

```c
// 06-dynamic-memory/dynvec.h
// Interface for a TRUE OPAQUE resizable integer vector ADT (DynVec).
// Clients see ONLY `struct dynvec;` (incomplete type) and CANNOT touch fields!

#ifndef DYNVEC_H
#define DYNVEC_H

#include <stdbool.h>

typedef struct dynvec DynVec;

// dynvec_create() allocates an empty resizable vector on the heap.
// effects: allocates heap memory; caller must call dynvec_destroy()
// time: O(1)
DynVec *dynvec_create(void);

// dynvec_destroy(v) frees all memory owned by v (no-op if v == NULL).
// effects: frees v and invalidates pointer v
// time: O(1)
void dynvec_destroy(DynVec *v);
```

Notice what is **missing** from `dynvec.h`: there are zero `{ ... }` fields anywhere! `typedef struct dynvec DynVec;` tells the compiler "`struct dynvec` exists somewhere, so clients may hold `DynVec *` pointers (always 8 bytes), even though they do not know `sizeof(DynVec)` or any field names."

Where does `struct dynvec` live? Completely hidden inside `dynvec.c`:

```c
struct dynvec {
  int *data;
  int len;
  int cap;
};
```

Try writing `v->len` inside `02-dynvec-demo.c`, and the compiler **refuses to compile** (`incomplete definition of type 'struct dynvec'`)! That is true compiler-enforced abstraction, and it is the exact style used across Assignments 8-10 in CS 136.

---

## 2. Two-Stage Create & Destroy (Inside-Out Freeing!)

Because `DynVec` owns **two** separate heap allocations (the control struct `v` AND the internal array `v->data`), look carefully at the memory diagram and order of cleanup:

```text
Stack (main)         Heap Box #1 (struct dynvec)       Heap Box #2 (int array)
+--------+           +------------------------+        +---+---+---+---+
| v: ----+---------> | data: -----------------+------> | 0 |10 |20 |30 | ...
+--------+           | len: 4   | cap: 4      |        +---+---+---+---+
                     +------------------------+
```

Look at `dynvec_create` and `dynvec_destroy` in `dynvec.c`:

```c
DynVec *dynvec_create(void) {
  DynVec *v = malloc(sizeof(*v));
  if (v == NULL) {
    return NULL;
  }
  v->data = malloc(DYNVEC_INIT_CAP * sizeof(*(v->data)));
  if (v->data == NULL) {
    free(v); // avoid leaking v if inner malloc fails!
    return NULL;
  }
  v->len = 0;
  v->cap = DYNVEC_INIT_CAP;
  return v;
}

void dynvec_destroy(DynVec *v) {
  if (v == NULL) {
    return;
  }
  free(v->data); // free inner heap array FIRST, then the outer struct!
  v->data = NULL;
  free(v);
}
```

Watch the two order invariants:
1. **Creation rollback:** If `v` succeeds (`malloc`) but `v->data` fails (`NULL`), we call `free(v)` before returning `NULL` so `v` is never leaked!
2. **Destruction inside-out:** Always `free(v->data)` **before** `free(v)`! Reversing them reads `v->data` *after* `v` was already freed (**use-after-free**)!

---

## 3. Safe `realloc` and Why Doubling Beats `+1`

When `dynvec_push` fills `cap`, `realloc(old_ptr, new_bytes)` asks the heap allocator for a resized block holding all previous data:
- If adjacent heap space is free, `realloc` grows the block in place.
- Otherwise, `realloc` allocates a fresh larger block, copies the old bytes over, frees the old block automatically, and returns the new address!

Look at `dynvec_push` in `dynvec.c`:

```c
void dynvec_push(DynVec *v, int val) {
  assert(v != NULL);
  if (v->len == v->cap) {
    int new_cap = v->cap * 2;
    // Safe realloc idiom: assign to tmp BEFORE overwriting v->data so if
    // realloc returns NULL we do not lose the only pointer to old data!
    int *tmp = realloc(v->data, (size_t)new_cap * sizeof(*tmp));
    assert(tmp != NULL);
    v->data = tmp;
    v->cap = new_cap;
  }
  v->data[v->len] = val;
  ++v->len;
}
```

**Why `int *tmp = realloc(...)` instead of `v->data = realloc(v->data, ...)`?** Because if `realloc` ever fails (`NULL`), overwriting `v->data = NULL` erases your *only* pointer to the existing elements, leaking the whole old array! Always store `realloc` into `tmp`, verify `tmp != NULL`, and only then update `v->data`.

### Amortized analysis: `+1` growth vs. `x 2` doubling

Suppose you push $n = 2^k$ integers onto an initially small vector:

1. **Grow by `+1` each time (`cap = 1, 2, 3, ..., n`):**
   Every push copies all `i` existing elements:
   $$1 + 2 + 3 + \dots + (n - 1) = \frac{n(n - 1)}{2} \in O(n^2)$$
   Push 100,000 items: ~5,000,000,000 copies!

2. **Double capacity each time (`cap = 4, 8, 16, ..., n`):**
   Copies happen *only* at powers of 2 ($4, 8, 16, \dots, n/2$):
   $$4 + 8 + 16 + \dots + \frac{n}{2} < n$$
   Total copying work across all $n$ pushes is strictly less than $n$! Add the $n$ constant-time writes themselves, and $n$ pushes take $< 2n$ work total: **$O(1)$ amortized per push**!

Think of doubling like saving two dollars per push in a jar: when the vector finally hits capacity $n$, half of the items ($n/2$ items) arrived since the last resize, and the jar pays for moving all $n$ items with change left over.

---

## Gotchas Checklist

1. **Freeing outer struct before inner fields (`free(v); free(v->data);`):** Instant use-after-free! Always destroy children before parents.
2. **Keeping an old pointer into `v->data` across `dynvec_push`:** `realloc` may move `v->data` to a brand-new address and free the old block, turning any saved element pointer `&v->data[0]` into a dangling pointer!
3. **Writing `v->data = realloc(...)` directly:** Risks leaking the old array if `realloc` returns `NULL`.
4. **Creating an opaque pointer and expecting `sizeof(DynVec)` in the client:** Clients only know `DynVec *`; they cannot declare stack values `DynVec v;` or array `DynVec arr[5];`.

## Fun Hook

Python `list`, Java `ArrayList`, C++ `std::vector`, and Rust `Vec` all use the exact same dynamic-array mechanism you just built in 75 lines of C (`data`, `len`, `cap`, multiplicative growth, `realloc`-style resizing). The only difference is that Python/Java wrap it behind runtime garbage collection while C hands you `dynvec_create` and `dynvec_destroy` bare-handed.
