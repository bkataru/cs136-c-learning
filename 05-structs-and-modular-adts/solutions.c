// 05-structs-and-modular-adts/solutions.c
// Test driver & struct problem solutions for Unit 05.
// Compile: clang -std=c99 -Wall -Wextra -Werror -pedantic \
//          rat.c cqueue.c solutions.c

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include "rat.h"
#include "cqueue.h"

typedef struct {
  int x;
  int y;
  int w;
  int h;
} Rect;

#define SET_CAP 32

typedef struct {
  int elems[SET_CAP];
  int len;
} BoundedSet;

int rect_area(const Rect *r);
bool rects_overlap(const Rect *a, const Rect *b);
void bset_init(BoundedSet *s);
bool bset_contains(const BoundedSet *s, int x);
bool bset_insert(BoundedSet *s, int x);
bool bset_remove(BoundedSet *s, int x);
int eval_rpn_tokens(const int tokens[], int len, const bool is_op[]);

// rect_area(r) returns width * height of *r.
// requires: r != NULL, r->w >= 0, r->h >= 0
int rect_area(const Rect *r) {
  assert(r != NULL && r->w >= 0 && r->h >= 0);
  return r->w * r->h;
}

// rects_overlap(a, b) returns true iff two axis-aligned rectangles share
// positive intersection area (touching only on an edge does not count).
// requires: a != NULL, b != NULL, widths and heights >= 0
bool rects_overlap(const Rect *a, const Rect *b) {
  assert(a != NULL && b != NULL);
  if (a->w == 0 || a->h == 0 || b->w == 0 || b->h == 0) {
    return false;
  }
  bool x_overlap = (a->x < b->x + b->w) && (b->x < a->x + a->w);
  bool y_overlap = (a->y < b->y + b->h) && (b->y < a->y + a->h);
  return x_overlap && y_overlap;
}

// bset_init(s) initializes an empty sorted-array BoundedSet.
// requires: s != NULL
void bset_init(BoundedSet *s) {
  assert(s != NULL);
  s->len = 0;
}

static int bset_lower_bound(const BoundedSet *s, int x) {
  int lo = 0;
  int hi = s->len;
  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (s->elems[mid] < x) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }
  return lo;
}

// bset_contains(s, x) checks membership in O(log len) via binary search.
// requires: s != NULL
// time: O(log len)
bool bset_contains(const BoundedSet *s, int x) {
  assert(s != NULL);
  int idx = bset_lower_bound(s, x);
  return idx < s->len && s->elems[idx] == x;
}

// bset_insert(s, x) adds x while keeping s->elems sorted with no duplicates.
// Returns true if inserted, false if x was already present or set is full.
// requires: s != NULL
// effects: mutates *s
// time: O(len) due to shifting
bool bset_insert(BoundedSet *s, int x) {
  assert(s != NULL);
  int idx = bset_lower_bound(s, x);
  if (idx < s->len && s->elems[idx] == x) {
    return false;
  }
  if (s->len == SET_CAP) {
    return false;
  }
  for (int i = s->len; i > idx; --i) {
    s->elems[i] = s->elems[i - 1];
  }
  s->elems[idx] = x;
  ++s->len;
  return true;
}

// bset_remove(s, x) deletes x from *s in O(len) time if present.
// requires: s != NULL
// effects: mutates *s
bool bset_remove(BoundedSet *s, int x) {
  assert(s != NULL);
  int idx = bset_lower_bound(s, x);
  if (idx == s->len || s->elems[idx] != x) {
    return false;
  }
  for (int i = idx; i < s->len - 1; ++i) {
    s->elems[i] = s->elems[i + 1];
  }
  --s->len;
  return true;
}

// eval_rpn_tokens(tokens, len, is_op) evaluates a Reverse Polish Notation
// stream where is_op[i] is true when tokens[i] holds '+' or '*' or '-'.
// Uses an internal stack array.
// requires: len >= 1, expression is valid RPN
int eval_rpn_tokens(const int tokens[], int len, const bool is_op[]) {
  assert(len >= 1 && tokens != NULL && is_op != NULL);
  int stk[64];
  int top = 0;
  for (int i = 0; i < len; ++i) {
    if (!is_op[i]) {
      assert(top < 64);
      stk[top++] = tokens[i];
    } else {
      assert(top >= 2);
      int rhs = stk[--top];
      int lhs = stk[--top];
      if (tokens[i] == '+') {
        stk[top++] = lhs + rhs;
      } else if (tokens[i] == '-') {
        stk[top++] = lhs - rhs;
      } else {
        assert(tokens[i] == '*');
        stk[top++] = lhs * rhs;
      }
    }
  }
  assert(top == 1);
  return stk[0];
}

int main(void) {
  // Problem 4: Rect area & overlap
  Rect r1 = {0, 0, 10, 5};
  Rect r2 = {8, 3, 4, 4};
  Rect r3 = {10, 0, 5, 5}; // touches edge x=10 only
  assert(rect_area(&r1) == 50);
  assert(rects_overlap(&r1, &r2));
  assert(!rects_overlap(&r1, &r3));

  // Problem 5 & 6: Rat ADT (rat.h / rat.c)
  Rat half = rat_make(2, 4);
  Rat third = rat_make(-1, -3);
  assert(half.num == 1 && half.den == 2);
  assert(third.num == 1 && third.den == 3);
  Rat sum = rat_add(half, third);
  assert(rat_equal(sum, rat_make(5, 6)));
  Rat prod = rat_mul(rat_make(3, -4), rat_make(2, 9));
  assert(prod.num == -1 && prod.den == 6);
  assert(rat_equal(rat_make(0, -7), rat_make(0, 5)));

  // Problem 7 & 8: CircularQueue ADT (cqueue.h / cqueue.c)
  CircularQueue q;
  cq_init(&q);
  assert(cq_is_empty(&q));
  // Fill, dequeue half, enqueue again to force ring wraparound!
  for (int i = 1; i <= 12; ++i) {
    cq_enqueue(&q, i * 10);
  }
  for (int i = 1; i <= 8; ++i) {
    assert(cq_dequeue(&q) == i * 10);
  }
  for (int i = 13; i <= 24; ++i) {
    cq_enqueue(&q, i * 10);
  }
  assert(cq_is_full(&q) && cq_size(&q) == 16);
  assert(cq_front(&q) == 90);
  for (int i = 9; i <= 24; ++i) {
    assert(cq_dequeue(&q) == i * 10);
  }
  assert(cq_is_empty(&q));

  // Problem 9: BoundedSet sorted array ADT
  BoundedSet bs;
  bset_init(&bs);
  assert(bset_insert(&bs, 20));
  assert(bset_insert(&bs, 5));
  assert(bset_insert(&bs, 12));
  assert(!bset_insert(&bs, 12)); // duplicate rejected
  assert(bs.len == 3 && bset_contains(&bs, 5) && !bset_contains(&bs, 9));
  assert(bset_remove(&bs, 12));
  assert(bs.len == 2 && !bset_contains(&bs, 12));

  // Problem 10: RPN evaluator: (3 + 4) * (10 - 2) = 56 -> "3 4 + 10 2 - *"
  int toks[] = {3, 4, '+', 10, 2, '-', '*'};
  bool ops[] = {false, false, true, false, false, true, true};
  assert(eval_rpn_tokens(toks, 7, ops) == 56);

  printf("solutions.c: all assertions passed!\n");
  return 0;
}
