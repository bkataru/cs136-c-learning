# 01-02: I/O Contracts, Loops, Recursion Limits, and Assertions

**File:** `02-io-loops-and-recursion.c` (compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic`)

## Learning Goals

By the end of this lesson you can:

1. Format values cleanly with `printf` and check return values on every `scanf` / `strtol` input loop.
2. Convert structural or accumulative recursion from CS 135 into idiomatic C `for` and `while` loops.
3. Explain why C99 has **no guaranteed Tail-Call Optimization (TCO)** and how deep recursion triggers a **stack overflow**.
4. Spot exponential blowup (naive `fib`) vs linear iterative accumulation (`fib_iter`).
5. Write effective `<assert.h>` unit tests and explain the `NDEBUG` side-effect trap.

---

## 1. Recursion vs. Loops: Why C Prefers Iteration

In CS 135, every repetition was recursive. Why can't we just keep writing tail-recursive helpers in C? Look at `factorial_rec` vs `factorial_iter` in `02-io-loops-and-recursion.c`:

```c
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
```

Both produce the exact same values for `0 <= n <= 12` (remember `13! = 6,227,020,800 > INT_MAX`, so even `factorial_iter` stops at `12` for 32-bit `int`!). Now compare their **stack memory**:

```text
factorial_rec(4):                    factorial_iter(4):
[ n = 4 ] -> waits for 3!            [ n = 4, acc = 1 -> 2 -> 6 -> 24 ]
  [ n = 3 ] -> waits for 2!          (ONE single stack frame, reused!)
    [ n = 2 ] -> waits for 1!
      [ n = 1 ] -> waits for 0!
        [ n = 0 ] -> returns 1
```

Every active recursive call pushes a brand-new **stack frame** onto the call stack (typically capped at 1 MB to 8 MB by your operating system). Call a recursive function `sum_up_to_rec(1000000)` a million levels deep, and C runs out of stack space and crashes with a **segmentation fault (stack overflow)**. Even if you write a tail-recursive accumulator in C, the C99 standard **does not require** compilers to optimize tail calls away (under `-O0` debugging builds, `clang` keeps every stack frame alive!).

So CS 136's rule of thumb is:
- Use **loops** (`for`, `while`) for linear chains and counting (`O(1)` stack space).
- Keep **recursion** for tree/divide-and-conquer branching (Merge Sort, Quicksort, Binary Search Trees in Units 04 and 07), where depth stays `O(log n)`!

---

## 2. Picking Between `for` and `while`, Plus Fibonacci

Compare the two loop forms:
- **`for (init; cond; step)`**: best when iteration follows a clear counter or index (`i = 0 .. n - 1`, `i = 2 .. n`). Look at `fib_iter` and `print_multiplication_row` in `02-io-loops-and-recursion.c`:

```c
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
```

Trace `fib_iter(5)`:

| Before iter `i` | `prev` ($F_{i-2}$) | `cur` ($F_{i-1}$) | `next` ($F_i$) |
|---|---|---|---|
| Start (`i = 2`) | `0` | `1` | `1` |
| `i = 3` | `1` | `1` | `2` |
| `i = 4` | `1` | `2` | `3` |
| `i = 5` | `2` | `3` | `5` |

Loop exits at `i = 6`, returning `cur = 5`. For `n = 50`, naive recursive `fib(50)` makes $2 \times F(51) - 1 = 40{,}730{,}022{,}147$ calls (about $4.07 \times 10^{10}$, near $2^{35.2}$), which takes minutes or hours; `fib_iter(50)` runs 49 loop passes and returns `12586269025` in nanoseconds.

- **`while (cond)`**: best when you do not know how many steps remain (`sum_up_to` shows the equivalent `while`, while `gcd_iter` in `solutions.c` repeats until `b == 0`):

```c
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
```

---

## 3. Formatted Output (`printf`) and Input Checking (`scanf` / `strtol`)

Formatted output uses `%` placeholders matched left-to-right with arguments after the format string:

```c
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
```

Notice two CS 136 grading details in `print_multiplication_row`:
1. **`if (c > 1) { printf(" "); }`**: puts spaces *between* numbers, avoiding a trailing space before `\n`! Waterloo's Marmoset/auto-grader checks exact character-for-character stdout diffs; trailing spaces fail automated tests.
2. **`%3d`**: right-aligns each number to width 3 (`"  7  14  21  28  35"`).

### Reading input safely without assuming success

When reading interactive or redirected `stdin` in C (`./prog < input.txt`), never write `scanf("%d", &x);` blindly. `scanf` returns the **number of items successfully parsed**, or `EOF` (typically `-1`) at end-of-file:

```text
int x = 0;
while (scanf("%d", &x) == 1) {
  /* process x */
}
```

Two rules make `scanf` reliable:
1. Pass `&x` (the address of `x`) for numeric/char targets so `scanf` can write into `x`.
2. Stop the loop whenever `scanf(...) != 1` (covering both `EOF` and bad non-numeric text). Note: on Windows MSVC UCRT, `scanf` triggers a Microsoft deprecation warning unless compiled with `-D_CRT_SECURE_NO_WARNINGS`, whereas standard `strtol` parses strings cleanly across every compiler without flags:

```c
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
```

Look at how `if (end == cursor) { break; }` mirrors `scanf != 1`: if `strtol` cannot parse a digit (like `"not_a_number"`), `end` stays equal to `cursor` and the loop exits cleanly instead of spinning forever!

### UW CS 136 course headers (`cs136.h` and `cs136-trace.h`)

In the first weeks of Waterloo's CS 136, assignments include `"cs136.h"`, which bundles standard headers plus course helpers `read_int()` (returns the next integer from input, or the constant `READ_INT_FAIL` on invalid input/EOF) and tracing macros like `trace_int(x)` (writes debug output to a separate trace stream so it never breaks `stdout` diffs):

```text
#include "cs136.h"

void twice_all(void) {
  const int val = read_int();
  if (READ_INT_FAIL != val) {
    printf("%d\n", 2 * val);
    twice_all();
  }
}
```

Mid-term (around Week 4 / A04), CS 136 drops `cs136.h` in favor of `"cs136-trace.h"`, which keeps only the `trace_*` macros and requires you to `#include <stdio.h>` and check `scanf(...) == 1` directly as taught above. Learning `scanf`/`strtol` right here means both styles feel immediate.

---

## 4. Testing with `<assert.h>` and the `NDEBUG` Trap

In CS 135, `(check-expect ...)` stayed safe because expressions had no side effects. In C:
1. `assert(cond)` checks `cond` at runtime; if `cond` is `0` (`false`), it prints the file, line number, and condition to `stderr` and aborts immediately.
2. **Never put side effects inside `assert(...)`!** Compiling with `-DNDEBUG` (used in release/benchmark builds) completely *deletes* every `assert(...)` statement before compilation. Writing `assert(scanf("%d", &x) == 1);` skips reading `x` altogether under `-DNDEBUG`! Always compute or read into a variable *first*, then assert on the result:

```c
  // 2. O(n) iterative Fibonacci reaches F(50) instantaneously
  assert(fib_iter(0) == 0);
  assert(fib_iter(1) == 1);
  assert(fib_iter(10) == 55);
  assert(fib_iter(50) == 12586269025LL);
```

Notice the `LL` suffix on `12586269025LL`: without `LL`, a literal larger than `INT_MAX` should be written cleanly as `long long` so C99 compilers with `-pedantic` never complain.

---

## Gotchas Checklist

1. **Forgetting `&` in `scanf("%d", &x)`:** Passing `x` instead of `&x` hands `scanf` an integer value as if it were a memory address -> immediate crash (or worse, silent corruption). Always compile with `-Wall -Werror` so `clang` flags mismatched format arguments!
2. **Trailing space on printed lines:** Auto-graders fail `"1 2 3 \n"` when expecting `"1 2 3\n"`. Print separators *before* elements `2..n` (`if (c > 1) printf(" ");`), not after every element.
3. **Leaving out `break` or misreading `strtol`/`scanf` failure:** On invalid non-numeric input (`"abc"`), `scanf("%d", &x)` leaves `"abc"` sitting in `stdin`! Looping `while (scanf(...) != EOF)` spins forever; looping `while (scanf("%d", &x) == 1)` exits cleanly on `0` *or* `EOF`.
4. **Assuming `i` lives after a `for (int i = 0; ...)` loop:** In C99, `i` is scoped strictly to the `for` loop body.

## Fun Hook

In `02-io-loops-and-recursion.c`, `fib_iter(50)` computes `12586269025` in under a microsecond. If you wrote the exact same math naively as `fib(n - 1) + fib(n - 2)` in CS 135 without memoization, evaluating `(fib 50)` makes $2 \times F(51) - 1 = 40{,}730{,}022{,}147$ function calls (about $4.07 \times 10^{10}$): your laptop fan spins up for minutes just to re-add `1 + 0` billions of times. Remembering just *two* variables (`prev` and `cur`) beats brute-force recursion by roughly nine orders of magnitude.
