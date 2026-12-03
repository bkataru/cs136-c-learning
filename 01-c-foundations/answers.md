# Unit 01 Answers & Explanations

All code below is copied verbatim from `solutions.c` (compiled cleanly under `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`, all `assert` checks passing).

---

## Part A: Warmup Bug Analysis

1. `1 / 2` executes integer division (`0`) before multiplying by `base`, so `area` is always `0.0`. Fix: `double area = 0.5 * base * height;`.
2. `(0 <= grade)` evaluates to `0` or `1`, and both are always `<= 100`, so the condition is always true. Fix: `if (0 <= grade && grade <= 100)`.
3. The stray `;` right after `for (...)` makes the loop body empty! Worse, `i` goes out of scope once the `for` header finishes, so `{ printf("%d\n", i); }` fails to compile because `i` is undeclared. Fix: remove the semicolon after `)`.
4. `x` is an uninitialized local stack variable; reading `x + 1` is **Undefined Behavior** (arbitrary stack garbage, or an aggressive compiler optimization trap). Fix: `int x = 0;`.

---

## Part B: Homework Solutions

### Problem 1: `gcd_iter`

```c
// gcd_iter(a, b) returns the greatest common divisor of a and b.
// requires: a >= 0, b >= 0, not both 0
// time: O(log(min(a, b)))
int gcd_iter(int a, int b) {
  assert(a >= 0 && b >= 0);
  assert(a > 0 || b > 0);
  while (b != 0) {
    int rem = a % b;
    a = b;
    b = rem;
  }
  return a;
}
```

Trace `gcd_iter(48, 18)`: `(48, 18) -> (18, 12) -> (12, 6) -> (6, 0)` -> returns `6`.

### Problem 2: `power_mod`

```c
// power_mod(base, exp, mod) computes (base^exp) % mod in [0, mod - 1].
// requires: exp >= 0, mod >= 1
// time: O(log exp)
// Both products promote to long long, so any mod in [1, INT_MAX] is safe.
int power_mod(int base, int exp, int mod) {
  assert(exp >= 0);
  assert(mod >= 1);
  int result = 1 % mod;
  int b = base % mod;
  if (b < 0) {
    b += mod;
  }
  while (exp > 0) {
    if (exp % 2 == 1) {
      result = (int)(((long long)result * b) % mod);
    }
    b = (int)(((long long)b * b) % mod);
    exp /= 2;
  }
  return result;
}
```

Two subtleties here:
- `int result = 1 % mod;` handles the edge case `mod == 1`, where anything modulo `1` must be `0`, even when `exp == 0`!
- Normalizing `b` into `[0, mod - 1]` up front fixes negative inputs like `(-3)^3 mod 5`: `b` starts at `-3 + 5 = 2`, and `2^3 mod 5 = 3`.
- Both multiplications run in `long long` (`((long long)result * b) % mod` and `((long long)b * b) % mod`), so any `mod` in `[1, INT_MAX]` stays overflow-free: `46341^2 = 2,147,488,281` exceeds `INT_MAX` by exactly `4634`, and `assert(power_mod(46341, 2, 2147483647) == 4634)` pins that boundary down.

### Problem 3: `count_collatz_steps`

```c
// count_collatz_steps(n) returns steps from n down to 1.
// requires: n >= 1
// Uses long long internally so 3*cur + 1 does not overflow 32-bit int.
int count_collatz_steps(int n) {
  assert(n >= 1);
  int steps = 0;
  long long cur = n;
  while (cur != 1) {
    if (cur % 2 == 0) {
      cur /= 2;
    } else {
      cur = 3 * cur + 1;
    }
    ++steps;
  }
  return steps;
}
```

Starting at `n = 113383`, the Collatz trajectory spikes up to `2,482,111,348`, which exceeds 32-bit `INT_MAX` (`2,147,483,647`). In C, signed integer overflow is Undefined Behavior, so storing `cur` in a 64-bit `long long` prevents overflow cleanly.

### Problem 4: `print_diamond`

```c
// print_diamond(n) prints a solid '*' diamond of half-height n.
// requires: n >= 1
// effects: writes 2*n - 1 lines to stdout
void print_diamond(int n) {
  assert(n >= 1);
  for (int row = -(n - 1); row <= n - 1; ++row) {
    int dist = (row < 0) ? -row : row;
    int stars = 2 * (n - dist) - 1;
    for (int s = 0; s < dist; ++s) {
      printf(" ");
    }
    for (int k = 0; k < stars; ++k) {
      printf("*");
    }
    printf("\n");
  }
}
```

Running `row` symmetrically from `-(n - 1)` to `+(n - 1)` lets one loop handle both the expanding top half and the shrinking bottom half via `dist = |row|`. No trailing spaces are printed after the stars.

### Problem 5: `is_perfect_number`

```c
// is_perfect_number(n) returns true iff n equals the sum of its proper
// positive divisors (e.g., 6 = 1 + 2 + 3, 28 = 1 + 2 + 4 + 7 + 14).
// time: O(sqrt(n))
bool is_perfect_number(int n) {
  if (n <= 1) {
    return false;
  }
  int sum = 1;
  for (int d = 2; d <= n / d; ++d) {
    if (n % d == 0) {
      sum += d;
      int other = n / d;
      if (other != d) {
        sum += other;
      }
    }
  }
  return sum == n;
}
```

Notice `if (other != d)`! If `n` is a perfect square like `36` and `d = 6`, `other = 36 / 6 = 6`; without guarding `other != d`, `6` gets added twice! And checking `1` up front prevents `sum = 1` from falsely counting `1` as a proper divisor of itself.

### Problem 6: `digital_root`

```c
// digital_root(n) repeatedly sums digits of n until a single digit remains.
// requires: n >= 0
int digital_root(int n) {
  assert(n >= 0);
  while (n >= 10) {
    int digit_sum = 0;
    while (n > 0) {
      digit_sum += n % 10;
      n /= 10;
    }
    n = digit_sum;
  }
  return n;
}
```

Outer loop repeats while `n` has 2+ digits; inner loop peels digits off base-10 with `% 10` and `/= 10`.

### Problem 7: `newton_sqrt_iter`

```c
// newton_sqrt_iter(x, tol) approximates sqrt(x) via Newton's method until
// |g * g - x| <= tol.
// requires: x >= 0.0, tol > 0.0
double newton_sqrt_iter(double x, double tol) {
  assert(x >= 0.0 && tol > 0.0);
  if (x == 0.0) {
    return 0.0;
  }
  double g = (x >= 1.0) ? x : 1.0;
  while (fabs(g * g - x) > tol) {
    g = 0.5 * (g + x / g);
  }
  return g;
}
```

Handling `x == 0.0` early avoids computing `0.0 / 0.0` (`NaN`), and starting at `max(x, 1.0)` keeps initial guesses reasonable for both huge and fractional `x` (`0.25`). Compare with Unit 07 of `cs135-htdp-racket-learning`: in BSL/ISL, Newton's method stayed in exact fractions (`577/408`); in C, `double` computes fast IEEE 754 floating-point approximations instead.

### Problem 8: `fib_iter`

```c
// fib_iter(n) returns the n-th Fibonacci number iteratively.
// requires: 0 <= n <= 90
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

Two state variables (`prev`, `cur`) advance in $O(n)$ steps using $O(1)$ memory. Returning `long long` reaches $F_{90} = 2,880,067,194,370,816,120$ without signed 64-bit overflow (unlike `int`, which overflows at $F_{47}$).
