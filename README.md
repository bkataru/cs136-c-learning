# CS 136: Complete Tutoring Course (C99 + CS 136L)

A complete, self-contained course for **CS 136: Elementary Algorithm Design and Data Abstraction** and **CS 136L: Tools and Techniques for Software Development** (University of Waterloo), built for 1:1 tutoring. Every topic is explained, traced in memory on paper, coded, and checked under strict C99 flags (`clang -std=c99 -Wall -Wextra -Werror -pedantic`, plus AddressSanitizer and UndefinedBehaviorSanitizer). Unit 00 runs in Racket's Advanced Student Language (ASL) to bridge directly from CS 135.

Every `.c` and `.h` file follows the UW CS Common Style Guide: lines at most 80 characters, explicit `requires:` / `effects:` / `time:` contract comments, `const`-correct pointer parameters, and `assert(...)` test suites.

## How this course is organized

```text
00-mutation-bridge/           Why mutation breaks CS135 substitution: set!, begin, aliasing
01-c-foundations/             Static types, I/O, loops vs recursion, prototypes, assert
02-memory-and-pointers/       Stack frames, &, *, out-parameters, const pointers, UB
03-arrays-and-strings/        Contiguous memory, array decay, pointer math, C-strings
04-efficiency-and-sorting/    Big-O, log-time ops, binary search, iterative & recursive sorts
05-structs-and-modular-adts/  struct, .h/.c separation, opaque ADTs, Stack & Queue
06-dynamic-memory/            Heap vs stack, malloc/realloc/free, leaks, 2D dynamic grids
07-linked-structures/         Linked lists, linked queues, BSTs, doubly-linked & delete preview
08-hashing-and-dictionaries/  Hash tables, collision resolution, dictionary ADTs
09-cs136l-tooling/            bash scripting, SSH, Git remotes, Make, GDB, sanitizers
10-history-and-paradigms/     History of C/ADTs + Java, C++, ML, and Haskell comparison
scripts/                      Persistent Windows + WSL Linux verification & leak-check tools
```

Each unit folder contains:

| File | What it is |
|---|---|
| `README.md` | Unit map: goals, prerequisites, navigation, verification |
| `NN-topic.md` | Dense teaching notes: mental models, memory diagrams, traces, gotchas |
| `NN-topic.c` / `.h` / `.rkt` | Verified, runnable code copied verbatim into the markdown |
| `assignments.md` | Paper memory traces + in-class + homework problems (no solutions) |
| `answers.md` | Full walkthroughs, box-and-arrow traces, and complexity proofs |
| `solutions.c` (plus `.h` / `.rkt`) | Every coding solution, compiled, sanitized, and asserted |

## How to work through a unit (the tutor + student loop)

1. **Teach from the `.md` concept files.** Read aloud: mental model -> memory diagram -> code -> gotcha.
2. **Trace memory on paper before running anything.** Draw stack frames, heap boxes, and arrows by hand.
3. **Compile and run strictly.** Always build with `-std=c99 -Wall -Wextra -Werror -pedantic` and `-fsanitize=address,undefined`.
4. **Type, never paste.** Retype C syntax (`*`, `&`, `->`, `const`, `;`) until it becomes muscle memory.
5. **Assign from `assignments.md`.** Work the warm-up traces and first couple of problems together, finish the rest solo, then check `answers.md` and `solutions.c`.

## Verification guarantee

Run the full verification suite from the repository root:

```sh
python3 scripts/verify_cs136.py
```

On POSIX shells (Linux, macOS, WSL, or Git Bash on Windows), you can also run:

```sh
make test
bash scripts/verify_wsl.sh   # full Linux GCC + LeakSanitizer + diff + gdb sweep
```

Every `.c` target compiles cleanly under `-std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined` (plus LeakSanitizer on Linux) and passes all `assert(...)` checks with exit code 0. Every `.rkt` bridge file passes Racket's `test-engine` `check-expect` suite when `racket` is installed.

## Session pacing

| Phase | Dates / Window | Units |
|---|---|---|
| 1. Launch & Bridge | Late Nov 2026 | `00` Mutation Bridge + toolchain setup |
| 2. CS135 Finals Lockdown | Dec 1 - Dec 14, 2026 | Pause CS136; focus on CS135 final prep |
| 3. Christmas Sprint | Dec 18, 2026 - Jan 10, 2027 | `01` to `04` + `09` Part 1 (walk in ahead of Jan 11 Week 1) |
| 4. Pre-Midterm + Reading Week | Jan 11 - Feb 21, 2027 | `05` to `06` + weekly assignments + midterm drills |
| 5. Post-Midterm + Finals | Feb 22 - Apr 2027 | `07` to `08` + `09` Part 2 + `10` + leak-free drills |

See [index.md](index.md), [course-plan.md](course-plan.md), and [cheat-sheet.md](cheat-sheet.md) for the full map.
