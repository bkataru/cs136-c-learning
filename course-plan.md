# CS 136 + CS 136L Course Plan: Syllabus Map & Pacing

## 1. Winter 2027 Timeline (10:00 PM IST / 11:30 AM EST)

This plan bridges two sources: Waterloo's `cDescr/CS136` outline (which starts with Scheme mutation and moves into C, efficiency, memory management, ADTs, and history) and modern Winter 2027 **CS 136 + CS 136L** (taught in C with a mandatory Linux/Git/Make/GDB co-requisite).

- **Phase 1: Launch & Bridge (Nov 19 - Nov 30, 2026).** Wrap CS 135 A08-A10, work through Unit `00-mutation-bridge` (explaining why mutation breaks CS 135's substitution model), and verify local `clang` / terminal tooling.
- **Phase 2: CS 135 Finals Lockdown (Dec 1 - Dec 14, 2026).** Pause CS 136 completely. Focus on past CS 135 finals, generative and accumulative recursion, and stepper traces ahead of the Dec 14 CS 135 final (Aaron's other finals wrap Dec 13-17; UW's Fall exam period runs through Dec 23).
- **Phase 3: Christmas Break Accelerator (Dec 18, 2026 - Jan 10, 2027).** Intensive ~3.3-week sprint (3 x 2-hr sessions/week, ~20 hours total). Target: finish **Units 01-04** (~21 hours budget, trimming exercises slightly where Aaron is already fluent) plus **Unit 09 Part 1** (shell, Git, Make basics) before Winter lectures begin **Mon Jan 11, 2027**, building a 4-5 week buffer.
- **Phase 4: Pre-Midterm + Reading Week (Jan 11 - Feb 21, 2027).** Keep 1-2 hrs/week ahead of lectures through **Units 05-06**, review weekly assignments A01-A06, and use Reading Week (Feb 13-21) for midterm drills.
- **Phase 5: Post-Midterm "Cliff" & Finals (Feb 22 - Apr 2027).** Step up to 1.5-2 hrs/week through **Units 07-08, 09 Part 2 (GDB/Valgrind), and 10**, A07-A10 support, and past CS 136 finals.

## 2. Syllabus Coverage & Hour Budget (~48 Hours Total)

| Unit | Topics Covered | Syllabus Alignment (`cDescr` + Modern CS 136/136L) | Est. Hours |
|---|---|---|---|
| `00` | `set!`, `begin`, box-and-pointer aliasing, Racket I/O, mutable structs/vectors | `cDescr` Sec 1 concept bridge | 2 |
| `01` | Static types, compilation, `printf`/`scanf`, loops, prototypes, limits of recursion | `cDescr` Sec 2 + Modern Wk 1-2 | 4 |
| `02` | Stack memory model, `&`, `*`, out-parameters, aliasing, `const`, `NULL`, UB | `cDescr` Sec 2 + Modern Wk 3-4 | 6 |
| `03` | Contiguous arrays, decay, `sizeof` trap, pointer math, `'\0'` strings, 2D arrays | `cDescr` Sec 3 + Modern Wk 5-6 | 5 |
| `04` | Big-O, log-time ops, linear/binary search, Insertion/Merge/Quicksort | `cDescr` Sec 3 + Modern Wk 7 | 6 |
| `05` | `struct`, `.h`/`.c` separate compilation, Scheme modules/libs, Stack/Queue ADTs | `cDescr` Sec 4-5 + Modern Wk 8 | 6 |
| `06` | `malloc`/`calloc`/`realloc`/`free`, heap leaks, UAF, dynamic arrays & 2D grids | `cDescr` Sec 4 + Modern Wk 9-10 | 6 |
| `07` | Singly linked lists, sentinel queues, BSTs, doubly linked & deletion preview | `cDescr` Sec 4 + Modern Wk 10-11 | 6 |
| `08` | Hash tables, hash functions, chaining & linear probing, dictionary ADTs | `cDescr` Sec 3 + Modern Wk 12 | 3 |
| `09` | `bash` scripting, SSH, Git remotes/branches, `make`, `gdb`, ASan/Valgrind, diff testing | **CS 136L** co-requisite | 2 (+ woven) |
| `10` | History of Unix/C/GC/ADTs; abstraction in Java, C++, ML, and Haskell | `cDescr` Sec 5-6 | 2 |

## 3. What a Tutoring Session Looks Like

1. **Review** (5-10 min): inspect last session's homework against style rules (<= 80 chars, contracts, `assert` edge cases, zero sanitizer errors).
2. **Trace on Paper** (10 min): draw stack frames, heap boxes, and pointer arrows before touching the compiler.
3. **Teach** (20 min): walk through one `.md` concept file and run its `.c`/`.rkt` companion under `-Wall -Wextra -Werror -pedantic`.
4. **Type** (10-15 min): student retypes core functions from scratch to build syntax muscle memory.
5. **Practice** (10-15 min): start `assignments.md` problems together; assign remaining drills and paper traces for homework.

## 4. Coaching Guardrails (Avoiding the Experienced-Programmer Trap)

- Students who already know Python, Java, or basic C syntax often breeze through Weeks 1-4 and then get hit hard by pointers, undefined behavior, and manual heap management in Weeks 5-12.
- Never accept "it printed the right number" as finished. Every program must pass strict warnings (`-Werror`), AddressSanitizer/UBSan, 80-column line checks, and explicit boundary `assert`s.
- Carry over CS 135's best habit: design contracts (`// fn(...)`, `// requires:`, `// effects:`, `// time:`) written *before* the function body.
