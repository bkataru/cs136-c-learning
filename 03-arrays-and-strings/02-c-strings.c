// 03-arrays-and-strings/02-c-strings.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

size_t my_strlen(const char *s);
int my_strcmp(const char *a, const char *b);
bool my_strcpy_bounded(char *dst, size_t cap, const char *src);
bool my_strcat_bounded(char *dst, size_t cap, const char *src);
void to_uppercase_inplace(char *s);
bool parse_nonneg_int(const char *s, int *out_val);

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

int main(void) {
  // 1. String literal (read-only) vs stack array (mutable)
  const char *lit = "Waterloo";
  char buf[20] = "CS136";
  assert(my_strlen(lit) == 8);
  assert(my_strlen("") == 0);
  assert(sizeof(buf) == 20);
  assert(my_strlen(buf) == 5);

  // 2. Terminators: '\0' == 0, whereas '0' == 48
  assert('\0' == 0);
  assert('0' == 48);

  // 3. String comparison: NEVER use == to compare string contents!
  char copy1[10] = "hello";
  char copy2[10] = "hello";
  assert(&copy1[0] != &copy2[0]); // different addresses!
  assert(my_strcmp(copy1, copy2) == 0);
  assert(my_strcmp("apple", "banana") < 0);
  assert(my_strcmp("cat", "car") > 0);
  assert(my_strcmp("ab", "abc") < 0);

  // 4. Bounded copy and concatenation prevent buffer overflow
  char msg[12] = "";
  assert(!my_strcpy_bounded(msg, sizeof(msg), "way too long string"));
  assert(my_strcpy_bounded(msg, sizeof(msg), "Hi "));
  assert(my_strcat_bounded(msg, sizeof(msg), "Aaron!"));
  assert(my_strcmp(msg, "Hi Aaron!") == 0);
  assert(!my_strcat_bounded(msg, sizeof(msg), "12345"));

  // 5. In-place character mutation on mutable char[]
  char word[] = "c99 rules!";
  to_uppercase_inplace(word);
  assert(my_strcmp(word, "C99 RULES!") == 0);

  // 6. Digit arithmetic ('0'..'9')
  int parsed = -1;
  assert(parse_nonneg_int("2027", &parsed) && parsed == 2027);
  assert(!parse_nonneg_int("12a4", &parsed));
  assert(!parse_nonneg_int("", &parsed));
  assert(!parse_nonneg_int("99999999999", &parsed)); // overflow refused

  printf("02-c-strings.c: all assertions passed!\n");
  printf("msg=\"%s\", word=\"%s\", parsed=%d\n", msg, word, parsed);
  return 0;
}
