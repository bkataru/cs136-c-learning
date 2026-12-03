// 01-c-foundations/02-io-loops-and-recursion.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int factorial_rec(int n);
int factorial_iter(int n);
long long fib_iter(int n);
long long sum_up_to(int n);
int count_evens_before_neg(const char *stream);
void print_multiplication_row(int r, int cols);

// factorial_rec(n) computes n! using structural recursion (Racket-style).
// requires: 0 <= n <= 12 (to avoid signed 32-bit overflow)
int factorial_rec(int n) {
  assert(n >= 0 && n <= 12);
  if (n == 0) {
    return 1;
  }
  return n * factorial_rec(n - 1);
}

// factorial_iter(n) computes n! using an accumulator loop (idiomatic C).
// requires: 0 <= n <= 12
// time: O(n), stack space: O(1)
int factorial_iter(int n) {
  assert(n >= 0 && n <= 12);
  int acc = 1;
  for (int i = 2; i <= n; ++i) {
    acc *= i;
  }
  return acc;
}

// fib_iter(n) returns the n-th Fibonacci number iteratively.
// requires: 0 <= n <= 90 (fits in 64-bit signed long long)
// Why loop? Naive recursive fib(n) takes O(2^n) time; this takes O(n).
long long fib_iter(int n) {
  assert(n >= 0 && n <= 90);
  if (n == 0) {
    return 0;
  }
  long long prev = 0;
  long long cur = 1;
  for (int i = 2; i <= n; ++i) {
    long long next = prev + cur;
    prev = cur;
    cur = next;
  }
  return cur;
}

// sum_up_to(n) computes 1 + 2 + ... + n using a while loop.
// requires: 0 <= n <= 10000000 (the sum needs 64-bit long long, not int)
// Note: for very large n (e.g. 1000000), recursion risks stack overflow
// in C because C99 does not guarantee tail-call optimization (TCO).
long long sum_up_to(int n) {
  assert(n >= 0 && n <= 10000000);
  long long total = 0;
  int i = 1;
  while (i <= n) {
    total += i;
    ++i;
  }
  return total;
}

// count_evens_before_neg(stream) parses whitespace-separated integers from
// stream using strtol until a negative sentinel, bad token, or end of input.
// Mirrors the item-by-item checking pattern used with scanf loops.
// requires: stream != NULL
int count_evens_before_neg(const char *stream) {
  assert(stream != NULL);
  int evens = 0;
  const char *cursor = stream;
  while (*cursor != '\0') {
    char *end = NULL;
    long val = strtol(cursor, &end, 10);
    if (end == cursor) {
      break;
    }
    cursor = end;
    if (val < 0) {
      break;
    }
    if (val % 2 == 0) {
      ++evens;
    }
  }
  return evens;
}

// print_multiplication_row(r, cols) prints r*1 r*2 ... r*cols on one line.
// requires: 1 <= cols <= 10000
// requires: -100000 <= r <= 100000, which keeps every printed r * c
// inside int and keeps r above INT_MIN
// effects: writes to stdout
void print_multiplication_row(int r, int cols) {
  assert(cols >= 1 && cols <= 10000);
  assert(r >= -100000 && r <= 100000);
  for (int c = 1; c <= cols; ++c) {
    if (c > 1) {
      printf(" ");
    }
    printf("%3d", r * c);
  }
  printf("\n");
}

int main(void) {
  // 1. Recursive vs iterative factorial
  for (int i = 0; i <= 12; ++i) {
    assert(factorial_rec(i) == factorial_iter(i));
  }
  assert(factorial_iter(0) == 1);
  assert(factorial_iter(12) == 479001600);

  // 2. O(n) iterative Fibonacci reaches F(50) instantaneously
  assert(fib_iter(0) == 0);
  assert(fib_iter(1) == 1);
  assert(fib_iter(10) == 55);
  assert(fib_iter(50) == 12586269025LL);

  // 3. Large loop sum (safe from stack overflow)
  assert(sum_up_to(0) == 0);
  assert(sum_up_to(100) == 5050);
  assert(sum_up_to(1000000) == 500000500000LL);

  // 4. scanf / sscanf item-count checking and sentinel termination
  assert(count_evens_before_neg("2 5 8 10 -1 4 6") == 3);
  assert(count_evens_before_neg("1 3 5") == 0);
  assert(count_evens_before_neg("not_a_number") == 0);

  // 5. Formatted output demo
  printf("Row 7 (cols 1..5): ");
  print_multiplication_row(7, 5);

  printf("02-io-loops-and-recursion.c: all assertions passed!\n");
  printf("F(50)=%lld, sum_up_to(1000000)=%lld, 12!=%d\n",
         fib_iter(50), sum_up_to(1000000), factorial_iter(12));
  return 0;
}
