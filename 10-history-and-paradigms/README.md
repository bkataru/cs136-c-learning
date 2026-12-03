# Unit 10: History of Systems & Abstraction Across Languages

**Time budget:** ~2 h (conceptual synthesis + `void *` / function pointer lab) · **Standard:** C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic`) · **Prerequisites:** Units 00-08 (especially `05-structs-and-modular-adts`, `06-dynamic-memory`, and CS 135 Unit 09).

## What This Unit Is About

CS 135 ended with Babbage, Church, and Turing. This final unit continues that timeline into the decades that built every tool in CS 136: McCarthy inventing Lisp and garbage collection (1959), Thompson and Ritchie designing Unix and C (1969-1973), Parnas and Liskov formalizing information hiding and Abstract Data Types (1972-1974), and Hoare inventing Quicksort (1961) and `NULL` (1965). It then compares how **C99**, **C++**, **Java**, **ML**, and **Haskell** solve the exact same abstraction problems using verified C `void *` + function pointers.

## Files in This Unit

| File | What it is | Verify |
|---|---|---|
| `01-history-of-c-and-memory.md` | Lesson 1: McCarthy GC, Unix/B/C, PDP-11 pointers, Parnas/Liskov ADTs, Hoare Quicksort/`NULL`, timeline & myths | Read and discuss |
| `02-abstraction-across-languages.md` | Lesson 2: C99 function pointers & `void *`, `qsort`, comparing C, C++, Java, ML, and Haskell | Read alongside `.c` |
| `02-paradigm-demo.c` | Verified C99 higher-order `int_map_inplace`, `int_fold`, `generic_count_if`, `qsort` | Compile and run |
| `assignments.md` | 8 problems: 4 historical/paradigm essay prompts + 4 generic C99 coding problems (no solutions) | Attempt essays & code |
| `answers.md` | Model answers, language trade-off notes, and verified code | Check after attempting |
| `solutions.c` | Generic `find`, `binary_search`, multi-key `qsort`, and `apply_twice_int` verified | Compile and run |

## Verification

```sh
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 02-paradigm-demo.c -o /tmp/u10_02 && /tmp/u10_02
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined solutions.c -o /tmp/u10_sol && /tmp/u10_sol
```

## Key Terms Checklist

John McCarthy & Lisp GC (1959) · Dennis Ritchie & Ken Thompson (Unix/C, 1969-1973) · David Parnas (information hiding, 1972) · Barbara Liskov (CLU & ADTs, 1974) · Tony Hoare (`NULL`, Quicksort) · `void *` generic pointers · function pointers · comparator contract (`< 0`, `0`, `> 0`) · C++ templates/RAII · Java interfaces/GC · ML modules/functors · Haskell typeclasses & purity
