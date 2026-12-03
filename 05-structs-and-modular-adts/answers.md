# Unit 05 Answers & Explanations

All code below matches `rat.h`, `rat.c`, `cqueue.h`, `cqueue.c`, and `solutions.c` verbatim (compiled together cleanly with `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`).

Separate note: `01-structs-and-typedef.c` (not mirrored in this file) calls `sqrt` from `<math.h>`, so on Linux/macOS append `-lm` to its compile command (the repository `Makefile` does this automatically; Windows needs no extra flag).

---

## Part A: Paper Traces & Module Audits

### Problem 1: Padding & Alignment
- `struct A`: `char c` (1) + 7 pad + `double d` (8) + `char e` (1) + 7 pad = **`24` bytes**.
- `struct B`: `double d` (8) + `char c` (1) + `char e` (1) + 6 pad = **`16` bytes**.
Putting `c` and `e` next to each other after `double` packs them into the same 8-byte aligned block instead of wasting 7 padding bytes twice.

### Problem 2: Separate Compilation Errors
1. **Linker error (`multiple definition of helper`).** Each `.c` file compiles to `.o` independently without knowing what symbols exist in the other `.c` file; the linker crashes when merging external symbols with the same name. Fix: mark private helpers `static`.
2. **`02-adt-demo.c` compiled cleanly** because `"stack.h"` declared prototypes for `stack_push`, promising the compiler those symbols exist *somewhere*. The linker then failed to find an `.o` implementing them because `stack.c` was omitted from the command.
3. **Linker error (`multiple definition of global_count`).** Putting definitions inside headers duplicates them into every `.o` file that includes the header. Keep only `extern` declarations (better yet, accessor functions) in `.h`, and define variables inside `.c`.

### Problem 3: Ring Buffer Wraparound Trace (`cap = 4`)
1. Enqueue `10, 20, 30`: `data = [10, 20, 30, _]`, `head = 0`, `len = 3`.
2. Dequeue twice (`10`, `20`): `head` advances `(0 + 1) % 4 -> 1 -> 2`, `len = 1` (slot `2` holds `30`).
3. Enqueue `40`: `tail = (2 + 1) % 4 = 3` -> `data[3] = 40`, `len = 2`.
   Enqueue `50`: `tail = (2 + 2) % 4 = 0` -> `data[0] = 50`, `len = 3`! It wrapped cleanly around to index `0` in $O(1)$ without shifting `30` or `40`!

---

## Part B: Coding Solutions

### Problem 4: `Rect` Area and Overlap

```c
// rect_area(r) returns width * height of *r.
// requires: r != NULL, r->w >= 0, r->h >= 0, r->w * r->h <= INT_MAX
int rect_area(const Rect *r) {
  assert(r != NULL && r->w >= 0 && r->h >= 0);
  assert((long long)r->w * r->h <= INT_MAX);
  return r->w * r->h;
}

// rects_overlap(a, b) returns true iff two axis-aligned rectangles share
// positive intersection area (touching only on an edge does not count).
// Edge sums run in long long so huge coordinates cannot overflow int.
// requires: a != NULL, b != NULL, widths and heights >= 0
bool rects_overlap(const Rect *a, const Rect *b) {
  assert(a != NULL && b != NULL);
  if (a->w == 0 || a->h == 0 || b->w == 0 || b->h == 0) {
    return false;
  }
  bool x_overlap = (long long)a->x < (long long)b->x + b->w &&
                   (long long)b->x < (long long)a->x + a->w;
  bool y_overlap = (long long)a->y < (long long)b->y + b->h &&
                   (long long)b->y < (long long)a->y + a->h;
  return x_overlap && y_overlap;
}
```

Strict `<` excludes edge-only touches (`a->x + a->w == b->x`).

### Problem 5 & 6: Normalized `Rat` ADT (`rat.h` + `rat.c`)

```c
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
```

```c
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
```

### Problem 7 & 8: `CircularQueue` ADT (`cqueue.h` + `cqueue.c`)

```c
// 05-structs-and-modular-adts/cqueue.c
// Implementation of the bounded FIFO Circular Queue ADT.

#include "cqueue.h"
#include <assert.h>
#include <stddef.h>

static bool valid_cq(const CircularQueue *q) {
  return q != NULL && q->head >= 0 && q->head < CQUEUE_CAP &&
         q->len >= 0 && q->len <= CQUEUE_CAP;
}

void cq_init(CircularQueue *q) {
  assert(q != NULL);
  q->head = 0;
  q->len = 0;
}

bool cq_is_empty(const CircularQueue *q) {
  assert(valid_cq(q));
  return q->len == 0;
}

bool cq_is_full(const CircularQueue *q) {
  assert(valid_cq(q));
  return q->len == CQUEUE_CAP;
}

int cq_size(const CircularQueue *q) {
  assert(valid_cq(q));
  return q->len;
}

void cq_enqueue(CircularQueue *q, int val) {
  assert(valid_cq(q));
  assert(q->len < CQUEUE_CAP);
  int tail = (q->head + q->len) % CQUEUE_CAP;
  q->data[tail] = val;
  ++q->len;
}

int cq_front(const CircularQueue *q) {
  assert(valid_cq(q));
  assert(q->len > 0);
  return q->data[q->head];
}

int cq_dequeue(CircularQueue *q) {
  assert(valid_cq(q));
  assert(q->len > 0);
  int val = q->data[q->head];
  q->head = (q->head + 1) % CQUEUE_CAP;
  --q->len;
  return val;
}
```

Why track `len` explicitly alongside `head` instead of `head` and `tail` alone? Because when `head == tail`, you cannot distinguish an empty queue (`len == 0`) from a full queue (`len == CQUEUE_CAP`) without wasting an array slot or adding a boolean flag! Tracking `len` resolves that ambiguity cleanly and makes `cq_size` $O(1)$.

### Problem 9: `BoundedSet`

```c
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
```

### Problem 10: `eval_rpn_tokens`

```c
// eval_rpn_tokens(tokens, len, is_op) evaluates a Reverse Polish Notation
// stream where is_op[i] is true when tokens[i] holds '+' or '*' or '-'.
// Uses an internal stack array.
// requires: len >= 1, expression is valid RPN, max operand stack depth
//   <= 64, and every intermediate result fits in int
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
      long long val;
      if (tokens[i] == '+') {
        val = (long long)lhs + rhs;
      } else if (tokens[i] == '-') {
        val = (long long)lhs - rhs;
      } else {
        assert(tokens[i] == '*');
        val = (long long)lhs * rhs;
      }
      assert(val >= INT_MIN && val <= INT_MAX);
      stk[top++] = (int)val;
    }
  }
  assert(top == 1);
  return stk[0];
}
```

Watch the pop order for `-`: the *first* item popped (`stk[--top]`) is `rhs` (right-hand side), and the *second* item popped is `lhs`! Reversing them computes `2 - 10 = -8` instead of `10 - 2 = 8`.
