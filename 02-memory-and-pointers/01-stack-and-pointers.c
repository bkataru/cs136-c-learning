// 02-memory-and-pointers/01-stack-and-pointers.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

void bad_swap(int a, int b);
void swap(int *pa, int *pb);
void divmod(int a, int b, int *out_q, int *out_r);
void minmax3(int a, int b, int c, int *out_min, int *out_max);
bool safe_div(int num, int den, int *out_quot);
void add_into(int *dst, const int *src);

// bad_swap(a, b) fails to swap caller variables because C passes by value.
void bad_swap(int a, int b) {
  int tmp = a;
  a = b;
  b = tmp;
}

// swap(pa, pb) exchanges the ints stored at addresses pa and pb.
// requires: pa != NULL, pb != NULL
// effects: mutates *pa and *pb
void swap(int *pa, int *pb) {
  assert(pa != NULL);
  assert(pb != NULL);
  int tmp = *pa;
  *pa = *pb;
  *pb = tmp;
}

// divmod(a, b, out_q, out_r) computes quotient and remainder via pointers.
// requires: b != 0, out_q != NULL, out_r != NULL, out_q != out_r
// requires: !(a == INT_MIN && b == -1) (that division overflows int)
// effects: mutates *out_q and *out_r
void divmod(int a, int b, int *out_q, int *out_r) {
  assert(b != 0);
  assert(!(a == INT_MIN && b == -1));
  assert(out_q != NULL);
  assert(out_r != NULL);
  assert(out_q != out_r);
  *out_q = a / b;
  *out_r = a % b;
}

// minmax3(a, b, c, out_min, out_max) finds both min and max of three ints.
// requires: out_min != NULL, out_max != NULL, out_min != out_max
// effects: mutates *out_min and *out_max
void minmax3(int a, int b, int c, int *out_min, int *out_max) {
  assert(out_min != NULL);
  assert(out_max != NULL);
  assert(out_min != out_max);
  int lo = a;
  int hi = a;
  if (b < lo) { lo = b; }
  if (b > hi) { hi = b; }
  if (c < lo) { lo = c; }
  if (c > hi) { hi = c; }
  *out_min = lo;
  *out_max = hi;
}

// safe_div(num, den, out_quot) computes num / den and returns true when
// the division is safe; returns false and leaves *out_quot untouched if
// den == 0 or (num == INT_MIN && den == -1), the one division that
// overflows int.
// requires: out_quot != NULL
// effects: mutates *out_quot when returning true
bool safe_div(int num, int den, int *out_quot) {
  assert(out_quot != NULL);
  if (den == 0 || (num == INT_MIN && den == -1)) {
    return false;
  }
  *out_quot = num / den;
  return true;
}

// add_into(dst, src) adds *src into *dst.
// Notice aliasing behavior: add_into(&x, &x) doubles x cleanly, whereas
// storing intermediate results directly in *dst before reading *src fails.
// requires: dst != NULL, src != NULL
// effects: mutates *dst
void add_into(int *dst, const int *src) {
  assert(dst != NULL);
  assert(src != NULL);
  int rhs = *src;
  *dst += rhs;
}

int main(void) {
  // 1. Address operator (&) and dereference operator (*)
  int box = 42;
  int *p = &box;
  assert(*p == 42);
  *p = 99;
  assert(box == 99);

  // 2. Call-by-value fails to mutate caller state
  int x = 10;
  int y = 25;
  bad_swap(x, y);
  assert(x == 10 && y == 25);

  // 3. Call-by-pointer mutates caller state
  swap(&x, &y);
  assert(x == 25 && y == 10);

  // 4. Self-aliasing edge case: swap(&x, &x) must preserve x
  swap(&x, &x);
  assert(x == 25);

  // 5. Returning multiple results via out-parameters
  int q = 0;
  int r = 0;
  divmod(29, 6, &q, &r);
  assert(q == 4 && r == 5);

  int lo = 0;
  int hi = 0;
  minmax3(7, -3, 19, &lo, &hi);
  assert(lo == -3 && hi == 19);

  // 6. Status return + out-parameter idiom
  int ans = 123;
  assert(!safe_div(10, 0, &ans));
  assert(ans == 123);
  assert(!safe_div(INT_MIN, -1, &ans));
  assert(ans == 123);
  assert(safe_div(20, 4, &ans));
  assert(ans == 5);

  // 7. Aliasing in add_into
  int val = 15;
  add_into(&val, &val);
  assert(val == 30);

  printf("01-stack-and-pointers.c: all assertions passed!\n");
  printf("sizeof(int)=%zu, sizeof(int*)=%zu, x=%d, y=%d, lo=%d, hi=%d\n",
         sizeof(int), sizeof(int *), x, y, lo, hi);
  return 0;
}
