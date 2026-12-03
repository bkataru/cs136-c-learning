// 10-history-and-paradigms/solutions.c
// Verified solutions for Unit 10 generic / function-pointer C99 exercises.
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char name[20];
  int score;
} Record;

const void *generic_find(const void *base, int len, size_t elem_size,
                         const void *key,
                         int (*cmp)(const void *, const void *));
int cmp_record_desc_then_name(const void *a, const void *b);
void apply_twice_int(int *x, int (*fn)(int));
int generic_binary_search(const void *base, int len, size_t elem_size,
                          const void *key,
                          int (*cmp)(const void *, const void *));

// generic_find(base, len, elem_size, key, cmp) performs polymorphic linear
// search over an array of arbitrary elements. Returns matching element pointer
// or NULL if not found.
// requires: len >= 0, elem_size >= 1, key != NULL, cmp != NULL
const void *generic_find(const void *base, int len, size_t elem_size,
                         const void *key,
                         int (*cmp)(const void *, const void *)) {
  assert(len >= 0 && elem_size >= 1 && key != NULL && cmp != NULL);
  assert(len == 0 || base != NULL);
  const char *bytes = (const char *)base;
  for (int i = 0; i < len; ++i) {
    const void *elem = bytes + (size_t)i * elem_size;
    if (cmp(elem, key) == 0) {
      return elem;
    }
  }
  return NULL;
}

// cmp_record_desc_then_name(a, b) orders Records by highest score first,
// breaking ties alphabetically by name (for qsort).
int cmp_record_desc_then_name(const void *a, const void *b) {
  const Record *ra = (const Record *)a;
  const Record *rb = (const Record *)b;
  if (ra->score > rb->score) { return -1; }
  if (ra->score < rb->score) { return 1; }
  return strcmp(ra->name, rb->name);
}

// apply_twice_int(x, fn) mutates *x <- fn(fn(*x)).
// requires: x != NULL, fn != NULL
void apply_twice_int(int *x, int (*fn)(int)) {
  assert(x != NULL && fn != NULL);
  *x = fn(fn(*x));
}

// generic_binary_search(base, len, elem_size, key, cmp) searches a sorted
// generic array in O(log len) comparisons, returning index or -1.
// requires: len >= 0, elem_size >= 1, key != NULL, cmp != NULL
int generic_binary_search(const void *base, int len, size_t elem_size,
                          const void *key,
                          int (*cmp)(const void *, const void *)) {
  assert(len >= 0 && elem_size >= 1 && key != NULL && cmp != NULL);
  assert(len == 0 || base != NULL);
  const char *bytes = (const char *)base;
  int lo = 0;
  int hi = len - 1;
  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    const void *mid_ptr = bytes + (size_t)mid * elem_size;
    int c = cmp(mid_ptr, key);
    if (c == 0) {
      return mid;
    } else if (c < 0) {
      lo = mid + 1;
    } else {
      hi = mid - 1;
    }
  }
  return -1;
}

static int cmp_str_ptr(const void *a, const void *b) {
  const char *sa = *(const char *const *)a;
  const char *sb = *(const char *const *)b;
  return strcmp(sa, sb);
}

static int cmp_int_safe(const void *a, const void *b) {
  int va = *(const int *)a;
  int vb = *(const int *)b;
  if (va < vb) { return -1; }
  if (va > vb) { return 1; }
  return 0;
}

static int add_three(int n) { return n + 3; }

int main(void) {
  // Problem 5: generic_find on strings (const char *[])
  const char *langs[] = {"C", "ML", "Haskell", "Racket"};
  const char *target = "Haskell";
  const char *const *hit = generic_find(langs, 4, sizeof(const char *),
                                        &target, cmp_str_ptr);
  assert(hit != NULL && strcmp(*hit, "Haskell") == 0);
  const char *miss = "Java";
  assert(generic_find(langs, 4, sizeof(const char *),
                      &miss, cmp_str_ptr) == NULL);

  // Problem 6: qsort multi-key comparator on structs
  Record rec[] = {{"Zoe", 90}, {"Aaron", 95}, {"Liam", 90}, {"Maya", 95}};
  qsort(rec, 4, sizeof(Record), cmp_record_desc_then_name);
  assert(strcmp(rec[0].name, "Aaron") == 0);
  assert(strcmp(rec[1].name, "Maya") == 0);
  assert(strcmp(rec[2].name, "Liam") == 0);
  assert(strcmp(rec[3].name, "Zoe") == 0);

  // Problem 7: apply_twice_int
  int v = 10;
  apply_twice_int(&v, add_three);
  assert(v == 16);

  // Problem 8: generic_binary_search on sorted ints
  int arr[] = {3, 10, 18, 27, 45};
  int k1 = 27;
  int k2 = 15;
  assert(generic_binary_search(arr, 5, sizeof(int), &k1, cmp_int_safe) == 3);
  assert(generic_binary_search(arr, 5, sizeof(int), &k2, cmp_int_safe) == -1);

  printf("solutions.c: all assertions passed!\n");
  return 0;
}
