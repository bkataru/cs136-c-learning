# 05-01: Structs, `typedef`, Arrow `->`, and Memory Padding

**File:** `01-structs-and-typedef.c` (compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic`)

## Learning Goals

By the end of this lesson you can:

1. Declare C structs with and without `typedef`, initialize them cleanly, and copy them with `=`.
2. Distinguish `.` (on a struct value) from `->` (on a struct pointer: `p->x == (*p).x`).
3. Decide when to pass a struct by value vs `const Struct *` pointer.
4. Predict why struct field order changes `sizeof(Struct)` due to CPU **alignment padding**.
5. Build nested structs (`Segment` containing `Point`s) and arrays of structs.

---

## 1. Declaring and Copying Structs vs. Arrays

In CS 135, `(define-struct point (x y))` gave you `make-point`, `point-x`, `point-y`, and `point?`. In C, a `struct` lays out named fields back-to-back in memory without generating any helper functions at all:

```c
// Define struct point with typedef alias Point
struct point {
  int x;
  int y;
};
typedef struct point Point;

// Anonymous-tag typedef pattern (common in CS 136 headers)
typedef struct {
  Point start;
  Point end;
} Segment;
```

Notice the semicolon right after `}`! Forgetting the semicolon at the end of a `struct` declaration produces confusing compiler errors on whatever function comes next.

Look at two ways `structs` behave **completely differently** from arrays in C:

```c
  // 1. Struct initialization and assignment copy
  Point p1 = {3, 4};
  Point p2 = p1; // struct = copies all fields independently!
  p2.x = 100;
  assert(p1.x == 3 && p2.x == 100);
  assert(fabs(distance_origin(&p1) - 5.0) < 1e-9);
```

1. **Assignment `p2 = p1` copies every field!** Unlike arrays (which decay to pointers), `p2 = p1` creates an independent `Point` box on `main`'s stack. Changing `p2.x = 100` leaves `p1.x == 3` untouched.
2. **Returning a `struct` by value is safe:** Look at `make_midpoint(Point a, Point b)`:

```c
// make_midpoint(a, b) demonstrates returning a struct value on the stack.
// Unlike arrays, returning a struct by value is safe in C (no dangling ptr!).
// Note: sums run in long long so (INT_MAX, INT_MAX) cannot overflow int.
Point make_midpoint(Point a, Point b) {
  Point mid = {(int)(((long long)a.x + b.x) / 2),
               (int)(((long long)a.y + b.y) / 2)};
  return mid;
}
```

Because `Point` is returned by value (copied into the caller's stack frame before `make_midpoint` pops), there is no dangling pointer.

---

## 2. The Arrow Operator `->` and Passing `const Point *`

Passing a 1,000-byte struct by value copies 1,000 bytes on every call, and mutating fields requires a pointer anyway. Passing a `const Point *` copies only an 8-byte address while preventing accidental edits:

```c
// distance_origin(p) returns Euclidean distance from (0, 0) to *p.
// Passes const Point * to avoid copying structs unnecessarily and to enforce
// read-only access.
// requires: p != NULL
double distance_origin(const Point *p) {
  assert(p != NULL);
  double dx = (double)p->x;
  double dy = (double)p->y;
  return sqrt(dx * dx + dy * dy);
}
```

And to mutate a struct in place, pass `Point *`:

```c
// translate_point(p, dx, dy) mutates *p in place using the -> operator.
// Notice p->x is identical to (*p).x.
// requires: p != NULL, p->x + dx and p->y + dy fit in int
// effects: mutates *p
void translate_point(Point *p, int dx, int dy) {
  assert(p != NULL);
  p->x += dx;
  (*p).y += dy;
}
```

Why do we need parentheses in `(*p).y`? Because `.` has **higher precedence** than `*`! Writing `*p.y` parses as `*(p.y)`, which fails to compile since `p` is a pointer, not a struct. `p->y` is C's clean shorthand for `(*p).y`.

---

## 3. Nested Structs and Arrays of Structs

Structs can hold other structs (`Segment` holds `Point start` and `Point end`):

```c
// segment_length(s) computes the length of a nested Segment struct.
// Note: casting BEFORE subtracting keeps (INT_MIN, INT_MAX) endpoints
// from overflowing int subtraction (which would be Undefined Behavior).
// requires: s != NULL
double segment_length(const Segment *s) {
  assert(s != NULL);
  double dx = (double)s->end.x - (double)s->start.x;
  double dy = (double)s->end.y - (double)s->start.y;
  return sqrt(dx * dx + dy * dy);
}
```

Watch the punctuation carefully: `s` is a **pointer** (`Segment *`), so reach `end` with `->` (`s->end`), which yields a `Point` **value**, so reach `x` with `.` (`s->end.x`).

And when you declare a plain `struct student` (without `typedef`), remember two C99 rules:
1. You must write the `struct` keyword in every type (`const struct student *arr`).
2. Declare `struct student { ... };` **above** any prototype mentioning `struct student`, or C treats the prototype's `struct student` as a separate function-scoped incomplete type!

```c
struct student {
  char name[24];
  int grade;
};

double distance_origin(const Point *p);
Point make_midpoint(Point a, Point b);
void translate_point(Point *p, int dx, int dy);
double segment_length(const Segment *s);
int find_top_scorer(const struct student *arr, int len);
```

```c
// find_top_scorer(arr, len) returns the index of the highest-grade student.
// requires: len >= 1, arr != NULL
// time: O(len)
int find_top_scorer(const struct student *arr, int len) {
  assert(len >= 1 && arr != NULL);
  int best = 0;
  for (int i = 1; i < len; ++i) {
    if (arr[i].grade > arr[best].grade) {
      best = i;
    }
  }
  return best;
}
```

---

## 4. Struct Alignment and Padding: Why Field Order Shrinks Memory

Look at `PaddedBad` vs `PaddedTight` in `01-structs-and-typedef.c`:

```c
// Struct padding demonstration: compare field order!
typedef struct {
  char tag;
  int count;
  char flag;
} PaddedBad;

typedef struct {
  int count;
  char tag;
  char flag;
} PaddedTight;
```

Both hold the exact same fields: one 4-byte `int` and two 1-byte `char`s ($4 + 1 + 1 = 6$ bytes of actual data). Yet running `01-structs-and-typedef.c` prints:

```text
sizeof(PaddedBad)=12, sizeof(PaddedTight)=8, top=Maya
```

Why does `PaddedBad` waste 6 bytes while `PaddedTight` uses only 8? **CPU alignment!** On 64-bit hardware, a 4-byte `int` prefers to sit at an address divisible by `4`, and the whole struct pads out to a multiple of its largest field's alignment (`4`):

```text
PaddedBad (12 bytes):
[ tag (1) | pad (3) | count (4) | flag (1) | pad (3) ]

PaddedTight (8 bytes):
[ count (4) | tag (1) | flag (1) | pad (2) ]
```

Simply sorting fields from largest alignment (`double`, pointers, `int`) down to smallest (`char`, `bool`) shrinks large arrays of structs by 30% to 50% for free. Also note why you **cannot** compare two structs with `s1 == s2` in C: padding bytes may hold uninitialized garbage, and C simply forbids `==` on structs! Write a field-by-field comparison helper (`rat_equal`, `point_equal`) instead.

---

## Gotchas Checklist

1. **Comparing structs with `==`:** Does not compile in C! Write `p1.x == p2.x && p1.y == p2.y`.
2. **Writing `*p.x` instead of `(*p).x` or `p->x`:** `.` binds tighter than `*`.
3. **Putting `struct foo` *below* a function prototype taking `struct foo *`:** Triggers a `-Wvisibility` scope error under `-Werror`. Define structs (or forward-declare `struct foo;`) before prototypes.
4. **Assuming `sizeof(Struct)` equals the sum of field sizes:** Padding makes `sizeof` larger; never hardcode byte offsets.

## Fun Hook

In performance-critical game engines and databases holding millions of structs in an array, programmers routinely cut RAM usage and boost cache hit rates by simply sorting the struct's fields largest-to-smallest, without changing a single algorithm. Packing `PaddedBad` (12 bytes) into `PaddedTight` (8 bytes) saves 40 MB across 10 million records just by reordering two lines!
