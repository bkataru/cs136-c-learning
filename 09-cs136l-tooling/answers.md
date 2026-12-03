# Unit 09 Answers & Explanations

All C code below matches `solutions.c` verbatim (verified under `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`).

---

## Part A: Shell, Git, Make, and GDB Answers

### Task 1: Black-Box `diff` Test
```sh
clang -std=c99 -Wall -Wextra -Werror -pedantic 02-debug-and-args.c -o /tmp/args_app
/tmp/args_app 10 20 -5 > /tmp/actual.out
printf "sum=25\n" > /tmp/expect.out
diff -u /tmp/expect.out /tmp/actual.out && echo "PASS"
```

### Task 2: `stdout` vs `stderr`
`/tmp/args_app 10 bad > /tmp/out.txt 2> /tmp/err.txt`:
- Exit code `$?` is `1`.
- `out.txt` is 0 bytes (`run_sum_args` returned `1` before `printf`).
- `err.txt` contains `error: invalid integer 'bad'` because `fprintf(stderr, ...)` wrote to file descriptor `2`.

### Task 3: Untrack Accidentally Committed Binary
```sh
git rm --cached main
printf "main\n*.o\n*.exe\n*.out\n" >> .gitignore
git status
```
`git rm --cached` removes `main` from Git tracking while preserving the compiled file on disk.

### Task 4: Multi-File `Makefile`
```makefile
CC = clang
CFLAGS = -std=c99 -Wall -Wextra -Werror -pedantic -g

OBJS = rat.o cqueue.o solutions.o

all: u5_sol

u5_sol: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

rat.o: rat.c rat.h
	$(CC) $(CFLAGS) -c $< -o $@

cqueue.o: cqueue.c cqueue.h
	$(CC) $(CFLAGS) -c $< -o $@

solutions.o: solutions.c rat.h cqueue.h
	$(CC) $(CFLAGS) -c $< -o $@

test: u5_sol
	./u5_sol

clean:
	rm -f $(OBJS) u5_sol

.PHONY: all test clean
```

### Task 5: GDB Crash Triage
```sh
gdb ./demo
(gdb) run
# crashes with SIGSEGV at offending line
(gdb) backtrace
(gdb) print cur
(gdb) print *cur
```

### Task 6: UW Linux Valgrind Sweep
```sh
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./prog
```
A clean run ends its summary with exactly `All heap blocks were freed -- no leaks are possible` plus `ERROR SUMMARY: 0 errors from 0 contexts`.

---

## Part B: C99 CLI Utility Solutions

### Problem 7: `count_matching_flag`

```c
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
```

### Problem 8: `extract_flag_value`

```c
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
```

Because `argv[i]` lives for the entire lifetime of `main`, returning `argv[i] + plen` into `*out_val` creates zero heap allocations and never dangles!

### Problem 9: `count_lines_in_text`

```c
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
```

### Problem 10: Why `strtol` Needs Three Separate Checks
When `text` is `""` (empty string), `strtol` parses zero digits, returns `0`, and sets `end` to `text` (`&text[0]`); `*end` **is `'\0'`**, so testing only `if (*end != '\0')` would accept `""` as `0`. Always check `if (text[0] == '\0')` (or `if (end == text)`) first. Trailing garbage (`"12xyz"`) fails the same `*end != '\0'` test because `strtol` stops at the `'x'`. Range validation needs the other two checks: set `errno = 0` before the call, then reject `errno == ERANGE` (overflow beyond `long`, e.g. `"99999999999999999999"`) and any `long` result outside `INT_MIN..INT_MAX` (e.g. `"2147483648"` on LP64 Linux, where `long` holds 64 bits but `int` holds 32). `-2147483648` passes because it equals `INT_MIN` exactly.
