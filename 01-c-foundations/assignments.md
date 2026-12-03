# Unit 01 Assignments: C Foundations

**UW CS 136 Style Rules (enforce on every problem):**
- Compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic`.
- Every line in `.c` files at most 80 characters.
- Write `// fn(...)`, `// requires:`, and `// effects:` (if any) above every function.
- Write `assert(...)` boundary tests inside `main(void)`.

---

## Part A: In-Class Warmup (Diagnose Without Compiling First!)

For each snippet below, predict what goes wrong (compile error, silent bug, or undefined behavior) and write the fixed C99 version on paper before running anything.

### Warmup 1
```text
double area = 1 / 2 * base * height;
```

### Warmup 2
```text
if (0 <= grade <= 100) {
  printf("valid\n");
}
```

### Warmup 3
```text
for (int i = 0; i < 5; ++i); {
  printf("%d\n", i);
}
```

### Warmup 4
```text
int x;
int y = x + 1;
```

---

## Part B: Homework Coding Problems

### Problem 1: `gcd_iter` *(easy)*
Write `int gcd_iter(int a, int b)` computing the greatest common divisor of `a` and `b` using Euclid's algorithm with a `while` loop (no recursion).
- Contract: `requires: a >= 0 && b >= 0 && (a > 0 || b > 0)`.
- Examples: `gcd_iter(48, 18) == 6`, `gcd_iter(17, 0) == 17`, `gcd_iter(13, 29) == 1`.

### Problem 2: `power_mod` *(medium)*
Write `int power_mod(int base, int exp, int mod)` returning `(base^exp) % mod` normalized to `[0, mod - 1]` in $O(\log \text{exp})$ time using repeated squaring (`exp >= 0`, `mod >= 1`). Make sure negative `base` values work properly (for example, `power_mod(-3, 3, 5) == 3`).
- Examples: `power_mod(2, 10, 1000) == 24`, `power_mod(5, 0, 7) == 1`, `power_mod(3, 7, 1) == 0`.

### Problem 3: `count_collatz_steps` *(medium)*
Given `n >= 1`, repeatedly apply:
- if even: $n \leftarrow n / 2$
- if odd: $n \leftarrow 3n + 1$
and return how many steps it takes to reach `1`.
- Why can a plain `int` loop counter variable break silently on `n = 113383`? Guard against intermediate overflow properly.
- Examples: `count_collatz_steps(1) == 0`, `count_collatz_steps(6) == 8`, `count_collatz_steps(27) == 111`, `count_collatz_steps(113383) == 247`.

### Problem 4: `print_diamond` *(easy-medium)*
Write `void print_diamond(int n)` printing a solid `*` diamond of half-height `n >= 1` (`2n - 1` rows) with no trailing spaces at the end of any row.
Example for `n = 3`:
```text
  *
 ***
*****
 ***
  *
```

### Problem 5: `is_perfect_number` *(medium)*
A positive integer is *perfect* if it equals the sum of all its positive divisors strictly less than itself (`6 = 1 + 2 + 3`, `28 = 1 + 2 + 4 + 7 + 14`). Write `bool is_perfect_number(int n)` running in $O(\sqrt{n})$ time, avoiding `d * d` overflow.
- Examples: `is_perfect_number(1) == false`, `is_perfect_number(6) == true`, `is_perfect_number(28) == true`, `is_perfect_number(496) == true`, `is_perfect_number(12) == false`.

### Problem 6: `digital_root` *(easy)*
Write `int digital_root(int n)` (`requires: n >= 0`) that repeatedly sums base-10 digits until a single digit remains.
- Examples: `digital_root(0) == 0`, `digital_root(9) == 9`, `digital_root(9875) == 2` (`9+8+7+5=29`, `2+9=11`, `1+1=2`).

### Problem 7: `newton_sqrt_iter` *(medium-challenge)*
Write `double newton_sqrt_iter(double x, double tol)` (`requires: x >= 0.0, tol > 0.0`) approximating $\sqrt{x}$ using Newton's update $g \leftarrow \frac{1}{2}(g + x / g)$ until $|g^2 - x| \le \text{tol}$. Handle `x == 0.0` cleanly without dividing by zero.
- Examples: `newton_sqrt_iter(0.0, 1e-6) == 0.0`, `newton_sqrt_iter(2.0, 1e-9)` within `1e-8` of `sqrt(2.0)`, `newton_sqrt_iter(0.25, 1e-9)` within `1e-8` of `0.5`.

### Problem 8: `fib_iter` *(easy)*
Write `long long fib_iter(int n)` (`requires: 0 <= n <= 90`) returning the `n`-th Fibonacci number ($F_0 = 0, F_1 = 1$) in $O(n)$ time and $O(1)$ space.
- Examples: `fib_iter(0) == 0`, `fib_iter(1) == 1`, `fib_iter(20) == 6765`.
