# 10-01: History of C, Dynamic Memory, and Abstract Data Types

## Learning Goals

By the end of this lesson you can:

1. Connect CS 135's 1936 foundations (Church, Turing) and 1945 stored-program model (von Neumann) to the systems era (1958-1974).
2. Explain why **John McCarthy** invented automatic garbage collection for Lisp (1959) while **Dennis Ritchie** kept explicit pointers and manual freeing in C (1972).
3. Trace how **David Parnas** (1972) and **Barbara Liskov** (1974) turned messy global shared state into `.h`/`.c` modules and **Abstract Data Types (ADTs)**.
4. Place **Tony Hoare's** two lasting legacies (`Quicksort` and `NULL`) in context of Unit 04 and Unit 02.

---

## 1. Two Branches From the Same 1950s Question

In CS 135 Unit 09, you left off in 1949 with EDSAC running stored programs from memory. Once computers existed, programmers faced a brand-new headache: assembly language forced every single instruction to name raw registers and byte offsets, and programs broke every time hardware changed.

Between 1957 and 1973, programming languages split along two philosophies that directly map onto your two first-year courses at Waterloo:

| Lineage | Key Creator(s) | Year | Core Priority | Waterloo Course |
|---|---|---|---|---|
| **Fortran** | John Backus (IBM) | 1957 | Fast numeric loops matching hand assembly | Early numeric computing |
| **Lisp -> Scheme -> Racket** | John McCarthy (MIT) | 1958-1959 | Symbolic recursion, `lambda` as data, **garbage collection** | **CS 135** |
| **ALGOL 60 -> B -> C** | Backus, Naur, Hoare, Thompson, Ritchie | 1960-1972 | Lexical block scope, direct hardware addresses, portable Unix OS | **CS 136** |

Notice how both CS 135 and CS 136 descend from that same 1958-1972 explosion!

---

## 2. John McCarthy and Lisp's Garbage Collector (1959)

When John McCarthy built Lisp at MIT in 1958-1959 to manipulate symbolic lists (`cons`, `car`/`first`, `cdr`/`rest`), he immediately hit the exact problem you suffered through in Unit 07: if two lists share a tail pointer, **who is safe to `free` a `cons` node without creating a dangling pointer?**

McCarthy's answer was radical: nobody calls `free` manually. When the free-node pool runs empty, pause the program, trace every pointer reachable from live stack variables (**mark**), and reclaim every unreachable node (**sweep**). That 1959 mark-and-sweep algorithm invented **automatic garbage collection**, making immutable recursion and higher-order closures ergonomic in Scheme, Java, Python, Go, and Racket.

---

## 3. Ken Thompson, Dennis Ritchie, and C (1969-1973)

So why did C walk away from garbage collection just over a decade later?

At Bell Labs in 1969, **Ken Thompson** and **Dennis Ritchie** built the first **Unix** operating system (process scheduler, filesystem, device drivers) on a **PDP-7** minicomputer with only tens of kilobytes of RAM. They moved Unix to the larger **PDP-11** in 1970-1971 and rewrote it in PDP-11 assembly, which meant porting Unix to a new CPU required rewriting the entire OS from scratch.

Thompson created a compact typeless language called **B** (inspired by BCPL), and Ritchie added static types (`int`, `char`, pointers, `struct`) to create **C**, then rewrote the Unix kernel in C in 1973.

Look at why C keeps the exact features you practiced in Units 01-08:
- **Zero hidden runtime:** No garbage collector stops the kernel mid-interrupt; memory lives strictly where you allocate it (stack or `malloc`/`free`).
- **Pointers map 1:1 to hardware addresses:** Incrementing `p + 1` and writing `*p = val;` compile directly into a couple of CPU machine instructions.
- **No bounds checks on `a[i]`:** Checking `0 <= i < len` on every array lookup in a tight 1970s kernel loop cost real cycles, so C trusted the programmer instead. (Today, ASan restores those checks during testing while release builds keep speed.)

In 1978, Brian Kernighan and Dennis Ritchie published *The C Programming Language* (**K&R C**), cementing `"Hello, World"` and C's terse style across the entire systems industry. In 1989/1990 (**ANSI C / C89**), function prototypes were standardized, and **C99** added `//` comments, `<stdbool.h>`, and `for (int i = 0; ...)` loop-scoped variables.

---

## 4. David Parnas, Barbara Liskov, and Information Hiding (1972-1974)

Early 1960s programs put giant arrays in global variables shared across every file. Change a single array layout, and 40 different functions across the codebase silently corrupted memory.

Two landmark papers solved this:
1. **David Parnas (1972), *"On the Criteria to Be Used in Decomposing Systems into Modules"*:** Parnas argued you should hide *changeable design decisions* (such as whether a queue uses a circular array or a linked list) behind a stable public interface. That is literally why Unit 05 put contracts in `stack.h` and kept representation inside `stack.c`.
2. **Barbara Liskov (1974), Abstract Data Types (and CLU, 1975-1977):** Liskov and Stephen Zilles formalized the idea that a data type is defined by **its public operations and behavioral invariants**, NOT its internal fields (`typedef struct dynvec DynVec;` in Unit 06!), and Liskov's group realized it in the CLU language.

---

## 5. Tony Hoare: Quicksort (1961) and the Billion-Dollar Mistake (1965)

At Moscow State University in 1959-1960, **Tony Hoare** worked on machine translation of Russian into English, where sorting the words of each sentence before magnetic-tape dictionary lookup demanded a fast in-place sort, and where he invented **Quicksort**. Back in England from August 1960, he first implemented Shell's new sort as an Elliott 803 library subroutine, then implemented his own method on the **British Elliott 803** (winning his boss's sixpence bet) and published it as Algorithm 64 in CACM in 1961 (still the backbone of fast $O(n \log n)$ in-place sorting today). In 1965, while designing the type system for ALGOL W, Hoare also introduced the **null reference (`NULL`)** simply because it was easy to implement in the compiler, calling it decades later his "billion-dollar mistake." Every `assert(p != NULL);` in CS 136 exists because `NULL` can sneak into any pointer variable unless contracts and assertions block it.

---

## 6. Timeline Summary

| Year | Event | Connection to CS 136 |
|---|---|---|
| 1958-1959 | McCarthy designs Lisp + mark-and-sweep GC | Why CS 135 Racket needed no `free()` |
| 1961 | Hoare publishes Quicksort | Unit 04 (`partition_med3`) |
| 1965 | Hoare introduces `NULL` pointer in ALGOL W | Unit 02 (`assert(p != NULL)`) |
| 1969-1973 | Thompson & Ritchie build Unix and C at Bell Labs | Units 01-09 (`clang`, pointers, `malloc`) |
| 1972 | Parnas publishes "Information Hiding" | Unit 05 (`.h` / `.c` boundaries) |
| 1974 | Liskov & Zilles define ADTs (implemented in CLU, 1975-1977) | Units 05-08 (`DynVec`, `LQueue`, `BST`, `HashSet`) |
| 1978 | Kernighan & Ritchie publish K&R C | Standard C idioms & `"hello, world"` |
| 1989 / 1999 | ANSI C89 & ISO C99 standards | Prototypes, `<stdbool.h>`, `-std=c99` |

---

## Gotchas & Historical Myths

1. **"C was designed to write application software safely."** False: C was built as a portable systems language to write the Unix kernel and device drivers without locking into PDP-11 assembly. Its trust-the-programmer philosophy assumes you enforce invariants manually (or via compiler warnings + sanitizers).
2. **"Garbage collection didn't exist when C was invented."** False: McCarthy implemented GC in Lisp more than a decade *before* C existed! Ritchie omitted GC deliberately for deterministic performance and tiny kernel footprints.
3. **"Babbage/Turing theory has nothing to do with C pointers."** Turing's tape head moving cell-by-cell (`left`, `right`, read/write byte at current address) behaves remarkably like a C `char *p` walking a memory buffer (`++p`, `--p`, `*p`)!

## Fun Hook

In early 1970s Bell Labs, Unix and C did not win through corporate marketing; they won because AT&T was legally barred by a 1956 antitrust consent decree from selling software for profit, so Bell Labs mailed Unix source tapes to universities (including Waterloo!) practically for the cost of postage. Generations of undergrads learned C by reading the clean, terse Unix source code itself.
