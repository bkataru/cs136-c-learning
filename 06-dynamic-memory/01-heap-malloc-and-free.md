# 06-01: Stack vs. Heap, `malloc`, `calloc`, and `free`

**File:** `01-heap-malloc-and-free.c` (compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic`)

## Learning Goals

By the end of this lesson you can:

1. Contrast **stack** allocation (automatic lifetime tied to `{ ... }`) with **heap** allocation (manual lifetime controlled by `malloc` and `free`).
2. Allocate arrays and strings safely using `malloc(n * sizeof(*p))` and `calloc(n, sizeof(*p))`, always checking for `NULL`.
3. Write clean **ownership contracts** (`caller must free()`) in function comments.
4. Allocate exact-sized filtered outputs (`filter_positive_alloc`) using the two-pass count-then-allocate idiom.
5. Diagnose the four classic heap failures: **memory leak**, **use-after-free (UAF)**, **double free**, and **heap buffer overflow**.

---

## 1. Why the Stack Is Not Enough

In Unit 02, returning `&local` created a **dangling pointer** because `local`'s stack frame vanishes when the function returns. And in Unit 03, declaring `int arr[n];` required knowing the maximum array size up front (or risking stack overflow on huge inputs).

The **heap** is a giant pool of long-lived memory managed by `<stdlib.h>`:
- Calling `malloc(bytes)` asks the allocator for `bytes` contiguous heap bytes and returns a pointer (`void *`, implicitly converted to any pointer type in C) to the start of that block, or `NULL` if memory runs out.
- Unlike stack locals, **a heap block stays alive across function returns** until some code calls `free(ptr)` on that exact address.

```text
STACK (auto-popped on return)         HEAP (lives until free())
+--- main() -----------------+        +-------------------------+
| sq: 0x5000                 | -----> | [ 0 | 1 | 4 | 9 | 16 ]  | (0x5000)
+----------------------------+        +-------------------------+
```

---

## 2. `malloc`, `sizeof(*arr)`, and `calloc`

Look at `make_squares_heap` and `make_zeroed_counts` in `01-heap-malloc-and-free.c`:

```c
// make_squares_heap(n) allocates and returns [0, 1, 4, ..., (n-1)^2].
// Returns NULL if n == 0 or if malloc fails.
// requires: 0 <= n <= 46341 (so the largest square (n - 1)^2 fits in int)
// effects: allocates heap memory; caller must free() returned pointer!
// time: O(n)
int *make_squares_heap(int n) {
  assert(n >= 0 && n <= 46341);
  if (n == 0) {
    return NULL;
  }
  int *arr = malloc((size_t)n * sizeof(*arr));
  if (arr == NULL) {
    return NULL;
  }
  for (int i = 0; i < n; ++i) {
    arr[i] = i * i;
  }
  return arr;
}

// make_zeroed_counts(n) demonstrates calloc(count, elem_size), which clears
// every allocated byte to 0 automatically (unlike uninitialized malloc).
// requires: n >= 1
// effects: allocates heap memory; caller must free()
int *make_zeroed_counts(int n) {
  assert(n >= 1);
  int *counts = calloc((size_t)n, sizeof(*counts));
  return counts;
}
```

Three habits in those two functions prevent bugs for the rest of your C degree:
1. **`sizeof(*arr)` instead of `sizeof(int)`:** If someone changes `int *arr` to `long long *arr` later, `sizeof(*arr)` updates automatically instead of quietly under-allocating by half!
2. **Check `if (arr == NULL)`:** Never write `assert(arr != NULL);` as your only check in production code, and remember on out-of-memory systems `malloc` returns `NULL`.
3. **`malloc` leaves garbage; `calloc` zeros bytes:** Reading freshly `malloc`-ed memory before writing into it is **Undefined Behavior**! When you need zero-initialized counters (like frequency buckets), `calloc(n, sizeof(*counts))` clears every byte to `0`.

Notice also how `main` cleans up `sq`:

```c
  // 1. Heap array survives past function return!
  int *sq = make_squares_heap(5);
  assert(sq != NULL);
  assert(sq[0] == 0 && sq[3] == 9 && sq[4] == 16);
  free(sq);
  sq = NULL; // defensive NULL prevents accidental use-after-free / double free
  free(sq);  // free(NULL) is guaranteed safe no-op by C99!
```

Setting `sq = NULL;` right after `free(sq);` guarantees two things:
- Any accidental future dereference hits `NULL` and fails loudly on `assert(p != NULL)` instead of silently reading stale heap data.
- Calling `free(NULL)` is defined as a harmless no-op by C99, so setting pointers to `NULL` prevents accidental double-frees!

---

## 3. Heap Strings and Two-Pass Allocation

C99 has no built-in `strdup`, so writing `strdup_c99` from scratch tests whether you remember the `+ 1` byte for `'\0'`:

```c
// strdup_c99(s) allocates a fresh null-terminated heap copy of string s.
// Note: strdup was POSIX, not standard C99, so CS 136 students write it!
// requires: s != NULL
// effects: allocates heap memory; caller must free()
// time: O(|s|)
char *strdup_c99(const char *s) {
  assert(s != NULL);
  size_t len = strlen(s);
  char *copy = malloc(len + 1); // +1 for '\0'!
  if (copy == NULL) {
    return NULL;
  }
  for (size_t i = 0; i <= len; ++i) {
    copy[i] = s[i];
  }
  return copy;
}
```

Wait: notice `sizeof(char) == 1` by definition in C, so `malloc(len + 1)` allocates `len + 1` bytes. Forget `+ 1`, and writing `copy[len] = '\0';` overflows the heap buffer by 1 byte (**heap buffer overflow** -> immediate crash under ASan or Valgrind!).

### Two-pass pattern: `filter_positive_alloc`

Suppose you want to filter only positive numbers from `a[0..len-1]` into a brand-new heap array without guessing an oversized capacity. Count matches first, then `malloc` the exact count:

```c
// filter_positive_alloc(a, len, out_len) allocates an array holding only
// elements > 0 from a[0..len-1], writing the result length to *out_len.
// Two-pass pattern: count matches first so we malloc the exact size!
// requires: len >= 0, (len == 0 || a != NULL), out_len != NULL
// effects: allocates heap memory (NULL if count == 0); mutates *out_len;
//          caller must free() non-NULL result
// time: O(len)
int *filter_positive_alloc(const int a[], int len, int *out_len) {
  assert(len >= 0 && (len == 0 || a != NULL) && out_len != NULL);
  int count = 0;
  for (int i = 0; i < len; ++i) {
    if (a[i] > 0) {
      ++count;
    }
  }
  *out_len = count;
  if (count == 0) {
    return NULL;
  }
  int *res = malloc((size_t)count * sizeof(*res));
  if (res == NULL) {
    *out_len = 0;
    return NULL;
  }
  int w = 0;
  for (int i = 0; i < len; ++i) {
    if (a[i] > 0) {
      res[w++] = a[i];
    }
  }
  return res;
}
```

Both passes scan `a` linearly, so total time stays $O(\text{len})$ while wasting zero heap bytes!

---

## 4. The Four Heap Errors (ASan & Valgrind Taxonomy)

Keep this reference table next to you during Assignments 7-10:

| Bug name | What caused it | What ASan / Valgrind reports | How to avoid |
|---|---|---|---|
| **Memory leak** | Allocated with `malloc`, lost last pointer without `free` | `definitely lost: X bytes` (Valgrind / LSan) | Every `malloc` has one owner responsible for `free` |
| **Use-after-free (UAF)** | Read or wrote `*p` after `free(p)` | `heap-use-after-free` | Set `p = NULL;` right after `free(p)` |
| **Double free** | Called `free(p)` twice on the same heap address | `attempting double-free` | Set `p = NULL;` after `free(p)` |
| **Heap buffer overflow** | Indexed `p[n]` on an `n`-element allocation (or forgot `+ 1` for `'\0'`) | `heap-buffer-overflow` / `Invalid write` | Allocate `len + 1` for strings; check bounds |

---

## Gotchas Checklist

1. **Calling `free` on a stack variable or string literal:** `int x = 5; free(&x);` or `free("abc");` is Undefined Behavior (often crashing or corrupting heap metadata)! Only pass pointers returned by `malloc`, `calloc`, `realloc`, or `NULL`.
2. **Writing `malloc(n)` instead of `malloc(n * sizeof(*arr))`:** `malloc` takes **bytes**, not element counts! Passing `10` for an `int` array allocates only `2.5` integers!
3. **Overwriting the only pointer to a heap block:** `int *p = malloc(16); p = malloc(32);` permanently leaks the first 16-byte block!
4. **Ignoring ownership in comments:** Always mark `// caller must free()` whenever a function returns newly allocated heap memory.

## Fun Hook

Back in CS 135, you created thousands of `cons` lists and never freed a single one because DrRacket's garbage collector paused silently in the background to rescue orphaned nodes. Real-time audio engines, spacecraft flight computers, and operating system kernels often avoid GC pauses altogether because losing 10 milliseconds mid-frame drops audio or misses hardware deadlines. `malloc` and `free` trade convenience for deterministic control.
