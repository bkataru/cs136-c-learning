// 03-arrays-and-strings/solutions.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

void array_minmax(const int a[], int len, int *out_min, int *out_max);
int dedup_sorted(int a[], int len);
void rotate_left_k(int a[], int len, int k);
bool is_palindrome(const char *s);
const char *my_strchr(const char *s, char target);
void trim_trailing_spaces(char *s);
void caesar_cipher(char *s, int shift);
int count_words(const char *s);
int matrix_trace(const int m[][4], int n);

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

// trim_trailing_spaces(s) removes trailing whitespace (' ' or '\t' or '\n')
// by moving the '\0' terminator left in O(|s|) time.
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

// matrix_trace(m, n) returns the sum of main diagonal entries m[i][i].
// requires: 0 <= n <= 4, (n == 0 || m != NULL)
int matrix_trace(const int m[][4], int n) {
  assert(n >= 0 && n <= 4 && (n == 0 || m != NULL));
  int sum = 0;
  for (int i = 0; i < n; ++i) {
    sum += m[i][i];
  }
  return sum;
}

int main(void) {
  // Problem 4: array_minmax
  int vals[] = {4, -9, 17, 2, -9};
  int lo = 0;
  int hi = 0;
  array_minmax(vals, 5, &lo, &hi);
  assert(lo == -9 && hi == 17);

  // Problem 5: dedup_sorted
  int sorted[] = {1, 1, 2, 2, 2, 5, 7, 7};
  int new_len = dedup_sorted(sorted, 8);
  assert(new_len == 4);
  assert(sorted[0] == 1 && sorted[1] == 2 && sorted[2] == 5 && sorted[3] == 7);
  assert(dedup_sorted(sorted, 0) == 0);

  // Problem 6: rotate_left_k
  int rot[] = {10, 20, 30, 40, 50};
  rotate_left_k(rot, 5, 7); // 7 % 5 = 2 -> {30, 40, 50, 10, 20}
  assert(rot[0] == 30 && rot[1] == 40 && rot[2] == 50);
  assert(rot[3] == 10 && rot[4] == 20);

  // Problem 7: is_palindrome
  assert(is_palindrome(""));
  assert(is_palindrome("a"));
  assert(is_palindrome("racecar"));
  assert(!is_palindrome("racket"));

  // Problem 8: my_strchr
  const char *s = "banana";
  assert(my_strchr(s, 'n') == s + 2);
  assert(my_strchr(s, 'z') == NULL);
  assert(my_strchr(s, '\0') == s + 6);

  // Problem 9: trim_trailing_spaces
  char line[20] = "hello   \t ";
  trim_trailing_spaces(line);
  assert(strcmp(line, "hello") == 0);
  char blank[10] = "   ";
  trim_trailing_spaces(blank);
  assert(strcmp(blank, "") == 0);

  // Problem 10: caesar_cipher
  char secret[] = "Hello, Zoo!";
  caesar_cipher(secret, 3);
  assert(strcmp(secret, "Khoor, Crr!") == 0);
  caesar_cipher(secret, -3);
  assert(strcmp(secret, "Hello, Zoo!") == 0);

  // Problem 11: count_words
  assert(count_words("") == 0);
  assert(count_words("   \t  ") == 0);
  assert(count_words("  cs136  c   rules ") == 3);

  // Problem 12: matrix_trace
  int mat[4][4] = {
    {2, 0, 0, 0},
    {1, 5, 0, 0},
    {0, 2, -1, 0},
    {9, 9, 9, 10}
  };
  assert(matrix_trace(mat, 4) == 16);

  printf("solutions.c: all assertions passed!\n");
  return 0;
}
