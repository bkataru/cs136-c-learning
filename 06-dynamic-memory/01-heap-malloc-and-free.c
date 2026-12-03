// 06-dynamic-memory/01-heap-malloc-and-free.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int *make_squares_heap(int n);
int *make_zeroed_counts(int n);
char *strdup_c99(const char *s);
int *filter_positive_alloc(const int a[], int len, int *out_len);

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

int main(void) {
  // 1. Heap array survives past function return!
  int *sq = make_squares_heap(5);
  assert(sq != NULL);
  assert(sq[0] == 0 && sq[3] == 9 && sq[4] == 16);
  free(sq);
  sq = NULL; // defensive NULL prevents accidental use-after-free / double free
  free(sq);  // free(NULL) is guaranteed safe no-op by C99!

  // 2. Zero-initialized calloc
  int *zeros = make_zeroed_counts(4);
  assert(zeros != NULL);
  for (int i = 0; i < 4; ++i) {
    assert(zeros[i] == 0);
  }
  free(zeros);
  zeros = NULL;

  // 3. Mutable heap string copy
  char *msg = strdup_c99("hello heap");
  assert(msg != NULL && strcmp(msg, "hello heap") == 0);
  msg[0] = 'H';
  assert(strcmp(msg, "Hello heap") == 0);
  free(msg);
  msg = NULL;

  // 4. Exact-sized filter output
  int raw[] = {-5, 3, 0, 12, -1, 7};
  int out_n = 0;
  int *pos = filter_positive_alloc(raw, 6, &out_n);
  assert(out_n == 3 && pos != NULL);
  assert(pos[0] == 3 && pos[1] == 12 && pos[2] == 7);
  free(pos);
  pos = NULL;

  // Empty filter result
  int negs[] = {-1, -2, 0};
  int *none = filter_positive_alloc(negs, 3, &out_n);
  assert(out_n == 0 && none == NULL);

  printf("01-heap-malloc-and-free.c: all assertions passed!\n");
  printf("heap allocations verified clean and freed.\n");
  return 0;
}
