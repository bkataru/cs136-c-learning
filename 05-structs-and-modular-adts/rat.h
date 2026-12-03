// 05-structs-and-modular-adts/rat.h
// Interface for a normalized Rational Number ADT (lowest terms, den > 0).

#ifndef RAT_H
#define RAT_H

#include <stdbool.h>

typedef struct {
  int num;
  int den;
} Rat;

// rat_make(num, den) builds num/den reduced to lowest terms with den > 0.
// requires: den != 0
// time: O(log(min(|num|, |den|)))
Rat rat_make(int num, int den);

// rat_add(a, b) returns a + b in lowest terms.
Rat rat_add(Rat a, Rat b);

// rat_mul(a, b) returns a * b in lowest terms.
Rat rat_mul(Rat a, Rat b);

// rat_equal(a, b) returns true iff a and b represent the same rational.
bool rat_equal(Rat a, Rat b);

#endif
