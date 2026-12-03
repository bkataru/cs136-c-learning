# Unit 09: CS 136L Tooling (Shell, SSH, Git, Make, GDB, and Sanitizers)

**Time budget:** ~2+ h (woven across Units 01-07) · **Course Link:** Mandatory **CS 136L** (*Tools and Techniques for Software Development*) co-requisite · **Prerequisites:** Basic terminal access (`bash`, `clang`, `git`, `make`, `gdb`).

## What This Unit Is About

Passing **CS 136L** is required on the CS 135/136 route before you can take **CS 246** or **CS 241**. CS 136L tests the day-to-day Unix developer toolkit that real C programmers rely on: navigating `bash`, piping and diffing `stdin`/`stdout`, connecting to Waterloo's Linux environment via SSH, tracking changes cleanly with Git, automating multi-file builds with `make`, stepping through crashes with `gdb`, and verifying memory safety with AddressSanitizer and Valgrind.

## Files in This Unit

| File | What it is | Verify |
|---|---|---|
| `01-shell-ssh-git.md` | Lesson 1: `bash` navigation, globbing vs `grep -E`, streams & `diff` testing, VS Code Remote-SSH & Marmoset, Git workflow | Practice in terminal |
| `02-make-gdb-sanitizers.md` | Lesson 2: `argc`/`argv` & `stderr`, `Makefile` rules/tabs, C preprocessor (`#define`, `-E`, `-D`), `gdb`, ASan vs Valgrind | Read alongside `.c` |
| `02-debug-and-args.c` | Verified Lesson 2 C99 program (`argc`/`argv` strict parsing + exit codes) | Compile and pass CLI args |
| `assignments.md` | 10 tasks: 6 hands-on CLI/Git/Make/GDB drills + 4 C99 CLI-utility problems (no solutions) | Attempt in shell & editor |
| `answers.md` | Complete command sequences, `Makefile` template, and verified C solutions | Check after attempting |
| `solutions.c` | CLI flag/line-count solutions with `assert(...)` suite | Compile and run |

## Suggested Route

1. Pair **`01-shell-ssh-git.md`** with Unit 01 during Christmas break so Git, `bash`, and I/O redirection (`./prog < in.txt`) feel natural before Day 1.
2. Pair **`02-make-gdb-sanitizers.md`** with Units 05-07: write your first `Makefile` when Unit 05 introduces multiple `.c` files, and practice `gdb` + ASan right when Unit 06 introduces `malloc`/`free`.

## Verification

```sh
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 02-debug-and-args.c -o /tmp/u9_02 && /tmp/u9_02 && /tmp/u9_02 10 20 -5
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined solutions.c -o /tmp/u9_sol && /tmp/u9_sol
```

## Key Terms Checklist

Standard streams (`stdin`, `stdout`, `stderr`) · redirection (`<`, `>`, `2>`) · pipes (`|`) · globbing vs `grep -E` · `diff -u` black-box testing · exit status (`$?`) · SSH, VS Code Remote-SSH & Marmoset · `git status` / `diff` / `add` / `commit` · `.gitignore` · `Makefile` tab rule & C preprocessor (`#define`, `-E`, `-D`) · `$@`, `$^`, `$<` · `gdb` (`break`, `next`, `step`, `print`, `backtrace`) · `argc` & `argv` · ASan/UBSan vs Valgrind
