// 01-c-foundations/01-racket-to-c.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

// Prototypes: C compiles top-down in one pass, so declare signatures first.
int square(int n);
int math_mod(int a, int m);
bool in_open_range(int x, int lo, int hi);
bool is_prime(int n);
int sum_digits(int n);
char letter_grade(int score);

// square(n) returns n * n.
// requires: |n| <= 46340 so n * n fits in 32-bit signed int
int square(int n) {
  assert(n >= -46340 && n <= 46340);
  return n * n;
}

// math_mod(a, m) returns the mathematical remainder in [0, m - 1].
// requires: m > 0
int math_mod(int a, int m) {
  assert(m > 0);
  int rem = a % m;
  if (rem < 0) {
    rem += m;
  }
  return rem;
}

// in_open_range(x, lo, hi) returns true iff lo < x < hi.
// Shows why chained "lo < x < hi" is broken in C: split with &&.
bool in_open_range(int x, int lo, int hi) {
  return (lo < x) && (x < hi);
}

// is_prime(n) returns true if n is prime, false otherwise.
// Notice loop bound d <= n / d instead of d * d <= n to avoid overflow.
// time: O(sqrt(n))
bool is_prime(int n) {
  if (n <= 1) {
    return false;
  }
  for (int d = 2; d <= n / d; ++d) {
    if (n % d == 0) {
      return false;
    }
  }
  return true;
}

// sum_digits(n) returns the sum of base-10 digits of |n|.
// requires: n > INT_MIN (since -INT_MIN overflows 32-bit signed int)
// Demonstrates pass-by-value: mutating n inside sum_digits never touches
// the caller's variable.
int sum_digits(int n) {
  assert(n > INT_MIN);
  if (n < 0) {
    n = -n;
  }
  int total = 0;
  while (n > 0) {
    total += n % 10;
    n /= 10;
  }
  return total;
}

// letter_grade(score) maps an integer score in [0, 100] to a grade letter.
// requires: 0 <= score <= 100
// Mirrors Racket's (cond ...) using an if / else if / else chain.
char letter_grade(int score) {
  assert(score >= 0 && score <= 100);
  if (score >= 90) {
    return 'A';
  } else if (score >= 80) {
    return 'B';
  } else if (score >= 70) {
    return 'C';
  } else if (score >= 60) {
    return 'D';
  } else {
    return 'F';
  }
}

int main(void) {
  // 1. Basic function call and return value
  int sq = square(5);
  assert(sq == 25);

  // 2. Integer division vs floating-point cast trap
  int a = 7;
  int b = 2;
  int trunc_div = a / b;
  double wrong_cast = (double)(a / b);
  double right_cast = (double)a / b;
  assert(trunc_div == 3);
  assert(wrong_cast == 3.0);
  assert(right_cast == 3.5);
  assert(-7 / 2 == -3);

  // 3. C remainder (%) vs mathematical modulo
  assert(-7 % 3 == -1);
  assert(math_mod(-7, 3) == 2);
  assert(math_mod(14, 5) == 4);

  // 4. Boolean short-circuiting and chained comparison fix
  assert(in_open_range(4, 1, 5));
  assert(!in_open_range(10, 1, 5));
  assert(!in_open_range(1, 1, 5));
  // Short-circuit && prevents dividing by zero when b == 0:
  int zero = 0;
  bool safe = (zero != 0) && (10 / zero > 1);
  assert(!safe);

  // 5. Ternary expression (C's value-producing counterpart to Racket if)
  int x = -12;
  int abs_x = (x < 0) ? -x : x;
  assert(abs_x == 12);

  // 6. Prime check and overflow-safe loop bound
  assert(!is_prime(0));
  assert(!is_prime(1));
  assert(is_prime(2));
  assert(is_prime(97));
  assert(!is_prime(91));

  // 7. Pass-by-value isolation
  int original = -4029;
  assert(sum_digits(original) == 15);
  assert(original == -4029);
  assert(sum_digits(0) == 0);

  // 8. Conditional grade mapping
  assert(letter_grade(95) == 'A');
  assert(letter_grade(80) == 'B');
  assert(letter_grade(59) == 'F');

  printf("01-racket-to-c.c: all assertions passed!\n");
  printf("sq(5)=%d, 7/2=%d, (double)7/2=%.1f, sum_digits(%d)=%d\n",
         sq, trunc_div, right_cast, original, sum_digits(original));
  return 0;
}
