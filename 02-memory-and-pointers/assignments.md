# Unit 02 Assignments: Memory Model and Pointers

**Rules:**
- Attempt **Part A (Problems 1-4) on paper first** before running any code.
- Implement **Part B (Problems 5-11)** in C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic`).
- Every line at most 80 characters. Write `// fn(...)`, `// requires:`, `// effects:` comments above every function.
- Write `assert(...)` tests covering aliasing, negative numbers, and boundary cases in `main(void)`.

---

## Part A: Paper Stack Traces & Undefined Behavior (In-Class)

### Problem 1: Stack Frame Trace
Draw the stack frames of `main` and `f` right before `f` returns, and predict what `main` prints:

```text
void f(int x, int *py) {
  x = x + 5;
  *py = *py + x;
}

int main(void) {
  int a = 10;
  int b = 20;
  f(a, &b);
  printf("%d %d\n", a, b);
  return 0;
}
```

### Problem 2: Aliasing Trace
Suppose `int x = 5;`. Compare what happens to `x` if someone writes this naive macro-like helper and calls `bad_add_into(&x, &x)`:

```text
void bad_add_into(int *dst, const int *src) {
  *dst = *dst + *src;  /* OK? Wait, what about: */
}

void broken_swap(int *pa, int *pb) {
  *pa = *pa + *pb;
  *pb = *pa - *pb;
  *pa = *pa - *pb;
}
```
1. Trace `broken_swap(&a, &b)` when `a = 3, b = 7`. Does it swap them?
2. Now trace `broken_swap(&x, &x)` when `x = 5`! What goes horribly wrong?

### Problem 3: `const` Compiler Quiz (No compiler!)
Given:
```text
int x = 1;
const int y = 2;
```
Which of the declarations/statements below are legal C99, and which trigger a compile error?
1. `const int *p = &x; *p = 5;`
2. `const int *p = &x; p = &y;`
3. `int *q = &y;`
4. `int * const r = &x; *r = 9;`
5. `int * const r = &x; r = &y;`

### Problem 4: Spot the Dangling Pointer
Why does `clang -Werror` reject or ASan crash on:
```text
const int *max_addr(int a, int b) {
  if (a >= b) {
    return &a;
  }
  return &b;
}
```
What is the one-character/type change to fix the signature cleanly?

---

## Part B: Coding Problems

### Problem 5: `order2` and `order3` *(easy)*
Write:
- `void order2(int *a, int *b)` (`requires: a != NULL, b != NULL`): ensures `*a <= *b` after return. Make sure `order2(&x, &x)` does not corrupt `x`.
- `void order3(int *a, int *b, int *c)`: sorts `*a <= *b <= *c` by composing `order2`.

### Problem 6: `rotate3` *(easy)*
Write `void rotate3(int *a, int *b, int *c)` (`requires:` non-NULL, pairwise distinct) that cyclically rotates values left: new `(*a, *b, *c)` equals old `(*b, *c, *a)`.

### Problem 7: `safe_divmod` *(easy)*
Write `bool safe_divmod(int num, int den, int *out_q, int *out_r)` (`requires: out_q != NULL, out_r != NULL, out_q != out_r`). If `den == 0` or (`num == INT_MIN && den == -1`, the lone signed division that overflows `int`), return `false` without modifying `*out_q` or `*out_r`. Otherwise write quotient and remainder and return `true`.

### Problem 8: `normalize_time` *(medium)*
Write `void normalize_time(int *hours, int *minutes)` (`requires: hours != NULL, minutes != NULL, hours != minutes`) so `*minutes` lands in `[0, 59]` and `*hours` folds modulo 24 into `[0, 23]`. Handle negative overflow too (for example, `hours = 1, minutes = -70` becomes `23:50`; `hours = 23, minutes = 75` becomes `00:15`).

### Problem 9: `apply_interest` *(easy-medium)*
Write `bool apply_interest(int *cents, int rate_pct)` (`requires: cents != NULL`). If `*cents < 0` or `rate_pct < 0`, leave `*cents` untouched and return `false`. Otherwise increase `*cents` by `(*cents * rate_pct) / 100` and return `true`. Compute the growth in `long long` as `delta = ((long long)*cents * rate_pct) / 100` and also return `false` (leaving `*cents` untouched) when `*cents + delta` would exceed `INT_MAX`, so 100000000 cents at 22 percent grows to 122000000 cleanly while larger balances fail cleanly instead of overflowing.

### Problem 10: `find_two_largest` *(medium-challenge)*
Write `bool find_two_largest(const char *stream, int *out_max1, int *out_max2)` parsing whitespace-separated integers from `stream` via `strtol` (like Lesson 01-02).
- If fewer than 2 integers exist, leave `*out_max1` and `*out_max2` unchanged and return `false`.
- Otherwise store the largest in `*out_max1`, the second largest in `*out_max2`, and return `true`. Handle duplicate maxima cleanly (`"5 12 3 12 9"` gives `max1 = 12, max2 = 12`) and negative values (`"-10 -3 -20 -1"` gives `max1 = -1, max2 = -3`).
- Reject any token outside the `int` range: set `errno = 0` before each `strtol` call and, if `errno == ERANGE` or the parsed `long` falls outside `[INT_MIN, INT_MAX]`, return `false` instead of silently truncating with `(int)`.

### Problem 11: `swap_if_greater` *(challenge)*
Write `void swap_if_greater(const int **pa, const int **pb)` (`requires: pa != NULL, pb != NULL, *pa != NULL, *pb != NULL`) that swaps the caller's pointer variables `*pa` and `*pb` if and only if `**pa > **pb`.
