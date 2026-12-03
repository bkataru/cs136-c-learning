// 09-cs136l-tooling/02-debug-and-args.c
// Demonstrates command-line arguments (argc/argv), stderr vs stdout,
// exit status codes, and an instrumented assertion harness.
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

bool parse_strict_int(const char *text, int *out_val);
int run_sum_args(int argc, const char *const argv[], int *out_sum);

// parse_strict_int(text, out_val) converts a complete base-10 integer string
// into *out_val; rejects empty strings, trailing garbage like "12abc", and
// out-of-range values (errno == ERANGE or outside INT_MIN..INT_MAX).
// requires: text != NULL, out_val != NULL
// effects: mutates *out_val on success
bool parse_strict_int(const char *text, int *out_val) {
  assert(text != NULL && out_val != NULL);
  if (text[0] == '\0') {
    return false;
  }
  char *end = NULL;
  errno = 0;
  long v = strtol(text, &end, 10);
  if (*end != '\0' || errno == ERANGE
      || v < INT_MIN || v > INT_MAX) {
    return false;
  }
  *out_val = (int)v;
  return true;
}

// run_sum_args(argc, argv, out_sum) sums argv[1..argc-1] if all parse cleanly.
// Returns 0 on success, 1 on bad argument (printing error to stderr).
// requires: argc >= 1, argv != NULL, out_sum != NULL
int run_sum_args(int argc, const char *const argv[], int *out_sum) {
  assert(argc >= 1 && argv != NULL && out_sum != NULL);
  int total = 0;
  for (int i = 1; i < argc; ++i) {
    int val = 0;
    if (!parse_strict_int(argv[i], &val)) {
      fprintf(stderr, "error: invalid integer '%s'\n", argv[i]);
      return 1;
    }
    total += val;
  }
  *out_sum = total;
  return 0;
}

int main(int argc, char *argv[]) {
  // 1. Self-test suite always runs cleanly when invoked with 0 extra args
  const char *ok_args[] = {"prog", "10", "-3", "25"};
  int total = 0;
  assert(run_sum_args(4, ok_args, &total) == 0 && total == 32);

  assert(!parse_strict_int("12xyz", &total));
  assert(!parse_strict_int("", &total));
  assert(parse_strict_int("-42", &total) && total == -42);
  assert(!parse_strict_int("99999999999999999999", &total));
  assert(!parse_strict_int("2147483648", &total));
  assert(parse_strict_int("-2147483648", &total) && total == INT_MIN);

  // 2. If user passes real CLI args (e.g. ./app 4 5 6), sum them cleanly!
  if (argc > 1) {
    int cli_sum = 0;
    int rc = run_sum_args(argc, (const char *const *)argv, &cli_sum);
    if (rc != 0) {
      return rc;
    }
    printf("sum=%d\n", cli_sum);
    return 0;
  }

  printf("02-debug-and-args.c: all assertions passed!\n");
  printf("argc=%d, prog=%s, demo sum=%d\n", argc, argv[0], 32);
  return 0;
}
