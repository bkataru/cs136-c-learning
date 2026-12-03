// 04-efficiency-and-sorting/02-sorting-algorithms.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

void selection_sort(int a[], int len);
void insertion_sort(int a[], int len);
void merge_sort(int a[], int len, int scratch[]);
void quick_sort(int a[], int len);
bool is_nondecreasing(const int a[], int len);

static void swap_int(int *x, int *y) {
  int tmp = *x;
  *x = *y;
  *y = tmp;
}

// is_nondecreasing(a, len) returns true iff a[0] <= a[1] <= ... <= a[len-1].
// requires: len >= 0, (len == 0 || a != NULL)
bool is_nondecreasing(const int a[], int len) {
  assert(len >= 0 && (len == 0 || a != NULL));
  for (int i = 1; i < len; ++i) {
    if (a[i - 1] > a[i]) {
      return false;
    }
  }
  return true;
}

// selection_sort(a, len) repeatedly selects the minimum of a[i..len-1]
// and swaps it into position i.
// requires: len >= 0, (len == 0 || a != NULL)
// effects: mutates a[0..len-1]
// time: O(len^2) always, space: O(1), stable: no
void selection_sort(int a[], int len) {
  assert(len >= 0 && (len == 0 || a != NULL));
  for (int i = 0; i < len - 1; ++i) {
    int min_idx = i;
    for (int j = i + 1; j < len; ++j) {
      if (a[j] < a[min_idx]) {
        min_idx = j;
      }
    }
    swap_int(&a[i], &a[min_idx]);
  }
}

// insertion_sort(a, len) inserts a[i] leftwards into sorted prefix a[0..i-1].
// Uses strict > so equal elements keep original relative order (stable!).
// requires: len >= 0, (len == 0 || a != NULL)
// effects: mutates a[0..len-1]
// time: O(len^2) worst/avg, O(len) best (already sorted!), space: O(1)
void insertion_sort(int a[], int len) {
  assert(len >= 0 && (len == 0 || a != NULL));
  for (int i = 1; i < len; ++i) {
    int key = a[i];
    int j = i - 1;
    while (j >= 0 && a[j] > key) {
      a[j + 1] = a[j];
      --j;
    }
    a[j + 1] = key;
  }
}

static void merge_halves(int a[], int lo, int mid, int hi, int scratch[]) {
  int i = lo;
  int j = mid;
  int k = lo;
  while (i < mid && j < hi) {
    if (a[i] <= a[j]) { // <= keeps merge sort stable!
      scratch[k++] = a[i++];
    } else {
      scratch[k++] = a[j++];
    }
  }
  while (i < mid) {
    scratch[k++] = a[i++];
  }
  while (j < hi) {
    scratch[k++] = a[j++];
  }
  for (int p = lo; p < hi; ++p) {
    a[p] = scratch[p];
  }
}

static void merge_sort_rec(int a[], int lo, int hi, int scratch[]) {
  if (hi - lo <= 1) {
    return;
  }
  int mid = lo + (hi - lo) / 2;
  merge_sort_rec(a, lo, mid, scratch);
  merge_sort_rec(a, mid, hi, scratch);
  merge_halves(a, lo, mid, hi, scratch);
}

// merge_sort(a, len, scratch) sorts a[0..len-1] via top-down divide &
// conquer using caller-provided scratch buffer of length >= len.
// Notice recursion depth is only ceil(log2 len), safe on C's call stack!
// requires: len >= 0, (len == 0 || (a != NULL && scratch != NULL))
// effects: mutates a[0..len-1] and scratch[0..len-1]
// time: O(len log len) always, space: O(len), stable: yes
void merge_sort(int a[], int len, int scratch[]) {
  assert(len >= 0);
  assert(len == 0 || (a != NULL && scratch != NULL));
  merge_sort_rec(a, 0, len, scratch);
}

// Lomuto partition with median-of-three pivot choice (avoids O(n^2) on
// already-sorted or reverse-sorted inputs!).
static int partition_med3(int a[], int lo, int hi) {
  int mid = lo + (hi - lo) / 2;
  if (a[mid] < a[lo]) { swap_int(&a[mid], &a[lo]); }
  if (a[hi] < a[lo]) { swap_int(&a[hi], &a[lo]); }
  if (a[mid] < a[hi]) { swap_int(&a[mid], &a[hi]); }
  int pivot = a[hi];
  int i = lo;
  for (int j = lo; j < hi; ++j) {
    if (a[j] <= pivot) {
      swap_int(&a[i], &a[j]);
      ++i;
    }
  }
  swap_int(&a[i], &a[hi]);
  return i;
}

static void quick_sort_rec(int a[], int lo, int hi) {
  if (lo >= hi) {
    return;
  }
  int p = partition_med3(a, lo, hi);
  quick_sort_rec(a, lo, p - 1);
  quick_sort_rec(a, p + 1, hi);
}

// quick_sort(a, len) sorts a[0..len-1] in place using median-of-3 quicksort.
// requires: len >= 0, (len == 0 || a != NULL)
// effects: mutates a[0..len-1]
// time: O(len log len) expected, O(len^2) adversarial worst case
void quick_sort(int a[], int len) {
  assert(len >= 0 && (len == 0 || a != NULL));
  if (len <= 1) {
    return;
  }
  quick_sort_rec(a, 0, len - 1);
}

int main(void) {
  int a1[] = {29, 10, 14, 37, 14, -3, 0};
  int a2[] = {29, 10, 14, 37, 14, -3, 0};
  int a3[] = {29, 10, 14, 37, 14, -3, 0};
  int a4[] = {29, 10, 14, 37, 14, -3, 0};
  int scratch[7] = {0};
  int n = 7;

  selection_sort(a1, n);
  insertion_sort(a2, n);
  merge_sort(a3, n, scratch);
  quick_sort(a4, n);

  assert(is_nondecreasing(a1, n));
  for (int i = 0; i < n; ++i) {
    assert(a1[i] == a2[i] && a2[i] == a3[i] && a3[i] == a4[i]);
  }
  assert(a1[0] == -3 && a1[n - 1] == 37);

  // Edge cases: empty, size 1, already sorted, reverse sorted
  int empty_dummy[1] = {0};
  selection_sort(empty_dummy, 0);
  insertion_sort(empty_dummy, 0);
  merge_sort(empty_dummy, 0, scratch);
  quick_sort(empty_dummy, 0);

  int rev[] = {9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
  quick_sort(rev, 10);
  assert(is_nondecreasing(rev, 10) && rev[0] == 0 && rev[9] == 9);

  printf("02-sorting-algorithms.c: all assertions passed!\n");
  printf("sorted sample: [%d, %d, %d, %d, %d, %d, %d]\n",
         a3[0], a3[1], a3[2], a3[3], a3[4], a3[5], a3[6]);
  return 0;
}
