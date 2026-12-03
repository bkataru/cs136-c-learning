// 05-structs-and-modular-adts/01-structs-and-typedef.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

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

struct student {
  char name[24];
  int grade;
};

double distance_origin(const Point *p);
Point make_midpoint(Point a, Point b);
void translate_point(Point *p, int dx, int dy);
double segment_length(const Segment *s);
int find_top_scorer(const struct student *arr, int len);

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

// make_midpoint(a, b) demonstrates returning a struct value on the stack.
// Unlike arrays, returning a struct by value is safe in C (no dangling ptr!).
// Note: sums run in long long so (INT_MAX, INT_MAX) cannot overflow int.
Point make_midpoint(Point a, Point b) {
  Point mid = {(int)(((long long)a.x + b.x) / 2),
               (int)(((long long)a.y + b.y) / 2)};
  return mid;
}

// translate_point(p, dx, dy) mutates *p in place using the -> operator.
// Notice p->x is identical to (*p).x.
// requires: p != NULL, p->x + dx and p->y + dy fit in int
// effects: mutates *p
void translate_point(Point *p, int dx, int dy) {
  assert(p != NULL);
  p->x += dx;
  (*p).y += dy;
}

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

int main(void) {
  // 1. Struct initialization and assignment copy
  Point p1 = {3, 4};
  Point p2 = p1; // struct = copies all fields independently!
  p2.x = 100;
  assert(p1.x == 3 && p2.x == 100);
  assert(fabs(distance_origin(&p1) - 5.0) < 1e-9);

  // 2. Pointer mutation via -> and returning structs by value
  Point p3 = {5, 8};
  Point m = make_midpoint(p1, p3);
  assert(m.x == 4 && m.y == 6);
  translate_point(&p1, 2, -1);
  assert(p1.x == 5 && p1.y == 3);

  // 2b. Extreme coordinates: 64-bit sums, no int overflow anywhere
  Point top_right = {INT_MAX, INT_MAX};
  Point mid_e = make_midpoint(top_right, top_right);
  assert(mid_e.x == INT_MAX && mid_e.y == INT_MAX);
  Segment span = {{INT_MIN, INT_MIN}, {INT_MAX, INT_MAX}};
  assert(fabs(segment_length(&span) - 4294967295.0 * sqrt(2.0)) < 1e-3);

  // 3. Nested structs
  Segment seg = {{0, 0}, {6, 8}};
  assert(fabs(segment_length(&seg) - 10.0) < 1e-9);

  // 4. Struct alignment & padding: sizeof(PaddedBad) >= sizeof(PaddedTight)
  assert(sizeof(PaddedBad) >= 9);
  assert(sizeof(PaddedTight) <= sizeof(PaddedBad));

  // 5. Array of structs
  struct student roster[3] = {
    {"Aaron", 94},
    {"Maya", 97},
    {"Liam", 88}
  };
  int top = find_top_scorer(roster, 3);
  assert(top == 1 && strcmp(roster[top].name, "Maya") == 0);

  printf("01-structs-and-typedef.c: all assertions passed!\n");
  printf("sizeof(PaddedBad)=%zu, sizeof(PaddedTight)=%zu, top=%s\n",
         sizeof(PaddedBad), sizeof(PaddedTight), roster[top].name);
  return 0;
}
