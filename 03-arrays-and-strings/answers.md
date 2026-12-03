# Unit 03 Answers & Explanations

All code below is copied verbatim from `solutions.c` (verified with `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`).

---

## Part A: Paper Traces

### Problem 1: Pointer Arithmetic Trace
1. `p = a + 2` -> `0x2000 + 2 * 4 = 0x2008`, `*p == a[2] == 30`.
2. `*(p + 3)` -> `a[2 + 3] == a[5] == 60`.
3. `p[-1]` -> `*(p - 1) == a[1] == 20`. Yes, negative indexing on `p` is legal here *solely* because `p - 1` (`&a[1]`) stays inside the bounds of `a`! (`a[-1]` would be illegal out-of-bounds UB.)
4. `(&a[5]) - p` -> `(&a[5]) - (&a[2]) == 3` elements.
5. `8` (on a 64-bit platform). Array `a` decays to `int *` on the call, losing its length.

### Problem 2: String Memory & Off-by-One Trace
```text
Index:   0     1     2     3      4      5      6      7
      +-----+-----+-----+------+------+------+------+------+
s:    | 'a' | 'b' | 'c' | '\0' | '\0' | '\0' | '\0' | '\0' |
      +-----+-----+-----+------+------+------+------+------+
```
1. `sizeof(s) == 8`, `strlen(s) == 3`.
2. Setting `s[3] = 'd'` replaces the first `'\0'`, leaving `s[4]` as `'\0'`, so `strlen(s) == 4` (`"abcd"`).
3. Setting `s[1] = '\0'` truncates the C string to `"a"`: `strlen(s) == 1`, while `s[2]` is still `'c'` sitting invisibly past the terminator!

### Problem 3: Three String Bugs
1. `char buf[4] = "Hi, ";` has no room for the terminator: `"Hi, "` needs 5 bytes (`'H','i',',',' ','\0'`) but the array holds only 4, so C99 stores the four visible characters and silently drops the `'\0'`. `buf` is then not a valid C string, and any `strlen(buf)` or append walks off the end into neighboring stack bytes (the exact bug `my_strcpy_bounded`'s `len + 1 > cap` check exists to prevent). Note: Clang accepts this exact-fit initializer quietly under C99, whereas GCC 15+ under `-Wall -Werror` rejects it at compile time with `-Werror=unterminated-string-initialization`.
2. `name == "Aaron"` compares pointer addresses instead of string characters! Fix: `strcmp(name, "Aaron") == 0`.
3. `char *tag = "cs136"; tag[0] = 'C';` attempts to mutate a read-only string literal (**Undefined Behavior** / segfault). Fix: `char tag[] = "cs136";` (and mark literal pointers `const char *`).

---

## Part B: Coding Solutions

### Problem 4: `array_minmax`

```c
// array_minmax(a, len, out_min, out_max) finds min and max of a[0..len-1].
// requires: len >= 1, a != NULL, out_min != NULL, out_max != NULL,
//           out_min != out_max
// effects: mutates *out_min and *out_max
// time: O(len)
void array_minmax(const int a[], int len, int *out_min, int *out_max) {
  assert(len >= 1 && a != NULL);
  assert(out_min != NULL && out_max != NULL && out_min != out_max);
  int lo = a[0];
  int hi = a[0];
  for (int i = 1; i < len; ++i) {
    if (a[i] < lo) { lo = a[i]; }
    if (a[i] > hi) { hi = a[i]; }
  }
  *out_min = lo;
  *out_max = hi;
}
```

Initializing `lo` and `hi` to `a[0]` avoids sentinel bugs on all-negative arrays.

### Problem 5: `dedup_sorted`

```c
// dedup_sorted(a, len) removes consecutive duplicates in place from a sorted
// array and returns the new logical length.
// requires: len >= 0, (len == 0 || a != NULL), a is non-decreasing
// effects: mutates a[0..len-1]
// time: O(len), space: O(1)
int dedup_sorted(int a[], int len) {
  assert(len >= 0 && (len == 0 || a != NULL));
  if (len <= 1) {
    return len;
  }
  int write = 1;
  for (int read = 1; read < len; ++read) {
    if (a[read] != a[write - 1]) {
      a[write] = a[read];
      ++write;
    }
  }
  return write;
}
```

Two-pointer in-place compaction: `write` marks the end of the unique prefix (`a[0..write-1]`), while `read` scans forward once (`O(len)` time, `O(1)` space).

### Problem 6: `rotate_left_k`

```c
static void reverse_slice(int a[], int lo, int hi) {
  while (lo < hi) {
    int tmp = a[lo];
    a[lo] = a[hi];
    a[hi] = tmp;
    ++lo;
    --hi;
  }
}

// rotate_left_k(a, len, k) cyclically shifts a left by k steps in place
// using the 3-reversal trick in O(len) time and O(1) extra space.
// requires: len >= 0, k >= 0, (len == 0 || a != NULL)
// effects: mutates a[0..len-1]
void rotate_left_k(int a[], int len, int k) {
  assert(len >= 0 && k >= 0 && (len == 0 || a != NULL));
  if (len <= 1) {
    return;
  }
  int shift = k % len;
  if (shift == 0) {
    return;
  }
  reverse_slice(a, 0, shift - 1);
  reverse_slice(a, shift, len - 1);
  reverse_slice(a, 0, len - 1);
}
```

Trace `{10, 20, 30, 40, 50}` with `shift = 2`:
1. Reverse `[0..1]`: `{20, 10, 30, 40, 50}`
2. Reverse `[2..4]`: `{20, 10, 50, 40, 30}`
3. Reverse `[0..4]`: `{30, 40, 50, 10, 20}`
Each element moves at most twice: $O(\text{len})$ total work and $O(1)$ space!

### Problem 7: `is_palindrome`

```c
// is_palindrome(s) returns true iff s reads the same forwards and backwards.
// requires: s != NULL
// time: O(|s|)
bool is_palindrome(const char *s) {
  assert(s != NULL);
  size_t len = strlen(s);
  if (len <= 1) {
    return true;
  }
  size_t lo = 0;
  size_t hi = len - 1;
  while (lo < hi) {
    if (s[lo] != s[hi]) {
      return false;
    }
    ++lo;
    --hi;
  }
  return true;
}
```

Note why `if (len <= 1) return true;` protects `size_t hi = len - 1;`: `size_t` is **unsigned**, so if `len == 0`, `len - 1` would wrap around to `SIZE_MAX` (`18446744073709551615`)! Always guard unsigned subtraction before `len - 1`.

### Problem 8: `my_strchr`

```c
// my_strchr(s, target) returns a pointer to the first occurrence of target
// in s (including '\0' if target == '\0'), or NULL if not found.
// requires: s != NULL
// time: O(|s|)
const char *my_strchr(const char *s, char target) {
  assert(s != NULL);
  while (*s != '\0') {
    if (*s == target) {
      return s;
    }
    ++s;
  }
  return (target == '\0') ? s : NULL;
}
```

### Problem 9: `trim_trailing_spaces`

```c
// trim_trailing_spaces(s) removes trailing whitespace per isspace by
// moving the '\0' terminator left in O(|s|) time.
// requires: s != NULL
// effects: mutates s
void trim_trailing_spaces(char *s) {
  assert(s != NULL);
  size_t len = strlen(s);
  while (len > 0 && isspace((unsigned char)s[len - 1])) {
    --len;
  }
  s[len] = '\0';
}
```

Walking backwards from `len` rather than scanning forward stops at the very first non-space character from the right, and writes `'\0'` once. Notice `len > 0 && ...` short-circuits before `s[len - 1]` so `len == 0` never underflows!

### Problem 10: `caesar_cipher`

```c
// caesar_cipher(s, shift) shifts every ASCII letter in s forward by shift
// positions modulo 26, preserving case and leaving non-letters unchanged.
// requires: s != NULL
// effects: mutates s
// time: O(|s|)
void caesar_cipher(char *s, int shift) {
  assert(s != NULL);
  int norm = shift % 26;
  if (norm < 0) {
    norm += 26;
  }
  for (size_t i = 0; s[i] != '\0'; ++i) {
    if (s[i] >= 'a' && s[i] <= 'z') {
      s[i] = (char)('a' + (s[i] - 'a' + norm) % 26);
    } else if (s[i] >= 'A' && s[i] <= 'Z') {
      s[i] = (char)('A' + (s[i] - 'A' + norm) % 26);
    }
  }
}
```

Normalizing `shift` into `[0, 25]` first prevents negative remainders when `shift < 0`.

### Problem 11: `count_words`

```c
// count_words(s) counts whitespace-separated words in s.
// requires: s != NULL
// time: O(|s|)
int count_words(const char *s) {
  assert(s != NULL);
  int words = 0;
  bool in_word = false;
  for (size_t i = 0; s[i] != '\0'; ++i) {
    if (isspace((unsigned char)s[i])) {
      in_word = false;
    } else if (!in_word) {
      in_word = true;
      ++words;
    }
  }
  return words;
}
```

A tiny two-state automaton (`in_word = false / true`) increments `words` only on transitions from whitespace into a word, handling arbitrary leading, repeated, or trailing whitespace cleanly.

### Problem 12: `matrix_trace`

```c
// matrix_trace(m, n) returns the sum of main diagonal entries m[i][i].
// requires: 0 <= n <= 4, (n == 0 || m != NULL)
int matrix_trace(int m[][4], int n) {
  assert(n >= 0 && n <= 4 && (n == 0 || m != NULL));
  int sum = 0;
  for (int i = 0; i < n; ++i) {
    sum += m[i][i];
  }
  return sum;
}
```
