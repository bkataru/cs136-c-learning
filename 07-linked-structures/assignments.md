# Unit 07 Assignments: Linked Lists, Queues, and BSTs

**Rules:**
- Attempt **Part A (Problems 1-3) on paper first** before compiling anything.
- Implement **Part B (Problems 4-11)** in `solutions.c` using C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`).
- Every line at most 80 characters. Clean up every single heap node (`free_chain`, `free_tree`) before `main` returns!

---

## Part A: Paper Box-and-Pointer Traces (In-Class)

### Problem 1: Trace Three-Pointer Reversal
Draw boxes and pointers after **each iteration** of `llist_reverse_inplace` on `head -> [10] -> [20] -> [30] -> NULL`. Label `prev`, `cur`, and `next` at each step.

### Problem 2: Spot the Two Heap Bugs
Find the memory bugs in both functions below before running anything:
```text
/* Bug A */
void destroy_list_bad(struct lnode *head) {
  for (struct lnode *p = head; p != NULL; p = p->next) {
    free(p);
  }
}

/* Bug B */
void destroy_bst_bad(struct bst_node *n) {
  if (n == NULL) return;
  free(n);
  destroy_bst_bad(n->left);
  destroy_bst_bad(n->right);
}
```

### Problem 3: Why `node->left->key < node->key` Is Not Enough for a BST
Draw a 4-node binary tree where *every* node satisfies `(left == NULL || left->key < node->key)` and `(right == NULL || right->key > node->key)`, yet the tree is **NOT** a valid Binary Search Tree! Where would `bst_contains` fail on your tree?

---

## Part B: Coding Problems

### Problem 4: `llist_append_tail` *(easy)*
Write `struct lnode *llist_append_tail(struct lnode *head, int val)` allocating a new node holding `val`, attaching it at the very end of the chain (handle `head == NULL`!), and returning the (possibly updated) head pointer.

### Problem 5: `llist_remove_all` *(medium)*
Write `struct lnode *llist_remove_all(struct lnode *head, int target)` unlinking and freeing **every** node matching `target` (including consecutive matches at the front or end) and returning the updated head pointer. Use `struct lnode **pp` so there are zero special head cases!
Example: `[5 -> 1 -> 5 -> 2 -> 5]` removing `5` becomes `[1 -> 2]`.

### Problem 6: `llist_merge_sorted` *(medium-challenge)*
Write `struct lnode *llist_merge_sorted(struct lnode *a, struct lnode *b)` splicing two sorted non-decreasing linked lists into one sorted list in **$O(|a| + |b|)$ time and $O(1)$ extra space** (rewire existing nodes directly without calling `malloc`!). The merge consumes both lists: reusing their nodes means the caller must not free `a` or `b` separately afterwards. Hint: start with a stack-allocated dummy head `struct lnode dummy = {0, NULL};` and return `dummy.next`.

### Problem 7: `llist_has_cycle` *(challenge)*
Write `bool llist_has_cycle(const struct lnode *head)` using Floyd's Tortoise and Hare (two pointers moving at 1x and 2x speed) in **$O(n)$ time and $O(1)$ extra space** to detect if any `next` link loops back onto an earlier node.

### Problem 8: `llist_middle` *(easy-medium)*
Using the slow/fast pointer trick, write `const struct lnode *llist_middle(const struct lnode *head)` returning the middle node in one $O(n)$ pass (for even length, return the second of the two middle nodes; return `NULL` when `head == NULL`).

### Problem 9: `tree_min` and `tree_max` *(easy)*
Given a non-empty valid BST (`root != NULL`), write `int tree_min(const struct bst_node *root)` and `int tree_max(const struct bst_node *root)` iteratively in $O(h)$ time and $O(1)$ space.

### Problem 10: `tree_count_leaves` *(easy)*
Write `int tree_count_leaves(const struct bst_node *root)` returning the number of leaf nodes (nodes where both `left == NULL` and `right == NULL`).

### Problem 11: `tree_is_valid_bst` *(challenge)*
Write `bool tree_is_valid_bst(const struct bst_node *root)` verifying the **global** BST invariant (strict inequality: left `<` key `<` right) using recursive `(lo, hi)` bounds (`long long` bounds cleanly handle `INT_MIN` and `INT_MAX` nodes!).
