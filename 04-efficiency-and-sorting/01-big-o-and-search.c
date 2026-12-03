// 04-efficiency-and-sorting/01-big-o-and-search.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

int linear_search(const int a[], int len, int target);
int binary_search(const int a[], int len, int target, int *out_steps);
int lower_bound(const int a[], int len, int target);
long long triangular_pairs_sum(const int a[], int len);
int count_vowels_linear(const char *s);
int log2_floor(int n);

// linear_search(a, len, target) returns first index of target, or -1.
// requires: len >= 0, (len == 0 || a != NULL)
// time: O(len)
int linear_search(const int a[], int len, int target) {
  assert(len >= 0 && (len == 0 || a != NULL));
  for (int i = 0; i < len; ++i) {
    if (a[i] == target) {
      return i;
    }
  }
  return -1;
}

// binary_search(a, len, target, out_steps) searches sorted a[0..len-1].
// Returns an index where a[idx] == target, or -1 if absent.
// If out_steps != NULL, records how many loop comparisons ran.
// Note: mid = lo + (hi - lo) / 2 avoids (lo + hi) signed overflow!
// requires: len >= 0, (len == 0 || a != NULL), a sorted non-decreasing
// effects: mutates *out_steps when out_steps != NULL
// time: O(log len)
int binary_search(const int a[], int len, int target, int *out_steps) {
  assert(len >= 0 && (len == 0 || a != NULL));
  int lo = 0;
  int hi = len - 1;
  int steps = 0;
  while (lo <= hi) {
    ++steps;
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == target) {
      if (out_steps != NULL) { *out_steps = steps; }
      return mid;
    } else if (a[mid] < target) {
      lo = mid + 1;
    } else {
      hi = mid - 1;
    }
  }
  if (out_steps != NULL) { *out_steps = steps; }
  return -1;
}

// lower_bound(a, len, target) returns the smallest index i in [0, len]
// such that a[i] >= target (returns len if all elements < target).
// Invariant: answer is in [lo, hi], all indices < lo have a[k] < target,
// all indices >= hi have a[k] >= target.
// requires: len >= 0, (len == 0 || a != NULL), a sorted non-decreasing
// time: O(log len)
int lower_bound(const int a[], int len, int target) {
  assert(len >= 0 && (len == 0 || a != NULL));
  int lo = 0;
  int hi = len;
  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (a[mid] < target) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }
  return lo;
}

// triangular_pairs_sum(a, len) sums a[i] * a[j] over all 0 <= i < j < len.
// Even though j shrinks as i grows, total pairs = len*(len - 1)/2 = O(len^2).
// requires: len >= 0, (len == 0 || a != NULL)
// time: O(len^2)
long long triangular_pairs_sum(const int a[], int len) {
  assert(len >= 0 && (len == 0 || a != NULL));
  long long total = 0;
  for (int i = 0; i < len; ++i) {
    for (int j = i + 1; j < len; ++j) {
      total += (long long)a[i] * a[j];
    }
  }
  return total;
}

// count_vowels_linear(s) counts lowercase vowels in O(|s|) time.
// Contrast with writing "for (i = 0; i < strlen(s); ++i)", which calls
// O(|s|) strlen on EVERY step and silently degrades to O(|s|^2)!
// requires: s != NULL
// time: O(|s|)
int count_vowels_linear(const char *s) {
  assert(s != NULL);
  int count = 0;
  for (size_t i = 0; s[i] != '\0'; ++i) {
    char c = s[i];
    if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
      ++count;
    }
  }
  return count;
}

// log2_floor(n) computes floor(log2(n)) by halving n until 1.
// Demonstrates O(log n) step count directly.
// requires: n >= 1
// time: O(log n)
int log2_floor(int n) {
  assert(n >= 1);
  int k = 0;
  while (n > 1) {
    n /= 2;
    ++k;
  }
  return k;
}

int main(void) {
  // 1. Linear vs binary search on sorted array
  int sorted[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
  int n = 10;
  assert(linear_search(sorted, n, 23) == 5);
  assert(linear_search(sorted, n, 99) == -1);

  int steps = 0;
  assert(binary_search(sorted, n, 23, &steps) == 5);
  assert(steps <= 4);
  assert(binary_search(sorted, n, 99, &steps) == -1);
  assert(steps <= 4);

  // 2. Empty and single-element edge cases
  assert(binary_search(sorted, 0, 5, NULL) == -1);
  assert(binary_search(sorted, 1, 2, NULL) == 0);
  assert(binary_search(sorted, 1, 9, NULL) == -1);

  // 3. lower_bound with duplicates
  int dups[] = {10, 20, 20, 20, 30, 50};
  assert(lower_bound(dups, 6, 20) == 1);
  assert(lower_bound(dups, 6, 25) == 4);
  assert(lower_bound(dups, 6, 5) == 0);
  assert(lower_bound(dups, 6, 99) == 6);

  // 4. Binary search scales logarithmically on larger arrays
  int big[1024];
  for (int i = 0; i < 1024; ++i) {
    big[i] = i * 3;
  }
  assert(binary_search(big, 1024, 3069, &steps) == 1023);
  assert(steps <= 11); // 1024 elements searched in at most 11 checks!

  // 5. Quadratic triangular loop vs linear scans
  int small[] = {1, 2, 3, 4};
  assert(triangular_pairs_sum(small, 4) == 35); // 2+3+4 + 6+8 + 12
  assert(count_vowels_linear("waterloo") == 4);
  assert(log2_floor(1024) == 10);

  printf("01-big-o-and-search.c: all assertions passed!\n");
  printf("bsearch(1024) worst steps=%d, lower_bound(20)=%d, log2(1024)=%d\n",
         steps, lower_bound(dups, 6, 20), log2_floor(1024));
  return 0;
}
