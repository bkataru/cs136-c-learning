# Unit 08: Hash Tables and Dictionaries

**Time budget:** ~3 h (concept walkthrough + chaining/probing labs) · **Standard:** C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic`) · **Prerequisites:** Unit 04 (Big-$O$), Unit 06 (`malloc`/`calloc`/`free`), Unit 07 (linked lists).

## What This Unit Is About

Sorted arrays with binary search hit $O(\log n)$ lookup but pay $O(n)$ on arbitrary inserts; balanced BSTs achieve $O(\log n)$ for both. **Hash tables** combine an array (`O(1)` indexing) with a deterministic hash function to achieve **$O(1)$ expected lookup, insertion, and deletion**! The catch: keys lose sorted order, collisions are unavoidable (pigeonhole principle), and poorly chosen hash functions or overloaded tables can still degrade to $O(n)$.

## Files in This Unit

| File | What it is | Verify |
|---|---|---|
| `01-hash-tables.md` | Lesson: hash functions (`djb2`), unsigned arithmetic, separate chaining, load factor & rehashing, linear probing & tombstones | Read alongside `.h`/`.c` |
| `hashset.h` & `hashset.c` & `01-hash-tables.c` | Verified opaque `HashSet` string ADT + client demo | Link and run together |
| `assignments.md` | 8 problems: 3 paper chaining/probing/tombstone traces + 5 coding problems (`poly_hash`, `IntDict`, `ProbeSet`, `two_sum_hash`) | Trace on paper first |
| `answers.md` | Full bucket/slot traces, tombstone proof, and verified code | Check after attempting |
| `solutions.c` | Complete solutions cleanly freed and verified | Compile and run |

## Suggested Route (~3 h)

1. **`01-hash-tables.md`** (~1.5 h). Walk through `hashset.c` line by line, paying attention to why `rehash_double` moves existing `struct hnode` pointers without calling `malloc` on keys again.
2. **`assignments.md`** (~1.5 h). Hand-trace Problems 1-3 (especially why setting a deleted linear-probing slot back to `EMPTY` breaks searches!), then code Problems 4-8.

## Verification

```sh
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined hashset.c 01-hash-tables.c -o /tmp/u8_01 && /tmp/u8_01
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined solutions.c -o /tmp/u8_sol && /tmp/u8_sol
```

## Key Terms Checklist

Hash function · determinism · uniform distribution · `unsigned long` wraparound · collision · separate chaining · bucket array · load factor ($\alpha = n / m$) · rehashing · open addressing · linear probing · tombstone (`DELETED`) sentinel · worst-case $O(n)$ clustering

**Next:** Unit 09 (`09-cs136l-tooling/`) covers the mandatory CS 136L CLI, Git, Make, GDB, and sanitizer workflow.
