// 01-c-foundations/solutions.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>

int gcd_iter(int a, int b);
int power_mod(int base, int exp, int mod);
int count_collatz_steps(int n);
void print_diamond(int n);
bool is_perfect_number(int n);
int digital_root(int n);
double newton_sqrt_iter(double x, double tol);
long long fib_iter(int n);

// gcd_iter(a, b) returns the greatest common divisor of a and b.
// requires: a >= 0, b >= 0, not both 0
// time: O(log(min(a, b)))
int gcd_iter(int a, int b) {
  assert(a >= 0 && b >= 0);
  assert(a > 0 || b > 0);
  while (b != 0) {
    int rem = a % b;
    a = b;
    b = rem;
  }
  return a;
}

// power_mod(base, exp, mod) computes (base^exp) % mod in [0, mod - 1].
// requires: exp >= 0, mod >= 1
// time: O(log exp)
// Both products promote to long long, so any mod in [1, INT_MAX] is safe.
int power_mod(int base, int exp, int mod) {
  assert(exp >= 0);
  assert(mod >= 1);
  int result = 1 % mod;
  int b = base % mod;
  if (b < 0) {
    b += mod;
  }
  while (exp > 0) {
    if (exp % 2 == 1) {
      result = (int)(((long long)result * b) % mod);
    }
    b = (int)(((long long)b * b) % mod);
    exp /= 2;
  }
  return result;
}

// count_collatz_steps(n) returns steps from n down to 1.
// requires: n >= 1
// Uses long long internally so 3*cur + 1 does not overflow 32-bit int.
int count_collatz_steps(int n) {
  assert(n >= 1);
  int steps = 0;
  long long cur = n;
  while (cur != 1) {
    if (cur % 2 == 0) {
      cur /= 2;
    } else {
      cur = 3 * cur + 1;
    }
    ++steps;
  }
  return steps;
}

// print_diamond(n) prints a solid '*' diamond of half-height n.
// requires: n >= 1
// effects: writes 2*n - 1 lines to stdout
void print_diamond(int n) {
  assert(n >= 1);
  for (int row = -(n - 1); row <= n - 1; ++row) {
    int dist = (row < 0) ? -row : row;
    int stars = 2 * (n - dist) - 1;
    for (int s = 0; s < dist; ++s) {
      printf(" ");
    }
    for (int k = 0; k < stars; ++k) {
      printf("*");
    }
    printf("\n");
  }
}

// is_perfect_number(n) returns true iff n equals the sum of its proper
// positive divisors (e.g., 6 = 1 + 2 + 3, 28 = 1 + 2 + 4 + 7 + 14).
// time: O(sqrt(n))
bool is_perfect_number(int n) {
  if (n <= 1) {
    return false;
  }
  int sum = 1;
  for (int d = 2; d <= n / d; ++d) {
    if (n % d == 0) {
      sum += d;
      int other = n / d;
      if (other != d) {
        sum += other;
      }
    }
  }
  return sum == n;
}

// digital_root(n) repeatedly sums digits of n until a single digit remains.
// requires: n >= 0
int digital_root(int n) {
  assert(n >= 0);
  while (n >= 10) {
    int digit_sum = 0;
    while (n > 0) {
      digit_sum += n % 10;
      n /= 10;
    }
    n = digit_sum;
  }
  return n;
}

// newton_sqrt_iter(x, tol) approximates sqrt(x) via Newton's method until
// |g * g - x| <= tol.
// requires: x >= 0.0, tol > 0.0
double newton_sqrt_iter(double x, double tol) {
  assert(x >= 0.0 && tol > 0.0);
  if (x == 0.0) {
    return 0.0;
  }
  double g = (x >= 1.0) ? x : 1.0;
  while (fabs(g * g - x) > tol) {
    g = 0.5 * (g + x / g);
  }
  return g;
}

// fib_iter(n) returns the n-th Fibonacci number iteratively.
// requires: 0 <= n <= 90
long long fib_iter(int n) {
  assert(n >= 0 && n <= 90);
  if (n == 0) {
    return 0;
  }
  long long prev = 0;
  long long cur = 1;
  for (int i = 2; i <= n; ++i) {
    long long next = prev + cur;
    prev = cur;
    cur = next;
  }
  return cur;
}

int main(void) {
  // Problem 1: gcd_iter
  assert(gcd_iter(48, 18) == 6);
  assert(gcd_iter(17, 0) == 17);
  assert(gcd_iter(13, 29) == 1);

  // Problem 2: power_mod
  assert(power_mod(2, 10, 1000) == 24);
  assert(power_mod(5, 0, 7) == 1);
  assert(power_mod(3, 7, 1) == 0);
  assert(power_mod(-3, 3, 5) == 3); // -27 mod 5 = 3
  assert(power_mod(46341, 2, 2147483647) == 4634); // 2147488281 - INT_MAX

  // Problem 3: count_collatz_steps
  assert(count_collatz_steps(1) == 0);
  assert(count_collatz_steps(6) == 8);
  assert(count_collatz_steps(27) == 111);
  assert(count_collatz_steps(113383) == 247);

  // Problem 4: print_diamond
  printf("Diamond (n = 3):\n");
  print_diamond(3);

  // Problem 5: is_perfect_number
  assert(!is_perfect_number(1));
  assert(is_perfect_number(6));
  assert(is_perfect_number(28));
  assert(is_perfect_number(496));
  assert(!is_perfect_number(12));

  // Problem 6: digital_root
  assert(digital_root(0) == 0);
  assert(digital_root(9) == 9);
  assert(digital_root(9875) == 2); // 9+8+7+5=29 -> 11 -> 2

  // Problem 7: newton_sqrt_iter
  assert(newton_sqrt_iter(0.0, 1e-6) == 0.0);
  assert(fabs(newton_sqrt_iter(2.0, 1e-9) - sqrt(2.0)) < 1e-8);
  assert(fabs(newton_sqrt_iter(0.25, 1e-9) - 0.5) < 1e-8);

  // Problem 8: fib_iter
  assert(fib_iter(0) == 0);
  assert(fib_iter(1) == 1);
  assert(fib_iter(20) == 6765);

  printf("solutions.c: all assertions passed!\n");
  return 0;
}
