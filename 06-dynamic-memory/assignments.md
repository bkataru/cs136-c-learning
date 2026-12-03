# Unit 06 Assignments: Dynamic Memory (`malloc`, `free`, `realloc`, 2D Grids)

**Rules:**
- Attempt **Part A (Problems 1-3) on paper first** before compiling anything.
- Implement **Part B (Problems 4-10)** in `solutions.c` using C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`).
- Every line at most 80 characters. Include `// fn(...)`, `// requires:`, `// effects:` (explicitly stating `caller must free()`!), and `// time:` contracts. Free every single allocation cleanly!

---

## Part A: Paper Heap-Bug Hunt (In-Class)

### Problem 1: Name All 4 Heap Bugs
Identify the exact memory bug (leak, UAF, double-free, or heap overflow) in each snippet before compiling:

```text
/* Snippet A */
char *s = malloc(5);
strcpy(s, "hello");

/* Snippet B */
int *p = malloc(sizeof(*p) * 4);
p = calloc(4, sizeof(*p));
free(p);

/* Snippet C */
int *x = malloc(sizeof(*x));
*x = 10;
free(x);
printf("%d\n", *x);

/* Snippet D */
int *arr = malloc(10 * sizeof(*arr));
int *alias = arr;
free(arr);
free(alias);
```

### Problem 2: `realloc` Leak Bug
Why does this naive resizing snippet violate clean heap hygiene when `realloc` runs out of memory?
```text
void grow(int **p, int new_n) {
  *p = realloc(*p, (size_t)new_n * sizeof(**p));
}
```

### Problem 3: Inside-Out Destruction Order
Why does `destroy_pair_broken` trigger a use-after-free under ASan/Valgrind, and why does `create_grid_broken` leak memory if the 3rd row allocation fails?
```text
void destroy_pair_broken(DynVec *v) {
  free(v);
  free(v->data);
}
```

---

## Part B: Coding Problems

### Problem 4: `iota_alloc` *(easy)*
Write `int *iota_alloc(int start, int count)` (`requires: count >= 0`, and `start + count - 1` must fit in `int`) allocating and returning `[start, start + 1, ..., start + count - 1]`. Return `NULL` cleanly when `count == 0`.

### Problem 5: `concat_arrays` *(easy)*
Write `int *concat_arrays(const int a[], int na, const int b[], int nb)` (`requires: na >= 0, nb >= 0`, and `na + nb` must not overflow `int`) allocating and returning a fresh array containing all `na` elements of `a` followed by all `nb` elements of `b`. Return `NULL` if `na + nb == 0`.

### Problem 6: `str_join` *(medium)*
Write `char *str_join(const char *const words[], int count, const char *sep)` joining `words[0..count-1]` on the heap with separator `sep` between adjacent words (`""` allocated on the heap when `count == 0`). Compute the exact total byte length first so you allocate **once** in $O(\text{total output length})$ time!
Example: `{"cs135", "cs136", "c99"}` with `" -> "` gives `"cs135 -> cs136 -> c99"`.

### Problem 7: `str_dup_range` *(easy-medium)*
Write `char *str_dup_range(const char *s, size_t start, size_t end)` (`requires: s != NULL, start <= end <= strlen(s)`) allocating a fresh null-terminated substring covering half-open indices `[start, end)`.
Example: `str_dup_range("Waterloo", 2, 5)` returns `"ter"`.

### Problem 8: `dyn_shrink_to_fit` *(medium)*
Write `int dyn_shrink_to_fit(int **data, int len, int *cap)` (`requires: data != NULL, cap != NULL, len >= 0, *cap >= len`) that safely reallocates `*data` down to `max(len, 1)` elements, updates `*cap`, and returns the new capacity without losing `*data` if `realloc` returns `NULL`.

### Problem 9 & 10: 2D Heap Matrix (`matrix2d_create`, `matrix2d_destroy`, `matrix2d_transpose`) *(challenge)*
Write three functions managing a heap-allocated `rows x cols` 2D grid (`int **` spine pointing to `rows` separate zeroed row arrays):
1. `int **matrix2d_create(int rows, int cols)` (`requires: rows >= 1, cols >= 1`): allocates the spine and every row via `calloc`; if any row allocation fails, frees every *earlier* row and the spine cleanly before returning `NULL`.
2. `void matrix2d_destroy(int **grid, int rows)`: frees rows `0..rows-1`, then frees `grid` (safe no-op if `grid == NULL`).
3. `int **matrix2d_transpose(int *const *grid, int rows, int cols)`: returns a freshly allocated `cols x rows` transposed matrix where `t[c][r] == grid[r][c]`.
