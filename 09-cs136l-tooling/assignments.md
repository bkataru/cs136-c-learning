# Unit 09 Assignments: CS 136L Tools and CLI C

**Rules:**
- Practice **Part A (Tasks 1-6)** hands-on in your terminal (`bash`, `git`, `make`, `gdb`).
- Implement **Part B (Problems 7-10)** in `solutions.c` (plus `02-debug-and-args.c` style) under `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`, max 80 chars/line.

---

## Part A: Practical Shell, Git, Make, and GDB Tasks

### Task 1: Redirection & `diff` Black-Box Test
In a temporary folder (`/tmp/cs136l_t1`), create `echo_test.in` (`10 20 -5`) and `echo_test.expect` (`sum=25`). Compile `02-debug-and-args.c` and verify `diff -u` exits `0` when you pass arguments or test failure output redirected via `2> err.txt`.

### Task 2: Stream Separation (`stdout` vs `stderr`)
Run your compiled `02-debug-and-args` binary with `bad` input (`./prog 10 bad > out.txt 2> err.txt`). Inspect `out.txt`, `err.txt`, and `$?`. Explain why `out.txt` stays empty while `err.txt` catches the error message.

### Task 3: Git `.gitignore` Hygiene Drill
Suppose a student initialized a repo and accidentally ran `git add .` after running `clang main.c -o main`. Write the three commands to remove `main` from Git's index *without deleting `main` from disk*, ignore future binaries, and verify `git status`.

### Task 4: Write a Multi-File `Makefile`
Write a `Makefile` for Unit 05's `rat.h`, `rat.c`, `cqueue.h`, `cqueue.c`, and `solutions.c` with:
- Separate `.o` rules depending on their matching `.h` headers
- Variables `CC` and `CFLAGS` (`-std=c99 -Wall -Wextra -Werror -pedantic -g`)
- `clean` and `test` `.PHONY` targets

### Task 5: GDB Crash Diagnosis
Suppose `demo` segfaults inside `sum_list(const struct lnode *head)` when `head` is valid except for one corrupted link. List the exact 4 GDB commands you type from shell launch to pinpoint the bad node's fields and full call chain.

### Task 6: UW Linux Valgrind Check
Write the exact Valgrind command (with flags!) to run on `linux.student.cs.uwaterloo.ca` to verify zero memory leaks and zero invalid reads/writes.

---

## Part B: C99 CLI Utility Coding Problems

Implement and verify these three functions in `solutions.c`:

### Problem 7: `count_matching_flag` *(easy)*
Write `int count_matching_flag(int argc, const char *const argv[], const char *flag)` returning how many times exact string `flag` appears in `argv[1..argc-1]`. (Remember index `0` is the program name, not a user flag!)

### Problem 8: `extract_flag_value` *(medium)*
Write `bool extract_flag_value(int argc, const char *const argv[], const char *prefix, const char **out_val)` scanning `argv[1..argc-1]` for the first argument beginning with `prefix` (for example `"--port="`). If found, set `*out_val` to point directly at the value suffix after `prefix` (zero `malloc`!) and return `true`; otherwise return `false`.

### Problem 9: `count_lines_in_text` *(easy)*
Write `int count_lines_in_text(const char *text)` matching POSIX `wc -l` semantics: count how many `'\n'` newline bytes appear in `text`.
- Examples: `"" -> 0`, `"one line without newline" -> 0`, `"line1\nline2\n" -> 2`.

### Problem 10: Strict Integer CLI Validator *(review)*
Review `parse_strict_int` from Lesson 02 (`02-debug-and-args.c`). It rejects three failure classes before writing `*out_val`: (1) the empty string, because `strtol("", &end, 10)` sets `*end` to `'\0'` even though it parsed no digits; (2) trailing garbage like `"12xyz"`, where `*end != '\0'`; and (3) out-of-range values, where `strtol` sets `errno == ERANGE` or returns a `long` outside `INT_MIN..INT_MAX`. Explain why all three checks are needed and give one input string that trips each one.
