// 02-memory-and-pointers/solutions.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void order2(int *a, int *b);
void order3(int *a, int *b, int *c);
void rotate3(int *a, int *b, int *c);
bool safe_divmod(int num, int den, int *out_q, int *out_r);
void normalize_time(int *hours, int *minutes);
bool apply_interest(int *cents, int rate_pct);
bool find_two_largest(const char *stream, int *out_max1, int *out_max2);
void swap_if_greater(const int **pa, const int **pb);

static void swap_int(int *x, int *y) {
  int tmp = *x;
  *x = *y;
  *y = tmp;
}

// order2(a, b) ensures *a <= *b after return.
// requires: a != NULL, b != NULL
// effects: mutates *a and *b
void order2(int *a, int *b) {
  assert(a != NULL && b != NULL);
  if (*a > *b) {
    swap_int(a, b);
  }
}

// order3(a, b, c) sorts *a, *b, *c in non-decreasing order.
// requires: a, b, c non-NULL and pairwise distinct
// effects: mutates *a, *b, *c
void order3(int *a, int *b, int *c) {
  assert(a != NULL && b != NULL && c != NULL);
  assert(a != b && b != c && a != c);
  order2(a, b);
  order2(b, c);
  order2(a, b);
}

// rotate3(a, b, c) cyclically shifts (*a, *b, *c) <- (*b, *c, *a).
// requires: a, b, c non-NULL and pairwise distinct
// effects: mutates *a, *b, *c
void rotate3(int *a, int *b, int *c) {
  assert(a != NULL && b != NULL && c != NULL);
  assert(a != b && b != c && a != c);
  int old_a = *a;
  *a = *b;
  *b = *c;
  *c = old_a;
}

// safe_divmod(num, den, out_q, out_r) stores quotient and remainder and
// returns true when the division is safe; returns false without writing
// if den == 0 or (num == INT_MIN && den == -1), the one division that
// overflows int.
// requires: out_q != NULL, out_r != NULL, out_q != out_r
// effects: mutates *out_q and *out_r on success
bool safe_divmod(int num, int den, int *out_q, int *out_r) {
  assert(out_q != NULL && out_r != NULL && out_q != out_r);
  if (den == 0 || (num == INT_MIN && den == -1)) {
    return false;
  }
  *out_q = num / den;
  *out_r = num % den;
  return true;
}

// normalize_time(hours, minutes) folds excess minutes (or negative borrow)
// into hours so *minutes ends in [0, 59] and *hours wraps modulo 24.
// Total minutes are computed in long long so extreme int inputs never
// overflow before the modulo 1440 step.
// requires: hours != NULL, minutes != NULL, hours != minutes
// effects: mutates *hours and *minutes
void normalize_time(int *hours, int *minutes) {
  assert(hours != NULL && minutes != NULL && hours != minutes);
  long long total = (long long)(*hours) * 60 + (*minutes);
  long long day_mins = 24 * 60;
  total %= day_mins;
  if (total < 0) {
    total += day_mins;
  }
  *hours = (int)(total / 60);
  *minutes = (int)(total % 60);
}

// apply_interest(cents, rate_pct) increases *cents by rate_pct% (rounded
// down) when *cents >= 0 and rate_pct >= 0, returning false and leaving
// *cents untouched on negative inputs or if the growth overflows int.
// requires: cents != NULL
// effects: mutates *cents when returning true
bool apply_interest(int *cents, int rate_pct) {
  assert(cents != NULL);
  if (*cents < 0 || rate_pct < 0) {
    return false;
  }
  long long delta = ((long long)(*cents) * rate_pct) / 100;
  if ((long long)(*cents) + delta > INT_MAX) {
    return false;
  }
  *cents += (int)delta;
  return true;
}

// find_two_largest(stream, out_max1, out_max2) parses integers from stream,
// placing the largest in *out_max1 and second largest in *out_max2.
// Returns true iff stream contains at least two integers that fit in int;
// returns false if fewer than two parse or any token leaves the int range.
// requires: stream != NULL, out_max1 != NULL, out_max2 != NULL,
//           out_max1 != out_max2
// effects: mutates *out_max1 and *out_max2 when returning true
bool find_two_largest(const char *stream, int *out_max1, int *out_max2) {
  assert(stream != NULL && out_max1 != NULL && out_max2 != NULL);
  assert(out_max1 != out_max2);
  int count = 0;
  int max1 = 0;
  int max2 = 0;
  const char *cursor = stream;
  while (*cursor != '\0') {
    char *end = NULL;
    errno = 0;
    long raw = strtol(cursor, &end, 10);
    if (end == cursor) {
      break;
    }
    cursor = end;
    if (errno == ERANGE || raw < INT_MIN || raw > INT_MAX) {
      return false;
    }
    int v = (int)raw;
    if (count == 0) {
      max1 = v;
    } else if (count == 1) {
      if (v > max1) {
        max2 = max1;
        max1 = v;
      } else {
        max2 = v;
      }
    } else if (v >= max1) {
      max2 = max1;
      max1 = v;
    } else if (v > max2) {
      max2 = v;
    }
    ++count;
  }
  if (count < 2) {
    return false;
  }
  *out_max1 = max1;
  *out_max2 = max2;
  return true;
}

// swap_if_greater(pa, pb) swaps the pointers *pa and *pb when **pa > **pb.
// requires: pa != NULL, pb != NULL, *pa != NULL, *pb != NULL
// effects: mutates *pa and *pb when **pa > **pb
void swap_if_greater(const int **pa, const int **pb) {
  assert(pa != NULL && pb != NULL);
  assert(*pa != NULL && *pb != NULL);
  if (**pa > **pb) {
    const int *tmp = *pa;
    *pa = *pb;
    *pb = tmp;
  }
}

int main(void) {
  // Problem 5: order2 & order3
  int a = 9;
  int b = 4;
  order2(&a, &b);
  assert(a == 4 && b == 9);
  order2(&a, &a);
  assert(a == 4);

  int x = 30;
  int y = 10;
  int z = 20;
  order3(&x, &y, &z);
  assert(x == 10 && y == 20 && z == 30);

  // Problem 6: rotate3
  rotate3(&x, &y, &z);
  assert(x == 20 && y == 30 && z == 10);

  // Problem 7: safe_divmod
  int q = -1;
  int r = -1;
  assert(!safe_divmod(10, 0, &q, &r));
  assert(q == -1 && r == -1);
  assert(!safe_divmod(INT_MIN, -1, &q, &r));
  assert(q == -1 && r == -1);
  assert(safe_divmod(29, 6, &q, &r));
  assert(q == 4 && r == 5);

  // Problem 8: normalize_time
  int h = 23;
  int m = 75;
  normalize_time(&h, &m);
  assert(h == 0 && m == 15);
  h = 1;
  m = -70;
  normalize_time(&h, &m);
  assert(h == 23 && m == 50);
  h = 0;
  m = INT_MIN;
  normalize_time(&h, &m);
  assert(h == 21 && m == 52);
  h = 0;
  m = INT_MAX;
  normalize_time(&h, &m);
  assert(h == 2 && m == 7);

  // Problem 9: apply_interest
  int bal = 1000;
  assert(apply_interest(&bal, 5));
  assert(bal == 1050);
  int big = 100000000;
  assert(apply_interest(&big, 22));
  assert(big == 122000000);
  int huge = 2000000000;               // +22% would give 2440000000
  assert(!apply_interest(&huge, 22));  // above INT_MAX: false, unchanged
  assert(huge == 2000000000);
  int neg = -10;
  assert(!apply_interest(&neg, 5));
  assert(neg == -10);

  // Problem 10: find_two_largest
  int m1 = 0;
  int m2 = 0;
  assert(!find_two_largest("42", &m1, &m2));
  assert(!find_two_largest("2147483648 5", &m1, &m2));
  assert(find_two_largest("5 12 3 12 9", &m1, &m2));
  assert(m1 == 12 && m2 == 12);
  assert(find_two_largest("-10 -3 -20 -1", &m1, &m2));
  assert(m1 == -1 && m2 == -3);

  // Problem 11: swap_if_greater
  const int v1 = 50;
  const int v2 = 20;
  const int *p1 = &v1;
  const int *p2 = &v2;
  swap_if_greater(&p1, &p2);
  assert(*p1 == 20 && *p2 == 50);

  printf("solutions.c: all assertions passed!\n");
  return 0;
}
