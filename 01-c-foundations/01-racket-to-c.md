# 01-01: From Racket Expressions to C Statements

**File:** `01-racket-to-c.c` (compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic`)

## Learning Goals

By the end of this lesson you can:

1. Explain every line of a minimal C99 program (`#include`, prototype, `int main(void)`, `return 0`).
2. Explain why C needs function prototypes before first use (single-pass compilation).
3. Avoid the integer division trap (`7 / 2 == 3`), the late-cast trap (`(double)(7 / 2)`), and C's truncated `%` remainder on negative numbers.
4. Rewrite Racket `(cond ...)` and chained comparisons cleanly in C without falling into `1 < x < 5` or `if (x = 0)` bugs.
5. Guard integer loops and arithmetic against signed overflow undefined behavior.
6. Prove via a box diagram why mutating a parameter inside a C function never changes the caller's variable (**pass-by-value**).

---

## 1. Anatomy of a C99 Program and Single-Pass Compilation

In Racket, definitions at the top or bottom of a file can call each other freely because DrRacket reads the entire file before running anything. **C reads strictly top-down in one pass.** When the compiler reaches a call like `square(5)` inside `main`, it must already know what parameter types and return type `square` expects.

```c
// Prototypes: C compiles top-down in one pass, so declare signatures first.
int square(int n);
int math_mod(int a, int m);
bool in_open_range(int x, int lo, int hi);
bool is_prime(int n);
int sum_digits(int n);
char letter_grade(int score);
```

Notice the semicolons after prototypes (`int square(int n);`). A prototype promises the compiler: "a function named `square` taking an `int` and returning an `int` will be defined later in this file (or in another `.c` file linked later)." In Unit 05, you will move prototypes into `.h` header files so multiple `.c` files can share them cleanly.

### Headers and `main(void)`

Every standard library facility comes from an explicit `#include`:

```c
#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
```

| Header | What it gives you |
|---|---|
| `<stdio.h>` | `printf`, `scanf`, `snprintf`, `EOF` |
| `<stdbool.h>` | `bool`, `true`, `false` (added in C99; earlier C just used `int`) |
| `<assert.h>` | `assert(cond)` runtime checks |
| `<limits.h>` | `INT_MIN`, `INT_MAX`, `LLONG_MAX` |

And every executable C program begins in `int main(void)`:
- Write `(void)` rather than `()` for zero parameters in C99. In a *declaration*, `()` leaves the parameter list unspecified (the compiler then accepts any argument list), whereas `(void)` pins the function to zero parameters. `(void)` marks zero parameters in both declarations and C99 definitions, so `int main(void)` is the precise spelling.
- Returning `0` tells the operating system shell (`bash`, `make`) that your program finished cleanly (`EXIT:0`). Any nonzero exit code signals failure.

---

## 2. Static Types, Integer Division, and the Modulo Trap

In Racket, `(/ 7 2)` gives the exact fraction `7/2`. C has no built-in rational type. Every variable and expression carries a fixed **static type** chosen before runtime, and that type dictates which hardware instruction executes:

| Type | Typical size (64-bit) | Approximate range | Literal example |
|---|---|---|---|
| `char` | 1 byte | `-128` to `127` (or `0..255`) | `'A'`, `'\n'`, `'\0'` |
| `int` | 4 bytes | `-2,147,483,648` to `2,147,483,647` | `42`, `-7` |
| `long long` | 8 bytes | `-9.22e18` to `9.22e18` | `12586269025LL` |
| `double` | 8 bytes | IEEE 754 float (~15-17 digits) | `3.5`, `1e-9` |
| `bool` | 1 byte | `false` (`0`) or `true` (`1`) | `true`, `false` |

Now watch `/` and `%` on `int` vs `double` in `01-racket-to-c.c`:

```c
  // 2. Integer division vs floating-point cast trap
  int a = 7;
  int b = 2;
  int trunc_div = a / b;
  double wrong_cast = (double)(a / b);
  double right_cast = (double)a / b;
  assert(trunc_div == 3);
  assert(wrong_cast == 3.0);
  assert(right_cast == 3.5);
  assert(-7 / 2 == -3);
```

Trace each expression step by step:
1. `a / b`: both `a` and `b` are `int`, so C performs **truncating integer division** toward zero (`7 / 2 -> 3`, `-7 / 2 -> -3`).
2. `(double)(a / b)`: parentheses force `a / b` *first* (producing `int` `3`), *then* convert `3` to `3.0`. Too late!
3. `(double)a / b`: `(double)` converts `a` to `7.0` *first*; C promotes `b` to `2.0` to match, producing `3.5`.

### C's `%` operator is remainder, not mathematical modulo

In CS 135, `(modulo -7 3)` returns `2` (always between `0` and `m - 1`). In C99, `-7 % 3` obeys the identity `(a / b) * b + (a % b) == a`. Because `-7 / 3` truncates toward zero to `-2`, `-7 % 3` evaluates to **`-1`**!

Whenever you need a true non-negative remainder in `[0, m - 1]` (say, wrapping array indices or computing `power_mod`), write a helper like `math_mod`:

```c
// math_mod(a, m) returns the mathematical remainder in [0, m - 1].
// requires: m > 0
int math_mod(int a, int m) {
  assert(m > 0);
  int rem = a % m;
  if (rem < 0) {
    rem += m;
  }
  return rem;
}
```

Trace `math_mod(-7, 3)`: `rem` starts as `-1`. Because `-1 < 0`, `rem += 3` sets `rem` to `2`. When `a` is already non-negative (`math_mod(14, 5)`), `rem` is `4`, `if (rem < 0)` skips, and `4` is returned.

---

## 3. Expressions vs. Statements, Conditionals, and Boolean Traps

In Racket, `(if cond a b)` is an **expression**: it evaluates to a value you can pass straight into `(+ 1 (if cond 2 3))`.

In C:
- `if (cond) { ... } else { ... }` is a **statement**. It produces *no* value; it chooses which statements execute (to mutate variables or `return` early).
- `(cond ? a : b)` (the ternary operator) *is* an expression, just like Racket's `if`: `(x < 0) ? -x : x` produces `12` when `x == -12`. Keep ternary expressions short and readable; use `if / else if / else` for multi-branch logic like Racket's `cond`:

```c
// letter_grade(score) maps an integer score in [0, 100] to a grade letter.
// requires: 0 <= score <= 100
// Mirrors Racket's (cond ...) using an if / else if / else chain.
char letter_grade(int score) {
  assert(score >= 0 && score <= 100);
  if (score >= 90) {
    return 'A';
  } else if (score >= 80) {
    return 'B';
  } else if (score >= 70) {
    return 'C';
  } else if (score >= 60) {
    return 'D';
  } else {
    return 'F';
  }
}
```

### Two silent C boolean traps

1. **Chained comparisons (`1 < x < 5`):** In C, comparison operators return `int` (`1` or `0`), and any nonzero `int` counts as truthy! So `1 < 10 < 5` parses left-to-right as `(1 < 10) < 5`, which becomes `1 < 5`, which is **`true` (`1`)** even though `10` is nowhere near `[1, 5]`! Always split comparisons with `&&`:

```c
// in_open_range(x, lo, hi) returns true iff lo < x < hi.
// Shows why chained "lo < x < hi" is broken in C: split with &&.
bool in_open_range(int x, int lo, int hi) {
  return (lo < x) && (x < hi);
}
```

2. **Short-circuiting `&&` and `||`:** Just like Racket's `and` and `or`, C evaluates `A && B` left-to-right and **never evaluates `B`** if `A` is false (`0`). Look at how `01-racket-to-c.c` relies on that guarantee:

```c
  // Short-circuit && prevents dividing by zero when b == 0:
  int zero = 0;
  bool safe = (zero != 0) && (10 / zero > 1);
  assert(!safe);
```

Because `zero != 0` is false, `10 / zero` never runs, preventing a division-by-zero crash. Never swap the two sides!

---

## 4. Overflow Undefined Behavior: Why `d <= n / d` Beats `d * d <= n`

In CS 135, integers grow arbitrarily huge (bignums). In C, `int` is fixed at 32 bits (`INT_MAX = 2,147,483,647`). **Signed integer overflow is Undefined Behavior (UB)**: the C standard gives the compiler permission to assume signed overflow *never* happens and silently delete checks or miscompile loops!

Look at `is_prime` in `01-racket-to-c.c`:

```c
// is_prime(n) returns true if n is prime, false otherwise.
// Notice loop bound d <= n / d instead of d * d <= n to avoid overflow.
// time: O(sqrt(n))
bool is_prime(int n) {
  if (n <= 1) {
    return false;
  }
  for (int d = 2; d <= n / d; ++d) {
    if (n % d == 0) {
      return false;
    }
  }
  return true;
}
```

Suppose `n = 2,147,483,647` (which happens to be a Mersenne prime, $2^{31} - 1$).
- If you wrote `d * d <= n`, once `d` hits `46341`, `46341 * 46341 = 2,147,488,281 > INT_MAX` -> **signed overflow UB**!
- Writing `d <= n / d` computes integer quotient `2147483647 / 46341 = 46340 < 46341`, exiting cleanly with **zero overflow** and without importing `<math.h>`'s `sqrt`!

The same `46341` threshold shows up in `square` from `01-racket-to-c.c`, which turns its `requires:` contract into a runtime check:

```c
// square(n) returns n * n.
// requires: |n| <= 46340 so n * n fits in 32-bit signed int
int square(int n) {
  assert(n >= -46340 && n <= 46340);
  return n * n;
}
```

---

## 5. Pass-by-Value: Mutating a Parameter Stays Local

Watch `sum_digits` and its test in `01-racket-to-c.c`:

```c
// sum_digits(n) returns the sum of base-10 digits of |n|.
// requires: n > INT_MIN (since -INT_MIN overflows 32-bit signed int)
// Demonstrates pass-by-value: mutating n inside sum_digits never touches
// the caller's variable.
int sum_digits(int n) {
  assert(n > INT_MIN);
  if (n < 0) {
    n = -n;
  }
  int total = 0;
  while (n > 0) {
    total += n % 10;
    n /= 10;
  }
  return total;
}
```

Trace calling `sum_digits(original)` when `original = -4029`:

```text
+--- main() stack frame ---+     +--- sum_digits() stack frame ---+
| original: -4029          |     | n: -4029 -> 4029 -> 402 -> 40 -> 4 -> 0 |
+--------------------------+     | total: 0 -> 9 -> 11 -> 11 -> 15         |
                                 +-----------------------------------------+
```

`sum_digits` receives a **copy** of `-4029` in its own box `n`. Dividing `n` down to `0` never touches `original`, so `assert(original == -4029)` passes after the call! Whenever you *do* want a function to mutate the caller's box, you must pass an explicit pointer (`&x`), which is Unit 02.

Note also `assert(n > INT_MIN);`: in two's complement 32-bit arithmetic, `INT_MIN = -2,147,483,648` and `INT_MAX = 2,147,483,647`. Negating `INT_MIN` overflows by 1, triggering UB, so our `requires:` contract explicitly guards against it!

---

## Gotchas Checklist

1. **Calling a function before its prototype:** Always declare prototypes at the top of the file (or put helper definitions above callers).
2. **`if (x = 5)` instead of `if (x == 5)`:** Single `=` mutates `x` to `5` and evaluates truthy! Always compile with `-Wall -Werror` so `clang` catches this immediately.
3. **Forgetting braces `{ ... }` on an `if` or `for`:** C allows single-line bodies without braces, which makes adding a second line later silently run outside the `if`! UW CS 136 style recommends always wrapping bodies in `{ ... }`.
4. **Assuming `bool` prints `"true"`:** `printf` has no `%b` for `bool` in C99; `printf("%d", flag)` prints `1` or `0` (or use `flag ? "true" : "false"`).

## Why This Matters

C gives you raw speed because the machine trusts your types, your casts, and your overflow invariants. Nobody catches `7 / 2 == 3` or `-INT_MIN` at runtime unless you build the habit of writing explicit `requires:` contracts and `<assert.h>` checks from Day 1.

## Fun Hook

In 1996, the Ariane 5 rocket self-destructed about 39 seconds after launch because a 64-bit floating-point horizontal velocity was converted into a 16-bit signed integer that overflowed at `T+36.7s`. Signed overflow and silent integer truncation are not textbook trivia; they break real hardware. Your `assert(n > INT_MIN)` and `(double)a / b` habits exist for a reason.
