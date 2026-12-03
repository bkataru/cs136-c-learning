// 05-structs-and-modular-adts/rat.c
// Implementation of the Rational Number ADT.

#include "rat.h"
#include <assert.h>
#include <limits.h>

// gcd_pos_ll(a, b) returns gcd(|a|, |b|) using long long so intermediates
// taken from int cross-products never overflow.
static long long gcd_pos_ll(long long a, long long b) {
  if (a < 0) { a = -a; }
  if (b < 0) { b = -b; }
  while (b != 0) {
    long long rem = a % b;
    a = b;
    b = rem;
  }
  return a;
}

// rat_from_ll(n, d) reduces n/d (with d > 0) to lowest terms and converts
// it back to a Rat, asserting the reduced values fit in int fields.
static Rat rat_from_ll(long long n, long long d) {
  if (n == 0) {
    Rat zero = {0, 1};
    return zero;
  }
  long long g = gcd_pos_ll(n, d);
  n /= g;
  d /= g;
  assert(n >= INT_MIN && n <= INT_MAX && d >= 1 && d <= INT_MAX);
  Rat res = {(int)n, (int)d};
  return res;
}

Rat rat_make(int num, int den) {
  assert(den != 0);
  long long n = num;
  long long d = den;
  if (d < 0) {
    n = -n;
    d = -d;
  }
  return rat_from_ll(n, d);
}

Rat rat_add(Rat a, Rat b) {
  long long n = (long long)a.num * b.den + (long long)b.num * a.den;
  long long d = (long long)a.den * b.den;
  return rat_from_ll(n, d);
}

Rat rat_mul(Rat a, Rat b) {
  long long n = (long long)a.num * b.num;
  long long d = (long long)a.den * b.den;
  return rat_from_ll(n, d);
}

bool rat_equal(Rat a, Rat b) {
  // a.num/a.den == b.num/b.den iff the long long cross-products match
  // (valid Rats keep den > 0, and 2^31 * 2^31 still fits long long).
  return (long long)a.num * b.den == (long long)b.num * a.den;
}
