// 05-structs-and-modular-adts/rat.h
// Interface for a normalized Rational Number ADT (lowest terms, den > 0).

#ifndef RAT_H
#define RAT_H

#include <stdbool.h>

typedef struct {
  int num;
  int den;
} Rat;

// Range contract shared by every function below: the arithmetic runs in
// long long, and each function asserts only that its REDUCED numerator
// stays in [INT_MIN, INT_MAX] and its REDUCED denominator stays in
// [1, INT_MAX]. Example: rat_make(INT_MIN, 2) reduces to -1073741824/1
// and succeeds, while rat_make(5, INT_MIN) reduces to -5/2147483648 and
// aborts (the reduced denominator exceeds INT_MAX).

// rat_make(num, den) builds num/den reduced to lowest terms with den > 0.
// requires: den != 0
// time: O(log(min(|num|, |den|)))
Rat rat_make(int num, int den);

// rat_add(a, b) returns a + b in lowest terms.
// requires: the reduced sum fits in int (see range contract above)
Rat rat_add(Rat a, Rat b);

// rat_mul(a, b) returns a * b in lowest terms.
// requires: the reduced product fits in int (see range contract above)
Rat rat_mul(Rat a, Rat b);

// rat_equal(a, b) returns true iff a and b represent the same rational.
// requires: a.den != 0, b.den != 0
bool rat_equal(Rat a, Rat b);

#endif
