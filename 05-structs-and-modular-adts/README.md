# Unit 05: Structs, Modules, and Abstract Data Types (ADTs)

**Time budget:** ~6 h (two ~2 h lessons + multi-file ADT labs) · **Standard:** C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic`) · **Prerequisites:** Unit 02 (pointers, `const`), Unit 03 (arrays), Unit 04 (binary search, Big-$O$).

## What This Unit Is About

In CS 135, `define-struct` bundled fields into one value and `local` hid private helpers. In C, **structures (`struct`)** bundle fields in memory, **header files (`.h`)** declare public contracts, **implementation files (`.c`)** hide private helpers using `static`, and **separate compilation** links `.o` object files together so big programs stay clean and modular.

## Files in This Unit

| File | What it is | Verify |
|---|---|---|
| `01-structs-and-typedef.md` | Lesson 1: `struct`, `typedef`, `.` vs `->`, passing `const Struct *`, padding/alignment, arrays of structs | Read alongside `.c` |
| `01-structs-and-typedef.c` | Verified Lesson 1 code (`Point`, `Segment`, `PaddedBad`/`PaddedTight`, `student`) | Compile and run |
| `02-modules-and-opaque-adts.md` | Lesson 2: `.h`/`.c` separation, `#ifndef` guards, `static` hiding, `stack.h`/`stack.c` ADT, `clang -c` separate compilation | Read alongside `.h`/`.c` |
| `stack.h` & `stack.c` & `02-adt-demo.c` | Verified multi-file Stack ADT + bracket validator | Link and run together |
| `assignments.md` | 10 problems: 3 struct/padding/linkage warmups + 7 coding problems incl. `Rat` & `CircularQueue` ADTs (no solutions) | Attempt on paper first |
| `answers.md` | Full walkthroughs, ring-buffer math, and verified code | Check after attempting |
| `rat.h`/`rat.c` & `cqueue.h`/`cqueue.c` & `solutions.c` | Complete multi-file solutions with `assert(...)` suites | Link and run together |

## Suggested Route (~6 h)

1. **`01-structs-and-typedef.md`** (~2 h). Draw byte padding for `PaddedBad` vs `PaddedTight` and trace `translate_point`.
2. **`02-modules-and-opaque-adts.md`** (~2 h). Compile `stack.c` and `02-adt-demo.c` separately with `-c` first so you see `.o` object linking in action.
3. **`assignments.md`** (~2 h). Solve the warmups on paper, then build `rat`, `cqueue`, `BoundedSet`, and `eval_rpn_tokens`.

## Verification

`01-structs-and-typedef.c` calls `sqrt` from `<math.h>`: on Linux/macOS append `-lm` to its compile command (the repository `Makefile` does this automatically; Windows needs no extra flag). From the repository root, `make test` builds every unit's programs, runs them, and checks the 80-column style rule. To build and run just this unit on a POSIX shell:

```sh
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 01-structs-and-typedef.c -o /tmp/u5_01 && /tmp/u5_01
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined stack.c 02-adt-demo.c -o /tmp/u5_02 && /tmp/u5_02
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined rat.c cqueue.c solutions.c -o /tmp/u5_sol && /tmp/u5_sol
```

## Key Terms Checklist

`struct` · `typedef` · compound assignment copy · `.` vs `->` (`(*p).field`) · struct padding & alignment · `#ifndef` include guard · interface (`.h`) vs implementation (`.c`) · `static` internal linkage · separate compilation (`.o` object files) · ADT invariants · ring buffer wraparound · forward declaration & opaque type preview

**Next:** Unit 06 (`06-dynamic-memory/`) adds `malloc` and `free`, which lets you hide struct fields behind opaque pointers: heap-allocated ADTs whose internal fields disappear completely from `.h` files.
