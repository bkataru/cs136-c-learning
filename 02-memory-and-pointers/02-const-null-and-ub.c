// 02-memory-and-pointers/02-const-null-and-ub.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

int read_plus_offset(const int *p, int offset);
int divide_with_opt_rem(int a, int b, int *out_rem);
const int *pick_larger_ptr(const int *a, const int *b);
void swap_ptrs(const int **pa, const int **pb);
bool same_address(const int *a, const int *b);
bool same_value(const int *a, const int *b);

// read_plus_offset(p, offset) reads *p through a pointer-to-const.
// Writing *p = 99 inside this function would be a compile error.
// requires: p != NULL
int read_plus_offset(const int *p, int offset) {
  assert(p != NULL);
  return *p + offset;
}

// divide_with_opt_rem(a, b, out_rem) returns a / b and optionally writes the
// remainder if out_rem is non-NULL.
// requires: b != 0
// requires: !(a == INT_MIN && b == -1) (that division overflows int)
// effects: mutates *out_rem when out_rem != NULL
int divide_with_opt_rem(int a, int b, int *out_rem) {
  assert(b != 0);
  assert(!(a == INT_MIN && b == -1));
  if (out_rem != NULL) {
    *out_rem = a % b;
  }
  return a / b;
}

// pick_larger_ptr(a, b) returns whichever pointer targets the larger value.
// Notice both inputs point into the caller's stack frame (which outlives
// pick_larger_ptr), so returning a or b never creates a dangling pointer!
// requires: a != NULL, b != NULL
const int *pick_larger_ptr(const int *a, const int *b) {
  assert(a != NULL && b != NULL);
  if (*a >= *b) {
    return a;
  }
  return b;
}

// swap_ptrs(pa, pb) swaps two (const int *) pointer variables in the caller.
// Note: pa holds the address of a pointer variable (two stars: **).
// requires: pa != NULL, pb != NULL
// effects: mutates *pa and *pb
void swap_ptrs(const int **pa, const int **pb) {
  assert(pa != NULL && pb != NULL);
  const int *tmp = *pa;
  *pa = *pb;
  *pb = tmp;
}

// same_address(a, b) checks pointer identity (do a and b alias the same box?).
bool same_address(const int *a, const int *b) {
  return a == b;
}

// same_value(a, b) checks value equality across possibly distinct boxes.
// requires: a != NULL, b != NULL
bool same_value(const int *a, const int *b) {
  assert(a != NULL && b != NULL);
  return *a == *b;
}

int main(void) {
  int first = 10;
  int second = 10;
  int third = 25;

  // 1. Pointer identity (==) vs pointed-to value equality (*a == *b)
  const int *p1 = &first;
  const int *p1_alias = &first;
  const int *p2 = &second;
  assert(same_address(p1, p1_alias));
  assert(!same_address(p1, p2));
  assert(same_value(p1, p2));

  // 2. Three flavors of const pointers
  const int *ptr_to_const = &first;
  ptr_to_const = &third;              // OK: pointer itself can move
  assert(*ptr_to_const == 25);

  int * const const_ptr = &first;     // fixed pointer to mutable int
  *const_ptr = 15;                    // OK: target can mutate
  assert(first == 15);

  const int * const locked = &first;  // neither pointer nor target moves
  assert(*locked == 15);

  // 3. Pointer-to-const parameter contract
  assert(read_plus_offset(&first, 5) == 20);

  // 4. Optional NULL out-parameter
  int rem = -1;
  assert(divide_with_opt_rem(23, 5, NULL) == 4);
  assert(rem == -1);
  assert(divide_with_opt_rem(23, 5, &rem) == 4);
  assert(rem == 3);

  // 5. Returning a pointer that belongs to caller's frame (safe, not dangling)
  const int *winner = pick_larger_ptr(&first, &third);
  assert(winner == &third);
  assert(*winner == 25);

  // 6. Pointer-to-pointer swap
  const int *pa = &first;
  const int *pb = &third;
  swap_ptrs(&pa, &pb);
  assert(*pa == 25 && *pb == 15);

  printf("02-const-null-and-ub.c: all assertions passed!\n");
  printf("same_addr=%d, same_val=%d, winner=%d, swapped=(%d, %d)\n",
         same_address(p1, p2), same_value(p1, p2), *winner, *pa, *pb);
  return 0;
}
