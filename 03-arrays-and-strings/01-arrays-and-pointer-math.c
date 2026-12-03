// 03-arrays-and-strings/01-arrays-and-pointer-math.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define MATRIX_COLS 3

int array_sum(const int a[], int len);
int array_sum_ptr(const int *begin, const int *end);
int *find_first_mutable(int *a, int len, int target);
void reverse_array(int a[], int len);
int sum_matrix_diagonal(int m[][MATRIX_COLS], int rows);
size_t decayed_param_size(const int a[]);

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

// decayed_param_size(a) proves that sizeof(a) inside a function measures
// a pointer (sizeof(int *)), NOT the caller's array byte count.
size_t decayed_param_size(const int a[]) {
  (void)a; // silences unused-parameter warning cleanly
  return sizeof(const int *);
}

int main(void) {
  // 1. Partial initializer pads remaining elements with 0
  int arr[5] = {10, 20, 30};
  assert(arr[3] == 0 && arr[4] == 0);
  assert(sizeof(arr) == 5 * sizeof(int));

  // 2. Array decay: arr is &arr[0], pointer math scales by sizeof(int)
  int *base = arr;
  assert(base == &arr[0]);
  assert(*(base + 2) == arr[2]);
  assert(*(arr + 1) == 20);
  ptrdiff_t dist = (&arr[4]) - (&arr[1]);
  assert(dist == 3); // element distance, NOT byte distance (12)!

  // 3. sizeof inside a function sees pointer size, not array length
  assert(decayed_param_size(arr) == sizeof(int *));

  // 4. Indexing vs half-open pointer range [begin, end)
  assert(array_sum(arr, 5) == 60);
  assert(array_sum_ptr(arr, arr + 5) == 60);
  assert(array_sum_ptr(arr + 1, arr + 3) == 50); // arr[1] + arr[2]

  // 5. Mutating an element returned by pointer
  int *slot = find_first_mutable(arr, 5, 20);
  assert(slot != NULL && *slot == 20);
  *slot = 200;
  assert(arr[1] == 200);
  assert(find_first_mutable(arr, 5, 999) == NULL);

  // 6. In-place reversal (odd, even, length 1, length 0)
  reverse_array(arr, 5);
  assert(arr[0] == 0 && arr[1] == 0 && arr[2] == 30);
  assert(arr[3] == 200 && arr[4] == 10);
  reverse_array(arr, 0);

  // 7. 2D row-major array
  int grid[2][MATRIX_COLS] = {
    {1, 2, 3},
    {4, 5, 6}
  };
  assert(sum_matrix_diagonal(grid, 2) == 6); // 1 + 5
  assert(&grid[1][0] - &grid[0][0] == MATRIX_COLS);

  printf("01-arrays-and-pointer-math.c: all assertions passed!\n");
  printf("sum=%d, ptr_dist=%td, diag=%d\n",
         array_sum(arr, 5), dist, sum_matrix_diagonal(grid, 2));
  return 0;
}
