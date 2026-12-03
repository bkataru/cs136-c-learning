# Unit 07: Linked Lists, Queues, and Binary Search Trees

**Time budget:** ~6 h (the post-midterm heap structures unit) · **Standard:** C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic`) · **Prerequisites:** Unit 05 (structs, modules), Unit 06 (`malloc`, `free`, opaque ADTs).

## What This Unit Is About

In CS 135, you processed linked lists (`cons`) and binary trees (`make-node`) effortlessly because Racket allocated every node and garbage-collected dead ones automatically. In C, you build `struct lnode` and `struct bst_node` on the heap yourself, wire every `next`, `left`, and `right` pointer cleanly, update both `front` and `back` in $O(1)$ linked queues, and free every node from the bottom up without triggering use-after-free bugs.

## Files in This Unit

| File | What it is | Verify |
|---|---|---|
| `01-singly-linked-lists.md` | Lesson 1: `struct lnode`, traversal, `**pp` insert/remove without special head cases, 3-pointer reverse, safe `llist_destroy` | Read alongside `.c` |
| `01-singly-linked-lists.c` | Verified Lesson 1 code | Compile and run |
| `02-linked-queues-and-bsts.md` | Lesson 2: unbounded `LQueue` (`front`+`back`), `BST` insert/contains/inorder, post-order `destroy_nodes` | Read alongside `.h`/`.c` |
| `lqueue.h`/`lqueue.c` & `bst.h`/`bst.c` & `02-structures-demo.c` | Verified opaque `LQueue` and `BST` ADTs | Link and run together |
| `assignments.md` | 11 problems: 3 paper pointer/UAF traces + 8 linked-list & BST problems (no solutions) | Trace on paper first |
| `answers.md` | Full box-and-arrow walkthroughs, Floyd's cycle explanation, BST range proof, verified code | Check after attempting |
| `solutions.c` | All 8 coding solutions cleanly freed and verified | Compile and run |

## Suggested Route (~6 h)

1. **`01-singly-linked-lists.md`** (~2.5 h). Draw the three-pointer dance (`prev`, `cur`, `next`) for `llist_reverse_inplace` on paper before coding it.
2. **`02-linked-queues-and-bsts.md`** (~2 h). Trace `lqueue_dequeue` down to the last node to see why forgetting `q->back = NULL;` turns `back` into a dangling pointer.
3. **`assignments.md`** (~1.5 h). Solve Problems 1-3 on paper, then code Problems 4-11.

## Verification

```sh
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 01-singly-linked-lists.c -o /tmp/u7_01 && /tmp/u7_01
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined lqueue.c bst.c 02-structures-demo.c -o /tmp/u7_02 && /tmp/u7_02
clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined solutions.c -o /tmp/u7_sol && /tmp/u7_sol
```

## Key Terms Checklist

Self-referential `struct` · `NULL`-terminated chain · sentinel / dummy node · pointer-to-pointer (`struct lnode **pp`) · three-pointer in-place reversal · safe node destruction · `front`/`back` dangling-tail trap · Binary Search Tree (BST) invariant · in-order traversal · post-order destruction · Floyd's tortoise-and-hare cycle check

**Next:** Unit 08 (`08-hashing-and-dictionaries/`) combines arrays and linked lists into $O(1)$-average hash tables.
