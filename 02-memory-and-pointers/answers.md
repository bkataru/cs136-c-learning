# Unit 02 Answers & Explanations

All code solutions below match `solutions.c` verbatim (compiled cleanly with `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`).

---

## Part A: Paper Traces & Quizzes

### Problem 1: Stack Frame Trace
Right before `f` returns:
```text
+--- main() ----------+     +--- f() --------------+
| a (0x1000): 10      |     | x (0x0FC0): 10 -> 15 |
| b (0x1004): 20 -> 35| <-- | py (0x0FC8): 0x1004  |
+---------------------+     +----------------------+
```
`a` was passed by value (`x` is a separate box), so `a` stays `10`. `b`'s address was passed in `py`, so `*py = *py + x` updates `b` to `20 + 15 = 35`. Output: `10 35`.

### Problem 2: Aliasing Trace
1. For distinct `a = 3, b = 7`:
   - `*pa = 3 + 7 = 10` (`a = 10, b = 7`)
   - `*pb = 10 - 7 = 3` (`a = 10, b = 3`)
   - `*pa = 10 - 3 = 7` (`a = 7, b = 3`)
   Wait: besides breaking on self-aliasing, `3 + 7` overflows UB for huge ints too!
2. For `broken_swap(&x, &x)` with `x = 5`:
   `*pa` and `*pb` are the **same box `x`**!
   - `*pa = *pa + *pb;` -> `x` becomes `5 + 5 = 10`.
   - `*pb = *pa - *pb;` -> `x` becomes `10 - 10 = 0`!
   - `*pa = *pa - *pb;` -> `x` becomes `0 - 0 = 0`!
   `x` is silently destroyed (`0`). Never skip `tmp` in a swap!

### Problem 3: `const` Compiler Quiz
1. **Error:** `p` points to `const int`, so `*p = 5` violates read-only target. (Even though `x` itself is mutable!)
2. **Legal:** `p`'s target is `const`, not `p` itself, so reassigning `p = &y` works.
3. **Error (under `-Werror`):** drops `const` qualifier from `&y` (`const int *` cannot bind to mutable `int *`).
4. **Legal:** `r` is a fixed pointer to mutable `int`, so `*r = 9` mutates `x`.
5. **Error:** `r` itself is `const` (`* const r`), so reassigning `r` fails to compile.

### Problem 4: Spot the Dangling Pointer
Parameters `a` and `b` are local copies inside `max_addr`'s stack frame. Returning `&a` or `&b` returns the address of stack slots that get popped and destroyed the instant `max_addr` returns (**Undefined Behavior**). Fix: take `const int *max_addr(const int *a, const int *b)` so the addresses point into the *caller's* still-living stack frame.

---

## Part B: Coding Solutions

### Problem 5: `order2` and `order3`

```c
static void swap_int(int *x, int *y) {
  int tmp = *x;
  *x = *y;
  *y = tmp;
}

// order2(a, b) ensures *a <= *b after return.
// requires: a != NULL, b != NULL
// effects: mutates *a and *b
void order2(int *a, int *b) {
  assert(a != NULL && b != NULL);
  if (*a > *b) {
    swap_int(a, b);
  }
}

// order3(a, b, c) sorts *a, *b, *c in non-decreasing order.
// requires: a, b, c non-NULL and pairwise distinct
// effects: mutates *a, *b, *c
void order3(int *a, int *b, int *c) {
  assert(a != NULL && b != NULL && c != NULL);
  assert(a != b && b != c && a != c);
  order2(a, b);
  order2(b, c);
  order2(a, b);
}
```

Why three `order2` steps? After `order2(a, b)` and `order2(b, c)`, the maximum value is guaranteed to bubble into `*c`. One final `order2(a, b)` orders the smaller two. Even `order2(&x, &x)` works safely because `*a > *b` is `false`. The `requires:` contract demands pairwise distinct pointers, and `order3` now enforces it with `assert(a != b && b != c && a != c);` so partially aliased calls like `order3(&x, &y, &x)` fail loudly instead of sorting into a shared box.

### Problem 6: `rotate3`

```c
// rotate3(a, b, c) cyclically shifts (*a, *b, *c) <- (*b, *c, *a).
// requires: a, b, c non-NULL and pairwise distinct
// effects: mutates *a, *b, *c
void rotate3(int *a, int *b, int *c) {
  assert(a != NULL && b != NULL && c != NULL);
  assert(a != b && b != c && a != c);
  int old_a = *a;
  *a = *b;
  *b = *c;
  *c = old_a;
}
```

Saving `old_a` before overwriting `*a` preserves the cycle. Asserting pairwise distinct addresses guards against confusing partial aliasing like `rotate3(&x, &y, &x)`.

### Problem 7: `safe_divmod`

```c
// safe_divmod(num, den, out_q, out_r) stores quotient and remainder and
// returns true when the division is safe; returns false without writing
// if den == 0 or (num == INT_MIN && den == -1), the one division that
// overflows int.
// requires: out_q != NULL, out_r != NULL, out_q != out_r
// effects: mutates *out_q and *out_r on success
bool safe_divmod(int num, int den, int *out_q, int *out_r) {
  assert(out_q != NULL && out_r != NULL && out_q != out_r);
  if (den == 0 || (num == INT_MIN && den == -1)) {
    return false;
  }
  *out_q = num / den;
  *out_r = num % den;
  return true;
}
```

Besides `den == 0`, the pair `num == INT_MIN, den == -1` is rejected with `false`: the quotient `INT_MIN / -1 = 2,147,483,648` exceeds `INT_MAX`, so that division is Undefined Behavior. The `main` suite asserts `!safe_divmod(INT_MIN, -1, &q, &r)` leaves `q` and `r` untouched.

### Problem 8: `normalize_time`

```c
// normalize_time(hours, minutes) folds excess minutes (or negative borrow)
// into hours so *minutes ends in [0, 59] and *hours wraps modulo 24.
// Total minutes are computed in long long so extreme int inputs never
// overflow before the modulo 1440 step.
// requires: hours != NULL, minutes != NULL, hours != minutes
// effects: mutates *hours and *minutes
void normalize_time(int *hours, int *minutes) {
  assert(hours != NULL && minutes != NULL && hours != minutes);
  long long total = (long long)(*hours) * 60 + (*minutes);
  long long day_mins = 24 * 60;
  total %= day_mins;
  if (total < 0) {
    total += day_mins;
  }
  *hours = (int)(total / 60);
  *minutes = (int)(total % 60);
}
```

Converting the whole time to total minutes first avoids tricky multi-step negative borrowing when minutes are e.g. `-185`. Normalizing `total` into `[0, 1439]` guarantees `total / 60` is in `[0, 23]` and `total % 60` is in `[0, 59]`. Because `total` is `long long`, even extreme inputs like `minutes = INT_MIN` (total `-2,147,483,648`) or `minutes = INT_MAX` never overflow before the modulo; `main` pins both down (`INT_MIN` minutes folds to `21:52`, `INT_MAX` minutes to `02:07`).

### Problem 9: `apply_interest`

```c
// apply_interest(cents, rate_pct) increases *cents by rate_pct% (rounded
// down) when *cents >= 0 and rate_pct >= 0, returning false and leaving
// *cents untouched on negative inputs or if the growth overflows int.
// requires: cents != NULL
// effects: mutates *cents when returning true
bool apply_interest(int *cents, int rate_pct) {
  assert(cents != NULL);
  if (*cents < 0 || rate_pct < 0) {
    return false;
  }
  long long delta = ((long long)(*cents) * rate_pct) / 100;
  if ((long long)(*cents) + delta > INT_MAX) {
    return false;
  }
  *cents += (int)delta;
  return true;
}
```

The growth `delta` is computed in `long long`, and the function returns `false` when `*cents + delta` would exceed `INT_MAX`. So `100000000` cents at `22%` grows to `122000000` and returns `true`, while `2000000000` at `22%` (would-be `2440000000`) returns `false` with the balance untouched, exactly what the `main` assertions pin down.

### Problem 10: `find_two_largest`

```c
// find_two_largest(stream, out_max1, out_max2) parses integers from stream,
// placing the largest in *out_max1 and second largest in *out_max2.
// Returns true iff stream contains at least two integers that fit in int;
// returns false if fewer than two parse or any token leaves the int range.
// requires: stream != NULL, out_max1 != NULL, out_max2 != NULL,
//           out_max1 != out_max2
// effects: mutates *out_max1 and *out_max2 when returning true
bool find_two_largest(const char *stream, int *out_max1, int *out_max2) {
  assert(stream != NULL && out_max1 != NULL && out_max2 != NULL);
  assert(out_max1 != out_max2);
  int count = 0;
  int max1 = 0;
  int max2 = 0;
  const char *cursor = stream;
  while (*cursor != '\0') {
    char *end = NULL;
    errno = 0;
    long raw = strtol(cursor, &end, 10);
    if (end == cursor) {
      break;
    }
    cursor = end;
    if (errno == ERANGE || raw < INT_MIN || raw > INT_MAX) {
      return false;
    }
    int v = (int)raw;
    if (count == 0) {
      max1 = v;
    } else if (count == 1) {
      if (v > max1) {
        max2 = max1;
        max1 = v;
      } else {
        max2 = v;
      }
    } else if (v >= max1) {
      max2 = max1;
      max1 = v;
    } else if (v > max2) {
      max2 = v;
    }
    ++count;
  }
  if (count < 2) {
    return false;
  }
  *out_max1 = max1;
  *out_max2 = max2;
  return true;
}
```

Notice three subtle points:
1. Initializing `max1` and `max2` from the first two numbers (rather than guessing `INT_MIN` or `0`) handles all-negative inputs (`-10 -3 -20 -1`) accurately!
2. Using `v >= max1` ensures duplicates (`12` appearing twice) promote the previous `max1` (`12`) into `max2` instead of leaving `max2` behind.
3. Each `strtol` call runs with `errno` reset to `0` first; a token that overflows (`errno == ERANGE`) or lands outside `[INT_MIN, INT_MAX]` returns `false` cleanly, so `"2147483648 5"` is rejected instead of silently truncating `2147483648` into a garbage `int`.

### Problem 11: `swap_if_greater`

```c
// swap_if_greater(pa, pb) swaps the pointers *pa and *pb when **pa > **pb.
// requires: pa != NULL, pb != NULL, *pa != NULL, *pb != NULL
// effects: mutates *pa and *pb when **pa > **pb
void swap_if_greater(const int **pa, const int **pb) {
  assert(pa != NULL && pb != NULL);
  assert(*pa != NULL && *pb != NULL);
  if (**pa > **pb) {
    const int *tmp = *pa;
    *pa = *pb;
    *pb = tmp;
  }
}
```

Double dereferencing `**pa` follows `pa` to the caller's pointer `*pa`, then follows `*pa` to the `const int` value. Swapping `const int *tmp = *pa;` updates only the pointers in the caller's frame.
