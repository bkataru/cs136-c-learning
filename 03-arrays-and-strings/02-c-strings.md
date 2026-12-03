# 03-02: Null-Terminated C Strings and Character Arithmetic

**File:** `02-c-strings.c` (compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic`)

## Learning Goals

By the end of this lesson you can:

1. Draw a C string in memory and explain why a `char` array of `N` letters needs `N + 1` bytes.
2. Distinguish `'\0'` (ASCII `0`), `'0'` (ASCII `48`), and `0`, and explain what happens when `'\0'` is missing.
3. Explain the difference between read-only string literals (`const char *lit = "Waterloo";`) and mutable stack buffers (`char buf[20] = "CS136";`).
4. Implement `my_strlen`, `my_strcmp`, bounded copy (`my_strcpy_bounded`), and bounded append (`my_strcat_bounded`).
5. Explain why `s1 == s2` is almost always a bug on strings, and why `<ctype.h>` functions expect `(unsigned char)` casts.

---

## 1. Strings Are Just `char` Arrays Ending in `'\0'`

C has no primitive `string` type. A C string is simply a pointer to the first `char` of a sequence terminated by the **null character `'\0'`** (numeric value `0`).

```text
Index:     0     1     2     3     4     5
        +-----+-----+-----+-----+-----+------+
buf:    | 'C' | 'S' | '1' | '3' | '6' | '\0' | ... (14 unused zero bytes)
        +-----+-----+-----+-----+-----+------+
```

Look closely at the two constants asserted in `02-c-strings.c`:

```c
  // 2. Terminators: '\0' == 0, whereas '0' == 48
  assert('\0' == 0);
  assert('0' == 48);
```

Confusing `'\0'` (byte zero, string end) with `'0'` (ASCII code 48, printed digit zero) is a classic beginner bug. Forget `'\0'` completely, and functions like `strlen` walk right past the end of your array reading random stack bytes until they stumble upon an accidental zero byte (or crash under ASan).

### String literals vs. mutable `char[]` buffers

```c
  // 1. String literal (read-only) vs stack array (mutable)
  const char *lit = "Waterloo";
  char buf[20] = "CS136";
  assert(my_strlen(lit) == 8);
  assert(my_strlen("") == 0);
  assert(sizeof(buf) == 20);
  assert(my_strlen(buf) == 5);
```

- `const char *lit = "Waterloo";`: `"Waterloo"` lives in **read-only** static memory. Trying to write `lit[0] = 'w'` is Undefined Behavior (usually crashing with a segmentation fault on modern systems). Always mark literal pointers `const char *`.
- `char buf[20] = "CS136";`: allocates 20 mutable bytes on the stack, copies `'C','S','1','3','6','\0'` into the first 6 bytes, and zeros the remaining 14 bytes. Notice `sizeof(buf)` is `20` (buffer capacity), while `my_strlen(buf)` is `5` (active characters before `'\0'`).

---

## 2. Length and Comparison: `my_strlen` and `my_strcmp`

Writing `my_strlen` with a moving pointer shows how pointer subtraction works in practice:

```c
// my_strlen(s) counts characters before the terminating '\0'.
// requires: s != NULL and s is properly null-terminated
// time: O(n) where n = strlen(s)
size_t my_strlen(const char *s) {
  assert(s != NULL);
  const char *p = s;
  while (*p != '\0') {
    ++p;
  }
  return (size_t)(p - s);
}
```

**Performance warning (important for Unit 04!):** Because C stores no hidden length field, `strlen(s)` takes **$O(n)$** time! Writing `for (size_t i = 0; i < strlen(s); ++i)` inside a loop calls `strlen(s)` on *every iteration*, turning an $O(n)$ loop into $O(n^2)$! Compute `size_t len = my_strlen(s);` once beforehand, or test `s[i] != '\0'` directly as `to_uppercase_inplace` does.

### Never compare strings with `==`

Look at `copy1` and `copy2` in `02-c-strings.c`:

```c
  // 3. String comparison: NEVER use == to compare string contents!
  char copy1[10] = "hello";
  char copy2[10] = "hello";
  assert(&copy1[0] != &copy2[0]); // different addresses!
  assert(my_strcmp(copy1, copy2) == 0);
  assert(my_strcmp("apple", "banana") < 0);
  assert(my_strcmp("cat", "car") > 0);
  assert(my_strcmp("ab", "abc") < 0);
```

`copy1 == copy2` compares two stack addresses (`false`!). To compare characters, walk both strings in lockstep with `my_strcmp`:

```c
// my_strcmp(a, b) compares strings lexicographically (ASCII order).
// Returns < 0 if a < b, 0 if a equals b, > 0 if a > b.
// Note: casts chars to unsigned char to match standard C strcmp semantics.
// requires: a != NULL, b != NULL
// time: O(min(|a|, |b|))
int my_strcmp(const char *a, const char *b) {
  assert(a != NULL && b != NULL);
  while (*a != '\0' && *a == *b) {
    ++a;
    ++b;
  }
  return (unsigned char)*a - (unsigned char)*b;
}
```

Memorize `strcmp`'s three-way return contract:
- **Negative** (`< 0`): `a` comes before `b` (`"ab" < "abc"`, since `'\0' - 'c' = 0 - 99 = -99`).
- **Zero** (`== 0`): identical strings (`"hello"` vs `"hello"`).
- **Positive** (`> 0`): `a` comes after `b` (`"cat" > "car"`, since `'t' - 'r' = 2`).

Notice the classic trap: `if (strcmp(a, b))` evaluates **true when the strings differ** (because nonzero is true in C!). Always write `strcmp(a, b) == 0` when testing equality.

---

## 3. Safe Copy and Append: Bounded by Capacity

Standard `strcpy(dst, src)` and `strcat(dst, src)` blindly assume `dst` is big enough, making them the root cause of classic buffer-overflow security bugs (and deprecated under MSVC on Windows!). Passing `cap` (`sizeof(msg)`) lets our bounded versions refuse oversized copies cleanly:

```c
// my_strcpy_bounded(dst, cap, src) copies src into dst if strlen(src) < cap.
// Always null-terminates dst when returning true; returns false without
// partial overwrite if cap is too small (never overflows dst!).
// requires: dst != NULL, src != NULL
bool my_strcpy_bounded(char *dst, size_t cap, const char *src) {
  assert(dst != NULL && src != NULL);
  size_t len = my_strlen(src);
  if (len + 1 > cap) {
    return false;
  }
  for (size_t i = 0; i <= len; ++i) {
    dst[i] = src[i];
  }
  return true;
}

// my_strcat_bounded(dst, cap, src) appends src onto dst if space allows.
// requires: dst != NULL, src != NULL, dst and src do not overlap
bool my_strcat_bounded(char *dst, size_t cap, const char *src) {
  assert(dst != NULL && src != NULL);
  size_t dlen = my_strlen(dst);
  size_t slen = my_strlen(src);
  if (dlen + slen + 1 > cap) {
    return false;
  }
  for (size_t i = 0; i <= slen; ++i) {
    dst[dlen + i] = src[i];
  }
  return true;
}
```

Look closely at `<= len` and `len + 1 > cap`: the `+ 1` reserves space for the terminating `'\0'`, and looping `i <= len` copies `src[len]` (`'\0'`) at the very end! Skipping `+ 1` is the single most common off-by-one bug in C strings.

---

## 4. Character Arithmetic and `<ctype.h>`

Characters in C are small integers (`'a' == 97`, `'A' == 65`, `'0' == 48`). Because digits `'0'..'9'` sit consecutively at ASCII codes `48..57`, turning a digit character `ch` into its integer value is just `ch - '0'`:

```c
// parse_nonneg_int(s, out_val) converts decimal digits in s into *out_val.
// Returns false if s is empty, holds a non-digit, or exceeds INT_MAX.
// requires: s != NULL, out_val != NULL
// effects: mutates *out_val when returning true
bool parse_nonneg_int(const char *s, int *out_val) {
  assert(s != NULL && out_val != NULL);
  if (s[0] == '\0') {
    return false;
  }
  int acc = 0;
  for (size_t i = 0; s[i] != '\0'; ++i) {
    if (!isdigit((unsigned char)s[i])) {
      return false;
    }
    int d = s[i] - '0';
    if (acc > (INT_MAX - d) / 10) {
      return false; // acc * 10 + d would overflow int (Undefined Behavior!)
    }
    acc = acc * 10 + d;
  }
  *out_val = acc;
  return true;
}
```

Look closely at the guard `acc > (INT_MAX - d) / 10`: appending one more digit `d` to a value of `acc` computes `acc * 10 + d`, and that expression overflows a 32-bit `int` (Undefined Behavior!) precisely when `acc` has already climbed past `(INT_MAX - d) / 10`. Returning `false` there keeps `parse_nonneg_int("99999999999", &parsed)` a clean `false` instead of a silent garbage value or a sanitizer abort.

And look at the `(unsigned char)` cast inside `isdigit((unsigned char)s[i])` and `toupper((unsigned char)s[i])` in `to_uppercase_inplace`:

```c
// to_uppercase_inplace(s) converts lowercase ASCII letters in s to upper.
// Note: pass a mutable char[] buffer, NEVER a string literal!
// requires: s != NULL
// effects: mutates s
void to_uppercase_inplace(char *s) {
  assert(s != NULL);
  for (size_t i = 0; s[i] != '\0'; ++i) {
    s[i] = (char)toupper((unsigned char)s[i]);
  }
}
```

Why cast to `unsigned char` before calling `<ctype.h>` helpers? On platforms where plain `char` is signed (`-128..127`), passing a negative non-ASCII byte into `isdigit(ch)` or `toupper(ch)` is **Undefined Behavior** per the C99 standard (`ctype` functions accept only `EOF` or `[0, 255]`)! Casting `(unsigned char)s[i]` eliminates that UB everywhere.

---

## Gotchas Checklist

1. **Allocating `char s[5]` for `"hello"`:** `"hello"` needs **6** bytes (`h e l l o \0`). Always leave room for `'\0'`.
2. **Checking `if (strcmp(a, b))` expecting equality:** Remember `strcmp` returns **`0`** on equal strings (falsy in C!). Write `strcmp(a, b) == 0`.
3. **Mutating a string literal:** `char *p = "hi"; p[0] = 'H';` crashes on modern systems because string literals reside in read-only memory. Use `char p[] = "hi";` when mutating.
4. **Calling `strlen(s)` inside a `for` loop condition:** Turns an $O(n)$ string scan into $O(n^2)$! Test `s[i] != '\0'` directly, or cache `len` once before the loop.
5. **The `strncpy` missing-null trap:** Standard `strncpy(dst, src, n)` stops after copying `n` bytes and writes **no `'\0'`** when `strlen(src) >= n`, leaving `dst` un-terminated. Either force `dst[n - 1] = '\0';` after `strncpy` or use a capacity-checked helper like `my_strcpy_bounded`.

## Fun Hook

In 1988, the Morris Worm infected roughly 10% of the entire early internet in hours largely by exploiting `gets()`, a C standard library string-input function that copied characters from input into a fixed `char` buffer with zero capacity limit (literally C99's version of forgetting `cap` in `my_strcpy_bounded`). C11 eventually deleted `gets()` from the language standard completely. Bounds-checking every string buffer is not pedantry; it is computer security history.
