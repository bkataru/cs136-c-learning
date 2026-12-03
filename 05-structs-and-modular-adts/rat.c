// 05-structs-and-modular-adts/rat.c
// Implementation of the Rational Number ADT.

#include "rat.h"
#include <assert.h>

static int gcd_pos(int a, int b) {
  if (a < 0) { a = -a; }
  if (b < 0) { b = -b; }
  while (b != 0) {
    int rem = a % b;
    a = b;
    b = rem;
  }
  return a;
}

Rat rat_make(int num, int den) {
  assert(den != 0);
  if (den < 0) {
    num = -num;
    den = -den;
  }
  if (num == 0) {
    Rat zero = {0, 1};
    return zero;
  }
  int g = gcd_pos(num, den);
  Rat res = {num / g, den / g};
  return res;
}

Rat rat_add(Rat a, Rat b) {
  return rat_make(a.num * b.den + b.num * a.den, a.den * b.den);
}

Rat rat_mul(Rat a, Rat b) {
  return rat_make(a.num * b.num, a.den * b.den);
}

bool rat_equal(Rat a, Rat b) {
  Rat na = rat_make(a.num, a.den);
  Rat nb = rat_make(b.num, b.den);
  return na.num == nb.num && na.den == nb.den;
}
