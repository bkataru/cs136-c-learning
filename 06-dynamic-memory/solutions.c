// 06-dynamic-memory/solutions.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int *iota_alloc(int start, int count);
int *concat_arrays(const int a[], int na, const int b[], int nb);
char *str_join(const char *const words[], int count, const char *sep);
char *str_dup_range(const char *s, size_t start, size_t end);
int dyn_shrink_to_fit(int **data, int len, int *cap);
int **matrix2d_create(int rows, int cols);
void matrix2d_destroy(int **grid, int rows);
int **matrix2d_transpose(int *const *grid, int rows, int cols);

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

int main(void) {
  // Problem 4: iota_alloc
  int *seq = iota_alloc(10, 4);
  assert(seq != NULL && seq[0] == 10 && seq[3] == 13);
  free(seq);
  assert(iota_alloc(5, 0) == NULL);

  // Problem 5: concat_arrays
  int a[] = {1, 2};
  int b[] = {7, 8, 9};
  int *cat = concat_arrays(a, 2, b, 3);
  assert(cat != NULL && cat[0] == 1 && cat[1] == 2);
  assert(cat[2] == 7 && cat[4] == 9);
  free(cat);

  // Problem 6: str_join
  const char *words[] = {"cs135", "cs136", "c99"};
  char *joined = str_join(words, 3, " -> ");
  assert(joined != NULL && strcmp(joined, "cs135 -> cs136 -> c99") == 0);
  free(joined);
  char *empty_join = str_join(words, 0, ",");
  assert(empty_join != NULL && strcmp(empty_join, "") == 0);
  free(empty_join);

  // Problem 7: str_dup_range
  char *sub = str_dup_range("Waterloo", 2, 5);
  assert(sub != NULL && strcmp(sub, "ter") == 0);
  free(sub);

  // Problem 8: dyn_shrink_to_fit
  int cap = 16;
  int *buf = malloc((size_t)cap * sizeof(*buf));
  assert(buf != NULL);
  buf[0] = 11;
  buf[1] = 22;
  int new_cap = dyn_shrink_to_fit(&buf, 2, &cap);
  assert(new_cap == 2 && cap == 2 && buf[0] == 11 && buf[1] == 22);
  free(buf);

  // Problem 9 & 10: 2D dynamic matrix create, transpose, destroy
  int **m = matrix2d_create(2, 3);
  assert(m != NULL);
  m[0][0] = 1; m[0][1] = 2; m[0][2] = 3;
  m[1][0] = 4; m[1][1] = 5; m[1][2] = 6;
  int **tr = matrix2d_transpose(m, 2, 3);
  assert(tr != NULL);
  assert(tr[0][0] == 1 && tr[0][1] == 4);
  assert(tr[2][0] == 3 && tr[2][1] == 6);
  matrix2d_destroy(m, 2);
  matrix2d_destroy(tr, 3);

  printf("solutions.c: all assertions passed!\n");
  return 0;
}
