// 04-efficiency-and-sorting/solutions.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

int count_occurrences_sorted(const int a[], int len, int target);
int integer_sqrt_bsearch(int n);
int find_peak_index(const int a[], int len);
void insertion_sort_desc(int a[], int len);
void merge_sorted_arrays(const int a[], int na,
                         const int b[], int nb, int out[]);
void dutch_national_flag(int a[], int len);
bool pair_sum_sorted(const int a[], int len, int target,
                     int *out_i, int *out_j);
bool are_anagrams_ascii(const char *s1, const char *s2);

static int lower_bound_local(const int a[], int len, int target) {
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

static int upper_bound_local(const int a[], int len, int target) {
  int lo = 0;
  int hi = len;
  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (a[mid] <= target) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }
  return lo;
}

// count_occurrences_sorted(a, len, target) counts copies of target in a
// using two binary searches (upper_bound - lower_bound).
// requires: len >= 0, (len == 0 || a != NULL), a sorted non-decreasing
// time: O(log len)
int count_occurrences_sorted(const int a[], int len, int target) {
  assert(len >= 0 && (len == 0 || a != NULL));
  return upper_bound_local(a, len, target) - lower_bound_local(a, len, target);
}

// integer_sqrt_bsearch(n) returns floor(sqrt(n)) via binary search without
// multiplying mid * mid (uses mid <= n / mid to stay overflow-free!).
// requires: n >= 0
// time: O(log n)
int integer_sqrt_bsearch(int n) {
  assert(n >= 0);
  if (n <= 1) {
    return n;
  }
  int lo = 1;
  int hi = n;
  int ans = 1;
  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    if (mid <= n / mid) {
      ans = mid;
      lo = mid + 1;
    } else {
      hi = mid - 1;
    }
  }
  return ans;
}

// find_peak_index(a, len) returns an index p where a[p] is not smaller
// than any existing neighbor in O(log len) time.
// requires: len >= 1, a != NULL
// time: O(log len)
int find_peak_index(const int a[], int len) {
  assert(len >= 1 && a != NULL);
  int lo = 0;
  int hi = len - 1;
  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (a[mid] < a[mid + 1]) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }
  return lo;
}

// insertion_sort_desc(a, len) sorts a[0..len-1] into non-increasing order.
// requires: len >= 0, (len == 0 || a != NULL)
// effects: mutates a[0..len-1]
// time: O(len^2) worst, O(len) if already descending
void insertion_sort_desc(int a[], int len) {
  assert(len >= 0 && (len == 0 || a != NULL));
  for (int i = 1; i < len; ++i) {
    int key = a[i];
    int j = i - 1;
    while (j >= 0 && a[j] < key) {
      a[j + 1] = a[j];
      --j;
    }
    a[j + 1] = key;
  }
}

// merge_sorted_arrays(a, na, b, nb, out) merges two sorted arrays into out.
// requires: na >= 0, nb >= 0, out has capacity >= na + nb
// effects: mutates out[0..na+nb-1]
// time: O(na + nb)
void merge_sorted_arrays(const int a[], int na,
                         const int b[], int nb, int out[]) {
  assert(na >= 0 && nb >= 0);
  assert(na == 0 || a != NULL);
  assert(nb == 0 || b != NULL);
  assert((na + nb) == 0 || out != NULL);
  int i = 0;
  int j = 0;
  int k = 0;
  while (i < na && j < nb) {
    if (a[i] <= b[j]) {
      out[k++] = a[i++];
    } else {
      out[k++] = b[j++];
    }
  }
  while (i < na) { out[k++] = a[i++]; }
  while (j < nb) { out[k++] = b[j++]; }
}

static void swap_val(int *x, int *y) {
  int tmp = *x;
  *x = *y;
  *y = tmp;
}

// dutch_national_flag(a, len) partitions an array of 0s, 1s, and 2s into
// sorted order in a single O(len) pass and O(1) space.
// requires: len >= 0, (len == 0 || a != NULL), each a[i] in {0, 1, 2}
// effects: mutates a[0..len-1]
// time: O(len)
void dutch_national_flag(int a[], int len) {
  assert(len >= 0 && (len == 0 || a != NULL));
  int lo = 0;
  int mid = 0;
  int hi = len - 1;
  while (mid <= hi) {
    if (a[mid] == 0) {
      swap_val(&a[lo], &a[mid]);
      ++lo;
      ++mid;
    } else if (a[mid] == 1) {
      ++mid;
    } else {
      assert(a[mid] == 2);
      swap_val(&a[mid], &a[hi]);
      --hi;
    }
  }
}

// pair_sum_sorted(a, len, target, out_i, out_j) finds i < j with
// a[i] + a[j] == target using two pointers in O(len) time.
// requires: len >= 0, (len == 0 || a != NULL), a sorted non-decreasing,
//           out_i != NULL, out_j != NULL, out_i != out_j
// effects: mutates *out_i and *out_j when returning true
// time: O(len)
bool pair_sum_sorted(const int a[], int len, int target,
                     int *out_i, int *out_j) {
  assert(len >= 0 && (len == 0 || a != NULL));
  assert(out_i != NULL && out_j != NULL && out_i != out_j);
  int lo = 0;
  int hi = len - 1;
  while (lo < hi) {
    long long sum = (long long)a[lo] + a[hi];
    if (sum == target) {
      *out_i = lo;
      *out_j = hi;
      return true;
    } else if (sum < target) {
      ++lo;
    } else {
      --hi;
    }
  }
  return false;
}

// are_anagrams_ascii(s1, s2) returns true iff s1 and s2 have identical
// character frequencies (frequency bucket array of size 256).
// requires: s1 != NULL, s2 != NULL
// time: O(|s1| + |s2|), space: O(1) (fixed 256 ints)
bool are_anagrams_ascii(const char *s1, const char *s2) {
  assert(s1 != NULL && s2 != NULL);
  int counts[256] = {0};
  size_t i = 0;
  while (s1[i] != '\0' && s2[i] != '\0') {
    ++counts[(unsigned char)s1[i]];
    --counts[(unsigned char)s2[i]];
    ++i;
  }
  if (s1[i] != s2[i]) {
    return false; // different lengths
  }
  for (int c = 0; c < 256; ++c) {
    if (counts[c] != 0) {
      return false;
    }
  }
  return true;
}

int main(void) {
  // Problem 5: count_occurrences_sorted
  int arr[] = {1, 2, 2, 2, 2, 5, 9, 9};
  assert(count_occurrences_sorted(arr, 8, 2) == 4);
  assert(count_occurrences_sorted(arr, 8, 9) == 2);
  assert(count_occurrences_sorted(arr, 8, 4) == 0);
  assert(count_occurrences_sorted(arr, 0, 2) == 0);

  // Problem 6: integer_sqrt_bsearch
  assert(integer_sqrt_bsearch(0) == 0);
  assert(integer_sqrt_bsearch(1) == 1);
  assert(integer_sqrt_bsearch(15) == 3);
  assert(integer_sqrt_bsearch(16) == 4);
  assert(integer_sqrt_bsearch(2147483647) == 46340);

  // Problem 7: find_peak_index
  int mountain[] = {1, 3, 7, 12, 9, 4};
  assert(find_peak_index(mountain, 6) == 3);
  int flat[] = {5};
  assert(find_peak_index(flat, 1) == 0);

  // Problem 8: insertion_sort_desc
  int desc[] = {3, 8, 1, 9, 3};
  insertion_sort_desc(desc, 5);
  assert(desc[0] == 9 && desc[1] == 8 && desc[2] == 3);
  assert(desc[3] == 3 && desc[4] == 1);

  // Problem 9: merge_sorted_arrays
  int a[] = {1, 4, 9};
  int b[] = {2, 4, 6, 10};
  int out[7] = {0};
  merge_sorted_arrays(a, 3, b, 4, out);
  int exp_m[] = {1, 2, 4, 4, 6, 9, 10};
  for (int k = 0; k < 7; ++k) {
    assert(out[k] == exp_m[k]);
  }

  // Problem 10: dutch_national_flag
  int dnf[] = {2, 0, 2, 1, 1, 0, 2, 0};
  dutch_national_flag(dnf, 8);
  int exp_d[] = {0, 0, 0, 1, 1, 2, 2, 2};
  for (int k = 0; k < 8; ++k) {
    assert(dnf[k] == exp_d[k]);
  }

  // Problem 11: pair_sum_sorted
  int ps[] = {-4, 1, 3, 7, 11, 15};
  int pi = -1;
  int pj = -1;
  assert(pair_sum_sorted(ps, 6, 10, &pi, &pj));
  assert(pi == 2 && pj == 3); // 3 + 7 = 10
  assert(!pair_sum_sorted(ps, 6, 100, &pi, &pj));

  // Problem 12: are_anagrams_ascii
  assert(are_anagrams_ascii("listen", "silent"));
  assert(!are_anagrams_ascii("hello", "bello"));
  assert(!are_anagrams_ascii("ab", "abc"));

  printf("solutions.c: all assertions passed!\n");
  return 0;
}
