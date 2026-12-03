// 10-history-and-paradigms/02-paradigm-demo.c
// Demonstrates C99 parametric polymorphism & higher-order functions via
// function pointers and void * (C's ancestor of CS 135 map/filter/fold).
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef int (*IntUnaryFn)(int);
typedef int (*IntFoldFn)(int elem, int acc);

void int_map_inplace(int a[], int len, IntUnaryFn fn);
int int_fold(const int a[], int len, int init, IntFoldFn combine);
int generic_count_if(const void *base, int len, size_t elem_size,
                     bool (*pred)(const void *));
int cmp_int_asc(const void *a, const void *b);
int cmp_int_desc(const void *a, const void *b);

// int_map_inplace(a, len, fn) applies fn to every element in place (like map!).
// requires: len >= 0, (len == 0 || a != NULL), fn != NULL
// effects: mutates a[0..len-1]
void int_map_inplace(int a[], int len, IntUnaryFn fn) {
  assert(len >= 0 && (len == 0 || a != NULL) && fn != NULL);
  for (int i = 0; i < len; ++i) {
    a[i] = fn(a[i]);
  }
}

// int_fold(a, len, init, combine) folds a[0..len-1] using combine(elem, acc).
// requires: len >= 0, (len == 0 || a != NULL), combine != NULL
int int_fold(const int a[], int len, int init, IntFoldFn combine) {
  assert(len >= 0 && (len == 0 || a != NULL) && combine != NULL);
  int acc = init;
  for (int i = 0; i < len; ++i) {
    acc = combine(a[i], acc);
  }
  return acc;
}

// generic_count_if(base, len, elem_size, pred) works on ANY element type T!
// Uses byte pointer arithmetic (const char *)base + i * elem_size because
// pointer arithmetic on void * is illegal in strict ISO C99 (-pedantic!).
// requires: len >= 0, (len == 0 || base != NULL), elem_size >= 1, pred != NULL
int generic_count_if(const void *base, int len, size_t elem_size,
                     bool (*pred)(const void *)) {
  assert(len >= 0 && elem_size >= 1 && pred != NULL);
  assert(len == 0 || base != NULL);
  const char *bytes = (const char *)base;
  int count = 0;
  for (int i = 0; i < len; ++i) {
    if (pred(bytes + (size_t)i * elem_size)) {
      ++count;
    }
  }
  return count;
}

// Standard qsort comparators (careful: NEVER return *pa - *pb directly,
// because subtracting INT_MIN and +1 overflows UB! Use < and > instead.)
int cmp_int_asc(const void *a, const void *b) {
  int va = *(const int *)a;
  int vb = *(const int *)b;
  if (va < vb) { return -1; }
  if (va > vb) { return 1; }
  return 0;
}

int cmp_int_desc(const void *a, const void *b) {
  return cmp_int_asc(b, a);
}

static int square_int(int x) { return x * x; }
static int add_ints(int elem, int acc) { return elem + acc; }
static bool is_even_ptr(const void *p) { return (*(const int *)p) % 2 == 0; }
static bool is_above_five_dbl(const void *p) {
  return *(const double *)p > 5.0;
}

int main(void) {
  // 1. Higher-order map & fold in C via function pointers
  int nums[] = {1, 2, 3, 4};
  int_map_inplace(nums, 4, square_int);
  assert(nums[0] == 1 && nums[1] == 4 && nums[2] == 9 && nums[3] == 16);
  assert(int_fold(nums, 4, 0, add_ints) == 30);

  // 2. Parametric void * works across BOTH int[] and double[]
  assert(generic_count_if(nums, 4, sizeof(int), is_even_ptr) == 2);
  double vals[] = {2.5, 6.1, 4.9, 9.0, 5.0};
  assert(generic_count_if(vals, 5, sizeof(double), is_above_five_dbl) == 2);

  // 3. Standard library qsort with custom comparator function pointer
  int messy[] = {42, -5, 17, 0, 17};
  qsort(messy, 5, sizeof(int), cmp_int_asc);
  assert(messy[0] == -5 && messy[4] == 42);
  qsort(messy, 5, sizeof(int), cmp_int_desc);
  assert(messy[0] == 42 && messy[4] == -5);

  printf("02-paradigm-demo.c: all assertions passed!\n");
  printf("fold(squares)=%d, even_cnt=%d, dbl_gt5=%d\n",
         int_fold(nums, 4, 0, add_ints),
         generic_count_if(nums, 4, sizeof(int), is_even_ptr),
         generic_count_if(vals, 5, sizeof(double), is_above_five_dbl));
  return 0;
}
