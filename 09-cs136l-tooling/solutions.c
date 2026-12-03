// 09-cs136l-tooling/solutions.c
// Verified solutions for CS 136L coding tasks (CLI flag parsing, line counter,
// range filter over string stream mirroring stdin/stdout pipeline tools).
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int count_matching_flag(int argc, const char *const argv[],
                        const char *flag);
int count_lines_in_text(const char *text);
bool extract_flag_value(int argc, const char *const argv[],
                        const char *prefix, const char **out_val);

// count_matching_flag(argc, argv, flag) counts occurrences of exact flag in
// argv[1..argc-1] (e.g. "-v", "--verbose").
// requires: argc >= 1, argv != NULL, flag != NULL
int count_matching_flag(int argc, const char *const argv[],
                        const char *flag) {
  assert(argc >= 1 && argv != NULL && flag != NULL);
  int count = 0;
  for (int i = 1; i < argc; ++i) {
    if (strcmp(argv[i], flag) == 0) {
      ++count;
    }
  }
  return count;
}

// count_lines_in_text(text) matches Unix `wc -l`: counts '\n' characters.
// requires: text != NULL
int count_lines_in_text(const char *text) {
  assert(text != NULL);
  int lines = 0;
  for (size_t i = 0; text[i] != '\0'; ++i) {
    if (text[i] == '\n') {
      ++lines;
    }
  }
  return lines;
}

// extract_flag_value(argc, argv, prefix, out_val) searches argv[1..argc-1]
// for an argument starting with prefix (e.g. "--port="), setting *out_val to
// the substring right after prefix.
// requires: argc >= 1, argv != NULL, prefix != NULL, out_val != NULL
bool extract_flag_value(int argc, const char *const argv[],
                        const char *prefix, const char **out_val) {
  assert(argc >= 1 && argv != NULL && prefix != NULL && out_val != NULL);
  size_t plen = strlen(prefix);
  for (int i = 1; i < argc; ++i) {
    if (strncmp(argv[i], prefix, plen) == 0) {
      *out_val = argv[i] + plen;
      return true;
    }
  }
  return false;
}

int main(void) {
  const char *sample_argv[] = {
    "mytool", "-v", "--port=8080", "input.txt", "-v"
  };
  assert(count_matching_flag(5, sample_argv, "-v") == 2);
  assert(count_matching_flag(5, sample_argv, "-q") == 0);

  const char *port = NULL;
  assert(extract_flag_value(5, sample_argv, "--port=", &port));
  assert(strcmp(port, "8080") == 0);
  assert(!extract_flag_value(5, sample_argv, "--host=", &port));

  assert(count_lines_in_text("") == 0);
  assert(count_lines_in_text("one line without newline") == 0);
  assert(count_lines_in_text("line1\nline2\n") == 2);

  printf("solutions.c: all assertions passed!\n");
  return 0;
}
