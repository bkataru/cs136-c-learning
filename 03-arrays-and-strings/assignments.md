# Unit 03 Assignments: Arrays and Strings

**Rules:**
- Attempt **Part A (Problems 1-3) on paper first** before compiling anything.
- Compile **Part B (Problems 4-12)** with `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`.
- Every line at most 80 characters. Include `// fn(...)`, `// requires:`, `// effects:`, `// time:` contracts and `assert(...)` tests.

---

## Part A: Paper Traces (In-Class)

### Problem 1: Pointer Arithmetic Trace
Assume `int a[6] = {10, 20, 30, 40, 50, 60};` starts at address `0x2000` and `sizeof(int) == 4`. Evaluate each expression:
1. `int *p = a + 2;` -> what address is `p`, and what is `*p`?
2. `*(p + 3)`
3. `p[-1]` (Wait: is `p[-1]` legal here? Why?)
4. `(&a[5]) - p`
5. Suppose a function `f(int x[])` prints `sizeof(x)` on a 64-bit machine. Does it print `24` or `8`?

### Problem 2: String Memory & Off-by-One Trace
Trace `char s[8] = "abc";` in memory (draw all 8 boxes):
1. What are `sizeof(s)` and `strlen(s)`?
2. After `s[3] = 'd';`, what is `strlen(s)`?
3. After `s[1] = '\0';`, what are `strlen(s)` and `s[2]`?

### Problem 3: Spot the 3 String Bugs
Find all three bugs before compiling:
```text
void greet(const char *name) {
  char buf[5] = "Hi, ";
  if (name == "Aaron") {
    buf[0] = 'h';
  }
  char *tag = "cs136";
  tag[0] = 'C';
}
```

---

## Part B: Coding Problems

### Problem 4: `array_minmax` *(easy)*
Write `void array_minmax(const int a[], int len, int *out_min, int *out_max)` (`requires: len >= 1, a != NULL, out_min != NULL, out_max != NULL, out_min != out_max`) finding the minimum and maximum of `a[0..len-1]` in one $O(\text{len})$ pass.

### Problem 5: `dedup_sorted` *(medium)*
Write `int dedup_sorted(int a[], int len)` (`requires: a` is sorted non-decreasing, `len >= 0`). Compact duplicate values out of `a` in place in $O(\text{len})$ time and $O(1)$ extra space, returning the new logical length.
Example: `{1, 1, 2, 2, 2, 5, 7, 7}` becomes `{1, 2, 5, 7, ...}` and returns `4`.

### Problem 6: `rotate_left_k` *(challenge)*
Write `void rotate_left_k(int a[], int len, int k)` (`requires: len >= 0, k >= 0`) cyclically shifting `a` left by `k` steps in **$O(\text{len})$ time and $O(1)$ extra space**! (Hint: three reversals: `[0..shift-1]`, `[shift..len-1]`, then `[0..len-1]`, where `shift = k % len`.)
Example: `{10, 20, 30, 40, 50}` with `k = 7` becomes `{30, 40, 50, 10, 20}`.

### Problem 7: `is_palindrome` *(easy)*
Write `bool is_palindrome(const char *s)` (`requires: s != NULL`) returning `true` iff `s` reads identically forwards and backwards. Handle empty strings and 1-char strings cleanly in $O(|s|)$ time and $O(1)$ space.

### Problem 8: `my_strchr` *(easy)*
Write `const char *my_strchr(const char *s, char target)` returning a pointer to the *first* occurrence of `target` in `s`, or `NULL` if absent. Match standard C `strchr`: if `target == '\0'`, return a pointer to the terminating `'\0'` at the end of `s`.

### Problem 9: `trim_trailing_spaces` *(easy-medium)*
Write `void trim_trailing_spaces(char *s)` (`requires: s != NULL`) removing all trailing whitespace characters (`isspace`) from `s` in place in $O(|s|)$ time. Handle all-whitespace strings cleanly.

### Problem 10: `caesar_cipher` *(medium)*
Write `void caesar_cipher(char *s, int shift)` (`requires: s != NULL`) shifting ASCII letters `'a'..'z'` and `'A'..'Z'` forward by `shift` positions modulo 26 (preserving case and leaving punctuation/spaces unchanged). Handle negative `shift` values properly (`shift = -3` decodes `shift = 3`)!

### Problem 11: `count_words` *(medium)*
Write `int count_words(const char *s)` (`requires: s != NULL`) returning the number of whitespace-separated words in `s`. Handle leading spaces, multiple consecutive spaces, tabs, and empty strings (`"  cs136  c   rules "` returns `3`).

### Problem 12: `matrix_trace` *(easy)*
Write `int matrix_trace(const int m[][4], int n)` (`requires: 0 <= n <= 4, (n == 0 || m != NULL)`) returning the sum of main diagonal entries $m[i][i]$ for $0 \le i < n$.
