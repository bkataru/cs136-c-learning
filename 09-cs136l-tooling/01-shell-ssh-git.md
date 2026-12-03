# 09-01: Unix Shell, Streams, SSH, and Git

## Learning Goals

By the end of this lesson you can:

1. Navigate directories, inspect files, and chain Unix tools using pipes (`|`) and redirection (`<`, `>`, `2>`).
2. Run black-box C tests automatically by feeding `.in` files and comparing outputs with `diff`.
3. Connect to UW's student Linux servers over SSH and copy files securely with `scp`.
4. Track multi-file C projects in Git cleanly while keeping compiled binaries out of history with `.gitignore`.

---

## 1. Essential `bash` Navigation and Text Utilities

Whether you work locally (macOS Terminal, Linux, or Windows Git Bash / WSL) or SSH into Waterloo's `linux.student.cs.uwaterloo.ca`, the same core shell commands drive everything:

| Command | Purpose | Example |
|---|---|---|
| `pwd` | Print current working directory | `pwd` |
| `ls -la` | List all files (including hidden `.gitignore`, sizes, permissions) | `ls -la` |
| `cd <dir>` | Change directory (`..` parent, `~` home) | `cd 05-structs-and-modular-adts` |
| `mkdir -p` | Create nested directories without failing if present | `mkdir -p tests/unit1` |
| `cat` / `less` | Print file / page through long file (`q` quits `less`) | `less 01-hash-tables.md` |
| `head` / `tail` | First or last lines (`-n 20`) | `head -n 20 stack.h` |
| `grep -n` | Search regex with line numbers (`-r` recursive) | `grep -rn "malloc" .` |
| `wc -l` | Count lines (or words `-w`, bytes `-c`) | `wc -l *.c *.h` |
| `sort` / `uniq` | Sort lines / collapse adjacent duplicates | `sort names.txt \| uniq -c` |

Note on spaces in filenames: avoid spaces in source filenames (`my_prog.c`, not `my prog.c`). If a path contains spaces, wrap it in quotes (`cd "COMP sessions"`).

### Globbing vs. Extended Regular Expressions (`grep -E`)

Shell **globbing** expands wildcard patterns into matching filenames *before* a command runs, whereas **extended regular expressions (`grep -E`)** match patterns inside file text. Quote regex arguments in single quotes (`'...'`) so `bash` passes them literally to `grep` instead of expanding globs against your directory!

| Feature | Shell Globbing (`ls`, `rm`, `cp`) | Extended Regex (`grep -E`) |
|---|---|---|
| Any single character | `?` (`test?.in`) | `.` (`a.b`) |
| Zero or more repetitions | `*` (any characters: `*.c`) | `*` (repeat *previous* atom: `[0-9]*`) |
| Character class / negated | `[abc]` / `[!0-9]` | `[abc]` / `[^0-9]` |
| Alternation / grouping | `{*.c,*.h}` (brace expansion) | `(foo\|bar)` |
| Line anchors | - | `^` (start), `$` (end) |

```sh
ls 0[1-3]-*/*.c                     # glob: shell expands matching filenames
grep -En "^int [a-z_]+\(" *.c       # regex: single quotes protect ^ ( ) + from bash
```

---

## 2. Standard Streams, Redirection, and `diff` Black-Box Testing

Every C program starts with three open streams managed by `<stdio.h>`:
- **`stdin` (fd 0):** standard input (keyboard by default, read by `scanf` / `getchar` / `fgets`).
- **`stdout` (fd 1):** standard output (screen by default, written by `printf`).
- **`stderr` (fd 2):** standard error, written by `fprintf(stderr, ...)` and `assert`; C99 guarantees stderr is *not fully buffered* (implementations keep it unbuffered or line buffered), so diagnostics appear promptly instead of waiting in a buffer.

Separating `stdout` from `stderr` matters because redirecting output to a file (`./prog > out.txt`) sends *only* `stdout` into `out.txt`, leaving error messages visible on your screen (use `2> err.txt` to capture `stderr`, or `> all.txt 2>&1` to capture both).

### The CS 136 automated test loop (`<` and `diff`)

Instead of manually typing test inputs at the keyboard 15 times after every edit, store inputs in `test1.in` and expected output in `test1.expect`, then let the shell verify exact byte-for-byte equality:

```sh
./my_prog < test1.in > actual.out
diff -u test1.expect actual.out
echo "diff exit code: $?"
```

- `diff -u` prints nothing and sets exit code `$?` to `0` if and only if every single character (including trailing spaces and final `\n`!) matches identically.
- If `$?` is `1`, `diff -u` highlights `-expected` vs `+actual` lines so you catch trailing spaces immediately.
- Chaining with `&&` (`clang ... && ./my_prog < test1.in > actual.out && diff -u test1.expect actual.out`) aborts automatically at the very first failure!

---

## 3. SSH and UW Student Linux (`linux.student.cs.uwaterloo.ca`)

Wait: why test on Waterloo's Linux environment even if your laptop compiles fine?
Because different operating systems differ in subtle C ways:
- Windows `clang` targeting Windows MSVC headers warns (`_CRT_SECURE_NO_WARNINGS` on `scanf`/`strcpy`), while MinGW headers do not emit that warning; UW's grading environment uses Linux GCC/Clang + `glibc` + Valgrind (`detect_leaks` works natively on Linux!).
- Some undefined behaviors (like reading uninitialized stack garbage) cause Undefined Behavior, often crashing under sanitizers or on Linux even when they happen to look harmless on macOS ARM64!

Core remote commands (replace `<userid>` with your WatIAM username):

```sh
ssh <userid>@linux.student.cs.uwaterloo.ca
scp -r ./a05 <userid>@linux.student.cs.uwaterloo.ca:~/cs136/
```

Tip: set up an SSH key pair (`ssh-keygen -t ed25519` and `ssh-copy-id <userid>@linux.student.cs.uwaterloo.ca`) or an `~/.ssh/config` host alias `Host uw` so connecting takes two words (`ssh uw`) instead of retyping the full domain every week.

### VS Code Remote-SSH and Marmoset Submissions

UW CS 136 retired its old Seashell browser IDE and recommends connecting **Visual Studio Code** via the **Remote - SSH** extension directly to `linux.student.cs.uwaterloo.ca`, so you edit, compile with `clang`, and run `gdb`/`valgrind` straight on the Linux grading target.

Assignments are submitted and auto-graded on **Marmoset** (`marmoset.student.cs.uwaterloo.ca`). Remember two Marmoset habits:
- **Public tests** run immediately on submit (unlimited attempts) and confirm your code compiles and passes basic checks; never treat green public tests as "finished".
- **Release and secret tests** check boundary cases, trailing whitespace via strict `diff`, memory leaks under Valgrind, and style constraints (<= 80 characters per line). Always run your own `.in`/`.expect` tests and Valgrind locally on Linux before trusting your final submission.

---

## 4. Git Workflow for C Projects

Never email zip folders `v1`, `v2_final`, `v2_really_final` to yourself or lose working code right before a deadline. Git tracks snapshots cleanly:

```sh
git init -b main
git status                 # always inspect BEFORE git add!
git diff                   # see exact line-by-line edits since last commit
git add stack.h stack.c Makefile
git commit -m "Implement bounded Stack ADT with full assert suite"
git log --oneline -5
```

### Always ignore build artifacts (`.gitignore`)

Executables (`*.exe`, `*.out`, `a.out`), object files (`*.o`), and debugger folders (`*.dSYM/`) are machine-specific binary artifacts rebuilt by `make`. Keep them out of Git right from Commit 1:

```gitignore
*.o
*.exe
*.out
*.dSYM/
build/
```

### Branching & Remote Collaboration

Local commits become real collaboration once a remote repository (GitHub or UW's `git.uwaterloo.ca` GitLab server, where course-practice repos must remain private) joins the picture:

```sh
git clone ssh://git@git.uwaterloo.ca/<userid>/a05.git   # UW GitLab (keep repo private!)
git remote -v               # list the fetch/push URLs git knows about
git branch                  # list local branches (* marks the current one)
git switch -c fix-leak      # create branch fix-leak and move onto it
git merge main              # fold main's latest commits into fix-leak
git pull                    # fetch + merge updates from the remote branch
git push -u origin fix-leak
```

The habit that keeps teams sane: keep `main` compiling and passing tests, do each feature or bugfix on a short-lived branch (`git switch -c fix-leak`), merge it back with `git merge`, then `git push`. Run `git pull` before starting work each day so you never build on a stale copy.

---

## 5. Writing Small Bash Scripts (`#!/usr/bin/env bash`)

Every workflow above gets reusable once you save it as a script file. Start every script with the shebang line so the kernel invokes `bash` no matter which shell launched it, then turn on safety switches with `set`:

```sh
#!/usr/bin/env bash
set -euo pipefail
```

- `-e`: exit immediately when any command fails, instead of limping onward with a garbage exit code.
- `-u`: error on unset variables, so a typo like `$USRE` fails loudly instead of silently expanding to an empty string.
- `-o pipefail`: a pipeline fails when *any* stage fails, rather than only the last one (`grep ... | wc -l` no longer hides a `grep` failure).

Always double-quote variable expansions (`"$1"`, `"$@"`): quoting preserves filenames containing spaces, and `"$@"` expands to each script argument as its own separate word. Here is a complete black-box test runner that feeds every `tests/*.in` file through your program and compares the output against a matching `tests/*.expect` file with `diff -u`:

```sh
#!/usr/bin/env bash
# run_tests.sh: usage ./run_tests.sh ./my_prog (exits 1 on the first failure)
set -euo pipefail

prog="$1"
for f in tests/*.in; do
  base="${f%.in}"
  "$prog" < "$f" > "$base.actual"
  if diff -u "$base.expect" "$base.actual"; then
    echo "PASS: $f"
  else
    echo "FAIL: $f"
    exit 1
  fi
done
echo "all test cases passed"
```

Details worth noticing: `chmod +x run_tests.sh` makes the script executable; `${f%.in}` strips the `.in` suffix so the loop builds the `.expect` and `.actual` paths; and `"$prog" < "$f"` keeps every filename safe even with spaces in it.

---

## Gotchas Checklist

1. **Running `git add .` before creating `.gitignore`:** Commits compiled binaries and `.o` bloat into repository history. Add `.gitignore` first, then run `git status` before staging!
2. **Writing `prog > file.txt` and forgetting to compare with `diff`:** Visually skimming terminal output misses invisible trailing spaces (`"32 \n"` vs `"32\n"`) that fail auto-graders.
3. **Writing error messages to `stdout` (`printf("error\n")`) instead of `stderr` (`fprintf(stderr, "error\n")`):** Pollutes piped output streams when callers redirect `stdout`.
4. **Testing only on Windows/macOS and submitting unseen to UW:** Always run a final compile + Valgrind pass on UW Linux before submission.
