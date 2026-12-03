# 03-01: Stack Arrays, Decay, and Pointer Arithmetic

**File:** `01-arrays-and-pointer-math.c` (compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic`)

## Learning Goals

By the end of this lesson you can:

1. Draw a contiguous stack array in memory with byte offsets and explain partial initialization zero-padding.
2. Explain **array-to-pointer decay** and why `sizeof(a)` lies inside a function parameter.
3. Translate any array expression `a[i]` into pointer arithmetic `*(a + i)` and compute pointer difference `q - p`.
4. Iterate arrays cleanly with half-open pointer ranges `[begin, end)`.
5. Explain why 2D arrays require the column count (`int m[][MATRIX_COLS]`) in parameter signatures.

---

## 1. Contiguous Layout and Partial Initialization

In Racket, a list of 5 numbers is 5 scattered `cons` boxes linked by pointers. In C, `int arr[5] = {10, 20, 30};` allocates **one uninterrupted block** of $5 \times \text{sizeof(int)}$ bytes (20 bytes on systems with 4-byte `int`s) right inside `main`'s stack frame:

```text
Address:   0x1000     0x1004     0x1008     0x100C     0x1010
         +----------+----------+----------+----------+----------+
arr:     |    10    |    20    |    30    |     0    |     0    |
         +----------+----------+----------+----------+----------+
Index:     arr[0]     arr[1]     arr[2]     arr[3]     arr[4]
```

Two rules from `01-arrays-and-pointer-math.c`:
1. If you provide fewer initializers than slots (`{10, 20, 30}` for size `5`), C zero-fills the remaining slots (`arr[3] == 0`, `arr[4] == 0`). So `int arr[5] = {0};` zeros the whole array cleanly. Leave off `= ...` (`int arr[5];`) and every slot holds stack garbage!
2. In the frame where `arr` was declared as an array, `sizeof(arr)` equals the full byte count: `5 * sizeof(int) == 20`.
3. **UW CS 136 VLA ban:** Although C99 allows Variable Length Arrays whose size is a runtime variable (`int a[n];`), CS 136 forbids VLAs because they cannot be statically checked or safely resized and risk silent stack overflow. Always size stack arrays with a compile-time constant or a `#define` macro (`#define MATRIX_COLS 3`); use `malloc` (Unit 06) when the size depends on runtime input.

---

## 2. Array Decay and the `sizeof` Trap

Watch what happens the moment you pass `arr` into a function:

```c
// array_sum(a, len) returns the sum of a[0..len-1].
// Note: const int a[] and const int *a are identical parameter types in C!
// requires: len >= 0, (len == 0 || a != NULL)
// time: O(len)
int array_sum(const int a[], int len) {
  assert(len >= 0);
  assert(len == 0 || a != NULL);
  int total = 0;
  for (int i = 0; i < len; ++i) {
    total += a[i];
  }
  return total;
}
```

C **never copies an entire array** onto the stack on a function call (imagine copying a 10-million-int array!). Instead, an array expression in almost every context automatically converts (**decays**) into a pointer to its very first element: `&arr[0]`.

Because `a` inside a function parameter is really `const int *a`:
- `sizeof(a)` inside a function sees a pointer (8 bytes on 64-bit), NOT 20 bytes! That is why **every C array function takes `len` as a separate parameter**.

```c
// decayed_param_size(a) proves that sizeof(a) inside a function measures
// a pointer (sizeof(int *)), NOT the caller's array byte count.
size_t decayed_param_size(const int a[]) {
  (void)a; // silences unused-parameter warning cleanly
  return sizeof(const int *);
}
```

---

## 3. Pointer Arithmetic: `p + i` Scales by `sizeof(*p)`

Suppose `base` points to `arr[0]` at address `0x1000`, and `sizeof(int) == 4`. What address is `base + 2`?

**Not** `0x1002`! C automatically multiplies the offset by `sizeof(*base)`:

$$\text{address}(base + i) = \text{address}(base) + i \times \text{sizeof}(*base)$$

So `base + 2` equals `0x1000 + 2 * 4 = 0x1008`, which is the exact address of `arr[2]`! In fact, C defines `a[i]` as pure shorthand for `*(a + i)`.

Look at Section 2 of `01-arrays-and-pointer-math.c`:

```c
  // 2. Array decay: arr is &arr[0], pointer math scales by sizeof(int)
  int *base = arr;
  assert(base == &arr[0]);
  assert(*(base + 2) == arr[2]);
  assert(*(arr + 1) == 20);
  ptrdiff_t dist = (&arr[4]) - (&arr[1]);
  assert(dist == 3); // element distance, NOT byte distance (12)!
```

Subtracting two pointers into the same array (`(&arr[4]) - (&arr[1])`) divides the byte gap (`12`) by `sizeof(int)` (`4`), returning the **element count** `3` with signed type `ptrdiff_t` (printed with `%td`).

---

## 4. Iterating with Half-Open Pointer Ranges `[begin, end)`

Because `arr + 5` (one element *past* the last valid slot `arr[4]`) is explicitly legal in C as an address for comparisons (you just cannot dereference `*(arr + 5)`!), C programmers often loop directly with pointers:

```c
// array_sum_ptr(begin, end) sums the half-open range [begin, end) using
// pointer iteration instead of an integer index.
// requires: begin <= end (both into the same array, or both NULL)
// time: O(end - begin)
int array_sum_ptr(const int *begin, const int *end) {
  assert((begin == NULL && end == NULL) || (begin != NULL && end != NULL));
  if (begin == NULL) {
    return 0;
  }
  assert(begin <= end);
  int total = 0;
  for (const int *p = begin; p < end; ++p) {
    total += *p;
  }
  return total;
}
```

Trace `array_sum_ptr(arr + 1, arr + 3)`: `p` visits `arr + 1` (`20`) and `arr + 2` (`30`), stops when `p == arr + 3`, and returns `50`.

And functions can also return a pointer straight to a slot inside the caller's array:

```c
// find_first_mutable(a, len, target) returns a pointer to the first element
// equal to target, or NULL if absent.
// requires: len >= 0, (len == 0 || a != NULL)
// time: O(len)
int *find_first_mutable(int *a, int len, int target) {
  assert(len >= 0);
  assert(len == 0 || a != NULL);
  for (int i = 0; i < len; ++i) {
    if (a[i] == target) {
      return a + i; // same address as &a[i]
    }
  }
  return NULL;
}
```

Because `arr` lives in `main`'s stack frame, returning `a + i` is safe (not dangling!), allowing `main` to write `*slot = 200;` and mutate `arr[1]` directly.

---

## 5. In-Place Reversal and 2D Row-Major Arrays

Look how `reverse_array` translates Unit 00's `vector-reverse!` into clean C:

```c
// reverse_array(a, len) reverses a[0..len-1] in place in O(1) extra space.
// requires: len >= 0, (len == 0 || a != NULL)
// effects: mutates a[0..len-1]
// time: O(len)
void reverse_array(int a[], int len) {
  assert(len >= 0);
  assert(len == 0 || a != NULL);
  int left = 0;
  int right = len - 1;
  while (left < right) {
    int tmp = a[left];
    a[left] = a[right];
    a[right] = tmp;
    ++left;
    --right;
  }
}
```

Now look at 2D arrays (`int grid[2][3]`): RAM is strictly 1-dimensional! C stores `grid` **row-major**, laying Row 0 right next to Row 1:

```text
grid[0][0], grid[0][1], grid[0][2],  grid[1][0], grid[1][1], grid[1][2]
  offset 0    offset 1    offset 2     offset 3    offset 4    offset 5
```

To turn `m[r][c]` into a 1D offset, C computes `r * COLS + c`. That formula needs `COLS`, which is why 2D parameters can omit `rows` (`m[][MATRIX_COLS]`) but **must** specify the column count:

```c
// sum_matrix_diagonal(m, rows) sums m[i][i] for a rows x MATRIX_COLS grid.
// Notice the column bound MATRIX_COLS MUST be known at compile time so C
// computes row stride = MATRIX_COLS * sizeof(int).
// requires: rows >= 0 && rows <= MATRIX_COLS, (rows == 0 || m != NULL)
int sum_matrix_diagonal(int m[][MATRIX_COLS], int rows) {
  assert(rows >= 0 && rows <= MATRIX_COLS);
  assert(rows == 0 || m != NULL);
  int total = 0;
  for (int i = 0; i < rows; ++i) {
    total += m[i][i];
  }
  return total;
}
```

This helper takes `int m[][MATRIX_COLS]` without `const` on purpose:
ISO C99 (before C23) has no implicit conversion that adds `const`
inside a pointer-to-array parameter, so `const int (*)[MATRIX_COLS]`
refuses the plain `int (*)[MATRIX_COLS]` that a mutable argument like
`int grid[2][MATRIX_COLS]` decays to, and `-Werror` rejects the call.
C99 2D array helpers therefore omit `const`; if you keep `const` in
the signature, declare the argument array `const` at the call site
too, so the two pointer types match exactly.

Notice `&grid[1][0] - &grid[0][0] == MATRIX_COLS` in `main` proves row-major adjacency empirically!

The `rows <= MATRIX_COLS` requirement is not red tape: `m[i][i]` reads column `i` as well as row `i`, and column `i` only exists when `i < MATRIX_COLS`, so a grid with more rows than columns would send the diagonal walk past the end of each row into garbage (or out of the array entirely).

---

## Gotchas Checklist

1. **Out-of-bounds indexing `a[len]` or `a[-1]`:** C does *no* runtime bounds checking. Accessing one past the end corrupts neighboring stack variables silently (or trips AddressSanitizer).
2. **`sizeof(arr) / sizeof(arr[0])` inside a helper function:** Works only in the scope where `arr` was declared with brackets (`int arr[5]`). Inside any function taking `int arr[]`, it divides pointer size (`8`) by `int` size (`4`) and gives `2` regardless of array length!
3. **Subtracting pointers from two different arrays:** `p - q` is only defined when `p` and `q` point into the *same* array (or one-past-end).
4. **Dereferencing the one-past-end pointer `end`:** Forming `arr + len` is legal; reading `*(arr + len)` is Undefined Behavior.

## Fun Hook

In C, because `a[i]` is literally defined as `*(a + i)`, and integer addition is commutative (`a + i == i + a`), the expression `2[arr]` compiles cleanly and returns `arr[2]`! Please never put `2[arr]` in production code or CS 136 assignments, though it wins bar bets and proves you genuinely understand array decay.
