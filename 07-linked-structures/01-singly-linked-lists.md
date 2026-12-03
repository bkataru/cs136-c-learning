# 07-01: Singly Linked Lists, Pointer-to-Pointer Tricks, and Safe Freeing

**File:** `01-singly-linked-lists.c` (compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic`)

## Learning Goals

By the end of this lesson you can:

1. Define a self-referential node struct (`struct lnode`) and explain why `struct lnode next;` without `*` cannot compile.
2. Push nodes onto the front in $O(1)$ time and traverse chains safely until `NULL`.
3. Insert into and delete from a singly linked list cleanly without separate empty/head edge-case code using `struct lnode **pp`.
4. Reverse a linked list in place in $O(n)$ time and $O(1)$ space using `prev`, `cur`, and `next`.
5. Free every node in a chain without triggering a use-after-free (`cur->next` read *before* `free(cur)`).

---

## 1. Self-Referential Structs: Why `*next` Works

In CS 135, `(cons 30 (cons 20 (cons 10 empty)))` built a chain of immutable pairs. In C, each link is a heap-allocated `struct lnode`, and `NULL` plays the role of `empty`:

```c
struct lnode {
  int item;
  struct lnode *next;
};

typedef struct {
  struct lnode *head;
} LList;
```

```text
LList on stack:             Heap nodes:
+--------+                  +----+------+     +----+------+     +----+------+
| head --+----------------> | 30 | next-+---> | 20 | next-+---> | 10 | NULL |
+--------+                  +----+------+     +----+------+     +----+------+
```

Notice why the `next` field **must** be a pointer (`struct lnode *next;`), never a direct `struct lnode next;`: a struct containing an entire copy of itself inside itself would have infinite size! Because a pointer is always 8 bytes regardless of what it targets, C knows `sizeof(struct lnode)` immediately.

---

## 2. Front Push, Traversal, and Safe Destruction

Pushing onto the head takes one `malloc` and $O(1)$ time:

```c
// llist_push_front(lst, val) prepends val at the head in O(1) time.
// Analogous to (cons val lst), except mutating lst->head in place.
void llist_push_front(LList *lst, int val) {
  assert(lst != NULL);
  lst->head = make_node(val, lst->head);
}
```

Traversing to compute length, sum, or search follows `cur = cur->next` until `cur == NULL`:

```c
int llist_length(const LList *lst) {
  assert(lst != NULL);
  int count = 0;
  for (const struct lnode *cur = lst->head; cur != NULL; cur = cur->next) {
    ++count;
  }
  return count;
}

// llist_sum(lst) returns the sum of every item in lst.
// requires: lst != NULL, the sum of elements fits in int
// time: O(n)
int llist_sum(const LList *lst) {
  assert(lst != NULL);
  int total = 0;
  for (const struct lnode *cur = lst->head; cur != NULL; cur = cur->next) {
    total += cur->item;
  }
  return total;
}

bool llist_contains(const LList *lst, int target) {
  assert(lst != NULL);
  for (const struct lnode *cur = lst->head; cur != NULL; cur = cur->next) {
    if (cur->item == target) {
      return true;
    }
  }
  return false;
}
```

### Destruction: save `next` BEFORE `free(cur)`

Look at what happens if you write `for (cur = lst->head; cur != NULL; cur = cur->next) { free(cur); }`: right after `free(cur)`, the `for` header evaluates `cur->next` on freed memory (**use-after-free**)! Always capture `next` in a local pointer first:

```c
// llist_destroy(lst) frees every node in lst safely (saves next BEFORE free!).
// requires: lst != NULL
// effects: frees all nodes and sets lst->head = NULL
// time: O(n)
void llist_destroy(LList *lst) {
  assert(lst != NULL);
  struct lnode *cur = lst->head;
  while (cur != NULL) {
    struct lnode *next = cur->next;
    free(cur);
    cur = next;
  }
  lst->head = NULL;
}
```

Setting `lst->head = NULL;` at the end leaves the list cleanly reusable and empty instead of holding a dangling head pointer.

---

## 3. Linus's Pointer-to-Pointer Trick (`struct lnode **pp`)

Normally, inserting into or deleting from a linked list forces you into two awkward branches: one updating `lst->head` when acting on node 0, and a completely different `prev->next` branch when acting deeper in the list.

Watch how `struct lnode **pp` eliminates that special case completely in `llist_insert_sorted` and `llist_remove_first`:

```c
// llist_insert_sorted(lst, val) inserts val into a sorted non-decreasing list.
// Uses pointer-to-pointer pp (&lst->head or &cur->next) so inserting before
// head and inserting in the middle follow the EXACT same code path!
// requires: lst != NULL and lst is sorted non-decreasing
// effects: allocates one node and updates lst
// time: O(n)
void llist_insert_sorted(LList *lst, int val) {
  assert(lst != NULL);
  struct lnode **pp = &lst->head;
  while (*pp != NULL && (*pp)->item < val) {
    pp = &((*pp)->next);
  }
  *pp = make_node(val, *pp);
}

// llist_remove_first(lst, target) unlinks and frees the first node matching
// target, returning true if found (false if absent).
// requires: lst != NULL
// effects: frees matching node if found
// time: O(n)
bool llist_remove_first(LList *lst, int target) {
  assert(lst != NULL);
  struct lnode **pp = &lst->head;
  while (*pp != NULL) {
    if ((*pp)->item == target) {
      struct lnode *victim = *pp;
      *pp = victim->next;
      free(victim);
      return true;
    }
    pp = &((*pp)->next);
  }
  return false;
}
```

Trace `pp` mentally: **`pp` does not point to a node; `pp` points to the pointer slot (`lst->head` OR some `prev->next`) that holds the address of the current node!**
- At the start, `pp = &lst->head`, so `*pp` is `lst->head`.
- On each step, `pp = &((*pp)->next)`, so `*pp` becomes the next link box.
- When `*pp` finds the insertion or deletion spot, writing `*pp = ...` updates either `lst->head` or `prev->next` with the exact same single assignment!

---

## 4. In-Place Reversal (`prev`, `cur`, `next`)

In CS 135, reversing a list rebuilt `cons` boxes onto an accumulator. In C, we flip every arrow backwards in place using zero `malloc` calls:

```c
// llist_reverse_inplace(lst) reverses pointer links in O(n) time, O(1) space.
// requires: lst != NULL
// effects: rewires all next pointers in lst
void llist_reverse_inplace(LList *lst) {
  assert(lst != NULL);
  struct lnode *prev = NULL;
  struct lnode *cur = lst->head;
  while (cur != NULL) {
    struct lnode *next = cur->next;
    cur->next = prev;
    prev = cur;
    cur = next;
  }
  lst->head = prev;
}
```

Trace `[30 -> 20 -> 10 -> NULL]` step by step:

```text
Start:  prev = NULL,   cur = [30]->[20]->[10]->NULL
Step 1: next = [20],   [30]->NULL,          prev = [30], cur = [20]
Step 2: next = [10],   [20]->[30]->NULL,    prev = [20], cur = [10]
Step 3: next = NULL,   [10]->[20]->[30]->NULL, prev = [10], cur = NULL
End:    lst->head = prev ([10])!
```

Order inside the loop matters strictly:
1. Save `next = cur->next` (before breaking the forward link).
2. Reverse `cur->next = prev`.
3. Advance `prev = cur`, then `cur = next`.

---

## Gotchas Checklist

1. **Advancing `cur = cur->next` after `free(cur)`:** Instant use-after-free. Always save `next` first.
2. **Writing `free(victim)` in `llist_remove_first` *before* reading `victim->next`:** Always unlink `*pp = victim->next;` before `free(victim);`.
3. **Mutating a list directly from `const struct lnode *`:** Keep read-only functions (`llist_length`, `llist_sum`, `llist_contains`) taking `const LList *`.
4. **Losing the head pointer (`lst->head = lst->head->next;` without saving `old_head`):** Leaks the removed front node permanently.

## Fun Hook

In a famous TED talk, Linus Torvalds contrasted "poor taste" linked-list deletion (with an ugly `if (prev == NULL)` branch to handle the head) against "good taste" deletion using `struct node **pp` (`*pp = victim->next;`). You now know the exact two-star pointer pattern Linus cited as clean C design.
