# 09-02: `argc`/`argv`, `Makefile`, GDB, and Sanitizers

**File:** `02-debug-and-args.c` (compile: `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 02-debug-and-args.c`)

## Learning Goals

By the end of this lesson you can:

1. Accept and validate command-line arguments in C via `int main(int argc, char *argv[])` and `strtol`.
2. Return meaningful exit codes (`0` success, nonzero failure) and write diagnostics to `stderr`.
3. Write a clean `Makefile` using variables, pattern/dependency rules, automatic variables (`$@`, `$^`, `$<`), and `.PHONY` targets.
4. Step through crashes and inspect stack variables inside `gdb`.
5. Explain what `-fsanitize=address,undefined` catches vs what `valgrind --leak-check=full` checks on UW Linux.

---

## 1. Command-Line Arguments (`argc` / `argv`) and Strict Parsing

When you type `./sum_args 10 -3 25` in `bash`, the operating system passes two arguments into `main`:
- `argc` (**argument count**): `4` (includes the program name at index `0`!).
- `argv` (**argument vector**): an array of C strings `{"./sum_args", "10", "-3", "25", NULL}` (`argv[argc]` is always `NULL`).

Look at how `02-debug-and-args.c` parses integers strictly without letting `"12xyz"` or `"2147483648"` slip past silently (`atoi("12xyz")` silently returns `12` without telling you `'xyz'` was garbage, and `atoi` cannot report integer overflow at all!):

```c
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
```

And look at `run_sum_args` reporting errors to `stderr` and returning exit code `1`:

```c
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
```

Notice `if (argc > 1)` inside `main`: when run with no arguments (`./app`), it executes its `assert` self-test suite cleanly (`EXIT:0`); when invoked with CLI integers (`./app 10 20 -5`), it prints `sum=25` and exits `0`; when passed `./app 10 bad`, it writes `error: invalid integer 'bad'` to `stderr` and exits `1`!

---

## 2. Automating Builds with `Makefile`

Typing `clang -std=c99 -Wall -Wextra -Werror -pedantic -g stack.c 02-adt-demo.c -o demo` gets old fast, and skips incremental recompilation. A `Makefile` encodes your dependency graph:

```makefile
CC = clang
CFLAGS = -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined

all: demo

demo: stack.o 02-adt-demo.o
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c stack.h
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: all clean
clean:
	rm -f *.o demo
```

Four rules every `Makefile` follows:
1. **Recipe lines MUST start with a real TAB (`\t`), NOT spaces!** Spaces trigger `missing separator` immediately.
2. **Automatic variables:** `$@` = target name (`demo`), `$^` = all prerequisites (`stack.o 02-adt-demo.o`), `$<` = first prerequisite (`%.c`).
3. **Include `.h` headers in prerequisites (`%.o: %.c stack.h`):** If you edit `stack.h` (for instance, changing a `struct` field), `make` knows it *must* recompile both `stack.o` and `02-adt-demo.o`!
4. **`.PHONY: all clean`:** Ensures `make clean` still runs even if a stray file named `clean` happens to sit in the folder.

---

## 2b. The C Preprocessor (`-E`, `#define`, `-D`)

Before the C compiler parses a single function, the **preprocessor (`cpp`)** performs pure textual substitution on lines starting with `#`:
- `#include <stdio.h>` pastes the contents of that header straight into your translation unit; `#ifndef HEADER_H ... #endif` include guards (Unit 05) stop repeated inclusion.
- `#define MATRIX_COLS 3` replaces every occurrence of token `MATRIX_COLS` with `3` (which is how CS 136 sizes arrays without illegal VLAs!).
- `#ifdef DEBUG ... #endif` compiles blocks conditionally; toggle from the command line with `-DDEBUG` (`clang -DDEBUG ...`) without editing source files.
- Run `clang -E file.c` to inspect the exact preprocessed C source after all `#include` and `#define` expansions.

**The macro-parentheses trap:** Because `#define` is dumb token pasting rather than typed evaluation, missing parentheses silently break operator precedence!

```text
#define BAD_SEVEN 3 + 4
#define GOOD_SEVEN (3 + 4)

int x = BAD_SEVEN * 2;    // expands to: 3 + 4 * 2 == 11 (NOT 14!)
int y = GOOD_SEVEN * 2;   // expands to: (3 + 4) * 2 == 14
```

Wrap both every parameter (`((x) * (x))`) and the whole macro expansion in parentheses, or better yet, prefer `static inline` C99 functions over function-like macros so you avoid double-evaluation bugs like `MAX(i++, j)`.

---

## 3. Debugging with GDB (Stop Guessing with `printf`)

Compile with `-g` (debug symbols mapping machine instructions back to `.c` source lines and variable names), then launch `gdb ./my_prog`:

| GDB command | Short | What it does |
|---|---|---|
| `break main` / `break stack.c:42` | `b` | Pause before executing `main` or line 42 |
| `run arg1 arg2` | `r` | Start program with CLI arguments |
| `next` | `n` | Step **over** current line (does not step into functions) |
| `step` | `s` | Step **into** function call on current line |
| `finish` | `fin` | Run until current function returns |
| `continue` | `c` | Resume until next breakpoint or crash |
| `print x` / `print *p` | `p` | Inspect expression or dereference pointer right now |
| `display cur` | `disp` | Auto-print `cur` after every step |
| `backtrace` | `bt` | Print full call stack frames (essential after a segfault!) |
| `frame 1` | `f 1` | Jump up to caller frame #1 to inspect its locals |

Habit to break: instead of staring at a `Segmentation fault` wondering which pointer was `NULL`, run `gdb ./app`, type `r`, and when it stops on the crash, type `bt` and `p ptr`! GDB shows the exact file, line number, and variable values in 5 seconds.

---

## 4. Sanitizers (`-fsanitize=address,undefined`) vs. Valgrind

Compile every test build locally with `-g -fsanitize=address,undefined`:
- **AddressSanitizer (ASan)** traps out-of-bounds array/heap indexing, heap use-after-free, and double free on the exact offending instruction with a readable stack trace! Stack use-after-return detection is enabled by default on Linux in LLVM 15+ (and current UW Linux servers), while on Windows, macOS, and older Clang/GCC builds you enable it with `ASAN_OPTIONS=detect_stack_use_after_return=1`.
- **UndefinedBehaviorSanitizer (UBSan)** reports signed integer overflow (`INT_MAX + 1`), shift-past-width, division by zero, and misaligned/null pointer dereferences by printing a diagnostic while the program keeps running; it aborts only when you add `-fno-sanitize-recover=all` (or `-fsanitize-trap`, which traps without linking the runtime).
- **Valgrind (on UW Linux: `valgrind --leak-check=full --show-leak-kinds=all ./prog`):** runs unmodified binaries under an instrumented CPU to report every single unfreed heap allocation (`definitely lost`, `indirectly lost`) at program exit. ASan has no LeakSanitizer (leak counting) support on Windows, so run your final leak sweep under Valgrind on UW Linux (`linux.student.cs.uwaterloo.ca`)! On distros/kernels that raised ASLR entropy to `vm.mmap_rnd_bits=32` (Linux 6.6+ / Ubuntu 24.04, including WSL2), older libasan / pre-LLVM-17 runtimes can segfault before `main`; prefer `sudo sysctl -w vm.mmap_rnd_bits=28` (persisted via `/etc/sysctl.d/`), or run one binary with `setarch $(uname -m) -R ./prog` (which disables ASLR for that run). LLVM 17+ and current GCC runtimes handle 32-bit ASLR entropy natively.

---

## Gotchas Checklist

1. **Using `atoi(argv[i])`:** `atoi("abc")` silently returns `0`! Always set `errno = 0`, call `strtol`, then verify `*end == '\0'`, `errno != ERANGE`, and `INT_MIN <= v <= INT_MAX` (plus `text[0] != '\0'`).
2. **Putting spaces instead of a TAB inside a `Makefile` recipe:** Triggers `Makefile:X: *** missing separator. Stop.`
3. **Compiling without `-g` before running `gdb` or ASan:** Stack traces lose line numbers and show raw hex addresses instead.
4. **Assuming `clang` on Windows checks leaks at exit:** Windows ASan catches UAF/OOB/UB immediately but ships no LeakSanitizer support, so full leak counting (`definitely lost`) requires Linux/macOS or Valgrind.

## Fun Hook

In 1947, Grace Hopper's team taped a real moth out of a Harvard Mark II relay into their logbook with the joke "First actual case of bug being found" (the word "bug" itself dates back at least to Edison in the 1870s). Almost eighty years later, C programmers still call `gdb` a *debugger*, except instead of a moth in a relay, `bt` usually reveals `cur == 0x0` in `lqueue_dequeue` on line 74.
