# Unit 06 Answers & Explanations

All code solutions below match `solutions.c` verbatim (compiled cleanly under `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`).

---

## Part A: Paper Heap-Bug Hunt

### Problem 1: Four Heap Bugs
- **Snippet A (Heap buffer overflow):** `"hello"` requires **6** bytes (`'h','e','l','l','o','\0'`). `malloc(5)` leaves no space for `'\0'`, overflowing 1 byte past the block!
- **Snippet B (Memory leak):** `p = calloc(...)` overwrites the only pointer to the first `malloc` block without calling `free(p)` first. Those `4 * sizeof(int)` bytes leak permanently.
- **Snippet C (Use-after-free):** `*x` reads freed heap memory right after `free(x)`. Set `x = NULL;` after `free(x)`.
- **Snippet D (Double free):** `alias` and `arr` point to the **same** heap block. Calling `free(alias)` after `free(arr)` frees an already-freed block (**Undefined Behavior** / ASan crash).

### Problem 2: `realloc` Leak
If `realloc(*p, ...)` fails and returns `NULL`, writing `*p = realloc(...)` directly overwrites `*p` with `NULL`, permanently leaking the original heap buffer. Store `int *tmp = realloc(...);`, check `if (tmp != NULL)`, and only then update `*p = tmp;`.

### Problem 3: Destruction Order & Partial Rollback
- Calling `free(v)` first returns `v`'s bytes back to the heap allocator. Reading `v->data` on the very next line is a **use-after-free**. Always free inner pointers (`free(v->data);`) before freeing the enclosing struct (`free(v);`).
- In a 2D `int **` grid, if row `2` returns `NULL`, rows `0` and `1` are already allocated on the heap! Calling `free(grid)` alone leaks rows `0` and `1`. Loop `r` from `0` up to `failed_row - 1` freeing each row first, then `free(grid)`.

---

## Part B: Coding Solutions

### Problem 4: `iota_alloc`

```c
// iota_alloc(start, count) returns [start, start+1, ..., start+count-1].
// requires: count >= 0, start + count - 1 fits in int
// effects: allocates heap memory (NULL if count == 0); caller must free()
int *iota_alloc(int start, int count) {
  assert(count >= 0);
  assert(count == 0 || (long long)start + (count - 1) <= INT_MAX);
  if (count == 0) {
    return NULL;
  }
  int *arr = malloc((size_t)count * sizeof(*arr));
  if (arr == NULL) {
    return NULL;
  }
  for (int i = 0; i < count; ++i) {
    arr[i] = start + i;
  }
  return arr;
}
```

### Problem 5: `concat_arrays`

```c
// concat_arrays(a, na, b, nb) allocates a new array holding a followed by b.
// requires: na >= 0, nb >= 0, na + nb fits in int,
//           (na == 0 || a != NULL), (nb == 0 || b != NULL)
// effects: allocates heap memory (NULL if na + nb == 0); caller must free()
int *concat_arrays(const int a[], int na, const int b[], int nb) {
  assert(na >= 0 && nb >= 0);
  assert(na <= INT_MAX - nb);
  assert(na == 0 || a != NULL);
  assert(nb == 0 || b != NULL);
  int total = na + nb;
  if (total == 0) {
    return NULL;
  }
  int *out = malloc((size_t)total * sizeof(*out));
  if (out == NULL) {
    return NULL;
  }
  for (int i = 0; i < na; ++i) {
    out[i] = a[i];
  }
  for (int j = 0; j < nb; ++j) {
    out[na + j] = b[j];
  }
  return out;
}
```

### Problem 6: `str_join`

```c
// str_join(words, count, sep) joins words[0..count-1] separated by sep on
// the heap. Returns heap-allocated "" when count == 0.
// requires: count >= 0, (count == 0 || words != NULL), sep != NULL
// effects: allocates heap memory; caller must free()
// time: O(total output length)
char *str_join(const char *const words[], int count, const char *sep) {
  assert(count >= 0 && sep != NULL);
  assert(count == 0 || words != NULL);
  if (count == 0) {
    char *empty = malloc(1);
    if (empty != NULL) { empty[0] = '\0'; }
    return empty;
  }
  size_t sep_len = strlen(sep);
  size_t total_len = (size_t)(count - 1) * sep_len;
  for (int i = 0; i < count; ++i) {
    assert(words[i] != NULL);
    total_len += strlen(words[i]);
  }
  char *res = malloc(total_len + 1);
  if (res == NULL) {
    return NULL;
  }
  size_t pos = 0;
  for (int i = 0; i < count; ++i) {
    if (i > 0) {
      for (size_t k = 0; k < sep_len; ++k) {
        res[pos++] = sep[k];
      }
    }
    size_t wlen = strlen(words[i]);
    for (size_t k = 0; k < wlen; ++k) {
      res[pos++] = words[i][k];
    }
  }
  res[pos] = '\0';
  return res;
}
```

Notice two engineering details:
1. Why return a heap-allocated `malloc(1)` empty string `""` instead of literal `""` when `count == 0`? Because the contract promises `caller must free()`! Returning literal `""` and expecting the caller to call `free()` would crash!
2. Tracking `pos` while writing directly takes $O(\text{output length})$ total time, avoiding repeated `strcat` rescans ($O(n^2)$).

### Problem 7: `str_dup_range`

```c
// str_dup_range(s, start, end) returns a heap copy of s[start..end-1].
// requires: s != NULL, start <= end <= strlen(s)
// effects: allocates heap memory; caller must free()
char *str_dup_range(const char *s, size_t start, size_t end) {
  assert(s != NULL);
  size_t slen = strlen(s);
  assert(start <= end && end <= slen);
  size_t n = end - start;
  char *slice = malloc(n + 1);
  if (slice == NULL) {
    return NULL;
  }
  for (size_t i = 0; i < n; ++i) {
    slice[i] = s[start + i];
  }
  slice[n] = '\0';
  return slice;
}
```

### Problem 8: `dyn_shrink_to_fit`

```c
// dyn_shrink_to_fit(data, len, cap) shrinks *data down to max(len, 1) slots
// safely via realloc, updating *cap and returning the new capacity.
// requires: data != NULL, cap != NULL, len >= 0, *cap >= len
// effects: may reallocate *data and mutate *cap
int dyn_shrink_to_fit(int **data, int len, int *cap) {
  assert(data != NULL && cap != NULL && len >= 0 && *cap >= len);
  int target = (len > 0) ? len : 1;
  if (target == *cap) {
    return *cap;
  }
  int *tmp = realloc(*data, (size_t)target * sizeof(*tmp));
  if (tmp != NULL) {
    *data = tmp;
    *cap = target;
  }
  return *cap;
}
```

### Problem 9 & 10: `matrix2d_create`, `matrix2d_destroy`, `matrix2d_transpose`

```c
// matrix2d_create(rows, cols) allocates a zero-initialized rows x cols heap
// grid (array of row pointers). Cleans up cleanly if any inner row fails.
// requires: rows >= 1, cols >= 1
// effects: allocates heap memory; caller must call matrix2d_destroy()
int **matrix2d_create(int rows, int cols) {
  assert(rows >= 1 && cols >= 1);
  int **grid = malloc((size_t)rows * sizeof(*grid));
  if (grid == NULL) {
    return NULL;
  }
  for (int r = 0; r < rows; ++r) {
    grid[r] = calloc((size_t)cols, sizeof(*(grid[r])));
    if (grid[r] == NULL) {
      matrix2d_destroy(grid, r); // free ONLY the rows [0..r-1] allocated!
      return NULL;
    }
  }
  return grid;
}

// matrix2d_destroy(grid, rows) frees rows 0..rows-1, then the outer spine.
// effects: frees grid and all its row arrays
void matrix2d_destroy(int **grid, int rows) {
  if (grid == NULL) {
    return;
  }
  for (int r = 0; r < rows; ++r) {
    free(grid[r]);
  }
  free(grid);
}

// matrix2d_transpose(grid, rows, cols) returns a new cols x rows transpose.
// requires: grid != NULL, rows >= 1, cols >= 1
// effects: allocates heap matrix; caller must call matrix2d_destroy(..., cols)
int **matrix2d_transpose(int *const *grid, int rows, int cols) {
  assert(grid != NULL && rows >= 1 && cols >= 1);
  int **t = matrix2d_create(cols, rows);
  if (t == NULL) {
    return NULL;
  }
  for (int r = 0; r < rows; ++r) {
    for (int c = 0; c < cols; ++c) {
      t[c][r] = grid[r][c];
    }
  }
  return t;
}
```

Look closely at the parameter type `int *const *grid` on `matrix2d_transpose`: why not `const int **grid`? Because in C99, an `int **` cannot silently convert to `const int **` (adding `const` only one level deep is fine, two levels deep opens a subtle type hole!), whereas `int *const *grid` converts cleanly from `int **` while still keeping the row-pointer spine read-only!
